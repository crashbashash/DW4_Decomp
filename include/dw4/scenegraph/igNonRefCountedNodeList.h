#ifndef DW4_SCENEGRAPH_IGNONREFCOUNTEDNODELIST_H
#define DW4_SCENEGRAPH_IGNONREFCOUNTEDNODELIST_H

#include "dw4/core/igTNonRefCountedObjectList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igNonRefCountedNodeList : public Core::igTNonRefCountedObjectList<igNode> {
public:
    IG_OBJECT_DEFINE(igNonRefCountedNodeList)
};
}
}

#endif
