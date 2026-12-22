#ifndef DW4_SCENEGRAPH_IGANIMATIONTRANSITIONDEFINITION_H
#define DW4_SCENEGRAPH_IGANIMATIONTRANSITIONDEFINITION_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igAnimationTransitionParams.h"
#include "dw4/scenegraph/igAnimationTransitionPointList.h"

namespace Gap {
namespace Sg {
/* How to come from one given animation into this one, by the point in time at which it is left. 20 bytes. */
class igAnimationTransitionDefinition : public igObject {
public:
    igAnimation *_baseAnimation;                   /* +8 */
    igSmartPointer<igAnimationTransitionPointList> _transitionPointList; /* +12 */
    igSmartPointer<igAnimationTransitionParams> _params; /* +16 */
    IG_OBJECT_DEFINE(igAnimationTransitionDefinition)
protected:
    static igMetaField *k_baseAnimation;
public:
    static igMetaField *k_transitionPointList;
    static igMetaField *k_params;
    inline const igAnimationTransitionPointList *getTransitionPointList() const { return _transitionPointList; }
    inline const igAnimationTransitionParams *getParams() const { return _params; }
    inline igAnimation *getBaseAnimation() const { return _baseAnimation; }
    inline void setTransitionParams(igAnimationTransitionParams *params) { _params = params; }
    inline igAnimationTransitionParams *getTransitionParams() { return _params; }
};
}
}

#endif
