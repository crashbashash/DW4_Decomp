#ifndef DW4_ATTRS_IGLIGHTSTATEATTRLIST_H
#define DW4_ATTRS_IGLIGHTSTATEATTRLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/attrs/igLightStateAttr.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Attrs {
/* 20 bytes */
class igLightStateAttrList : public Core::igTObjectList<igLightStateAttr> {
public:
    IG_OBJECT_DEFINE(igLightStateAttrList)
};
}
}

#endif
