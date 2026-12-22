#ifndef DW4_ATTRS_IGGEOMETRYATTRLIST_H
#define DW4_ATTRS_IGGEOMETRYATTRLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/attrs/igGeometryAttr.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Attrs {
/* 20 bytes */
class igGeometryAttrList : public Core::igTObjectList<igGeometryAttr> {
public:
    IG_OBJECT_DEFINE(igGeometryAttrList)
};
}
}

#endif
