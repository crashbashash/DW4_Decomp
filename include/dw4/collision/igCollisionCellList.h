#ifndef DW4_COLLISION_IGCOLLISIONCELLLIST_H
#define DW4_COLLISION_IGCOLLISIONCELLLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/collision/igCollisionCell.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Collision {
/* 20 bytes */
class igCollisionCellList : public Core::igTObjectList<igCollisionCell> {
public:
    IG_OBJECT_DEFINE(igCollisionCellList)
};
}
}

#endif
