#ifndef DW4_SCENEGRAPH_IGTRAVERSALFUNCTIONLIST_H
#define DW4_SCENEGRAPH_IGTRAVERSALFUNCTIONLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igSg.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igTraversalFunctionList : public Core::igTDataList<igTraversalFunctionPtr> {
public:
    IG_OBJECT_DEFINE(igTraversalFunctionList)
};
}
}

#endif
