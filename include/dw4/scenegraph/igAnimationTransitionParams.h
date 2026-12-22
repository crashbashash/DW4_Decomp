#ifndef DW4_SCENEGRAPH_IGANIMATIONTRANSITIONPARAMS_H
#define DW4_SCENEGRAPH_IGANIMATIONTRANSITIONPARAMS_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Sg {
/* One blend: from and to which ratio, how long, and where the new animation starts. 32 bytes. */
class igAnimationTransitionParams : public igObject {
public:
    float _startRatio;                             /* +8 */
    float _endRatio;                               /* +12 */
    long long _duration;                           /* +16 */
    long long _targetStartTime;                    /* +24 */
    IG_OBJECT_DEFINE(igAnimationTransitionParams)
protected:
    static igMetaField *k_startRatio;
public:
    static igMetaField *k_endRatio;
    static igMetaField *k_duration;
    static igMetaField *k_targetStartTime;
    inline void setStartRatio(float startRatioParam) { _startRatio = startRatioParam; }
    inline float getStartRatio() const { return _startRatio; }
    inline void setEndRatio(float endRatioParam) { _endRatio = endRatioParam; }
    inline float getEndRatio() const { return _endRatio; }
    inline void setDuration(long long durationParam) { _duration = durationParam; }
    inline long long getDuration() const { return _duration; }
    inline void setTargetStartTime(long long targetStartTimeParam) { _targetStartTime = targetStartTimeParam; }
    inline long long getTargetStartTime() const { return _targetStartTime; }
};
}
}

#endif
