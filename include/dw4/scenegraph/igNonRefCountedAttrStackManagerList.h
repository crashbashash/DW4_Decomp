#ifndef DW4_SCENEGRAPH_IGNONREFCOUNTEDATTRSTACKMANAGERLIST_H
#define DW4_SCENEGRAPH_IGNONREFCOUNTEDATTRSTACKMANAGERLIST_H

#include "dw4/core/igTNonRefCountedObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igAttrStackManager.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igNonRefCountedAttrStackManagerList : public Core::igTNonRefCountedObjectList<igAttrStackManager> {
public:
    IG_OBJECT_DEFINE(igNonRefCountedAttrStackManagerList)
};
}
}

#endif
