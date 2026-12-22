#ifndef DW4_COLLISION_IGCOLLISIONGROUP_H
#define DW4_COLLISION_IGCOLLISIONGROUP_H

#include "dw4/scenegraph/igGroup.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/scenegraph/igTransform.h"

namespace Gap {
namespace Collision {
/* Something that can collide: a sphere around part of the scene, and where it was before. 96 bytes. */
class igCollisionGroup : public igGroup {
public:
    igSmartPointer<igTransform> _transform;        /* +32 */
    igVec3f _position;                             /* +36 */
    igVec3f _lastPosition;                         /* +48 */
    igVec3f _collisionPosition;                    /* +60 */
    igVec3f _direction;                            /* +72 */
    float _radius;                                 /* +84 */
    float _time;                                   /* +88 */
    int _collisionCells;                           /* +92 */
    IG_OBJECT_DEFINE(igCollisionGroup)
private:
    static igMetaField *k_transform;
public:
    static igMetaField *k_position;
    static igMetaField *k_lastPosition;
    static igMetaField *k_collisionPosition;
    static igMetaField *k_direction;
    static igMetaField *k_radius;
    static igMetaField *k_time;
    static igMetaField *k_collisionCells;
    void resetPositions();
};
}
}

#endif
