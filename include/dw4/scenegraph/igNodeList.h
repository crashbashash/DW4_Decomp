#ifndef DW4_SCENEGRAPH_IGNODELIST_H
#define DW4_SCENEGRAPH_IGNODELIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igNode.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igNodeList : public Core::igTObjectList<igNode> {
public:
    IG_OBJECT_DEFINE(igNodeList)
};
}
}

#endif
