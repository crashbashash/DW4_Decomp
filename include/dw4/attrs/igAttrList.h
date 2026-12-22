#ifndef DW4_ATTRS_IGATTRLIST_H
#define DW4_ATTRS_IGATTRLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/attrs/igAttr.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Attrs {
/* 20 bytes */
class igAttrList : public Core::igTObjectList<igAttr> {
public:
    IG_OBJECT_DEFINE(igAttrList)
};
}
}

#endif
