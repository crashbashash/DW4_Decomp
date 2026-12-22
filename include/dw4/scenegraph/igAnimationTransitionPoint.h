#ifndef DW4_SCENEGRAPH_IGANIMATIONTRANSITIONPOINT_H
#define DW4_SCENEGRAPH_IGANIMATIONTRANSITIONPOINT_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igAnimationTransitionParams.h"

namespace Gap {
namespace Sg {
/* A point in time of an animation and the blend that starts there. 24 bytes. */
class igAnimationTransitionPoint : public igObject {
public:
    long long _transitionTime;                     /* +8 */
    igSmartPointer<igAnimationTransitionParams> _transitionParams; /* +16 */
    char _pad20[4];
    IG_OBJECT_DEFINE(igAnimationTransitionPoint)
protected:
    static igMetaField *k_transitionTime;
public:
    static igMetaField *k_transitionParams;
    inline void setTransitionTime(long long transitionTimeParam) { _transitionTime = transitionTimeParam; }
    inline long long getTransitionTime() const { return _transitionTime; }
    inline void setTransitionParams(igAnimationTransitionParams *transitionParamsParam) { _transitionParams = transitionParamsParam; }
    inline igAnimationTransitionParams *getTransitionParams() const { return _transitionParams; }
};
}
}

#endif
