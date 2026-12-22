#ifndef DW4_SCENEGRAPH_IGANIMATIONTRANSITIONPOINTLIST_H
#define DW4_SCENEGRAPH_IGANIMATIONTRANSITIONPOINTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igAnimationTransitionPoint.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igAnimationTransitionPointList : public Core::igTObjectList<igAnimationTransitionPoint> {
public:
    IG_OBJECT_DEFINE(igAnimationTransitionPointList)
};
}
}

#endif
