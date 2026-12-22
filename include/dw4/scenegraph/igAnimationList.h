#ifndef DW4_SCENEGRAPH_IGANIMATIONLIST_H
#define DW4_SCENEGRAPH_IGANIMATIONLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igAnimation.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igAnimationList : public Core::igTObjectList<igAnimation> {
public:
    IG_OBJECT_DEFINE(igAnimationList)
};
}
}

#endif
