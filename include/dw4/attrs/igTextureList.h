#ifndef DW4_ATTRS_IGTEXTURELIST_H
#define DW4_ATTRS_IGTEXTURELIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/attrs/igTextureAttr.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Attrs {
/* 20 bytes */
class igTextureList : public Core::igTObjectList<igTextureAttr> {
public:
    IG_OBJECT_DEFINE(igTextureList)
};
}
}

#endif
