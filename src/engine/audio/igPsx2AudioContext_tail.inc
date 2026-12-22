namespace Gap {
namespace Audio {

void igPsx2AudioContext::setImmediateMode(int mode)
{
    if (!_immediateMode && mode == 1)
        flush();
    _immediateMode = mode == 1;
}

void igPsx2AudioContext::initDefaults()
{
    g_audioSources = igPsx2AudioSourceList::_instantiateRefFromPool(getMemoryPool());
}
}
}

/* The IOP's end-of-source message: the source it names stops playing. */
void igPsx2AudioContext_OnSourceEnd(void *packet)
{
    g_audioSources->get(((int *)packet)[3])._playing = 0;
}

int g_pendingIopCallbackValue;
Gap::Core::igSemaphore *g_streamingSemaphore;

void igPsx2AudioContext_OnStreamRequest(void *packet) {
    g_pendingIopCallbackValue = ((int *)packet)[3] | 0x20000000;
    g_streamingSemaphore->releaseResourceFromInterrupt();
}

void igPsx2AudioContext_StreamingThread(int (*callback)(int)) {
    for (;;) {
        g_streamingSemaphore->obtainResource(true);
        callback(g_pendingIopCallbackValue);
    }
}

namespace Gap {
namespace Audio {

void igPsx2AudioContext::close()
{
    if (_connection != 0) {
        igPsx2IopRpcConnection_CallNoData((igPsx2IopRpcConnectionView *)_connection.p, kSoundCommandClose, 1);
        _connection = 0;
    }
    if (_batchMemory != 0) {
        free(_batchMemory);
        _batchMemory = 0;
    }
}

void igPsx2AudioContext::releaseDefaults()
{
    close();
    g_audioSources.clear();
    igObject::releaseDefaults();
}
}
}

namespace Gap {
namespace Audio {

igResult igPsx2AudioContext::open()
{
    if (sceSifSearchModuleByName("Intrinsic_Sound_Module") < 0) {
        if (igPsx2_LoadIopModule("igAudio.irx", 2, 0, 0) != g_resultSuccess)
            return g_resultFailure;
    }
    igMemoryPoolView *pool = getMemoryPool();
    _connection.release();
    _connection.p = (igPsx2IopRpcConnection *)igPsx2IopRpcConnection_Create((int)pool);
    igPsx2IopRpcConnection_Bind((igPsx2IopRpcConnectionView *)_connection.p, 0x12111);
    int *settings = (int *)mallocAligned(16, 16);
    settings[0] = _sdInitValue;
    settings[1] = _maxWavCount;
    settings[2] = _maxVagCount;
    g_audioSources->setCapacity(_maxWavCount + _maxVagCount);
    g_audioSources->setCount(_maxWavCount + _maxVagCount);
    g_audioSources->clearAll();
    igPsx2IopRpcConnection_Call((igPsx2IopRpcConnectionView *)_connection.p, kSoundCommandInit, settings, 16, 0, 0, 0);
    free(settings);
    igPsx2IopRpcConnection_CallWithData((igPsx2IopRpcConnectionView *)_connection.p, kSoundCommandSetMasterVolume0, 0x3FFF3FFF, 0, 0);
    igPsx2IopRpcConnection_CallWithData((igPsx2IopRpcConnectionView *)_connection.p, kSoundCommandSetMasterVolume1, 0x3FFF3FFF, 0, 0);
    _batchMemory = (int *)mallocAligned(0x2000, 16);
    DIntr();
    sceSifAddCmdHandler(3, (void (*)(void *, void *))igPsx2AudioContext_OnSourceEnd, 0);
    EIntr();
    return g_resultSuccess;
}

void igPsx2AudioContext::vfunc_61(int index, int value)
{
    g_audioSources->get(index)._flag8_4 = value;
    g_audioSources->get(index)._dirty = 1;
}

int igPsx2AudioContext::createSource()
{
    int count = g_audioSources->getCount();
    int i = 0;
    for (; i < count; i++) {
        if (!g_audioSources->get(i)._used)
            break;
    }
    if (i == count)
        return -1;
    igPsx2AudioSource *source = &g_audioSources->get(i);
    memset(source, 0, sizeof(igPsx2AudioSource));
    source->_used = 1;
    source->_volume = 1.0f;
    source->_leftGain = 1.0f;
    source->_rightGain = 1.0f;
    source->_streamBufferSize = 0x4000;
    source->_pitch = 0x10000;
    source->_partner = -1;
    return i;
}

igResult igPsx2AudioContext::destroySource(int index)
{
    igPsx2AudioSource *source = &g_audioSources->get(index);
    int partner = source->_partner;
    if (partner >= 0)
        g_audioSources->get(partner)._partner = -1;
    igPsx2IopRpcConnection_CallNoData((igPsx2IopRpcConnectionView *)_connection.p, index | kSoundCommandDestroy, 0);
    source->_used = 0;
    return g_resultSuccess;
}

/* matching construct: a small sweep of spellings */
void igPsx2AudioContext::setSourceFormat(int index, PlayRequest *request)
{
    igPsx2AudioSource *source = &g_audioSources->get(index);
    if (request->channels > 1)
        source->_stereo = 1;
    switch (request->mode) {
    case kPlayResidentPaused:
        source->_startPaused = 1;
        source->_resident = 1;
        break;
    case kPlayResident:
        source->_resident = 1;
        source->_startPlaying = 1;
        break;
    case kPlayStreamedPaused:
        source->_streamed = 1;
        source->_startPaused = 1;
        break;
    case kPlayStreamed:
        source->_streamed = 1;
        source->_startPosition = (unsigned int)floor(request->start);
        source->_startPlaying = 1;
        break;
    case 0:
        return;
    default:
        return;
    }
    source->_dirty = 1;
}

igResult igPsx2AudioContext::setSourceDataAsync(int index, void *data, int parameter, int size, int callback)
{
    return uploadSource(index, data, parameter, size, true, callback, true);
}

igResult igPsx2AudioContext::setSourceData(int index, void *data, int parameter, int size)
{
    return uploadSource(index, data, parameter, size, false, 0, true);
}

igResult igPsx2AudioContext::uploadSource(int index, void *data, int parameter, int size, bool async, int callback, bool streamed)
{
    if ((int)data & 0xF)
        return g_resultFailure;
    igPsx2AudioSource *source = &g_audioSources->get(index);
    if (source->_takesNoData)
        return g_resultFailure;
    int *message = (int *)mallocAligned(16, 16);
    int *reply = (int *)mallocAligned(16, 16);
    unsigned char flags;
    if (source->_streamed)
        flags = kSoundLoadStreamed;
    else if (source->_resident)
        flags = kSoundLoadResident;
    else
        flags = kSoundLoadAuto | kSoundLoadPaused;
    if (source->_startPaused)
        flags |= kSoundLoadPaused;
    message[0] = (source->_streamBufferSize << 8) | flags;
    message[1] = size;
    message[2] = parameter;
    message[3] = (int)data & 0xDFFFFFFF;
    SyncDCache(data, (char *)data + size);
    if (async) {
        igPsx2IopRpcConnection_Call((igPsx2IopRpcConnectionView *)_connection.p, index | kSoundCommandLoadData, message, 16, 0, 0, 0);
        if (streamed)
            *reply = kSoundReplyStreamed;
        else
            *reply = kSoundReplyResident;
    } else {
        igPsx2IopRpcConnection_Call((igPsx2IopRpcConnectionView *)_connection.p, index | kSoundCommandLoadData, message, 16, reply, 16, 0);
    }
    free(message);
    source->_dirty = 1;
    int result = *reply;
    if (result != kSoundReplyFailed) {
        if (result == kSoundReplyStreamed) {
            source->_streamed = 1;
            if (source->_startPosition != 0)
                igPsx2IopRpcConnection_CallWithData((igPsx2IopRpcConnectionView *)_connection.p, index | kSoundCommandSetStartPosition, source->_startPosition, 0, 0);
        } else {
            source->_resident = 1;
        }
        free(reply);
        return g_resultSuccess;
    }
    free(reply);
    return g_resultFailure;
}

/* Has the IOP sound module load the sound file `name` for source `index`, held the way `request` asks or, without one, as
 * the module chooses. */
igResult igPsx2AudioContext::loadSoundFile(int index, char *name, PlayRequest *request)
{
    int *reply;
    int size;
    LoadFileMessage *message;
    char *path;
    igPsx2AudioSource *source;
    int length;
    source = &g_audioSources->get(index);
    path = Gap::Core::igPsx2File::makeCompletePath(name);
    length = strlen(path) + 5;
    size = length + ((16 - (length & 0xF)) & 0xF);
    if (size > 128) {
        return g_resultFailure;
    }
    message = (LoadFileMessage *)mallocAligned(size, 16);
    if (request != 0) {
        switch (request->mode) {
        case kPlayResidentPaused:
            message->flags = kSoundLoadResident | kSoundLoadPaused;
            break;
        case kPlayResident:
            message->flags = kSoundLoadResident;
            break;
        case kPlayStreamedPaused:
            message->flags = kSoundLoadStreamed | kSoundLoadPaused;
            break;
        case kPlayStreamed:
            message->flags = kSoundLoadStreamed;
            break;
        case 0:
            return g_resultFailure;
        default:
            return g_resultFailure;
        }
    } else {
        message->flags = kSoundLoadAuto | kSoundLoadPaused;
    }
    unsigned int bufferSize = source->_streamBufferSize;
    message->bufferSize[0] = bufferSize;
    message->bufferSize[1] = bufferSize >> 8;
    message->bufferSize[2] = bufferSize >> 16;
    sprintf(message->path, "%s", path);
    Memory_FreeBuffer(path);
    reply = (int *)mallocAligned(16, 16);
    igPsx2IopRpcConnection_Call((igPsx2IopRpcConnectionView *)_connection.p, index | kSoundCommandLoadFile, message, size, reply, 16, 0);
    free(message);
    source->_dirty = 1;
    if (*reply != kSoundReplyFailed) {
        if (request != 0) {
            source->_startPlaying = 1;
            if (request->mode == kPlayStreamedPaused || request->mode == kPlayResidentPaused) {
                source->_startPaused = 1;
            }
        }
        if (*reply == kSoundReplyStreamed) {
            source->_streamed = 1;
            if (request != 0) {
                igPsx2IopRpcConnectionView *connection = (igPsx2IopRpcConnectionView *)_connection.p;
                igPsx2IopRpcConnection_CallWithData(connection, index | kSoundCommandSetStartPosition, (unsigned int)floor(request->start), 0, 0);
            }
        } else {
            source->_resident = 1;
        }
        free(reply);
        return g_resultSuccess;
    } else {
        free(reply);
        return g_resultFailure;
    }
}

igResult igPsx2AudioContext::isSourceDataLoaded(int index, int request)
{
    int status;
    igPsx2IopRpcConnection_CallWithData((igPsx2IopRpcConnectionView *)_connection.p, index | kSoundCommandGetLoadStatus, request, &status, 1);
    if (status == 2)
        return g_resultSuccess;
    return g_resultFailure;
}

void *igPsx2AudioContext::vfunc_51()
{
    void *reply = ((igMemoryPoolView *)getMemoryPool())->AllocateAligned(0x20, 0x10);
    igPsx2IopRpcConnection_Call((igPsx2IopRpcConnectionView *)_connection.p, 0x10000, 0, 0, reply, 0x20, 0);
    return reply;
}

void igPsx2AudioContext::vfunc_52(int *first, int *second, int *third, int *fourth)
{
    int reply[4];
    igPsx2IopRpcConnection_Call((igPsx2IopRpcConnectionView *)_connection.p, 0xE0000, 0, 0, reply, 0x20, 0);
    if (first != 0)
        *first = reply[0];
    if (second != 0)
        *second = reply[1];
    if (third != 0)
        *third = reply[2];
    if (fourth != 0)
        *fourth = reply[3];
}

igResult igPsx2AudioContext::setSourceVolume(int index, float volume)
{
    igPsx2AudioSource *source = &g_audioSources->get(index);
    source->_volume = volume;
    if (_immediateMode) {
        igPsx2IopRpcConnectionView *connection = (igPsx2IopRpcConnectionView *)_connection.p;
        igPsx2IopRpcConnection_CallWithData(connection, index | kSoundCommandSetVolume, packVolume(source), 0, 0);
    } else
        source->_changed._volume = 1;
    return g_resultSuccess;
}

igResult igPsx2AudioContext::setSourcePan(int index, float pan)
{
    igPsx2AudioSource *source = &g_audioSources->get(index);
    if (pan == 0.0f) {
        source->_leftGain = 1.0f;
        source->_rightGain = 1.0f;
    } else if (pan < 0.0f) {
        source->_leftGain = 1.0f;
        source->_rightGain = 1.0f + pan;
    } else {
        source->_rightGain = 1.0f;
        source->_leftGain = 1.0f - pan;
    }
    if (_immediateMode) {
        igPsx2IopRpcConnectionView *connection = (igPsx2IopRpcConnectionView *)_connection.p;
        igPsx2IopRpcConnection_CallWithData(connection, index | kSoundCommandSetVolume, packVolume(source), 0, 0);
    } else
        source->_changed._volume = 1;
    return g_resultSuccess;
}

igResult igPsx2AudioContext::setSourcePitch(int index, float pitch)
{
    igPsx2AudioSource *source = &g_audioSources->get(index);
    if (source->_resident)
        return g_resultFailure;
    int whole = (int)floor(pitch);
    pitch = pitch - (float)floor(pitch);
    int fixedPitch = (whole << 16) | (int)((double)0xffff * pitch);
    source->_pitch = fixedPitch;
    if (_immediateMode)
        igPsx2IopRpcConnection_CallWithData((igPsx2IopRpcConnectionView *)_connection.p, index | kSoundCommandSetPitch, fixedPitch, 0, 0);
    else
        source->_changed._pitch = 1;
    return g_resultSuccess;
}

void igPsx2AudioContext::setSourceLoop(int index, unsigned char loop)
{
    igPsx2AudioSource *source = &g_audioSources->get(index);
    if (source->_loop != loop && (!source->_flag9_1 || source->_dirty)) {
        source->_loop = loop;
        source->_dirty = 1;
    }
}

void igPsx2AudioContext::linkSources(int first, int second)
{
    g_audioSources->get(first)._partner = second;
    g_audioSources->get(second)._partner = first;
    igPsx2IopRpcConnection_CallWithData((igPsx2IopRpcConnectionView *)_connection.p, first | kSoundCommandLink, second, 0, 1);
}

void igPsx2AudioContext::updateSource(int index)
{
    igPsx2AudioSource *source = &g_audioSources->get(index);
    if (!_immediateMode) {
        source->_changed._source = 1;
        return;
    }
    igPsx2IopRpcConnectionView *connection = (igPsx2IopRpcConnectionView *)_connection.p;
    igPsx2IopRpcConnection_CallWithData(connection, index | kSoundCommandSetFlags, packSourceFlags(source), 0, 1);
    source->_dirty = 0;
}

void igPsx2AudioContext::playSource(int index)
{
    int command[5];
    igPsx2AudioSource *source = &g_audioSources->get(index);
    if (!source->_playing || source->_paused) {
        source->_playing = 1;
        source->_paused = 0;
        int partner = source->_partner;
        if (partner >= 0) {
            igPsx2AudioSource *linked = &g_audioSources->get(partner);
            linked->_playing = 1;
            linked->_paused = 0;
        }
        if (!_immediateMode) {
            source->_changed._play = 1;
            return;
        }
        command[0] = packVolume(source);
        command[1] = source->_pitch;
        if (source->_dirty) {
            command[2] = packSourceFlags(source);
            igPsx2IopRpcConnection_Call((igPsx2IopRpcConnectionView *)_connection.p, index | kSoundCommandPlayWithFlags, command, 0x10, 0, 0, 0);
            source->_dirty = 0;
            return;
        }
        igPsx2IopRpcConnection_Call((igPsx2IopRpcConnectionView *)_connection.p, index | kSoundCommandPlay, command, 0x10, 0, 0, 0);
    }
}

void igPsx2AudioContext::stopSource(int index)
{
    igPsx2AudioSource *source = &g_audioSources->get(index);
    source->_playing = 0;
    int partner = source->_partner;
    if (partner >= 0) {
        igPsx2AudioSource *linked = &g_audioSources->get(partner);
        linked->_playing = 0;
    }
    if (_immediateMode) {
        igPsx2IopRpcConnection_CallNoData((igPsx2IopRpcConnectionView *)_connection.p, index | kSoundCommandStop, 0);
        return;
    }
    source->_changed._play = 1;
}

void igPsx2AudioContext::pauseSource(int index)
{
    igPsx2AudioSource *source = &g_audioSources->get(index);
    /* matching construct: spelling sweep — the redundant !_playing test keeps retail's second branch on the same flag */
    if (!(source->_playing || (!source->_playing && source->_changed._play)))
        return;
    source->_paused = 1;
    int partner = source->_partner;
    if (partner >= 0) {
        igPsx2AudioSource *linked = &g_audioSources->get(partner);
        linked->_paused = 1;
    }
    if (_immediateMode)
        igPsx2IopRpcConnection_CallNoData((igPsx2IopRpcConnectionView *)_connection.p, index | kSoundCommandPause, 0);
    else
        source->_changed._stop = 1;
}

void igPsx2AudioContext::setSourceBufferSize(int index, int size)
{
    if (!(size & 0x3F))
        g_audioSources->get(index)._streamBufferSize = size & ~0x3F;
}

void igPsx2AudioContext::startStreamingThread(int (*callback)(int))
{
    if (_streamingThread == 0) {
        Gap::Core::igSemaphore *semaphore = Gap::Core::igSemaphore::_instantiateFromPool(0);
        g_streamingSemaphore = semaphore;
        semaphore->activate();
        g_streamingSemaphore->obtainResource(true);
        _streamingThread = (igThread *)igThread_Create(0);
        ((igPsx2ThreadCalls *)_streamingThread.p)->setFunction((void *)&igPsx2AudioContext_StreamingThread);
        ((igPsx2ThreadCalls *)_streamingThread.p)->setArg((void *)callback);
        ((igPsx2ThreadCalls *)_streamingThread.p)->start();
        DIntr();
        sceSifAddCmdHandler(0, (void (*)(void *, void *))&igPsx2AudioContext_OnStreamRequest, (void *)&g_pendingIopCallbackValue);
        EIntr();
    }
}
}
}
