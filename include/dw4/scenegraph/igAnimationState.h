#ifndef DW4_SCENEGRAPH_IGANIMATIONSTATE_H
#define DW4_SCENEGRAPH_IGANIMATIONSTATE_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igAnimation.h"

namespace Gap {
namespace Sg {
/* One animation that plays in a combiner: its clock, its speed, and its blend in and out. 160 bytes. */
class igAnimationState : public igObject {
public:
    enum CombineMode { kOverride, kBlend, kTween };
    enum TransitionMode { kEaseIn, kEaseInReplace, kEaseOut, kManual, kNone, kEaseInReplaceAll };
    enum Status { kPlaying, kPaused, kAwaitingTransitionPoint, kFinished };
    igSmartPointer<igAnimation> _animation;        /* +8 */
    CombineMode _combineMode;                      /* +12 */
    TransitionMode _transitionMode;                /* +16 */
    Status _status;                                /* +20 */
    igSmartPointer<igAnimationState> _baseState;   /* +24 */
    bool _new;                                     /* +28 */
    char _pad29[3];
    float _currentBlendRatio;                      /* +32 */
    char _pad36[4];
    long long _localTime;                          /* +40 */
    long long _baseTransitionTime;                 /* +48 */
    float _timeScale;                              /* +56 */
    char _pad60[4];
    long long _timeBias;                           /* +64 */
    long long _blendStartTime;                     /* +72 */
    float _blendStartRatio;                        /* +80 */
    float _blendRatioRange;                        /* +84 */
    long long _blendDuration;                      /* +88 */
    long long _animationStartTime;                 /* +96 */
    long long _cachedCycleTime;                    /* +104 */
    unsigned long long _cachedCycleNumber;         /* +112 */
    igSmartPointer<igAnimationState> _cycleMatchTargetState; /* +120 */
    bool _isCycleMatchTarget;                      /* +124 */
    bool _cycleMatchDisable;                       /* +125 */
    bool _manualCycleMatch;                        /* +126 */
    char _pad127[1];
    long long _cycleMatchBaseDuration;             /* +128 */
    long long _cycleMatchDurationRange;            /* +136 */
    long long _cycleMatchTargetDuration;           /* +144 */
    long long _timeRequested;                      /* +152 */
    IG_OBJECT_DEFINE(igAnimationState)
    static igMetaEnum *getCombineModeMetaEnum();
private:
    static igMetaEnum *CombineMode_Meta;
public:
    static igMetaEnum *getTransitionModeMetaEnum();
private:
    static igMetaEnum *TransitionMode_Meta;
public:
    static igMetaEnum *getStatusMetaEnum();
private:
    static igMetaEnum *Status_Meta;
protected:
    static igMetaField *k_animation;
public:
    static igMetaField *k_combineMode;
    static igMetaField *k_transitionMode;
    static igMetaField *k_status;
    static igMetaField *k_baseState;
    static igMetaField *k_new;
    static igMetaField *k_currentBlendRatio;
    static igMetaField *k_localTime;
    static igMetaField *k_baseTransitionTime;
    static igMetaField *k_timeScale;
    static igMetaField *k_timeBias;
    static igMetaField *k_blendStartTime;
    static igMetaField *k_blendStartRatio;
    static igMetaField *k_blendRatioRange;
    static igMetaField *k_blendDuration;
    static igMetaField *k_animationStartTime;
    static igMetaField *k_cachedCycleTime;
    static igMetaField *k_cachedCycleNumber;
    static igMetaField *k_cycleMatchTargetState;
    static igMetaField *k_isCycleMatchTarget;
    static igMetaField *k_cycleMatchDisable;
    static igMetaField *k_manualCycleMatch;
    static igMetaField *k_cycleMatchBaseDuration;
    static igMetaField *k_cycleMatchDurationRange;
    static igMetaField *k_cycleMatchTargetDuration;
    static igMetaField *k_timeRequested;
    virtual void activate();
    virtual void deactivate();
    virtual void preVisit();
    virtual void postVisit();
    inline float getCurrentBlendRatio() const { return _currentBlendRatio; }
    inline long long getCycleMatchDurationRange() const { return _cycleMatchDurationRange; }
    inline void setAnimationTime(long long newLocalTime, long long currentAbsoluteTime) {
        float currentTimeFloat = (float)(unsigned int)(currentAbsoluteTime >> 18);
        currentTimeFloat *= _timeScale;
        long long currentTimeLong = (long long)currentTimeFloat;
        currentTimeLong <<= 18;
        _timeBias = newLocalTime - currentTimeLong;
    }
    inline void setPlaySpeed(float newPlaySpeed, long long currentAbsoluteTime) {
        float currentTimeFloat = (float)(unsigned int)(currentAbsoluteTime >> 18);
        float currentTimeFloatWithScale = currentTimeFloat * _timeScale;
        long long currentTimeLong = (long long)currentTimeFloatWithScale;
        currentTimeLong <<= 18;
        currentTimeLong += _timeBias;
        _timeBias = currentTimeLong;
        float currentTimeWithNewPlayspeed = currentTimeFloat * newPlaySpeed;
        long long currentTimeWithNewPlayspeedLong = (long long)currentTimeWithNewPlayspeed;
        currentTimeWithNewPlayspeedLong <<= 18;
        _timeBias -= currentTimeWithNewPlayspeedLong;
        _timeScale = newPlaySpeed;
    }
    inline igAnimation *getAnimation() const { return _animation; }
    inline void configure(igAnimation *animation, CombineMode combineMode, TransitionMode transitionMode, Status status) {
        _animation = animation;
        _combineMode = combineMode;
        _transitionMode = transitionMode;
        _status = status;
        _new = true;
    }
    void updateLocalTime(long long currentAbsoluteTime);
    static inline long long scaleLongTime(long long time, float fScale) {
        float tempTime = (float)(unsigned int)(time >> 18);
        tempTime *= fScale;
        return (long long)(unsigned int)tempTime << 18;
    }
};
}
}

#endif
