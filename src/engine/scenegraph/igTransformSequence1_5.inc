/* How many whole {cycleTime}s {time} holds, and the time into the last one. The last answer is kept: every track of
 * an animation asks for the same one. */
unsigned int getCycleTime(long long time, long long cycleTime, long long *deltaTime) {
    static long long lastTime;
    static long long lastCycleTime;
    static unsigned int lastCycle;
    static long long lastDeltaTime;
    if (lastTime == time && cycleTime == lastCycleTime) {
        *deltaTime = lastDeltaTime;
        return lastCycle;
    }
    lastTime = time;
    lastCycleTime = cycleTime;
    long long cycle = (unsigned long long)time / (unsigned long long)cycleTime;
    long long rest = time - cycle * cycleTime;
    lastDeltaTime = rest;
    *deltaTime = rest;
    lastCycle = (unsigned int)cycle;
    return lastCycle;
}

namespace Gap {
namespace Sg {

/* Negates a quaternion key that is nearly the exact negative of the key before it: the same rotation with the other sign. The
 * interpolation takes the short way between any two keys by itself (igQuaternionf::slerp and lerp). */
void igTransformSequence1_5::validateKeyframes() {
    if (getComponentChannels() & IG_MATH_TRANSFORM_QUATERNION_ROTATION) {
        int count = getKeyFrameCount();
        for (int i = 0; i < count - 1; i++) {
            const igVec4f *key = getQuaternion(i);
            igVec4f *next = (igVec4f *)getQuaternion(i + 1);
            float dot = key->vec[0] * next->vec[0] + key->vec[1] * next->vec[1] + key->vec[2] * next->vec[2] + key->vec[3] * next->vec[3];
            if (dot < -0.99999f) {
                next->vec[0] = -next->vec[0];
                next->vec[1] = -next->vec[1];
                next->vec[2] = -next->vec[2];
                next->vec[3] = -next->vec[3];
            }
        }
    }
}

const igVec4f *igTransformSequence1_5::getQuaternion(int i) const {
    if (_drivenChannels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) {
        return &_quatList->get(i);
    }
    return 0;
}

void igTransformSequence1_5::setKeyFrameTimeOffset(long long keyframeTimeOffset) {
    _keyframeTimeOffset = keyframeTimeOffset;
}

/* Splits the matrix into key {i} of every driven channel. */
void igTransformSequence1_5::setMatrix(int i, const igMatrix44f *matrix) {
    float euler[3];
    float inverseScale[3];
    if (_drivenChannels & IG_MATH_TRANSFORM_TRANSLATION) {
        igVec3f &translation = _xlateList->get(i);
        translation[0] = matrix->mat[3][0];
        translation[1] = matrix->mat[3][1];
        translation[2] = matrix->mat[3][2];
    }
    igMatrix44f rotation;
    if (_drivenChannels & IG_MATH_TRANSFORM_SCALE) {
        float *scale = _scaleList->get(i).vec;
        for (int axis = 0; axis < 3; axis++) {
            const float *row = &matrix->mat[axis][0];
            scale[axis] = sqrtf(row[0] * row[0] + row[1] * row[1] + row[2] * row[2]);
        }
        rotation = *matrix;
        if (igMatrix44f::determinant(*matrix) < 0.0f) {
            scale[0] = -scale[0];
            scale[1] = -scale[1];
            scale[2] = -scale[2];
        }
        {
            float z = 1.0f / scale[2];
            float x = 1.0f / scale[0];
            float y = 1.0f / scale[1];
            inverseScale[0] = x;
            inverseScale[2] = z;
            inverseScale[1] = y;
        }
        rotation.preScale(*(igVec3f *)inverseScale);
    } else {
        rotation = *matrix;
    }
    if (_drivenChannels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) {
        ((igQuaternionf &)_quatList->get(i)).setMatrix(rotation);
    } else if (_drivenChannels & IG_MATH_TRANSFORM_EULER_ROTATION) {
        /* matching construct: the key's byte offset in a local; _quatList->get(i) at each use takes other registers */
        int offset = i * sizeof(igVec4f);
        (*(igQuaternionf *)((igVec4f *)(_quatList->_data + offset))->vec).setMatrix(rotation);
        float *eulerZ = &euler[2];
        float *eulerY = &euler[1];
        (*(igQuaternionf *)((igVec4f *)(_quatList->_data + offset))->vec).getRotationRadians(euler[0], *eulerY, *eulerZ);
        euler[0] = igRadiansToDegreesf(euler[0]);
        *eulerY = igRadiansToDegreesf(*eulerY);
        *eulerZ = igRadiansToDegreesf(*eulerZ);
        igVec4f &key = *(igVec4f *)(_quatList->_data + offset);
        key.set(euler[0], *eulerY, *eulerZ, 0.0f);
    }
}

/* Doubles key {index}: the time, every driven channel's key and the key's pair of control points. */
void igTransformSequence1_5::insertKeyFrame(int index) {
    long long time = _timeListLong->get(index);
    _timeListLong->insert(index, time);
    if (_drivenChannels & IG_MATH_TRANSFORM_TRANSLATION) {
        igVec3f translation = _xlateList->get(index);
        _xlateList->insert(index, translation);
        if (_interpolationDataTranslation != 0) {
            igVec3f controlPoint1 = _interpolationDataTranslation->get(index * 2);
            igVec3f controlPoint2 = _interpolationDataTranslation->get(index * 2 + 1);
            _interpolationDataTranslation->insert(index * 2, controlPoint2);
            _interpolationDataTranslation->insert(index * 2, controlPoint1);
        }
    }
    if (_drivenChannels & IG_MATH_TRANSFORM_SCALE) {
        igVec3f scale = _scaleList->get(index);
        _scaleList->insert(index, scale);
        if (_interpolationDataScale != 0) {
            igVec3f controlPoint1 = _interpolationDataScale->get(index * 2);
            igVec3f controlPoint2 = _interpolationDataScale->get(index * 2 + 1);
            _interpolationDataScale->insert(index * 2, controlPoint2);
            _interpolationDataScale->insert(index * 2, controlPoint1);
        }
    }
    if ((_drivenChannels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) || (_drivenChannels & IG_MATH_TRANSFORM_EULER_ROTATION)) {
        igVec4f rotation = _quatList->get(index);
        _quatList->insert(index, rotation);
        if (_interpolationDataRotation != 0) {
            igVec3f controlPoint1 = _interpolationDataRotation->get(index * 2);
            igVec3f controlPoint2 = _interpolationDataRotation->get(index * 2 + 1);
            _interpolationDataRotation->insert(index * 2, controlPoint2);
            _interpolationDataRotation->insert(index * 2, controlPoint1);
        }
    }
}

/* Builds key {i}'s transform: rotation (quaternion, or Euler angles in degrees) about the centre of
 * rotation, then the translation, then the scale. */
void igTransformSequence1_5::getMatrix(int i, igMatrix44f *matrix) const {
    bool rotated = false;
    matrix->makeIdentity();
    if (_drivenChannels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) {
        ((igQuaternionf &)_quatList->get(i)).getMatrix(*matrix);
        rotated = true;
    } else if (_drivenChannels & IG_MATH_TRANSFORM_EULER_ROTATION) {
        const igVec3f &euler = *(const igVec3f *)&_quatList->get(i);
        matrix->setRotationRadians(degToRad(euler[0]), degToRad(euler[1]), degToRad(euler[2]));
        rotated = true;
    }
    if (rotated) {
        igVec3f center = _centerOfRotation;
        igVec3f moved;
        moved.transformVector(center, *matrix);
        center[0] -= moved[0];
        center[1] -= moved[1];
        center[2] -= moved[2];
        matrix->mat[3][0] = center[0];
        matrix->mat[3][1] = center[1];
        matrix->mat[3][2] = center[2];
    }
    if (_drivenChannels & IG_MATH_TRANSFORM_TRANSLATION) {
        igVec3f translation = _xlateList->get(i);
        matrix->mat[3][0] += translation[0];
        matrix->mat[3][1] += translation[1];
        matrix->mat[3][2] += translation[2];
    }
    if (_drivenChannels & IG_MATH_TRANSFORM_SCALE) {
        igVec3f scale = _scaleList->get(i);
        matrix->preScale(scale);
    }
}

/* Translation and scale start out linear, rotation as a spherical interpolation. */
void igTransformSequence1_5::userRegister() {
    if (_Meta != 0) {
        igCharArrayMetaField *method = (igCharArrayMetaField *)_Meta->getMetaField("_interpolationMethod");
        if (method != 0) {
            method->setDefault(0, IG_MATH_INTERPOLATION_LINEAR);
            method->setDefault(1, IG_MATH_INTERPOLATION_SLERP);
            method->setDefault(2, IG_MATH_INTERPOLATION_LINEAR);
        }
    }
}

/* A Bezier channel has two control points to a key; no other method keeps any. */
void igTransformSequence1_5::setInterpolationMethod(IG_MATH_TRANSFORM channel, IG_MATH_INTERPOLATION method) {
    if ((_drivenChannels & channel) == 0) {
        return;
    }
    switch (channel) {
    case IG_MATH_TRANSFORM_TRANSLATION:
        if ((unsigned int)method <= IG_MATH_INTERPOLATION_BEZIER) {
            _interpolationMethod[TRANSLATION_KEYS] = method;
            if (method == IG_MATH_INTERPOLATION_BEZIER) {
                _interpolationDataTranslation = igSmartPointer<igVec3fList>(igVec3fList::_instantiateRefFromPool(getMemoryPool()));
                _interpolationDataTranslation->setCount(_timeListLong->getCount() * 2);
            } else {
                _interpolationDataTranslation = 0;
            }
        }
        break;
    case IG_MATH_TRANSFORM_QUATERNION_ROTATION:
        if (method == IG_MATH_INTERPOLATION_NONE || method == IG_MATH_INTERPOLATION_LINEAR || method == IG_MATH_INTERPOLATION_SLERP) {
            _interpolationMethod[ROTATION_KEYS] = method;
            _interpolationDataRotation = 0;
        }
        break;
    case IG_MATH_TRANSFORM_EULER_ROTATION:
        if ((unsigned int)method <= IG_MATH_INTERPOLATION_BEZIER) {
            _interpolationMethod[ROTATION_KEYS] = method;
            if (method == IG_MATH_INTERPOLATION_BEZIER) {
                _interpolationDataRotation = igSmartPointer<igVec3fList>(igVec3fList::_instantiateRefFromPool(getMemoryPool()));
                _interpolationDataRotation->setCount(_timeListLong->getCount() * 2);
            } else {
                _interpolationDataRotation = 0;
            }
        }
        break;
    case IG_MATH_TRANSFORM_SCALE:
        if ((unsigned int)method <= IG_MATH_INTERPOLATION_BEZIER) {
            _interpolationMethod[SCALE_KEYS] = method;
            if (method == IG_MATH_INTERPOLATION_BEZIER) {
                _interpolationDataScale = igSmartPointer<igVec3fList>(igVec3fList::_instantiateRefFromPool(getMemoryPool()));
                _interpolationDataScale->setCount(_timeListLong->getCount() * 2);
            } else {
                _interpolationDataScale = 0;
            }
        }
        break;
    }
}

IG_MATH_INTERPOLATION igTransformSequence1_5::getInterpolationMethod(IG_MATH_TRANSFORM channel) const {
    if (!(_drivenChannels & channel)) {
        return (IG_MATH_INTERPOLATION)-1;
    }
    switch (channel) {
    case IG_MATH_TRANSFORM_TRANSLATION:
        return (IG_MATH_INTERPOLATION)_interpolationMethod[TRANSLATION_KEYS];
    case IG_MATH_TRANSFORM_QUATERNION_ROTATION:
    case IG_MATH_TRANSFORM_EULER_ROTATION:
        return (IG_MATH_INTERPOLATION)_interpolationMethod[ROTATION_KEYS];
    case IG_MATH_TRANSFORM_SCALE:
        return (IG_MATH_INTERPOLATION)_interpolationMethod[SCALE_KEYS];
    default:
        return (IG_MATH_INTERPOLATION)-1;
    }
}

/* Gives every channel in {channels} a key to each key time and drops the keys of the others. A sequence holds its
 * rotations as quaternions or as Euler angles, never both. */
void igTransformSequence1_5::setComponentChannels(unsigned char channels) {
    if ((channels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) != 0 && (channels & IG_MATH_TRANSFORM_EULER_ROTATION) != 0) {
        return;
    }
    unsigned char previous = _drivenChannels;
    _drivenChannels = channels;
    if ((channels & IG_MATH_TRANSFORM_TRANSLATION) != 0) {
        _interpolationMethod[TRANSLATION_KEYS] = IG_MATH_INTERPOLATION_LINEAR;
        if ((previous & IG_MATH_TRANSFORM_TRANSLATION) == 0) {
            _xlateList = igSmartPointer<igVec3fList>(igVec3fList::_instantiateRefFromPool(getMemoryPool()));
            _xlateList->setCount(_timeListLong->getCount());
            _interpolationDataTranslation = 0;
        }
    } else {
        _xlateList = 0;
    }
    _interpolationDataTranslation = 0;
    if ((channels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) != 0 || (channels & IG_MATH_TRANSFORM_EULER_ROTATION) != 0) {
        if ((previous & IG_MATH_TRANSFORM_QUATERNION_ROTATION) == 0 && (previous & IG_MATH_TRANSFORM_EULER_ROTATION) == 0) {
            _quatList = igSmartPointer<igQuaternionfList>(igQuaternionfList::_instantiateRefFromPool(getMemoryPool()));
            _quatList->setCount(_timeListLong->getCount());
        }
        if ((channels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) != 0) {
            _interpolationMethod[ROTATION_KEYS] = IG_MATH_INTERPOLATION_SLERP;
        } else {
            _interpolationMethod[ROTATION_KEYS] = IG_MATH_INTERPOLATION_LINEAR;
        }
    } else {
        _quatList = 0;
    }
    _interpolationDataRotation = 0;
    if ((channels & IG_MATH_TRANSFORM_SCALE) != 0) {
        if ((previous & IG_MATH_TRANSFORM_SCALE) == 0) {
            _scaleList = igSmartPointer<igVec3fList>(igVec3fList::_instantiateRefFromPool(getMemoryPool()));
            _scaleList->setCount(_timeListLong->getCount());
        }
        _interpolationMethod[SCALE_KEYS] = IG_MATH_INTERPOLATION_LINEAR;
    } else {
        _scaleList = 0;
    }
    _interpolationDataScale = 0;
}

void igTransformSequence1_5::setInterpolationData(int index, IG_MATH_TRANSFORM channel, const igVec3f *bezierControlPoint1, const igVec3f *bezierControlPoint2) {
    if (_drivenChannels & channel) {
        igVec3fList *controlPoints = 0;
        if (channel & IG_MATH_TRANSFORM_TRANSLATION) {
            controlPoints = _interpolationDataTranslation;
        } else if ((channel & IG_MATH_TRANSFORM_QUATERNION_ROTATION) || (channel & IG_MATH_TRANSFORM_EULER_ROTATION)) {
            controlPoints = _interpolationDataRotation;
        } else if (channel & IG_MATH_TRANSFORM_SCALE) {
            controlPoints = _interpolationDataScale;
        }
        if (controlPoints->getCount() == 0) {
            controlPoints->setCount(_timeListLong->getCount() * 2);
        }
        controlPoints->set(index * 2, *bezierControlPoint1);
        controlPoints->set(index * 2 + 1, *bezierControlPoint2);
    }
}

/* The Euler angles stand in the first three elements of the rotation keys. */
const igVec3f *igTransformSequence1_5::getEulerRotation(int i) const {
    if (_drivenChannels & IG_MATH_TRANSFORM_EULER_ROTATION) {
        return (const igVec3f *)&_quatList->get(i);
    }
    return 0;
}

/* The value between two keys of a translation, Euler or scale channel: the first key alone, linear, or a cubic
 * Bezier through the key's two control points. */
template <class T>
static inline void interpolateChannel(int method, const igSmartPointer<T> &keys, const igSmartPointer<igVec3fList> &controlPoints, float *out, int lowerBound, int upperBound, float ratio) {
    if (method == IG_MATH_INTERPOLATION_NONE) {
        const float *key = keys->get(lowerBound).vec;
        out[0] = key[0];
        out[1] = key[1];
        out[2] = key[2];
        return;
    }
    if (method == IG_MATH_INTERPOLATION_LINEAR) {
        ((igVec3f *)out)->lerp(ratio, (const igVec3f &)keys->get(lowerBound), (const igVec3f &)keys->get(upperBound));
        return;
    }
    ((igVec3f *)out)->bezierInterpolate(ratio, (const igVec3f &)keys->get(lowerBound), controlPoints->get(lowerBound * 2),
                                        controlPoints->get(lowerBound * 2 + 1), (const igVec3f &)keys->get(upperBound));
}

void igTransformSequence1_5::constructInterpolatedTranslation(igVec3f &interpolatedTranslation, int lowerBound, int upperBound, float ratio) const {
    interpolateChannel(_interpolationMethod[TRANSLATION_KEYS], _xlateList, _interpolationDataTranslation, interpolatedTranslation.vec, lowerBound, upperBound, ratio);
}

/* Gives the matrix the translation from `from` to `to`. */
static inline void setTranslationBetween(igMatrix44f &matrix, const igVec3f &to, const igVec3f &from) {
    float x = to.vec[0] - from.vec[0];
    float y = to.vec[1] - from.vec[1];
    float z = to.vec[2] - from.vec[2];
    matrix.mat[3][0] = x;
    matrix.mat[3][1] = y;
    matrix.mat[3][2] = z;
}

/* The transform between two keys: rotation about the centre of rotation, translation, scale. */
void igTransformSequence1_5::constructInterpolatedMatrix(igMatrix44f &matrix, int lowerBound, int upperBound, float ratio) const {
    igVec3f translation;
    igVec3f scale;
    float euler[3];
    matrix.makeIdentity();
    do {
        if (_drivenChannels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) {
            igVec4f quaternion;
            constructInterpolatedQuaternion(quaternion, lowerBound, upperBound, ratio);
            ((igQuaternionf &)quaternion).getMatrix(matrix);
        } else if (_drivenChannels & IG_MATH_TRANSFORM_EULER_ROTATION) {
            interpolateChannel(_interpolationMethod[ROTATION_KEYS], _quatList, _interpolationDataRotation, euler, lowerBound, upperBound, ratio);
            matrix.setRotationRadians(degToRad(euler[0]), degToRad(euler[1]), degToRad(euler[2]));
        } else {
            break;
        }
        igVec3f center;
        center.set(_centerOfRotation);
        igVec3f moved = center;
        moved.transformVector(center, matrix);
        setTranslationBetween(matrix, center, moved); /* so that the centre stays where it is */
    } while (0);
    if (_drivenChannels & IG_MATH_TRANSFORM_TRANSLATION) {
        constructInterpolatedTranslation(translation, lowerBound, upperBound, ratio);
        matrix.mat[3][0] += translation[0];
        matrix.mat[3][1] += translation[1];
        matrix.mat[3][2] += translation[2];
    }
    if (_drivenChannels & IG_MATH_TRANSFORM_SCALE) {
        interpolateChannel(_interpolationMethod[SCALE_KEYS], _scaleList, _interpolationDataScale, scale.vec, lowerBound, upperBound, ratio);
        matrix.preScale(scale);
    }
}

void igTransformSequence1_5::constructInterpolatedQuaternion(igVec4f &interpolatedQuaternion, int lowerBound, int upperBound, float ratio) const {
    if (_interpolationMethod[ROTATION_KEYS] == IG_MATH_INTERPOLATION_NONE) {
        interpolatedQuaternion.set(_quatList->get(lowerBound));
    } else if (_interpolationMethod[ROTATION_KEYS] == IG_MATH_INTERPOLATION_SLERP) {
        ((igQuaternionf &)interpolatedQuaternion).slerp(ratio, (igQuaternionf &)_quatList->get(lowerBound), (igQuaternionf &)_quatList->get(upperBound));
    } else {
        ((igQuaternionf &)interpolatedQuaternion).lerp(ratio, (igQuaternionf &)_quatList->get(lowerBound), (igQuaternionf &)_quatList->get(upperBound));
    }
}

/* Walks {keyframe} from where the previous search left it to the key after {partialCycleTime}, and returns the two
 * keys around the time and the fraction of the way between them. */
void igTransformSequence1_5::findKeyframe(long long partialCycleTime, int &lowerBoundKey, int &upperBoundKey, float &ratio, int &keyframe) {
    if (partialCycleTime > _timeListLong->get(keyframe)) {
        do {
            keyframe++;
        } while (partialCycleTime > _timeListLong->get(keyframe));
    } else if (partialCycleTime < _timeListLong->get(keyframe - 1)) {
        do {
            keyframe--;
        } while (partialCycleTime < _timeListLong->get(keyframe - 1));
    }
    upperBoundKey = keyframe;
    lowerBoundKey = keyframe - 1;
    float elapsed = (float)(unsigned int)((partialCycleTime - _timeListLong->get(lowerBoundKey)) >> IG_UTILS_LONG_TIME_PRECISION_DROP);
    float span = (float)(unsigned int)((_timeListLong->get(upperBoundKey) - _timeListLong->get(lowerBoundKey)) >> IG_UTILS_LONG_TIME_PRECISION_DROP);
    if (span < 1e-6f) {
        ratio = 0.0f;
    } else {
        ratio = elapsed / span;
    }
}

/* The keys of a uniform sequence are all as far apart as its first key time says. */
void igTransformSequence1_5::findUniformKeyframe(long long partialCycleTime, int &lowerBoundKey, int &upperBoundKey, float &ratio) {
    float time = (float)(unsigned int)(partialCycleTime >> IG_UTILS_LONG_TIME_PRECISION_DROP);
    float interval = (float)(unsigned int)(_timeListLong->get(0) >> IG_UTILS_LONG_TIME_PRECISION_DROP);
    lowerBoundKey = (int)(time / interval);
    upperBoundKey = lowerBoundKey + 1;
    ratio = fmodf(time, interval) / interval;
}

/* How far a time past the last key of a looping sequence is on the way to its first one. */
static inline void setLoopRatio(float &ratio, const igTransformSequence1_5 *sequence, long long time, long long last, long long end)
{
    float elapsed;
    float span;
    if (!sequence->_uniformTimeEnabled) {
        elapsed = (float)(unsigned int)((time - last) >> IG_UTILS_LONG_TIME_PRECISION_DROP);
        span = (float)(unsigned int)((end - last) >> IG_UTILS_LONG_TIME_PRECISION_DROP);
    } else {
        span = (float)(unsigned int)(sequence->_timeListLong->get(0) >> IG_UTILS_LONG_TIME_PRECISION_DROP);
        elapsed = fmodf((float)(unsigned int)(time >> IG_UTILS_LONG_TIME_PRECISION_DROP), span);
    }
    if (span < 1e-6f) {
        ratio = 0.0f;
    } else {
        ratio = elapsed / span;
    }
}

/* Evaluates the whole transform at {time}: wraps the time by the play mode like evaluateRotation, finds the
 * bracketing keys and builds the interpolated matrix; a key-less or clamped time takes the key's own matrix. */
bool igTransformSequence1_5::getMatrix(igMatrix44f &matrix, long long time) {
    long long first;
    long long end;
    long long last;
    igLongList *times;
    long long duration;
    long long partialCycleTime;
    float ratio;
    int upperBound;
    int lowerBound;

    long long now = time - _keyframeTimeOffset;
    if (!_uniformTimeEnabled) {
        times = _timeListLong;
        first = times->get(0);
        last = times->getLast();
        duration = _animationDuration;
        end = first + duration;
    } else {
        times = _timeListLong;
        first = 0;
        last = times->get(0) * (long long)(_quatList->getCount() - 1);
        end = _animationDuration;
        duration = end;
    }
    if (duration == 0) {
        getMatrix(0, &matrix);
        return true;
    }
    if (end < now) {
        switch (_playMode) {
        case IG_UTILS_PLAY_MODE_CLAMP:
            getMatrix(times->getCount() - 1, &matrix);
            return true;
        case IG_UTILS_PLAY_MODE_LOOP:
        case IG_UTILS_PLAY_MODE_REPEAT:
            getCycleTime(now - first, duration, &partialCycleTime);
            now = first + partialCycleTime;
            if (_lastTime != 1 && now < _timeListLong->get(_lastTime - 1)) {
                _lastTime = 1;
            }
            break;
        case IG_UTILS_PLAY_MODE_BOUNCE: {
            unsigned long long cycle = getCycleTime(now - first, duration, &partialCycleTime);
            if ((int)cycle & 1) {
                now = end - partialCycleTime;
            } else {
                now = first + partialCycleTime;
            }
        } break;
        default:
            getMatrix(0, &matrix);
            return true;
        }
    } else if (now < first) {
        getMatrix(0, &matrix);
        return true;
    }
    if (last < now) {
        if (_playMode == IG_UTILS_PLAY_MODE_LOOP) {
            lowerBound = _timeListLong->getCount() - 1;
            upperBound = 0;
            setLoopRatio(ratio, this, now, last, end);
        } else {
            getMatrix(getKeyFrameCount() - 1, &matrix);
            return true;
        }
    } else if (!_uniformTimeEnabled) {
        findKeyframe(now, lowerBound, upperBound, ratio, _lastTime);
    } else {
        findUniformKeyframe(now, lowerBound, upperBound, ratio);
    }
    constructInterpolatedMatrix(matrix, lowerBound, upperBound, ratio);
    return true;
}

long long igTransformSequence1_5::getFirstFrameTime() {
    int count = getKeyFrameCount();
    long long first = 0;
    if (count != 0) {
        first = getTimeAsLong(0);
    }
    return _keyframeTimeOffset + first;
}

long long igTransformSequence1_5::getLastFrameTime() {
    return _keyframeTimeOffset + (getKeyFrameCount() != 0 ? _animationDuration + getFirstFrameTime() : 0);
}

static inline void copyTranslation(float *dst, const igVec3f *src) { dst[0] = src->vec[0]; dst[1] = src->vec[1]; dst[2] = src->vec[2]; }
static inline void copyQuaternion(float *dst, const igVec4f *src) { dst[0] = src->vec[0]; dst[1] = src->vec[1]; dst[2] = src->vec[2]; dst[3] = src->vec[3]; }

/* Evaluates the translation and rotation tracks at {time}: wraps the time by the play mode, finds the
 * bracketing keys and interpolates between them into {translation} and {quaternion}. {cachedLastTimeFrame} caches the
 * key search position. */
bool igTransformSequence1_5::evaluateRotationAndTranslation(float *quaternion, float *translation, long long time, int *cachedLastTimeFrame, int flags) {
    long long first;
    long long end;
    long long last;
    igLongList *times;
    long long duration;
    long long partialCycleTime;
    float ratio;
    int upperBound;
    int lowerBound;

    long long now = time - _keyframeTimeOffset;
    if (!_uniformTimeEnabled) {
        times = _timeListLong;
        first = times->get(0);
        last = times->getLast();
        duration = _animationDuration;
        end = first + duration;
    } else {
        times = _timeListLong;
        first = 0;
        last = times->get(0) * (long long)(_quatList->getCount() - 1);
        end = _animationDuration;
        duration = end;
    }
    if (duration == 0) {
        copyTranslation(translation, getTranslation(0));
        return true;
    }
    if (end < now) {
        switch (_playMode) {
        case IG_UTILS_PLAY_MODE_CLAMP: {
            int lastIndex = times->getCount() - 1;
            copyTranslation(translation, getTranslation(lastIndex));
            copyQuaternion(quaternion, getQuaternion(lastIndex));
        }
            return true;
        case IG_UTILS_PLAY_MODE_LOOP:
        case IG_UTILS_PLAY_MODE_REPEAT:
            getCycleTime(now - first, duration, &partialCycleTime);
            now = first + partialCycleTime;
            if (*cachedLastTimeFrame != 1 && now < _timeListLong->get(*cachedLastTimeFrame - 1)) {
                *cachedLastTimeFrame = 1;
            }
            break;
        case IG_UTILS_PLAY_MODE_BOUNCE: {
            unsigned long long cycle = getCycleTime(now - first, duration, &partialCycleTime);
            if ((int)cycle & 1) {
                now = end - partialCycleTime;
            } else {
                now = first + partialCycleTime;
            }
        } break;
        default:
            copyTranslation(translation, getTranslation(0));
            copyQuaternion(quaternion, getQuaternion(0));
            return true;
        }
    } else if (now < first) {
        copyTranslation(translation, getTranslation(0));
        copyQuaternion(quaternion, getQuaternion(0));
        return true;
    }
    if (last < now) {
        if (_playMode == IG_UTILS_PLAY_MODE_LOOP) {
            lowerBound = _timeListLong->getCount() - 1;
            upperBound = 0;
            setLoopRatio(ratio, this, now, last, end);
        } else {
            int lastIndex = getKeyFrameCount() - 1;
            copyTranslation(translation, getTranslation(lastIndex));
            copyQuaternion(quaternion, getQuaternion(lastIndex));
            return true;
        }
    } else if (!_uniformTimeEnabled) {
        findKeyframe(now, lowerBound, upperBound, ratio, *cachedLastTimeFrame);
    } else {
        findUniformKeyframe(now, lowerBound, upperBound, ratio);
    }
    constructInterpolatedTranslation(*(igVec3f *)translation, lowerBound, upperBound, ratio);
    constructInterpolatedQuaternion(*(igVec4f *)quaternion, lowerBound, upperBound, ratio);
    return true;
}

/* Evaluates the rotation track at {time}: wraps the time by the play mode, finds the bracketing keys
 * and interpolates between them into {quaternion}. {cachedLastTimeFrame} caches the key search position. */
bool igTransformSequence1_5::evaluateRotation(float *quaternion, long long time, int *cachedLastTimeFrame, int flags) {
    long long first;
    long long end;
    long long last;
    igLongList *times;
    long long duration;
    long long partialCycleTime;
    float ratio;
    int upperBound;
    int lowerBound;

    long long now = time - _keyframeTimeOffset;
    if (!_uniformTimeEnabled) {
        times = _timeListLong;
        first = times->get(0);
        last = times->getLast();
        duration = _animationDuration;
        end = first + duration;
    } else {
        times = _timeListLong;
        first = 0;
        last = times->get(0) * (long long)(_quatList->getCount() - 1);
        end = _animationDuration;
        duration = end;
    }
    if (duration == 0) {
        copyQuaternion(quaternion, getQuaternion(0));
        return true;
    }
    if (end < now) {
        switch (_playMode) {
        case IG_UTILS_PLAY_MODE_CLAMP:
            copyQuaternion(quaternion, getQuaternion(times->getCount() - 1));
            return true;
        case IG_UTILS_PLAY_MODE_LOOP:
        case IG_UTILS_PLAY_MODE_REPEAT:
            getCycleTime(now - first, duration, &partialCycleTime);
            now = first + partialCycleTime;
            if (*cachedLastTimeFrame != 1 && now < _timeListLong->get(*cachedLastTimeFrame - 1)) {
                *cachedLastTimeFrame = 1;
            }
            break;
        case IG_UTILS_PLAY_MODE_BOUNCE: {
            unsigned long long cycle = getCycleTime(now - first, duration, &partialCycleTime);
            if ((int)cycle & 1) {
                now = end - partialCycleTime;
            } else {
                now = first + partialCycleTime;
            }
        } break;
        default:
            copyQuaternion(quaternion, getQuaternion(0));
            return true;
        }
    } else if (now < first) {
        copyQuaternion(quaternion, getQuaternion(0));
        return true;
    }
    if (last < now) {
        if (_playMode == IG_UTILS_PLAY_MODE_LOOP) {
            lowerBound = _timeListLong->getCount() - 1;
            upperBound = 0;
            setLoopRatio(ratio, this, now, last, end);
        } else {
            copyQuaternion(quaternion, getQuaternion(getKeyFrameCount() - 1));
            return true;
        }
    } else if (!_uniformTimeEnabled) {
        findKeyframe(now, lowerBound, upperBound, ratio, *cachedLastTimeFrame);
    } else {
        findUniformKeyframe(now, lowerBound, upperBound, ratio);
    }
    constructInterpolatedQuaternion(*(igVec4f *)quaternion, lowerBound, upperBound, ratio);
    return true;
}

bool igTransformSequence1_5::isTransformable() const {
    if (_centerOfRotation != g_vec3Zero) {
        return false;
    }
    if (_interpolationDataTranslation != 0 || _interpolationDataRotation != 0 || _interpolationDataScale != 0) {
        return false;
    }
    return true;
}

/* Takes key n out of the times and of every channel the sequence drives. */
void igTransformSequence1_5::removeKeyFrame(int n) {
    _timeListLong->remove(n);
    if (_drivenChannels & IG_MATH_TRANSFORM_TRANSLATION) {
        _xlateList->remove(n);
    }
    if ((_drivenChannels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) || (_drivenChannels & IG_MATH_TRANSFORM_EULER_ROTATION)) {
        _quatList->remove(n);
    }
    if (_drivenChannels & IG_MATH_TRANSFORM_SCALE) {
        _scaleList->remove(n);
    }
}

void igTransformSequence1_5::setKeyFrameCount(int n) {
    _timeListLong->setCount(n);
    if (_drivenChannels & IG_MATH_TRANSFORM_TRANSLATION) {
        _xlateList->setCount(n);
    }
    if ((_drivenChannels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) || (_drivenChannels & IG_MATH_TRANSFORM_EULER_ROTATION)) {
        _quatList->setCount(n);
    }
    if (_drivenChannels & IG_MATH_TRANSFORM_SCALE) {
        _scaleList->setCount(n);
    }
}

void igTransformSequence1_5::setTimeAsLong(int i, long long time) {
    _timeListLong->set(i, time);
}

/* A key of a channel the sequence does not drive is ignored. */
void igTransformSequence1_5::setTranslation(int i, const igVec3f *xlate) {
    if (_drivenChannels & IG_MATH_TRANSFORM_TRANSLATION) {
        _xlateList->set(i, *xlate);
    }
}

void igTransformSequence1_5::setQuaternion(int i, const igVec4f *quaternion) {
    if (_drivenChannels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) {
        _quatList->set(i, *quaternion);
    }
}

void igTransformSequence1_5::setEulerRotation(int i, const igVec3f *euler) {
    if (_drivenChannels & IG_MATH_TRANSFORM_EULER_ROTATION) {
        igVec4f &key = _quatList->get(i);
        key.set((*euler)[0], (*euler)[1], (*euler)[2], 0.0f);
    }
}

void igTransformSequence1_5::setScale(int i, const igVec3f *scale) {
    if (_drivenChannels & IG_MATH_TRANSFORM_SCALE) {
        _scaleList->set(i, *scale);
    }
}

long long igTransformSequence1_5::getKeyFrameTimeOffset() const {
    return _keyframeTimeOffset;
}

void igTransformSequence1_5::setDuration(long long duration) {
    _animationDuration = duration;
}

/* Caches the span from the first key to the last while the duration is still unset. */
void igTransformSequence1_5::postFileRead() {
    if (_animationDuration == -1) {
        if (_timeListLong->getCount()) {
            _animationDuration = _timeListLong->getLast() - _timeListLong->get(0);
        } else {
            _animationDuration = 0;
        }
    }
}

/* Converts a pre-1.5 sequence: the double key times (seconds) become nanosecond longs, and the start time becomes
 * the key-frame offset. */
void igTransformSequence1_5::makeConcrete(igMetaObject *sourceObjectType) {
    if (igTransformSequence::_Meta == sourceObjectType) {
        if (_timeList) {
            for (int i = 0; i < _timeList->getCount(); i++) {
                long long time = (long long)(_timeList->get(i) * 1000000000LL);
                _timeListLong->append(time);
            }
            _timeList->_count = 0;
        }
        if (_startTime >= 0) {
            setKeyFrameTimeOffset((long long)(_startTime * 1000000000LL));
        }
    }
    _interpolationMethod[TRANSLATION_KEYS] = IG_MATH_INTERPOLATION_LINEAR;
    _interpolationMethod[ROTATION_KEYS] = IG_MATH_INTERPOLATION_SLERP;
    _interpolationMethod[SCALE_KEYS] = IG_MATH_INTERPOLATION_LINEAR;
}

void igTransformSequence1_5::removeScaleChannel() {
    _drivenChannels &= (unsigned char)~IG_MATH_TRANSFORM_SCALE;
    _scaleList = 0;
}

/* The keys of a channel the sequence does not drive are null. */
const igVec3f *igTransformSequence1_5::getScale(int i) const {
    if (_drivenChannels & IG_MATH_TRANSFORM_SCALE) {
        return &_scaleList->get(i);
    }
    return 0;
}

void igTransformSequence1_5::removeTranslationChannel() {
    _drivenChannels &= (unsigned char)~IG_MATH_TRANSFORM_TRANSLATION;
    _xlateList = 0;
}

long long igTransformSequence1_5::getDuration() {
    return _animationDuration;
}

long long igTransformSequence1_5::getTimeAsLong(int i) const {
    return _timeListLong->get(i);
}

const igVec3f *igTransformSequence1_5::getTranslation(int i) const {
    if (_drivenChannels & IG_MATH_TRANSFORM_TRANSLATION) {
        return &_xlateList->get(i);
    }
    return 0;
}

int igTransformSequence1_5::getTranslationCount() const {
    if (_drivenChannels & IG_MATH_TRANSFORM_TRANSLATION) {
        return _xlateList->getCount();
    }
    return 0;
}

int igTransformSequence1_5::getScaleCount() const {
    if (_drivenChannels & IG_MATH_TRANSFORM_SCALE) {
        return _scaleList->getCount();
    }
    return 0;
}

unsigned char igTransformSequence1_5::getComponentChannels() const {
    return _drivenChannels;
}

igVec3fList *igTransformSequence1_5::getTranslationList() {
    return _xlateList;
}

int igTransformSequence1_5::getKeyFrameCount() const {
    return _timeListLong->getCount();
}
}
}
