#ifndef DW4_SCENEGRAPH_IGGRAPHPATHLIST_H
#define DW4_SCENEGRAPH_IGGRAPHPATHLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igGraphPath.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igGraphPathList : public Core::igTObjectList<igGraphPath> {
public:
    IG_OBJECT_DEFINE(igGraphPathList)
};
}
}

#endif
