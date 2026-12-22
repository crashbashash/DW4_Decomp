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

/* The IOP's end-of-source command: the source its option word names stops playing. */
void igPsx2AudioContext_OnSourceEnd(void *packet, void *)
{
    g_audioSources->get(((sceSifCmdHdr *)packet)->opt)._playing = 0;
}

int g_pendingIopCallbackValue;
igSemaphore *g_streamingSemaphore;

/* The IOP's stream request: its option word is the request's address, read uncached by the streaming thread. */
void igPsx2AudioContext_OnStreamRequest(void *packet, void *) {
    g_pendingIopCallbackValue = ((sceSifCmdHdr *)packet)->opt | EE_UNCACHED;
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
    _connection = igPsx2IopRpcConnection::_instantiateRefFromPool(getMemoryPool());
    _connection->bind(kSoundServerId);
    SoundInitMessage *message = (SoundInitMessage *)mallocAligned(sizeof(SoundInitMessage), 16);
    message->sdInitValue = _sdInitValue;
    message->maxWavCount = _maxWavCount;
    message->maxVagCount = _maxVagCount;
    g_audioSources->setCapacity(_maxWavCount + _maxVagCount);
    g_audioSources->setCount(_maxWavCount + _maxVagCount);
    g_audioSources->clearAll();
    _connection->call(kSoundCommandInit, message, sizeof(SoundInitMessage), 0, 0, false);
    free(message);
    _connection->callWithData(kSoundCommandSetMasterVolume0, (kSoundFullVolume << 16) | kSoundFullVolume, 0, false);
    _connection->callWithData(kSoundCommandSetMasterVolume1, (kSoundFullVolume << 16) | kSoundFullVolume, 0, false);
    _batchMemory = (int *)mallocAligned(kSoundBatchCount * kSoundBatchSize * sizeof(SoundBatchCommand), 16);
    DIntr();
    sceSifAddCmdHandler(kSoundSifSourceEnd, igPsx2AudioContext_OnSourceEnd, 0);
    EIntr();
    return g_resultSuccess;
}

void igPsx2AudioContext::setSourceOption(int index, int value)
{
    g_audioSources->get(index)._option = value;
    g_audioSources->get(index)._dirty = 1;
}

/* What a new source has: the bytes of its buffer on the IOP, and its own pitch, 1 in 16.16. */
enum { kDefaultStreamBuffer = 0x4000, kOwnPitch = 0x10000 };

/* Takes a free source and gives it full volume and its own pitch; -1 when all are taken. */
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
    source->_streamBufferSize = kDefaultStreamBuffer;
    source->_pitch = kOwnPitch;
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
    LoadDataMessage *message = (LoadDataMessage *)mallocAligned(sizeof(LoadDataMessage), 16);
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
    message->flagsAndBufferSize = (source->_streamBufferSize << 8) | flags;
    message->size = size;
    message->parameter = parameter;
    message->address = (int)data & ~EE_UNCACHED;
    SyncDCache(data, (char *)data + size);
    if (async) {
        _connection->call(index | kSoundCommandLoadData, message, sizeof(LoadDataMessage), 0, 0, false);
        if (vag)
            *reply = kSoundReplyVag;
        else
            *reply = kSoundReplyWav;
    } else {
        _connection->call(index | kSoundCommandLoadData, message, sizeof(LoadDataMessage), reply, 16, false);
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
 * the module finds in its header. A bug of the original: a path too long, or a format it does not know, leaks the path. */
igResult igPsx2AudioContext::loadSoundFile(int index, char *name, igWaveFormat *format)
{
    igPsx2AudioSource *source = &g_audioSources->get(index);
    char *path = igPsx2File::makeCompletePath(name);
    int length = strlen(path) + 5; /* four bytes ahead of the path, and its end */
    int size = length + ((16 - (length & 0xF)) & 0xF);
    if (size > 128) { /* what the module takes */
        return g_resultFailure;
    }
    LoadFileMessage *message = (LoadFileMessage *)mallocAligned(size, 16);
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
        case igWaveFormat::UNKNOWN:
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
    Gap::Core::igMemory::igFree((Gap::igMemoryRef)path);
    int *reply = (int *)mallocAligned(16, 16);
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
                _connection->callWithData(index | kSoundCommandSetSampleRate, (unsigned int)floor(format->_sampleRate), 0, false);
            }
        } else {
            source->_wav = 1;
        }
        free(reply);
        return g_resultSuccess;
    }
    free(reply);
    return g_resultFailure;
}

igResult igPsx2AudioContext::isSourceDataLoaded(int index, int request)
{
    int status;
    _connection->callWithData(index | kSoundCommandGetLoadStatus, request, &status, true);
    if (status == kSoundLoaded)
        return g_resultSuccess;
    return g_resultFailure;
}

void *igPsx2AudioContext::getModuleInfo()
{
    void *reply = getMemoryPool()->mallocAligned(0x20, 0x10);
    _connection->call(kSoundCommandGetModuleInfo, 0, 0, reply, 0x20, false);
    return reply;
}

/* Asks the sound driver on the IOP for its status and gives out the first four words of it; a null pointer is a word
 * the caller does not want. No code of the game calls this, and what the words say is not known: the driver, igAudio.irx, is not
 * on the disc. */
void igPsx2AudioContext::getModuleStatus(int *word0, int *word1, int *word2, int *word3)
{
    int reply[4]; /* A bug of the original: the answer is twice as long */
    _connection->call(kSoundCommandGetModuleStatus, 0, 0, reply, 0x20, false);
    if (word0 != 0)
        *word0 = reply[0];
    if (word1 != 0)
        *word1 = reply[1];
    if (word2 != 0)
        *word2 = reply[2];
    if (word3 != 0)
        *word3 = reply[3];
}

igResult igPsx2AudioContext::setSourceVolume(int index, float volume)
{
    igPsx2AudioSource *source = &g_audioSources->get(index);
    source->_volume = volume;
    if (_immediateMode)
        _connection->callWithData(index | kSoundCommandSetVolume, packVolume(source), 0, false);
    else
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
    if (_immediateMode)
        _connection->callWithData(index | kSoundCommandSetVolume, packVolume(source), 0, false);
    else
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

void igPsx2AudioContext::setSourceLoop(int index, bool loop)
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
    _connection->callWithData(index | kSoundCommandSetFlags, packSourceFlags(source), 0, true);
    source->_dirty = 0;
}

void igPsx2AudioContext::playSource(int index)
{
    int message[5]; /* the volume, the pitch, the flags */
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
        message[0] = packVolume(source);
        message[1] = source->_pitch;
        if (source->_dirty) {
            message[2] = packSourceFlags(source);
            _connection->call(index | kSoundCommandPlayWithFlags, message, 16, 0, 0, false);
            source->_dirty = 0;
            return;
        }
        _connection->call(index | kSoundCommandPlay, message, 16, 0, 0, false);
    }
}

void igPsx2AudioContext::stopSource(int index)
{
    igPsx2AudioSource *source = &g_audioSources->get(index);
    source->_playing = 0;
    int partner = source->_partner;
    if (partner >= 0) {
        g_audioSources->get(partner)._playing = 0;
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
        g_audioSources->get(partner)._paused = 1;
    }
    if (_immediateMode)
        _connection->callNoData(index | kSoundCommandPause, false);
    else
        source->_changed._stop = 1;
}

/* The size of the buffer a sound is streamed through. Only a multiple of 64 bytes is taken; any other size changes nothing. */
void igPsx2AudioContext::setSourceBufferSize(int index, int size)
{
    if (!(size & 0x3F))
        g_audioSources->get(index)._streamBufferSize = size & ~0x3F;
}

void igPsx2AudioContext::startStreamingThread(int (*callback)(int))
{
    if (_streamingThread == 0) {
        igSemaphore *semaphore = igSemaphore::_instantiateFromPool(0);
        g_streamingSemaphore = semaphore;
        semaphore->activate();
        g_streamingSemaphore->obtainResource(true);
        _streamingThread = igThread::_instantiateFromPool(0);
        _streamingThread->setFunction(&igPsx2AudioContext_StreamingThread);
        _streamingThread->setFunctionArgument((void *)callback);
        _streamingThread->activate();
        DIntr();
        sceSifAddCmdHandler(kSoundSifStreamRequest, igPsx2AudioContext_OnStreamRequest, &g_pendingIopCallbackValue);
        EIntr();
    }
}

int igPsx2AudioContext::allocateStreamMemory(int size)
{
    return (int)mallocAligned(size, getSourceDataAlignment()) | EE_UNCACHED;
}

unsigned short igPsx2AudioContext::getSourceDataAlignment()
{
    return 0x10;
}

void igPsx2AudioContext::freeStreamMemory(int address)
{
    free((void *)(address & ~EE_UNCACHED));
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
    g_audioSources->get(index)._core = core;
    g_audioSources->get(index)._voice = voice;
    g_audioSources->get(index)._voiceGiven = 1;
    g_audioSources->get(index)._dirty = 1;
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

/* Sends every source's pending changes to the IOP as one batch. */
void igPsx2AudioContext::flush()
{
    if (_immediateMode)
        return;
    int sent = 0;
    SoundBatchCommand *command = (SoundBatchCommand *)(_batchMemory + _batchOffset);
    int count = g_audioSources->getCount();
    for (int i = 0; i < count; i++) {
        igPsx2AudioSource *source = &g_audioSources->get(i);
        if (!source->_used) continue;
        if (source->_pending == 0) continue;
        if (source->_changed._source) {
            command->command = i | kSoundCommandSetFlags;
            command->data[0] = packSourceFlags(source);
            source->_changed._source = 0;
            source->_dirty = 0;
            sent++;
            command++;
        }
        if (source->_changed._pitch) {
            sent++;
            command->command = i | kSoundCommandSetPitch;
            command->data[0] = source->_pitch;
            command++;
        }
        if (source->_changed._volume) {
            command->command = i | kSoundCommandSetVolume;
            command->data[0] = packVolume(source);
            sent++;
            command++;
        }
        if (source->_changed._position) {
            sent++;
            command->command = i | kSoundCommandSetPosition;
            command->data[0] = source->_position;
            command++;
        }
        if (source->_changed._stop) {
            sent++;
            command->command = i | kSoundCommandPause;
            command++;
        }
        if (source->_changed._play) {
            if (source->_playing) {
                command->data[0] = packVolume(source);
                command->data[1] = source->_pitch;
                if (source->_dirty) {
                    command->command = i | kSoundCommandPlayWithFlags;
                    command->data[2] = packSourceFlags(source);
                    source->_dirty = 0;
                } else {
                    command->command = i | kSoundCommandPlay;
                }
                sent++;
                command++;
            } else {
                sent++;
                command->command = i | kSoundCommandStop;
                command++;
            }
        }
        source->_pending = 0;
    }
    /* A bug of the original: a batch of more than kSoundBatchSize commands is not sent, though its changes are ticked off above
     * and it has run over its half of the batch memory. */
    if (sent <= kSoundBatchSize && sent != 0) {
        _connection->call(kSoundCommandBatch, _batchMemory + _batchOffset, sent * sizeof(SoundBatchCommand), 0, 0, false);
        _batchOffset = kSoundBatchSize * (sizeof(SoundBatchCommand) / sizeof(int)) - _batchOffset;
    }
}

int igPsx2AudioContext::getSourcePosition(int index)
{
    int reply;
    _connection->callWithData(index | kSoundCommandGetPosition, 0, &reply, false);
    return reply;
}

bool igPsx2AudioContext::isSourcePlaying(int index)
{
    return g_audioSources->get(index)._playing != 0;
}

unsigned igPsx2AudioContext::packVolume(const igPsx2AudioSource *source) const
{
    int maximum = kSoundFullVolume;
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
