#ifndef DW4_SCENEGRAPH_IGGEOMETRYLIST_H
#define DW4_SCENEGRAPH_IGGEOMETRYLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igGeometry.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igGeometryList : public Core::igTObjectList<igGeometry> {
public:
    IG_OBJECT_DEFINE(igGeometryList)
};
}
}

#endif
