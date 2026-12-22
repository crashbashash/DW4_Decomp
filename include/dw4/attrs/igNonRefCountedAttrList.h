#ifndef DW4_ATTRS_IGNONREFCOUNTEDATTRLIST_H
#define DW4_ATTRS_IGNONREFCOUNTEDATTRLIST_H

#include "dw4/core/igTNonRefCountedObjectList.h"
#include "dw4/attrs/igAttr.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Attrs {
/* 20 bytes */
class igNonRefCountedAttrList : public Core::igTNonRefCountedObjectList<igAttr> {
public:
    IG_OBJECT_DEFINE(igNonRefCountedAttrList)
};
}
}

#endif
