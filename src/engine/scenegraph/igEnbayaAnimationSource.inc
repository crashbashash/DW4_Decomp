namespace Gap {
namespace Sg {

void igEnbayaAnimationSource::userRegister()
{
    Enbaya_Initialize(0);
}

void igEnbayaAnimationSource::userUnregister()
{
}

void igEnbayaAnimationSource::userResetFields(bool resetPersistent)
{
    _interpolationMethod[TRANSLATION_KEYS] = IG_MATH_INTERPOLATION_LINEAR;
    _interpolationMethod[ROTATION_KEYS] = IG_MATH_INTERPOLATION_SLERP;
    _interpolationMethod[SCALE_KEYS] = IG_MATH_INTERPOLATION_LINEAR;
}

bool igEnbayaAnimationSource::getMatrix(igMatrix44f &matrix, long long time, int trackId)
{
    float translation[4];
    float quaternion[4];
    bool result = evaluateRotationAndTranslation(quaternion, translation, time, trackId);
    (*(igQuaternionf *)quaternion).getMatrix(matrix);
    matrix.setTranslation(*(igVec3f *)translation);
    return result;
}

bool igEnbayaAnimationSource::getMatrix(igMatrix44f &matrix, long long time, int *cachedLastTimeFrame, int flags, int trackId)
{
    return getMatrix(matrix, time, trackId);
}
}
}

float g_enbayaPlayOnceEndOffset;
static int getCycleTime(float &cycleTime, float time, float duration);

/* The time from a key to the next, 30 a second, and the duration taken for an animation that is no longer than that. */
#define ENBAYA_KEY_INTERVAL (1.0f / 30.0f)
#define ENBAYA_SINGLE_KEY_DURATION (1.5f * ENBAYA_KEY_INTERVAL)

namespace Gap {
namespace Sg {

/* The time in seconds inside the animation, by its play mode. The last answer is kept. */
static inline float localTime(igEnbayaAnimationSource *source, long long time)
{
    float seconds;
    float cycleTime;
    if (source->_lastUpdateTime == time) {
        seconds = source->_lastUpdateTimef;
    } else {
        seconds = IG_UTILS_LONG_TIME_DROPPED_UNIT * (float)(int)(time >> IG_UTILS_LONG_TIME_PRECISION_DROP);
        float duration = source->_enbayaAnimationStream->getDuration();
        if (duration <= ENBAYA_KEY_INTERVAL) {
            duration = ENBAYA_SINGLE_KEY_DURATION;
        }
        switch (source->_playMode) {
        case igEnbayaAnimationSource::OFFSET_CLAMP:
            duration += g_enbayaPlayOnceEndOffset;
        case igEnbayaAnimationSource::CLAMP:
            if (seconds > duration) {
                cycleTime = duration;
            } else if (seconds < 0.0f) {
                cycleTime = 0.0f;
            } else {
                getCycleTime(cycleTime, seconds, duration);
            }
            break;
        case igEnbayaAnimationSource::LOOP:
        case igEnbayaAnimationSource::REPEAT:
            getCycleTime(cycleTime, seconds, duration);
            break;
        case igEnbayaAnimationSource::BOUNCE:
            if (getCycleTime(cycleTime, seconds, duration) & 1) {
                cycleTime = duration - cycleTime;
            }
            break;
        default:
            cycleTime = 0.0f;
            break;
        }
        seconds = cycleTime;
        source->_lastUpdateTimef = seconds;
        source->_lastUpdateTime = time;
    }
    return seconds;
}

bool igEnbayaAnimationSource::evaluateRotation(float *quaternion, long long time, int trackId)
{
    float duration;
    float seconds;
    PgKeyframe *before;
    PgKeyframe *after;
    float cycleTime;
    /* matching construct: localTime(this, time) written out; called, two registers are exchanged */
    if (_lastUpdateTime == time) {
        seconds = _lastUpdateTimef;
    } else {
        seconds = IG_UTILS_LONG_TIME_DROPPED_UNIT * (float)(int)(time >> IG_UTILS_LONG_TIME_PRECISION_DROP);
        duration = _enbayaAnimationStream->getDuration();
        if (duration <= ENBAYA_KEY_INTERVAL) {
            duration = ENBAYA_SINGLE_KEY_DURATION;
        }
        switch (_playMode) {
        case OFFSET_CLAMP:
            duration += g_enbayaPlayOnceEndOffset;
        case CLAMP:
            if (seconds > duration) {
                cycleTime = duration;
            } else if (seconds < 0.0f) {
                cycleTime = 0.0f;
            } else {
                getCycleTime(cycleTime, seconds, duration);
            }
            break;
        case LOOP:
        case REPEAT:
            getCycleTime(cycleTime, seconds, duration);
            break;
        case BOUNCE:
            if (getCycleTime(cycleTime, seconds, duration) & 1) {
                cycleTime = duration - cycleTime;
            }
            break;
        default:
            cycleTime = 0.0f;
            break;
        }
        seconds = cycleTime;
        _lastUpdateTimef = seconds;
        _lastUpdateTime = time;
    }
    PgAnimationContextImp *context = igEnbayaAnimationState::_currentContext;
    before = 0;
    after = 0;
    context->getKeyframes(trackId, seconds, &before, &after);
    PgKeyframe *lower = before;
    PgKeyframe *upper = after;
    float ratio = (seconds - lower->time) / context->_keyInterval;
    switch (_interpolationMethod[ROTATION_KEYS]) {
    case IG_MATH_INTERPOLATION_SLERP:
        (*(igQuaternionf *)quaternion).slerp(ratio, *(igQuaternionf *)lower->quaternion, *(igQuaternionf *)upper->quaternion);
        break;
    case IG_MATH_INTERPOLATION_LINEAR:
        (*(igQuaternionf *)quaternion).lerp(ratio, *(igQuaternionf *)lower->quaternion, *(igQuaternionf *)upper->quaternion);
        break;
    case IG_MATH_INTERPOLATION_NONE:
        ((igVec4f *)quaternion)->set(upper->quaternion);
        break;
    case IG_MATH_INTERPOLATION_BEZIER:
        break;
    }
    return true;
}
}
}

/* The time inside its cycle and the number of the cycle. The last answer is kept: every track of an animation asks
 * for the same one. */
static int getCycleTime(float &cycleTime, float time, float duration)
{
    static float lastTime;
    static float lastDuration;
    static int lastCycle;
    static float lastCycleTime;
    if (lastTime == time && duration == lastDuration) {
        cycleTime = lastCycleTime;
        return lastCycle;
    }
    int cycle = (int)(time / duration);
    lastTime = time;
    lastDuration = duration;
    lastCycleTime = time - (float)cycle * duration;
    lastCycleTime = lastCycleTime > 0.0f ? lastCycleTime : 0.0f;
    cycleTime = lastCycleTime;
    lastCycle = cycle;
    return cycle;
}

namespace Gap {
namespace Sg {

bool igEnbayaAnimationSource::evaluateRotation(float *quaternion, long long time, int *cachedLastTimeFrame, int flags, int trackId)
{
    return evaluateRotation(quaternion, time, trackId);
}

bool igEnbayaAnimationSource::evaluateRotationAndTranslation(float *quaternion, float *translation, long long time, int trackId)
{
    float seconds = localTime(this, time);
    PgAnimationContextImp *context = igEnbayaAnimationState::_currentContext;
    PgKeyframe *before = 0;
    PgKeyframe *after = 0;
    context->getKeyframes(trackId, seconds, &before, &after);
    PgKeyframe *lower = before;
    PgKeyframe *upper = after;
    float ratio = (seconds - lower->time) / context->_keyInterval;
    const float *lowerTranslation = lower->translation;
    const float *upperTranslation = upper->translation;
    switch (_interpolationMethod[TRANSLATION_KEYS]) {
    case IG_MATH_INTERPOLATION_LINEAR:
        ((igVec3f *)translation)->lerp(ratio, *(igVec3f *)lowerTranslation, *(igVec3f *)upperTranslation);
        break;
    case IG_MATH_INTERPOLATION_NONE:
        ((igVec4f *)translation)->set(upperTranslation);
        break;
    case IG_MATH_INTERPOLATION_SLERP:
    case IG_MATH_INTERPOLATION_BEZIER:
        break;
    }
    switch (_interpolationMethod[ROTATION_KEYS]) {
    case IG_MATH_INTERPOLATION_SLERP:
        (*(igQuaternionf *)quaternion).slerp(ratio, *(igQuaternionf *)lower->quaternion, *(igQuaternionf *)upper->quaternion);
        break;
    case IG_MATH_INTERPOLATION_LINEAR:
        (*(igQuaternionf *)quaternion).lerp(ratio, *(igQuaternionf *)lower->quaternion, *(igQuaternionf *)upper->quaternion);
        break;
    case IG_MATH_INTERPOLATION_NONE:
        ((igVec4f *)quaternion)->set(upper->quaternion);
        break;
    case IG_MATH_INTERPOLATION_BEZIER:
        break;
    }
    return true;
}

bool igEnbayaAnimationSource::evaluateRotationAndTranslation(float *quaternion, float *translation, long long time, int *cachedLastTimeFrame, int flags, int trackId)
{
    return evaluateRotationAndTranslation(quaternion, translation, time, trackId);
}

void igEnbayaAnimationSource::postFileRead()
{
    _enbayaAnimationStream = PgAnimationStreamImp::create(_enbayaAnimationStream);
}

/* The animation's length in nanoseconds, the unit of the scene graph's times; the stream has it in seconds. */
long long igEnbayaAnimationSource::getLastFrameTime()
{
    return (unsigned long long)(1000000000 * (double)_enbayaAnimationStream->getDuration());
}
}
}
