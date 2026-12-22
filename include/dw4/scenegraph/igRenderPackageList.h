#ifndef DW4_SCENEGRAPH_IGRENDERPACKAGELIST_H
#define DW4_SCENEGRAPH_IGRENDERPACKAGELIST_H

#include "dw4/core/igTNonRefCountedObjectList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igRenderPackageList : public Core::igTNonRefCountedObjectList<igRenderPackage> {
public:
    IG_OBJECT_DEFINE(igRenderPackageList)
};
}
}

#endif
