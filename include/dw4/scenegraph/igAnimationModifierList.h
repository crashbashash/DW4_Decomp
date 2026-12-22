#ifndef DW4_SCENEGRAPH_IGANIMATIONMODIFIERLIST_H
#define DW4_SCENEGRAPH_IGANIMATIONMODIFIERLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igAnimationModifier.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igAnimationModifierList : public Core::igTObjectList<igAnimationModifier> {
public:
    IG_OBJECT_DEFINE(igAnimationModifierList)
};
}
}

#endif
