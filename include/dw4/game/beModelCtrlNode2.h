#ifndef DW4_GAME_BEMODELCTRLNODE2_H
#define DW4_GAME_BEMODELCTRLNODE2_H

#include "dw4/scenegraph/igTransform.h"
#include "dw4/attrs/igAttrList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igSg.h"

namespace Gap {
namespace Bec {
/* A model's node in the scene, with its place and a clock that can run slower. 144 bytes. */
class beModelCtrlNode2 : public igTransform {
public:
    char _pad108[4];
    long long _time;                               /* +112 */
    float _timeScale;                              /* +120 */
    char _pad124[4];
    long long _timeBias;                           /* +128 */
    igSmartPointer<igAttrList> _overrideAttrList;  /* +136 */
    char _pad140[4];
    IG_OBJECT_DEFINE(beModelCtrlNode2)
    static igMetaField *k_time;
    static igMetaField *k_timeScale;
    static igMetaField *k_timeBias;
    static igMetaField *k_overrideAttrList;
    static void userRegister();
    long long localTime(long long now);
    inline void setAnimationTime(long long newLocalTime, long long currentAbsoluteTime) {
        float currentTimeFloat = (float)(unsigned int)(currentAbsoluteTime >> 18);
        currentTimeFloat *= _timeScale;
        long long currentTimeLong = (long long)currentTimeFloat;
        currentTimeLong <<= 18;
        _timeBias = newLocalTime - currentTimeLong;
    }
    inline float getPlaySpeed() const { return _timeScale; }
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
    Gap::Sg::IG_TRAVERSAL_RETURN traverse(igCommonTraversal *trav);
private:
    static void arkRegisterUser();
public:
    inline igAttrList *getOverrideAttrList() const { return _overrideAttrList; }
};
}
}

#endif
