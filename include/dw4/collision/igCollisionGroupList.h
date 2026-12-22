#ifndef DW4_COLLISION_IGCOLLISIONGROUPLIST_H
#define DW4_COLLISION_IGCOLLISIONGROUPLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/collision/igCollisionGroup.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Collision {
/* 20 bytes */
class igCollisionGroupList : public Core::igTObjectList<igCollisionGroup> {
public:
    IG_OBJECT_DEFINE(igCollisionGroupList)
};
}
}

#endif
