#ifndef DW4_SCENEGRAPH_IGNODELISTLIST_H
#define DW4_SCENEGRAPH_IGNODELISTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igNodeList.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igNodeListList : public Core::igTObjectList<igNodeList> {
public:
    IG_OBJECT_DEFINE(igNodeListList)
};
}
}

#endif
