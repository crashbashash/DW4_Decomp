#undef CAST_INLINE

namespace Gap {
namespace Sg {

/* The state's own clock: the time scaled, plus the bias. The last answer is kept: the states of many combiners are
 * asked for the same time and scale. */
void igAnimationState::updateLocalTime(long long currentAbsoluteTime) {
    static long long lastTime = -1;
    static float lastTimeScale = -1.0f;
    static long long lastScaledTime;
    if (lastTime != currentAbsoluteTime || lastTimeScale != _timeScale) {
        float time = (float)(unsigned int)(currentAbsoluteTime >> IG_UTILS_LONG_TIME_PRECISION_DROP);
        time *= _timeScale;
        lastScaledTime = (long long)time;
        lastTime = currentAbsoluteTime;
        lastTimeScale = _timeScale;
    }
    long long localTime = lastScaledTime << IG_UTILS_LONG_TIME_PRECISION_DROP;
    localTime += _timeBias;
    _localTime = localTime;
}

void igAnimationState::activate() {

}

void igAnimationState::deactivate() {

}

void igAnimationState::preVisit() {

}

void igAnimationState::postVisit() {

}
}
}
