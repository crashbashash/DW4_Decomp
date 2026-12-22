#ifndef DW4_SCENEGRAPH_IGANIMATIONBINDINGLIST_H
#define DW4_SCENEGRAPH_IGANIMATIONBINDINGLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igAnimationBinding.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igAnimationBindingList : public Core::igTObjectList<igAnimationBinding> {
public:
    IG_OBJECT_DEFINE(igAnimationBindingList)
};
}
}

#endif
