#ifndef DW4_COLLISION_IGCOLLISIONCELL_H
#define DW4_COLLISION_IGCOLLISIONCELL_H

#include "dw4/core/igObject.h"
#include "dw4/collision/igCollisionGroupList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igAABox.h"

namespace Gap {
namespace Collision {
/* One cell of the collision grid, with the groups in it. 32 bytes. */
class igCollisionCell : public igObject {
public:
    igSmartPointer<igCollisionGroupList> _objects; /* +8 */
    igCollisionGrid *_grid;                        /* +12 */
    igSmartPointer<igAABox> _box;                  /* +16 */
    int _staticCount;                              /* +20 */
    int _priority;                                 /* +24 */
    bool _active;                                  /* +28 */
    char _pad29[3];
    IG_OBJECT_DEFINE(igCollisionCell)
private:
    static igMetaField *k_objects;
public:
    static igMetaField *k_grid;
    static igMetaField *k_box;
    static igMetaField *k_staticCount;
    static igMetaField *k_priority;
    static igMetaField *k_active;
    void addStaticGroup(igCollisionGroup *group);
};
}
}

#endif
