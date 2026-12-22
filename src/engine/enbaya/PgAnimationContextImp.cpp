#include "dw4/enbaya/PgAnimationContext.h"
#include "dw4/enbaya/PgMemoryManagement.h"

/* The code says how large a number is. */
enum { PG_CODE_ZERO, PG_CODE_BYTE, PG_CODE_SHORT, PG_CODE_WORD };

/* A change's code is the change itself (0, 1, -1), or says that it takes a nibble or more. */
#define PG_CHANGE_CODE_LARGER 2

/* The EE's scratchpad, the fast cache. */
#define PG_FAST_CACHE_ADDRESS 0x70000000
#define PG_FAST_CACHE_SIZE 0x4000

/* The shifts that take the next code out of a packed byte, the high bits first. */
int PgChangeReader::codeShifts[4] = { 6, 4, 2, 0 };
int PgChangeReader::nibbleShifts[2] = { 4, 0 };
int PgFirstKeyReader::codeShifts[4] = { 6, 4, 2, 0 };
int PgRunReader::codeShifts[4] = { 6, 4, 2, 0 };

inline PgAnimationContextImp::PgAnimationContextImp()
{
    _stream = 0;
    _time = 0.0f;
    _keyInterval = 0.0f;
}

int PgAnimationContextImp::getSize(int trackCount)
{
    return (trackCount - 1) * sizeof(PgTrackState) + sizeof(PgAnimationContextImp);
}

PgAnimationContextImp *PgAnimationContextImp::create(void *memory, int trackCount)
{
    PgAnimationContextImp *context = new (memory) PgAnimationContextImp;
    context->_laterKey = 0;
    context->_tracks = context->_trackStates;
    context->_tracksFitFastCache = false;
    context->_tracksInFastCache = false;
    context->_tracksSize = trackCount * sizeof(PgTrackState);
    return context;
}

void PgAnimationContextImp::resetReaders()
{
    _firstKeyReader.set(_firstKeyCodes, _firstKeyBytes, _firstKeyShorts, _firstKeyWords);
    _changeReader.set(_changeCodes, _changeNibbles, _changeBytes, _changeShorts, _changeWords);
    _runReader.set(_runCodes, _runBytes, _runShorts, _runWords);
}

void PgAnimationContextImp::initialize(PgAnimationStreamImp *stream, unsigned char fastCache)
{
    _time = -1.0f;
    _key = -1;
    _laterTime = -1.0f;
    _earlierTime = -1.0f;
    _stream = stream;
    _keyInterval = 1.0f / (float)_stream->_sampleRate;
    _laterKey = 0;
    _streamSize = _stream->getSize();
    _changeMasks = _stream->getChangeMasks();
    _firstKeyCodes = _stream->getFirstKeyCodes();
    _firstKeyBytes = _stream->getFirstKeyBytes();
    _firstKeyShorts = _stream->getFirstKeyShorts();
    _firstKeyWords = _stream->getFirstKeyWords();
    _changeCodes = _stream->getChangeCodes();
    _changeNibbles = _stream->getChangeNibbles();
    _changeBytes = _stream->getChangeBytes();
    _changeShorts = _stream->getChangeShorts();
    _changeWords = _stream->getChangeWords();
    _runCodes = _stream->getRunCodes();
    _runBytes = _stream->getRunBytes();
    _runShorts = _stream->getRunShorts();
    _runWords = _stream->getRunWords();
    _fastCache = fastCache;
    relocateToFastCache();
    resetReaders();
}

PgKeyframe *PgAnimationContextImp::getLaterKey(int track)
{
    if (_tracksInFastCache) {
        return &_tracks[track].keys[_laterKey];
    }
    return &_trackStates[track].keys[_laterKey];
}

PgKeyframe *PgAnimationContextImp::getEarlierKey(int track)
{
    if (_tracksInFastCache) {
        return &_tracks[track].keys[_laterKey ^ 1];
    }
    return &_trackStates[track].keys[_laterKey ^ 1];
}

/* Moves every track one key on, or back when `forward` is 0: the key on that side plus delta * scale, its
 * quaternion made a unit one again, replaces the key on the other side. */
void PgAnimationContextImp::computeNextKeys(int trackCount, float scale, float time, int forward)
{
    int next;
    int current;
    _laterKey ^= 1;
    if (forward) {
        next = _laterKey;
        current = !_laterKey;
    } else {
        current = _laterKey;
        next = !_laterKey;
    }
    /* C has no spelling for VU0's vector instructions. */
    __asm__ (
        "lw $4, 16($4)\n"
        "sll %0, %0, 5\n"
        "sll %1, %1, 5\n"
        "lqc2 $vf1, 64($4)\n"
        "lqc2 $vf2, 80($4)\n"
        "add %0, %0, $0\n"
        "add %0, $4, %0\n"
        "add $8, %1, $0\n"
        "add $8, $4, $8\n"
        "mfc1 $3, $f13\n"
        "nop\n"
        "ctc2 $3, $vi21\n"
        "lqc2 $vf3, 0($8)\n"
        "lqc2 $vf4, 16($8)\n"
        "vmuli.w $vf6, $vf0, I\n"
        "mfc1 $3, $f12\n"
        "nop\n"
        "ctc2 $3, $vi21\n"
        "vaddax.xyzw ACC, $vf3, $vf0x\n"
        "vmaddi.xyzw $vf5, $vf1, I\n"
        "vaddax.xyzw ACC, $vf4, $vf0x\n"
        "vmaddi.xyz $vf6, $vf2, I\n"
        "vmul.xyzw $vf7, $vf5, $vf5\n"
        "vaddw.z $vf7, $vf7, $vf7w\n"
        "vaddz.y $vf7, $vf7, $vf7z\n"
        "vaddy.x $vf8, $vf7, $vf7y\n"
        "1:\n"
        "vrsqrt Q, $vf0w, $vf8x\n"
        "lqc2 $vf1, 160($4)\n"
        "lqc2 $vf2, 176($4)\n"
        "lqc2 $vf3, 96($8)\n"
        "lqc2 $vf4, 112($8)\n"
        "sqc2 $vf6, 16(%0)\n"
        "vmulw.xyzw $vf12, $vf5, $vf0w\n"
        "vaddax.xyzw ACC, $vf3, $vf0x\n"
        "vmaddi.xyzw $vf5, $vf1, I\n"
        "vaddax.xyzw ACC, $vf4, $vf0x\n"
        "vmaddi.xyz $vf6, $vf2, I\n"
        "vmul.xyzw $vf7, $vf5, $vf5\n"
        "vaddw.z $vf7, $vf7, $vf7w\n"
        "vaddz.y $vf7, $vf7, $vf7z\n"
        "vaddy.x $vf8, $vf7, $vf7y\n"
        "vmulq.xyzw $vf9, $vf12, Q\n"
        "addiu $5, $5, -1\n"
        "addiu $4, $4, 96\n"
        "addiu $8, $8, 96\n"
        "sqc2 $vf9, 0(%0)\n"
        "addiu %0, %0, 96\n"
        "bnez $5, 1b\n"
        : : "r"(next), "r"(current));
}

/* The first key into both keys of every track, from the numbers readFirstKey left in the deltas: scaled, the
 * quaternion made a unit one, the time 0. The deltas start at 0 and the masks as the stream gives them. */
void PgAnimationContextImp::computeFirstKeys(int trackCount, float scale, signed char *changeMasks)
{
    /* C has no spelling for VU0's vector instructions. */
    __asm__ (
        "lw $8, 16($4)\n"
        "daddu $7, $6, $0\n"
        "lqc2 $vf1, 64($8)\n"
        "lqc2 $vf2, 80($8)\n"
        "lb $6, 0($7)\n"
        "addiu $7, $7, 1\n"
        "vmulx.xyzw $vf11, $vf0, $vf0x\n"
        "mfc1 $3, $f12\n"
        "nop\n"
        "ctc2 $3, $vi21\n"
        "vmuli.xyzw $vf5, $vf1, I\n"
        "vmuli.xyz $vf6, $vf2, I\n"
        "vmul.xyzw $vf7, $vf5, $vf5\n"
        "vaddw.z $vf7, $vf7, $vf7w\n"
        "vaddz.y $vf7, $vf7, $vf7z\n"
        "vaddy.x $vf8, $vf7, $vf7y\n"
        "vmulx.w $vf6, $vf0, $vf0x\n"
        "1:\n"
        "vrsqrt Q, $vf0w, $vf8x\n"
        "sqc2 $vf6, 16($8)\n"
        "sqc2 $vf6, 48($8)\n"
        "lqc2 $vf1, 160($8)\n"
        "lqc2 $vf2, 176($8)\n"
        "vmulw.xyzw $vf12, $vf5, $vf0w\n"
        "vmuli.xyzw $vf5, $vf1, I\n"
        "vmuli.xyz $vf6, $vf2, I\n"
        "vmul.xyzw $vf7, $vf5, $vf5\n"
        "vaddw.z $vf7, $vf7, $vf7w\n"
        "vaddz.y $vf7, $vf7, $vf7z\n"
        "vaddy.x $vf8, $vf7, $vf7y\n"
        "vmulx.w $vf6, $vf0, $vf0x\n"
        "vmulq.xyzw $vf9, $vf12, Q\n"
        "addiu $5, $5, -1\n"
        "sqc2 $vf11, 64($8)\n"
        "sqc2 $vf11, 80($8)\n"
        "sb $6, 92($8)\n"
        "lb $6, 0($7)\n"
        "addiu $7, $7, 1\n"
        "sqc2 $vf9, 0($8)\n"
        "sqc2 $vf9, 32($8)\n"
        "addiu $8, $8, 96\n"
        "bnez $5, 1b\n"
        "nop\n");
    _laterKey = 0;
}

inline int PgRunReader::readNext()
{
    signed char code;
    int value;
    if (codeIndex == 4) {
        codeIndex = 0;
        codes++;
    }
    code = (*codes >> codeShifts[codeIndex]) & 3;
    codeIndex++;
    if (code == PG_CODE_ZERO) {
        value = code;
    } else {
        switch (code) {
        case PG_CODE_BYTE:
            value = *bytes;
            bytes++;
            break;
        case PG_CODE_SHORT:
            value = *shorts;
            shorts++;
            break;
        case PG_CODE_WORD:
            value = *words;
            words++;
            break;
        default:
            value = 0;
            break;
        }
    }
    return value;
}

inline int PgRunReader::readPrevious()
{
    signed char code;
    int value;
    codeIndex--;
    if (codeIndex == -1) {
        codeIndex = 3;
        codes--;
    }
    code = (*codes >> codeShifts[codeIndex]) & 3;
    if (code == PG_CODE_ZERO) {
        value = code;
    } else {
        switch (code) {
        case PG_CODE_BYTE:
            bytes--;
            value = *bytes;
            break;
        case PG_CODE_SHORT:
            shorts--;
            value = *shorts;
            break;
        case PG_CODE_WORD:
            words--;
            value = *words;
            break;
        default:
            value = 0;
            break;
        }
    }
    return value;
}

/* Times below this are the first key's. */
#define PG_FIRST_KEY_TIME 1e-06f
/* What is left of the animation when its last key is reached. */
#define PG_END_TOLERANCE 1e-05f

/* Decodes key by key until `time` lies between the two keys. It starts over from the first key when that is
 * nearer, or when the first interval is entered from behind. */
void PgAnimationContextImp::moveTo(float time)
{
    loadFastCache();
    int trackCount = _stream->_trackCount;
    float scale = _stream->_scale;
    bool restart = _time == -1.0f || time < PG_FIRST_KEY_TIME || _time - time > time
        || (_time >= _keyInterval && time < _keyInterval);
    if (restart) {
        _key = 0;
        _laterTime = 0.0f;
        _earlierTime = 0.0f;
        resetReaders();
        _direction = DIRECTION_NONE;
        _maskRun.start(&_runReader);
        readFirstKey(trackCount, &_firstKeyReader);
        computeFirstKeys(trackCount, scale, _changeMasks);
    }
    if (!(time < PG_FIRST_KEY_TIME)) {
        float duration = _stream->_duration;
        while (time > _laterTime && duration - _laterTime > PG_END_TOLERANCE) {
            if (_direction == DIRECTION_BACKWARD) {
                _runReader.readNext();
                _direction = DIRECTION_FORWARD;
            } else if (_key > 0) {
                _maskRun.stepForward(_tracks, trackCount, &_runReader);
                _direction = DIRECTION_FORWARD;
            }
            _key++;
            addChanges(trackCount, &_changeReader);
            float keyTime = (float)_key * _keyInterval;
            computeNextKeys(trackCount, scale, keyTime < duration ? keyTime : duration, 1);
            _laterTime = (float)_key * _keyInterval;
            _earlierTime = (float)(_key - 1) * _keyInterval;
        }
        while (time < _earlierTime) {
            if (_direction == DIRECTION_FORWARD) {
                _runReader.readPrevious();
                _direction = DIRECTION_BACKWARD;
            } else {
                _maskRun.stepBackward(_tracks, trackCount, &_runReader);
            }
            _key--;
            subtractChanges(trackCount, &_changeReader);
            float keyTime = (float)(_key - 1) * _keyInterval;
            computeNextKeys(trackCount, -scale, keyTime, 0);
            _laterTime = (float)_key * _keyInterval;
            _earlierTime = keyTime;
        }
    }
    _time = time;
    if (_tracksInFastCache) {
        storeFastCache();
    }
}

void PgAnimationContextImp::getKeyframes(int track, float time, PgKeyframe **earlier, PgKeyframe **later)
{
    bool outside = !isBetweenKeys(time);
    if (outside) {
        moveTo(time);
    }
    *later = getLaterKey(track);
    *earlier = getEarlierKey(track);
}

inline int PgFirstKeyReader::readNext()
{
    signed char code;
    int value;
    if (codeIndex == 4) {
        codeIndex = 0;
        codes++;
    }
    code = (*codes >> codeShifts[codeIndex]) & 3;
    codeIndex++;
    if (code == PG_CODE_ZERO) {
        value = code;
    } else {
        switch (code) {
        case PG_CODE_BYTE:
            value = *bytes;
            bytes++;
            break;
        case PG_CODE_SHORT:
            value = *shorts;
            shorts++;
            break;
        case PG_CODE_WORD:
            value = *words;
            words++;
            break;
        default:
            value = 0;
            break;
        }
    }
    return value;
}

/* The first key's numbers, kept in the deltas until computeFirstKeys. */
void PgAnimationContextImp::readFirstKey(int trackCount, PgFirstKeyReader *reader)
{
    for (int track = 0; track < trackCount; track++) {
        for (int channel = 0; channel < PG_CHANNEL_COUNT; channel++) {
            _tracks[track].delta[channel] = reader->readNext();
        }
    }
}

inline int PgChangeReader::readNext()
{
    signed char code;
    int value;
    if (codeIndex == 4) {
        codeIndex = 0;
        codes++;
    }
    code = (*codes >> codeShifts[codeIndex]) & 3;
    codeIndex++;
    if (code != PG_CHANGE_CODE_LARGER) {
        return codeValues[code];
    }
    if (nibbleIndex == 2) {
        nibbleIndex = 0;
        nibbles++;
    }
    code = (*nibbles >> nibbleShifts[nibbleIndex]) & 15;
    nibbleIndex++;
    if (code != 0) {
        return nibbleValues[code];
    }
    code = *bytes++;
    if (code != 0) {
        if (code > 0 && code < 9) {
            return code + 127;
        }
        if (code > -9 && code < 0) {
            return code - 128;
        }
        return code;
    }
    value = *shorts;
    shorts++;
    if (value != 0) {
        return value;
    }
    value = *words;
    words++;
    return value;
}

inline int PgChangeReader::readPrevious()
{
    signed char code;
    int value;
    codeIndex--;
    if (codeIndex == -1) {
        codeIndex = 3;
        codes--;
    }
    code = (*codes >> codeShifts[codeIndex]) & 3;
    if (code != PG_CHANGE_CODE_LARGER) {
        return codeValues[code];
    }
    nibbleIndex--;
    if (nibbleIndex == -1) {
        nibbleIndex = 1;
        nibbles--;
    }
    code = (*nibbles >> nibbleShifts[nibbleIndex]) & 15;
    if (code != 0) {
        return nibbleValues[code];
    }
    bytes--;
    code = *bytes;
    if (code != 0) {
        if (code > 0 && code < 9) {
            return code + 127;
        }
        if (code > -9 && code < 0) {
            return code - 128;
        }
        return code;
    }
    shorts--;
    value = *shorts;
    if (value != 0) {
        return value;
    }
    words--;
    value = *words;
    return value;
}

void PgAnimationContextImp::addChanges(int trackCount, PgChangeReader *reader)
{
    for (int track = 0; track < trackCount; track++) {
        if (_tracks[track].changeMask) {
            for (int channel = 0; channel < PG_CHANNEL_COUNT; channel++) {
                if (_tracks[track].changeMask & (1 << channel)) {
                    _tracks[track].delta[channel] += reader->readNext();
                }
            }
        }
    }
}

/* Track 0 is left out, though addChanges reads changes for it: the reader is then behind by as many. */
void PgAnimationContextImp::subtractChanges(int trackCount, PgChangeReader *reader)
{
    for (int track = trackCount - 1; track > 0; track--) {
        if (_tracks[track].changeMask) {
            for (int channel = PG_CHANNEL_COUNT - 1; channel >= 0; channel--) {
                if (_tracks[track].changeMask & (1 << channel)) {
                    _tracks[track].delta[channel] -= reader->readPrevious();
                }
            }
        }
    }
}

void PgAnimationContextImp::loadFastCache()
{
}

void PgAnimationContextImp::storeFastCache()
{
}

/* Points the readers at the stream's place in the scratchpad, and the tracks at the scratchpad's end when they fit
 * behind it. A stream that does not fit is read where it is. */
void PgAnimationContextImp::relocateToFastCache()
{
    if (_fastCache) {
        if (_streamSize < PG_FAST_CACHE_SIZE) {
            unsigned int tracksOffset = (unsigned int)_trackStates - ((unsigned int)_trackStates & ~15);
            int data = (int)_stream->_data;
            int dataOffset = data - (data & ~15);
            unsigned int room;
            _firstKeyCodes = (signed char *)((char *)_firstKeyCodes - data + (PG_FAST_CACHE_ADDRESS + dataOffset));
            _firstKeyBytes = (signed char *)((char *)_firstKeyBytes - data + (PG_FAST_CACHE_ADDRESS + dataOffset));
            _firstKeyShorts = (short *)((char *)_firstKeyShorts - data + (PG_FAST_CACHE_ADDRESS + dataOffset));
            _firstKeyWords = (int *)((char *)_firstKeyWords - data + (PG_FAST_CACHE_ADDRESS + dataOffset));
            _changeCodes = (signed char *)((char *)_changeCodes - data + (PG_FAST_CACHE_ADDRESS + dataOffset));
            _changeNibbles = (signed char *)((char *)_changeNibbles - data + (PG_FAST_CACHE_ADDRESS + dataOffset));
            _changeBytes = (signed char *)((char *)_changeBytes - data + (PG_FAST_CACHE_ADDRESS + dataOffset));
            _changeShorts = (short *)((char *)_changeShorts - data + (PG_FAST_CACHE_ADDRESS + dataOffset));
            _changeWords = (int *)((char *)_changeWords - data + (PG_FAST_CACHE_ADDRESS + dataOffset));
            _runCodes = (signed char *)((char *)_runCodes - data + (PG_FAST_CACHE_ADDRESS + dataOffset));
            _runBytes = (unsigned char *)((char *)_runBytes - data + (PG_FAST_CACHE_ADDRESS + dataOffset));
            _runShorts = (unsigned short *)((char *)_runShorts - data + (PG_FAST_CACHE_ADDRESS + dataOffset));
            _runWords = (unsigned int *)((char *)_runWords - data + (PG_FAST_CACHE_ADDRESS + dataOffset));
            room = PG_FAST_CACHE_SIZE - ((_streamSize + dataOffset + 15) & ~15);
            if (_tracksSize + tracksOffset < room) {
                _tracksFitFastCache = true;
                _tracks = (PgTrackState *)(PG_FAST_CACHE_ADDRESS + PG_FAST_CACHE_SIZE - room);
            }
        } else {
            _fastCache = 0;
        }
    }
}

void *PgAnimationContextImp::place(unsigned int size, void *memory)
{
    return memory;
}

void Enbaya_Initialize(PgMemoryManagementInterface *memory)
{
    Enbaya_InitMemoryManagement(memory);
}

void PgMaskRun::start(PgRunReader *reader)
{
    remaining = reader->readNext();
    consumed = 0;
}

void PgMaskRun::stepForward(PgTrackState *tracks, int trackCount, PgRunReader *reader)
{
    int channelCount = trackCount * PG_CHANNEL_COUNT;
    int i = 0;
    while (i < channelCount) {
        if (remaining == 0) {
            int channel = i % PG_CHANNEL_COUNT;
            int track = i / PG_CHANNEL_COUNT;
            switch (channel) {
            case 0:
                tracks[track].changeMask ^= 0x01;
                break;
            case 1:
                tracks[track].changeMask ^= 0x02;
                break;
            case 2:
                tracks[track].changeMask ^= 0x04;
                break;
            case 3:
                tracks[track].changeMask ^= 0x08;
                break;
            case 4:
                tracks[track].changeMask ^= 0x10;
                break;
            case 5:
                tracks[track].changeMask ^= 0x20;
                break;
            case 6:
                tracks[track].changeMask ^= 0x40;
                break;
            case 7:
                break;
            }
            remaining = reader->readNext();
            i++;
            consumed = 0;
        } else {
            int count = remaining < channelCount - i ? remaining : channelCount - i;
            i += count;
            remaining -= count;
            consumed += count;
        }
    }
}

void PgMaskRun::stepBackward(PgTrackState *tracks, int trackCount, PgRunReader *reader)
{
    int i = trackCount * PG_CHANNEL_COUNT - 1;
    while (i >= 0) {
        if (consumed == 0) {
            int channel = i % PG_CHANNEL_COUNT;
            int track = i / PG_CHANNEL_COUNT;
            switch (channel) {
            case 0:
                tracks[track].changeMask ^= 0x01;
                break;
            case 1:
                tracks[track].changeMask ^= 0x02;
                break;
            case 2:
                tracks[track].changeMask ^= 0x04;
                break;
            case 3:
                tracks[track].changeMask ^= 0x08;
                break;
            case 4:
                tracks[track].changeMask ^= 0x10;
                break;
            case 5:
                tracks[track].changeMask ^= 0x20;
                break;
            case 6:
                tracks[track].changeMask ^= 0x40;
                break;
            case 7:
                break;
            }
            consumed = reader->readPrevious();
            i--;
            remaining = 0;
        } else {
            int count = consumed < i + 1 ? consumed : i + 1;
            i -= count;
            remaining += count;
            consumed -= count;
        }
    }
}

/* The change a 2-bit code stands for, and a 4-bit one. */
const int PgChangeReader::codeValues[4] = { 0, 1, 0, -1 };
const int PgChangeReader::nibbleValues[16] = { 0, 8, 2, 3, 4, 5, 6, 7, -8, -7, -6, -5, -4, -3, -2, -9 };
