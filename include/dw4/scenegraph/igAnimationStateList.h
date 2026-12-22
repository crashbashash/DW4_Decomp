#ifndef DW4_SCENEGRAPH_IGANIMATIONSTATELIST_H
#define DW4_SCENEGRAPH_IGANIMATIONSTATELIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igAnimationState.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igAnimationStateList : public Core::igTObjectList<igAnimationState> {
public:
    IG_OBJECT_DEFINE(igAnimationStateList)
};
}
}

#endif
