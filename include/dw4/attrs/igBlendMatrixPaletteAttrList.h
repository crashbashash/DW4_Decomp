#ifndef DW4_ATTRS_IGBLENDMATRIXPALETTEATTRLIST_H
#define DW4_ATTRS_IGBLENDMATRIXPALETTEATTRLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/attrs/igBlendMatrixPaletteAttr.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Attrs {
/* 20 bytes */
class igBlendMatrixPaletteAttrList : public Core::igTObjectList<igBlendMatrixPaletteAttr> {
public:
    IG_OBJECT_DEFINE(igBlendMatrixPaletteAttrList)
};
}
}

#endif
