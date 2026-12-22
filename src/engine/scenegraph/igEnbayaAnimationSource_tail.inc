namespace Gap {
namespace Sg {

void igEnbayaAnimationSource::userRegister()
{
    Enbaya_Initialize(0);
}

void igEnbayaAnimationSource::userUnregister()
{
}

void igEnbayaAnimationSource::resetFields(int flag)
{
    _interpolationMethod[0] = IG_MATH_INTERPOLATION_LINEAR;
    _interpolationMethod[1] = IG_MATH_INTERPOLATION_SLERP;
    _interpolationMethod[2] = IG_MATH_INTERPOLATION_LINEAR;
}

bool igEnbayaAnimationSource::getMatrix(igMatrix44f &matrix, long long time, int trackId)
{
    float translation[4];
    float quaternion[4];
    bool result = evaluateRotationAndTranslation(quaternion, translation, time, trackId);
    (*(igQuaternionf *)quaternion).getMatrix(matrix);
    igMatrix44f_SetTranslation(matrix.m, translation);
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

/* The key after the last one, 30 a second, and the shortest duration a time is wrapped by. */
#define ENBAYA_KEY_INTERVAL (1.0f / 30.0f)
#define ENBAYA_MINIMUM_DURATION 0.050000004f

namespace Gap {
namespace Sg {

bool igEnbayaAnimationSource::evaluateRotation(float *quaternion, long long time, int trackId)
{
    float ratio;
    PgKeyframe *lower;
    PgKeyframe *upper;
    float duration;
    float seconds;
    PgKeyframe *before;
    PgKeyframe *after;
    PgAnimationContextImp *context;
    float cycleTime;
    if (_lastUpdateTime == time) {
        seconds = _lastUpdateTimef;
    } else {
        seconds = (IG_UTILS_LONG_TIME_DROPPED_UNIT) * (float)(int)(time >> IG_UTILS_LONG_TIME_PRECISION_DROP);
        duration = _enbayaAnimationStream->getDuration();
        if (duration <= ENBAYA_KEY_INTERVAL) {
            duration = ENBAYA_MINIMUM_DURATION;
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
    context = igEnbayaAnimationState::_currentContext;
    before = 0;
    after = 0;
    context->getKeyframes(trackId, seconds, &before, &after);
    lower = before;
    upper = after;
    ratio = (seconds - lower->time) / context->_keyInterval;
    switch (_interpolationMethod[1]) {
    case IG_MATH_INTERPOLATION_SLERP:
        (*(igQuaternionf *)quaternion).slerp(ratio, (*(igQuaternionf *)lower->quaternion), (*(igQuaternionf *)upper->quaternion));
        break;
    case IG_MATH_INTERPOLATION_LINEAR:
        (*(igQuaternionf *)quaternion).lerp(ratio, (*(igQuaternionf *)lower->quaternion), (*(igQuaternionf *)upper->quaternion));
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
    lastCycleTime = (lastCycleTime > 0.0f) ? lastCycleTime : 0.0f;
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
    float ratio;
    const float *lowerTranslation;
    const float *upperTranslation;
    PgKeyframe *lower;
    PgKeyframe *upper;
    float duration;
    float seconds;
    PgKeyframe *before;
    PgKeyframe *after;
    PgAnimationContextImp *context;
    float cycleTime;
    if (_lastUpdateTime == time) {
        seconds = _lastUpdateTimef;
    } else {
        seconds = (IG_UTILS_LONG_TIME_DROPPED_UNIT) * (float)(int)(time >> IG_UTILS_LONG_TIME_PRECISION_DROP);
        duration = _enbayaAnimationStream->getDuration();
        if (duration <= ENBAYA_KEY_INTERVAL) {
            duration = ENBAYA_MINIMUM_DURATION;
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
    context = igEnbayaAnimationState::_currentContext;
    before = 0;
    after = 0;
    context->getKeyframes(trackId, seconds, &before, &after);
    lower = before;
    upper = after;
    ratio = (seconds - lower->time) / context->_keyInterval;
    lowerTranslation = lower->translation;
    upperTranslation = upper->translation;
    switch (_interpolationMethod[0]) {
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
    switch (_interpolationMethod[1]) {
    case IG_MATH_INTERPOLATION_SLERP:
        (*(igQuaternionf *)quaternion).slerp(ratio, (*(igQuaternionf *)lower->quaternion), (*(igQuaternionf *)upper->quaternion));
        break;
    case IG_MATH_INTERPOLATION_LINEAR:
        (*(igQuaternionf *)quaternion).lerp(ratio, (*(igQuaternionf *)lower->quaternion), (*(igQuaternionf *)upper->quaternion));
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

void igEnbayaAnimationSource::userPostLoad()
{
    _enbayaAnimationStream = PgAnimationStreamImp::create(_enbayaAnimationStream);
}

unsigned long long igEnbayaAnimationSource::getDurationNs()
{
    return (unsigned long long)(1000000000 * (double)_enbayaAnimationStream->getDuration());
}
}
}
