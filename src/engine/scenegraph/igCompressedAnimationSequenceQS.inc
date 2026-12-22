namespace Gap {
namespace Sg {
/* Takes over a sequence's keys in 16 bits each: a component as its place in the channel's range, a time as sign and
 * magnitude in units of 2^23 ns. */
void igCompressedAnimationSequenceQS::configure(igTransformSequence1_5 *transSeq)
{
    int count = transSeq->getKeyFrameCount();
    unsigned char channels = transSeq->getComponentChannels();
    float minimum = 0.0f;
    float range = 0.0f;
    _animationDuration = transSeq->getDuration();
    _playMode = transSeq->_playMode;
    _channels = channels;
    if (channels & IG_MATH_TRANSFORM_TRANSLATION) {
        _interpolationMethod[TRANSLATION_KEYS] = transSeq->getInterpolationMethod(IG_MATH_TRANSFORM_TRANSLATION);
    }
    if (channels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) {
        _interpolationMethod[ROTATION_KEYS] = transSeq->getInterpolationMethod(IG_MATH_TRANSFORM_QUATERNION_ROTATION);
    }
    if (channels & IG_MATH_TRANSFORM_TRANSLATION) {
        if (_compressedTranslationList == 0) {
            igMemoryPool *pool = getMemoryPool();
            _compressedTranslationList = igUnsignedShortList::_instantiateRefFromPool(pool);
        }
        _compressedTranslationList->setCount(count * 3);
        _compressedTranslationList->setCapacityToCount();
        igCompressVec3fList(transSeq->getTranslationList(), (unsigned short *)_compressedTranslationList->_data, &minimum, &range);
        _translationBase = minimum;
        _translationRangeOverMaxUShort = (1.0f / 65535.0f) * range;
    }
    if (channels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) {
        if (_compressedQuaternionList == 0) {
            igMemoryPool *pool = getMemoryPool();
            _compressedQuaternionList = igUnsignedShortList::_instantiateRefFromPool(pool);
        }
        _compressedQuaternionList->setCount(count * 4);
        _compressedQuaternionList->setCapacityToCount();
        igCompressVec4fList(transSeq->getQuaternionList(), (short *)_compressedQuaternionList->_data, &minimum, &range);
        _quaternionBase = minimum;
        _quaternionRangeOverMaxUShort = (1.0f / 65535.0f) * range;
    }
    if (_compressedTimeList == 0) {
        igMemoryPool *pool = getMemoryPool();
        _compressedTimeList = igUnsignedShortList::_instantiateRefFromPool(pool);
    }
    _compressedTimeList->setCount(count);
    _compressedTimeList->setCapacityToCount();
    for (int i = 0; i < count; i++) {
        setTimeAsLong(i, transSeq->getTimeAsLong(i));
    }
}

/* A stored time is a sign bit and a 15-bit magnitude in units of 2^23 ns. */
enum { STORED_TIME_SHIFT = 23, STORED_TIME_SIGN = 0x8000 };

void igCompressedAnimationSequenceQS::setTimeAsLong(int i, long long time)
{
    /* matching construct: the address is built in steps on one pointer; `&get(i)` or the array plus {i} loads the
     * list's data to v1 before the shift */
    int offset = i << 1;
    unsigned char *data = _compressedTimeList->_data;
    data = data + offset;
    unsigned short *stored = (unsigned short *)data;
    *stored = 0;
    if (time < 0) {
        time = -time;
        *stored |= STORED_TIME_SIGN;
    }
    *stored |= (time >> STORED_TIME_SHIFT) & 0xFFFF;
}
}
}

#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Sg {
/* A key's translation: each component is a 16-bit fraction of the channel's range above its smallest value. The result
 * lasts until the next call. */
const igVec3f *igCompressedAnimationSequenceQS::getTranslation(int index) const
{
    static igVec3f translation;
    const unsigned short *key = _compressedTranslationList->getArray() + index * 3;
    float *out = translation.vec;
    *out++ = _translationBase + (float)(unsigned int)*key++ * _translationRangeOverMaxUShort;
    *out++ = _translationBase + (float)(unsigned int)*key++ * _translationRangeOverMaxUShort;
    *out++ = _translationBase + (float)(unsigned int)*key++ * _translationRangeOverMaxUShort;
    return &translation;
}

void igCompressedAnimationSequenceQS::getQuaternion(int index, igVec4f &quat) const
{
    float *out = quat.vec;
    const unsigned short *key = _compressedQuaternionList->getArray() + index * 4;
    *out++ = _quaternionBase + (float)(unsigned int)*key++ * _quaternionRangeOverMaxUShort;
    *out++ = _quaternionBase + (float)(unsigned int)*key++ * _quaternionRangeOverMaxUShort;
    *out++ = _quaternionBase + (float)(unsigned int)*key++ * _quaternionRangeOverMaxUShort;
    *out++ = _quaternionBase + (float)(unsigned int)*key++ * _quaternionRangeOverMaxUShort;
}

/* The same, into `vec`. */
void igCompressedAnimationSequenceQS::getTranslation(int index, igVec3f &vec) const
{
    float *out = vec.vec;
    const unsigned short *key = _compressedTranslationList->getArray() + index * 3;
    *out++ = _translationBase + (float)(unsigned int)*key++ * _translationRangeOverMaxUShort;
    *out++ = _translationBase + (float)(unsigned int)*key++ * _translationRangeOverMaxUShort;
    *out++ = _translationBase + (float)(unsigned int)*key++ * _translationRangeOverMaxUShort;
}

long long igCompressedAnimationSequenceQS::getTimeAsLong(int index) const
{
    const unsigned short *times = _compressedTimeList->getArray();
    long long time = times[index];
    if (time & STORED_TIME_SIGN) {
        time &= STORED_TIME_SIGN - 1;
        time <<= STORED_TIME_SHIFT;
        time = -time;
    } else {
        time <<= STORED_TIME_SHIFT;
    }
    return time;
}

/* Wraps {time} by the play mode and finds the keys around it. {first} or {last} is set when the time lies outside the
 * keys and that key's own value holds; else the two keys come back with the time past the lower one and the time
 * between the two. */
void igCompressedAnimationSequenceQS::computeKeyframe(bool &first, bool &last, int &lowerBoundKey, int &upperBoundKey, float &partialCycleFloat, float &cycleLengthFloat, long long time)
{
    long long partialCycleTime;
    long long endTime;
    first = false;
    last = false;
    long long firstTime = getTimeAsLong(0);
    long long lastTime = getTimeAsLong(_compressedTimeList->getCount() - 1);
    endTime = firstTime + (long long)_animationDuration;
    if (endTime < time) {
        switch (_playMode) {
        case IG_UTILS_PLAY_MODE_CLAMP:
            last = true;
            return;
        case IG_UTILS_PLAY_MODE_LOOP:
        case IG_UTILS_PLAY_MODE_REPEAT:
            getCycleTime(time - firstTime, _animationDuration, &partialCycleTime);
            time = firstTime + partialCycleTime;
            if (_lastTime != 1 && time < getTimeAsLong(_lastTime - 1)) {
                _lastTime = 1;
            }
            break;
        case IG_UTILS_PLAY_MODE_BOUNCE: {
            unsigned long long cycle = getCycleTime(time - firstTime, _animationDuration, &partialCycleTime);
            if ((int)cycle & 1) {
                time = endTime - partialCycleTime;
            } else {
                time = firstTime + partialCycleTime;
            }
        } break;
        default:
            first = true;
            return;
        }
    } else if (time < firstTime) {
        first = true;
        return;
    }
    if (lastTime < time) {
        if (_playMode == IG_UTILS_PLAY_MODE_LOOP) {
            int units = (int)((time - lastTime) >> IG_UTILS_LONG_TIME_PRECISION_DROP);
            lowerBoundKey = _compressedTimeList->getCount() - 1;
            upperBoundKey = 0;
            partialCycleFloat = (float)(unsigned int)units;
            units = (int)((endTime - lastTime) >> IG_UTILS_LONG_TIME_PRECISION_DROP);
            cycleLengthFloat = (float)(unsigned int)units;
            return;
        }
        last = true;
        return;
    }
    findKeyframe(time, lowerBoundKey, upperBoundKey, partialCycleFloat, cycleLengthFloat);
}

/* The transform at a time: the first key's before it, the last key's after it, else one between the two keys around
 * it. A channel the sequence does not have stays as in the identity matrix. */
bool igCompressedAnimationSequenceQS::getMatrix(igMatrix44f &matrix, long long time)
{
    bool first;
    bool last;
    int lowerBound;
    int upperBound;
    float elapsed;
    float span;
    igVec3f translation;
    igVec4f quaternion;
    computeKeyframe(first, last, lowerBound, upperBound, elapsed, span, time);
    matrix.makeIdentity();
    if (first) {
        if (_channels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) {
            getQuaternion(0, quaternion);
            ((igQuaternionf &)quaternion).getMatrix(matrix);
        }
        if (_channels & IG_MATH_TRANSFORM_TRANSLATION) {
            getTranslation(0, translation);
            matrix.setTranslation(translation);
        }
    } else if (last) {
        if (_channels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) {
            getQuaternion(_compressedTimeList->getCount() - 1, quaternion);
            ((igQuaternionf &)quaternion).getMatrix(matrix);
        }
        if (_channels & IG_MATH_TRANSFORM_TRANSLATION) {
            getTranslation(getTimeCount() - 1, translation);
            matrix.setTranslation(translation);
        }
    } else {
        float ratio;
        /* two keys at the same time: the earlier one */
        if (span < 1e-6f) {
            ratio = 0.0f;
        } else {
            ratio = elapsed / span;
        }
        if (_channels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) {
            constructInterpolatedQuaternion(quaternion, lowerBound, upperBound, ratio);
            ((igQuaternionf &)quaternion).getMatrix(matrix);
        }
        if (_channels & IG_MATH_TRANSFORM_TRANSLATION) {
            constructInterpolatedTranslation(translation, lowerBound, upperBound, ratio);
            matrix.setTranslation(translation);
        }
    }
    return true;
}

int igCompressedAnimationSequenceQS::getTimeCount() const
{
    return _compressedTimeList->getCount();
}

/* Walks from the key the last search ended on, kept in _lastTime. */
void igCompressedAnimationSequenceQS::findKeyframe(long long partialCycleTime, int &lowerBoundKey, int &upperBoundKey, float &partialCycleFloat, float &cycleLengthFloat)
{
    int key = _lastTime;
    if (getTimeAsLong(key) < partialCycleTime) {
        do {
            key++;
        } while (getTimeAsLong(key) < partialCycleTime && key < _compressedTimeList->getCount());
    } else if (partialCycleTime < getTimeAsLong(key - 1)) {
        do {
            key--;
        } while (partialCycleTime < getTimeAsLong(key - 1) && key > 0);
    }
    int count = _compressedTimeList->getCount();
    if (key >= count) {
        key = count - 1;
    } else if (key <= 0) {
        key = 1;
    }
    _lastTime = key;
    upperBoundKey = key;
    lowerBoundKey = key - 1;
    if (lowerBoundKey < 0) {
        lowerBoundKey = 0;
    }
    partialCycleFloat = (float)(unsigned int)((partialCycleTime - getTimeAsLong(lowerBoundKey)) >> IG_UTILS_LONG_TIME_PRECISION_DROP);
    long long lowerTime = getTimeAsLong(lowerBoundKey);
    cycleLengthFloat = (float)(unsigned int)((getTimeAsLong(upperBoundKey) - lowerTime) >> IG_UTILS_LONG_TIME_PRECISION_DROP);
}

void igCompressedAnimationSequenceQS::constructInterpolatedQuaternion(igVec4f &interpolatedQuaternion, int lowerBound, int upperBound, float ratio) const
{
    igVec4f slerpFrom;
    igVec4f slerpTo;
    igVec4f lerpFrom;
    igVec4f lerpTo;
    unsigned char method = _interpolationMethod[ROTATION_KEYS];
    if (method == IG_MATH_INTERPOLATION_NONE) {
        getQuaternion(lowerBound, interpolatedQuaternion);
        return;
    }
    if (method == IG_MATH_INTERPOLATION_SLERP) {
        getQuaternion(lowerBound, slerpFrom);
        getQuaternion(upperBound, slerpTo);
        ((igQuaternionf &)interpolatedQuaternion).slerp(ratio, (igQuaternionf &)slerpFrom, (igQuaternionf &)slerpTo);
        return;
    }
    getQuaternion(lowerBound, lerpFrom);
    getQuaternion(upperBound, lerpTo);
    ((igQuaternionf &)interpolatedQuaternion).lerp(ratio, (igQuaternionf &)lerpFrom, (igQuaternionf &)lerpTo);
}

void igCompressedAnimationSequenceQS::constructInterpolatedTranslation(igVec3f &translation, int lowerBound, int upperBound, float ratio) const
{
    igVec3f from;
    igVec3f to;

    if (_interpolationMethod[TRANSLATION_KEYS] == IG_MATH_INTERPOLATION_NONE) {
        getTranslation(lowerBound, translation);
        return;
    }
    getTranslation(lowerBound, from);
    getTranslation(upperBound, to);
    translation.lerp(ratio, from, to);
}

bool igCompressedAnimationSequenceQS::evaluateRotation(float *quaternion, long long time)
{
    bool first;
    bool last;
    int lowerBound;
    int upperBound;
    float elapsed;
    float span;

    computeKeyframe(first, last, lowerBound, upperBound, elapsed, span, time);
    if (first) {
        getQuaternion(0, *(igVec4f *)quaternion);
    } else if (last) {
        getQuaternion(_compressedTimeList->getCount() - 1, *(igVec4f *)quaternion);
    } else {
        constructInterpolatedQuaternion(*(igVec4f *)quaternion, lowerBound, upperBound, elapsed / span);
    }
    return true;
}

bool igCompressedAnimationSequenceQS::evaluateRotationAndTranslation(float *quaternion, float *translation, long long time)
{
    bool first;
    bool last;
    int lowerBound;
    int upperBound;
    float elapsed;
    float span;
    computeKeyframe(first, last, lowerBound, upperBound, elapsed, span, time);
    if (first) {
        getQuaternion(0, *(igVec4f *)quaternion);
        getTranslation(0, *(igVec3f *)translation);
    } else if (last) {
        getQuaternion(_compressedTimeList->getCount() - 1, *(igVec4f *)quaternion);
        getTranslation(getTimeCount() - 1, *(igVec3f *)translation);
    } else {
        float ratio;
        /* two keys at the same time: the earlier one */
        if (span < 1e-6f) {
            ratio = 0.0f;
        } else {
            ratio = elapsed / span;
        }
        constructInterpolatedQuaternion(*(igVec4f *)quaternion, lowerBound, upperBound, ratio);
        constructInterpolatedTranslation(*(igVec3f *)translation, lowerBound, upperBound, ratio);
    }
    return true;
}

unsigned char igCompressedAnimationSequenceQS::getComponentChannels() const
{
    return _channels;
}

void igCompressedAnimationSequenceQS::removeTranslationChannel()
{
    _channels &= (unsigned char)~IG_MATH_TRANSFORM_TRANSLATION;
    _compressedTranslationList = 0;
}

int igCompressedAnimationSequenceQS::getScaleCount() const
{
    return 0;
}

const igVec3f *igCompressedAnimationSequenceQS::getScale(int i) const
{
    return 0;
}

void igCompressedAnimationSequenceQS::removeScaleChannel()
{
}

long long igCompressedAnimationSequenceQS::getKeyframeTimeOffset()
{
    return 0;
}

unsigned long long igCompressedAnimationSequenceQS::getDuration()
{
    return _animationDuration;
}

void igCompressedAnimationSequenceQS::setDuration(unsigned long long duration)
{
    _animationDuration = duration;
}

bool igCompressedAnimationSequenceQS::evaluateRotation(float *quaternion, long long time, int *cachedLastTimeFrame, int flags)
{
    igMatrix44f matrix(0);
    bool result = getMatrix(matrix, time, cachedLastTimeFrame, flags);
    ((igQuaternionf *)quaternion)->setMatrix(matrix);
    return result;
}
}
}
