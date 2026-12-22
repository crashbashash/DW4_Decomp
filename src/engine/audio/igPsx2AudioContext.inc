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

void *igPsx2AudioContext_StreamingThread(void *callback) {
    for (;;) {
        g_streamingSemaphore->obtainResource(true);
        ((int (*)(int))callback)(g_pendingIopCallbackValue);
    }
}

namespace Gap {
namespace Audio {

void igPsx2AudioContext::close()
{
    if (_connection != 0) {
        _connection->callNoData(kSoundCommandClose, true);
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

igResult igPsx2AudioContext::open()
{
    if (sceSifSearchModuleByName("Intrinsic_Sound_Module") < 0) {
        if (igPsx2_LoadIopModule("igAudio.irx", 2, 0, 0) != g_resultSuccess)
            return g_resultFailure;
    }
    igMemoryPoolView *pool = getMemoryPool();
    _connection.release();
    _connection.p = Gap::Core::igPsx2IopRpcConnection::_instantiateFromPool(pool);
    _connection->bind(0x12111);
    int *settings = (int *)mallocAligned(16, 16);
    settings[0] = _sdInitValue;
    settings[1] = _maxWavCount;
    settings[2] = _maxVagCount;
    g_audioSources->setCapacity(_maxWavCount + _maxVagCount);
    g_audioSources->setCount(_maxWavCount + _maxVagCount);
    g_audioSources->clearAll();
    _connection->call(kSoundCommandInit, settings, 16, 0, 0, false);
    free(settings);
    _connection->callWithData(kSoundCommandSetMasterVolume0, 0x3FFF3FFF, 0, false);
    _connection->callWithData(kSoundCommandSetMasterVolume1, 0x3FFF3FFF, 0, false);
    _batchMemory = (int *)mallocAligned(0x2000, 16);
    DIntr();
    sceSifAddCmdHandler(3, (void (*)(void *, void *))igPsx2AudioContext_OnSourceEnd, 0);
    EIntr();
    return g_resultSuccess;
}

void igPsx2AudioContext::setSourceOption(int index, int value)
{
    g_audioSources->get(index)._option = value;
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
    _connection->callNoData(index | kSoundCommandDestroy, false);
    source->_used = 0;
    return g_resultSuccess;
}

void igPsx2AudioContext::setSourceFormat(int index, igWaveFormat *format)
{
    igPsx2AudioSource *source = &g_audioSources->get(index);
    if (format->_channels > 1)
        source->_stereo = 1;
    switch (format->_dataType) {
    case igWaveFormat::MS_WAV:
        source->_hasHeader = 1;
        source->_wav = 1;
        break;
    case igWaveFormat::RAW_PCM:
        source->_wav = 1;
        source->_formatGiven = 1;
        break;
    case igWaveFormat::PSX2_VAG:
        source->_vag = 1;
        source->_hasHeader = 1;
        break;
    case igWaveFormat::PSX2_ADPCM:
        source->_vag = 1;
        source->_sampleRate = (unsigned int)floor(format->_sampleRate);
        source->_formatGiven = 1;
        break;
    case igWaveFormat::UNKNOWN:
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

igResult igPsx2AudioContext::uploadSource(int index, void *data, int parameter, int size, bool async, int callback, bool vag)
{
    if ((int)data & 0xF)
        return g_resultFailure;
    igPsx2AudioSource *source = &g_audioSources->get(index);
    if (source->_takesNoData)
        return g_resultFailure;
    int *message = (int *)mallocAligned(16, 16);
    int *reply = (int *)mallocAligned(16, 16);
    unsigned char flags;
    if (source->_vag)
        flags = kSoundLoadVag;
    else if (source->_wav)
        flags = kSoundLoadWav;
    else
        flags = kSoundLoadAuto | kSoundLoadHeader;
    if (source->_hasHeader)
        flags |= kSoundLoadHeader;
    message[0] = (source->_streamBufferSize << 8) | flags;
    message[1] = size;
    message[2] = parameter;
    message[3] = (int)data & 0xDFFFFFFF;
    SyncDCache(data, (char *)data + size);
    if (async) {
        _connection->call(index | kSoundCommandLoadData, message, 16, 0, 0, false);
        if (vag)
            *reply = kSoundReplyVag;
        else
            *reply = kSoundReplyWav;
    } else {
        _connection->call(index | kSoundCommandLoadData, message, 16, reply, 16, false);
    }
    free(message);
    source->_dirty = 1;
    int result = *reply;
    if (result != kSoundReplyFailed) {
        if (result == kSoundReplyVag) {
            source->_vag = 1;
            if (source->_sampleRate != 0)
                _connection->callWithData(index | kSoundCommandSetSampleRate, source->_sampleRate, 0, false);
        } else {
            source->_wav = 1;
        }
        free(reply);
        return g_resultSuccess;
    }
    free(reply);
    return g_resultFailure;
}

/* Has the IOP sound module load the sound file `name` for source `index`, which holds what `format` says or, without one, what
 * the module finds in its header. */
igResult igPsx2AudioContext::loadSoundFile(int index, char *name, igWaveFormat *format)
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
    if (format != 0) {
        switch (format->_dataType) {
        case igWaveFormat::MS_WAV:
            message->flags = kSoundLoadWav | kSoundLoadHeader;
            break;
        case igWaveFormat::RAW_PCM:
            message->flags = kSoundLoadWav;
            break;
        case igWaveFormat::PSX2_VAG:
            message->flags = kSoundLoadVag | kSoundLoadHeader;
            break;
        case igWaveFormat::PSX2_ADPCM:
            message->flags = kSoundLoadVag;
            break;
        case 0:
            return g_resultFailure;
        default:
            return g_resultFailure;
        }
    } else {
        message->flags = kSoundLoadAuto | kSoundLoadHeader;
    }
    unsigned int bufferSize = source->_streamBufferSize;
    message->bufferSize[0] = bufferSize;
    message->bufferSize[1] = bufferSize >> 8;
    message->bufferSize[2] = bufferSize >> 16;
    sprintf(message->path, "%s", path);
    Memory_FreeBuffer(path);
    reply = (int *)mallocAligned(16, 16);
    _connection->call(index | kSoundCommandLoadFile, message, size, reply, 16, false);
    free(message);
    source->_dirty = 1;
    if (*reply != kSoundReplyFailed) {
        if (format != 0) {
            source->_formatGiven = 1;
            if (format->_dataType == igWaveFormat::PSX2_VAG || format->_dataType == igWaveFormat::MS_WAV) {
                source->_hasHeader = 1;
            }
        }
        if (*reply == kSoundReplyVag) {
            source->_vag = 1;
            if (format != 0) {
                Gap::Core::igPsx2IopRpcConnection *connection = _connection;
                connection->callWithData(index | kSoundCommandSetSampleRate, (unsigned int)floor(format->_sampleRate), 0, false);
            }
        } else {
            source->_wav = 1;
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
    _connection->callWithData(index | kSoundCommandGetLoadStatus, request, &status, true);
    if (status == 2)
        return g_resultSuccess;
    return g_resultFailure;
}

void *igPsx2AudioContext::getModuleInfo()
{
    void *reply = ((igMemoryPoolView *)getMemoryPool())->mallocAligned(0x20, 0x10);
    _connection->call(kSoundCommandGetModuleInfo, 0, 0, reply, 0x20, false);
    return reply;
}

void igPsx2AudioContext::getModuleStatus(int *first, int *second, int *third, int *fourth)
{
    int reply[4];
    _connection->call(kSoundCommandGetModuleStatus, 0, 0, reply, 0x20, false);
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
        Gap::Core::igPsx2IopRpcConnection *connection = _connection;
        connection->callWithData(index | kSoundCommandSetVolume, packVolume(source), 0, false);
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
        Gap::Core::igPsx2IopRpcConnection *connection = _connection;
        connection->callWithData(index | kSoundCommandSetVolume, packVolume(source), 0, false);
    } else
        source->_changed._volume = 1;
    return g_resultSuccess;
}

igResult igPsx2AudioContext::setSourcePitch(int index, float pitch)
{
    igPsx2AudioSource *source = &g_audioSources->get(index);
    if (source->_wav)
        return g_resultFailure;
    int whole = (int)floor(pitch);
    pitch = pitch - (float)floor(pitch);
    int fixedPitch = (whole << 16) | (int)((double)0xffff * pitch);
    source->_pitch = fixedPitch;
    if (_immediateMode)
        _connection->callWithData(index | kSoundCommandSetPitch, fixedPitch, 0, false);
    else
        source->_changed._pitch = 1;
    return g_resultSuccess;
}

void igPsx2AudioContext::setSourceLoop(int index, unsigned char loop)
{
    igPsx2AudioSource *source = &g_audioSources->get(index);
    if (source->_loop != loop && (!source->_streamed || source->_dirty)) {
        source->_loop = loop;
        source->_dirty = 1;
    }
}

void igPsx2AudioContext::linkSources(int first, int second)
{
    g_audioSources->get(first)._partner = second;
    g_audioSources->get(second)._partner = first;
    _connection->callWithData(first | kSoundCommandLink, second, 0, true);
}

void igPsx2AudioContext::updateSource(int index)
{
    igPsx2AudioSource *source = &g_audioSources->get(index);
    if (!_immediateMode) {
        source->_changed._source = 1;
        return;
    }
    Gap::Core::igPsx2IopRpcConnection *connection = _connection;
    connection->callWithData(index | kSoundCommandSetFlags, packSourceFlags(source), 0, true);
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
            _connection->call(index | kSoundCommandPlayWithFlags, command, 0x10, 0, 0, false);
            source->_dirty = 0;
            return;
        }
        _connection->call(index | kSoundCommandPlay, command, 0x10, 0, 0, false);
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
        _connection->callNoData(index | kSoundCommandStop, false);
        return;
    }
    source->_changed._play = 1;
}

void igPsx2AudioContext::pauseSource(int index)
{
    igPsx2AudioSource *source = &g_audioSources->get(index);
    /* matching construct: retail tests _playing a second time; `_playing || _changed._play`, also through a local, gives
     * 24 bytes less */
    if (!(source->_playing || (!source->_playing && source->_changed._play)))
        return;
    source->_paused = 1;
    int partner = source->_partner;
    if (partner >= 0) {
        igPsx2AudioSource *linked = &g_audioSources->get(partner);
        linked->_paused = 1;
    }
    if (_immediateMode)
        _connection->callNoData(index | kSoundCommandPause, false);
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
        _streamingThread = Gap::Core::igThread::_instantiateFromPool(0);
        _streamingThread->setFunction(&igPsx2AudioContext_StreamingThread);
        _streamingThread->setFunctionArgument((void *)callback);
        _streamingThread->activate();
        DIntr();
        sceSifAddCmdHandler(0, (void (*)(void *, void *))&igPsx2AudioContext_OnStreamRequest, (void *)&g_pendingIopCallbackValue);
        EIntr();
    }
}
}
}

namespace Gap {
namespace Audio {

int igPsx2AudioContext::allocateStreamMemory(int size)
{
    return (int)mallocAligned(size, getSourceDataAlignment()) | 0x20000000;
}

unsigned short igPsx2AudioContext::getSourceDataAlignment()
{
    return 0x10;
}

void igPsx2AudioContext::freeStreamMemory(int address)
{
    free((void *)(address & 0xDFFFFFFF));
}

void igPsx2AudioContext::setSourceTakesNoData(int index)
{
    g_audioSources->get(index)._takesNoData = 1;
    g_audioSources->get(index)._dirty = 1;
}

void igPsx2AudioContext::setSourceStreamed(int index)
{
    g_audioSources->get(index)._streamed = 1;
    g_audioSources->get(index)._dirty = 1;
}

void igPsx2AudioContext::setSourceCore(int index, int core)
{
    g_audioSources->get(index)._core = core;
    g_audioSources->get(index)._dirty = 1;
    g_audioSources->get(index)._voiceGiven = 1;
}

void igPsx2AudioContext::setSourceVoice(int index, int core, int voice)
{
    int offset = index;
    g_audioSources->get(offset)._core = core;
    g_audioSources->get(offset)._voice = voice;
    g_audioSources->get(offset)._voiceGiven = 1;
    g_audioSources->get(offset)._dirty = 1;
}

igResult igPsx2AudioContext::setSourcePosition(int index, int position)
{
    igPsx2AudioSource *source = &g_audioSources->get(index);
    if (source->_streamed)
        return g_resultSuccess;
    if (_immediateMode) {
        _connection->callWithData(index | kSoundCommandSetPosition, position, 0, false);
    } else {
        source->_position = position;
        source->_changed._position = 1;
    }
    return g_resultSuccess;
}

void igPsx2AudioContext::beginUpdates()
{

}

void igPsx2AudioContext::endUpdates()
{
    flush();
}

/* Sends every source's pending changes to the IOP as one batch of 16-byte commands. */
void igPsx2AudioContext::flush()
{
    if (_immediateMode)
        return;
    int sent = 0;
    int *command = _batchMemory + _batchOffset;
    int count = g_audioSources->getCount();
    for (int i = 0; i < count; i++) {
        igPsx2AudioSource *source = &g_audioSources->get(i);
        if (!source->_used) continue;
        if (source->_pending == 0) continue;
        if (source->_changed._source) {
            command[0] = i | kSoundCommandSetFlags;
            command[1] = packSourceFlags(source);
            source->_changed._source = 0;
            source->_dirty = 0;
            sent++;
            command += 4;
        }
        if (source->_changed._pitch) {
            sent++;
            command[0] = i | kSoundCommandSetPitch;
            command[1] = source->_pitch;
            command += 4;
        }
        if (source->_changed._volume) {
            command[0] = i | kSoundCommandSetVolume;
            command[1] = packVolume(source);
            sent++;
            command += 4;
        }
        if (source->_changed._position) {
            sent++;
            command[0] = i | kSoundCommandSetPosition;
            command[1] = source->_position;
            command += 4;
        }
        if (source->_changed._stop) {
            sent++;
            command[0] = i | kSoundCommandPause;
            command += 4;
        }
        if (source->_changed._play) {
            if (source->_playing) {
                command[1] = packVolume(source);
                command[2] = source->_pitch;
                if (source->_dirty) {
                    command[0] = i | kSoundCommandPlayWithFlags;
                    command[3] = packSourceFlags(source);
                    source->_dirty = 0;
                } else {
                    command[0] = i | kSoundCommandPlay;
                }
                sent++;
                command += 4;
            } else {
                sent++;
                command[0] = i | kSoundCommandStop;
                command += 4;
            }
        }
        source->_pending = 0;
    }
    if (sent <= 256 && sent != 0) {
        _connection->call(kSoundCommandBatch, _batchMemory + _batchOffset, sent * 16, 0, 0, false);
        _batchOffset = 1024 - _batchOffset;
    }
}

int igPsx2AudioContext::getSourcePosition(int index)
{
    int reply;
    _connection->callWithData(index | kSoundCommandGetPosition, 0, &reply, false);
    return reply;
}

int igPsx2AudioContext::isSourcePlaying(int index)
{
    return g_audioSources->get(index)._playing != 0;
}

unsigned igPsx2AudioContext::packVolume(const igPsx2AudioSource *source) const
{
    int maximum = 0x3FFF;
    float scaled = (float)maximum * source->_volume;
    unsigned left = (unsigned)(scaled * source->_leftGain);
    unsigned right = (unsigned)(scaled * source->_rightGain);
    return (left << 16) | right;
}

int igPsx2AudioContext::packSourceFlags(const igPsx2AudioSource *source) const
{
    SourceFlagWord word;
    word.flags.formatGiven = source->_formatGiven;
    word.flags.stereo = source->_stereo;
    word.flags.loop = source->_loop;
    word.flags.option = source->_option;
    word.flags.takesNoData = source->_takesNoData;
    word.flags.streamed = source->_streamed;
    word.flags.voiceGiven = source->_voiceGiven;
    word.flags.core = source->_core;
    word.flags.voice = source->_voice;
    return word.word;
}

void igPsx2AudioContext::setWindow(igWindow *window)
{
    _window = window;
}

igWindow *igPsx2AudioContext::getWindow()
{
    return _window;
}
}
}
