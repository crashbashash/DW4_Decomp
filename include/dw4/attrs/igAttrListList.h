#ifndef DW4_ATTRS_IGATTRLISTLIST_H
#define DW4_ATTRS_IGATTRLISTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/attrs/igAttrList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Attrs {
/* 20 bytes */
class igAttrListList : public Core::igTObjectList<igAttrList> {
public:
    IG_OBJECT_DEFINE(igAttrListList)
};
}
}

#endif
