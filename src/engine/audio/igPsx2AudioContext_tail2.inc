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

void igPsx2AudioContext::vfunc_57(int index)
{
    g_audioSources->get(index)._takesNoData = 1;
    g_audioSources->get(index)._dirty = 1;
}

void igPsx2AudioContext::vfunc_58(int index)
{
    g_audioSources->get(index)._flag9_1 = 1;
    g_audioSources->get(index)._dirty = 1;
}

void igPsx2AudioContext::vfunc_59(int index, int value)
{
    g_audioSources->get(index)._flag9_2 = value;
    g_audioSources->get(index)._dirty = 1;
    g_audioSources->get(index)._flag9_5 = 1;
}

void igPsx2AudioContext::vfunc_60(int index, int first, int second)
{
    int offset = index;
    g_audioSources->get(offset)._flag9_2 = first;
    g_audioSources->get(offset)._flag10 = second;
    g_audioSources->get(offset)._flag9_5 = 1;
    g_audioSources->get(offset)._dirty = 1;
}

igResult igPsx2AudioContext::vfunc_37(int index, int value)
{
    igPsx2AudioSource *source = &g_audioSources->get(index);
    if (source->_flag9_1)
        return g_resultSuccess;
    if (_immediateMode) {
        igPsx2IopRpcConnection_CallWithData((igPsx2IopRpcConnectionView *)_connection.p, index | kSoundCommandSetValue28, value, 0, 0);
    } else {
        source->_value28 = value;
        source->_changed._value28 = 1;
    }
    return g_resultSuccess;
}

void igPsx2AudioContext::vfunc_44()
{

}

void igPsx2AudioContext::vfunc_45()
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
        if (source->_changed._value28) {
            sent++;
            command[0] = i | kSoundCommandSetValue28;
            command[1] = source->_value28;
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
        igPsx2IopRpcConnection_Call((igPsx2IopRpcConnectionView *)_connection.p, kSoundCommandBatch, _batchMemory + _batchOffset, sent * 16, 0, 0, 0);
        _batchOffset = 1024 - _batchOffset;
    }
}

int igPsx2AudioContext::vfunc_38(int index)
{
    int reply;
    igPsx2IopRpcConnection_CallWithData((igPsx2IopRpcConnectionView *)_connection.p, index | 0xB0000, 0, &reply, 0);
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
    word.flags.startPlaying = source->_startPlaying;
    word.flags.stereo = source->_stereo;
    word.flags.loop = source->_loop;
    word.flags.flag3 = source->_flag8_4;
    word.flags.takesNoData = source->_takesNoData;
    word.flags.flag5 = source->_flag9_1;
    word.flags.flag6 = source->_flag9_5;
    word.flags.flag7 = source->_flag9_2;
    word.flags.value8 = source->_flag10;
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

