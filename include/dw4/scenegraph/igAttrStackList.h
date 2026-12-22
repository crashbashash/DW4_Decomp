#ifndef DW4_SCENEGRAPH_IGATTRSTACKLIST_H
#define DW4_SCENEGRAPH_IGATTRSTACKLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igAttrStack.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igAttrStackList : public Core::igTObjectList<igAttrStack> {
public:
    IG_OBJECT_DEFINE(igAttrStackList)
};
}
}

#endif
