#ifndef DW4_SCENEGRAPH_IGSKINLIST_H
#define DW4_SCENEGRAPH_IGSKINLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igSkin.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igSkinList : public Core::igTObjectList<igSkin> {
public:
    IG_OBJECT_DEFINE(igSkinList)
};
}
}

#endif
