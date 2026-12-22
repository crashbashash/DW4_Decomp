#ifndef DW4_COLLISION_IGCOLLISIONGRIDHELPER_H
#define DW4_COLLISION_IGCOLLISIONGRIDHELPER_H

#include "dw4/core/igObject.h"
#include "dw4/collision/igCollisionGrid.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Collision {
/* 16 bytes */
class igCollisionGridHelper : public igObject {
public:
    igSmartPointer<igCollisionGrid> _grid;         /* +8 */
    igSmartPointer<igMetaObject> _staticGroupType; /* +12 */
    IG_OBJECT_DEFINE(igCollisionGridHelper)
private:
    static igMetaField *k_grid;
public:
    static igMetaField *k_staticGroupType;
};
}
}

#endif
