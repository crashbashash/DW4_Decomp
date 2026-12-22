#ifndef DW4_ATTRS_IGMODELVIEWMATRIXATTRLIST_H
#define DW4_ATTRS_IGMODELVIEWMATRIXATTRLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/attrs/igModelViewMatrixAttr.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Attrs {
/* 20 bytes */
class igModelViewMatrixAttrList : public Core::igTObjectList<igModelViewMatrixAttr> {
public:
    IG_OBJECT_DEFINE(igModelViewMatrixAttrList)
};
}
}

#endif
