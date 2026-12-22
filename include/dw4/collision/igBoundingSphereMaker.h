#ifndef DW4_COLLISION_IGBOUNDINGSPHEREMAKER_H
#define DW4_COLLISION_IGBOUNDINGSPHEREMAKER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igSphere.h"

namespace Gap {
namespace Collision {
/* Computes a sphere around geometry. 12 bytes. */
class igBoundingSphereMaker : public igObject {
public:
    igSmartPointer<igSphere> _sphere;              /* +8 */
    IG_OBJECT_DEFINE(igBoundingSphereMaker)
private:
    static igMetaField *k_sphere;
public:
    igSmartPointer<igSphere> createBoundingSphere(igGeometry *geometry);
    igSmartPointer<igSphere> createBoundingSphere(igNode *root);
private:
    void transformBound(igTransform *transform);
public:
    void extendBound(igNode *node);
};
}
}

#endif
