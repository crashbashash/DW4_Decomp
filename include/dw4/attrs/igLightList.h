#ifndef DW4_ATTRS_IGLIGHTLIST_H
#define DW4_ATTRS_IGLIGHTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/attrs/igLightAttr.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Attrs {
/* 20 bytes */
class igLightList : public Core::igTObjectList<igLightAttr> {
public:
    IG_OBJECT_DEFINE(igLightList)
};
}
}

#endif
