#ifndef DW4_MATHS_IGSPHERE_H
#define DW4_MATHS_IGSPHERE_H

#include "dw4/maths/igVolume.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMath.h"
#include "dw4/maths/igVec3f.h"

struct igMatrix44f;

namespace Gap {
namespace Math {
/* 24 bytes */
class igSphere : public igVolume {
public:
    igVec3f _center;                               /* +8 */
    float _radius;                                 /* +20 */
    IG_OBJECT_DEFINE(igSphere)
private:
    static igMetaField *k_center;
    static igMetaField *k_radius;
public:
    inline bool isEmpty() const { return _radius < 0.0f; }
    static void userRegister();
private:
    static void arkRegisterUser();
public:
    void transform(const igMatrix44f &matrix);
    static bool igSphereIntersectAABox(const igVolume *sphereVol, const igVolume *aaBoxVol);
    static bool igSphereIntersectPlane(const igVolume *sphereVol, const igVolume *planeVol);
    static bool igSphereIntersectSphere(const igVolume *sphereVol1, const igVolume *sphereVol2);
    static bool igSphereIntersectRay(const igVolume *sphereVol, const igRay *ray);
    static IG_MATH_CONTAINMENT_RESULTS igSphereContainsPlane(const igVolume *sphereVol, const igVolume *planeVol);
    static IG_MATH_CONTAINMENT_RESULTS igSphereContainsAABox(const igVolume *sphereVol, const igVolume *aaBoxVol);
    static IG_MATH_CONTAINMENT_RESULTS igSphereContainsSphere(const igVolume *sphereVol1, const igVolume *sphereVol2);
    static IG_MATH_CONTAINMENT_RESULTS igSphereContainsRay(const igVolume *sphereVol, const igRay *ray);
    static IG_MATH_CONTAINMENT_RESULTS igSphereContainsVec(const igVolume *sphereVol, const igVec3f &point);
    static void igSphereExtendByAABox(igVolume *sphereVol, const igVolume *aaBoxVol);
    static void igSphereExtendBySphere(igVolume *sphereVol1, const igVolume *sphereVol2);
    static void igSphereExtendByRay(igVolume *sphereVol, const igRay *ray);
    static void igSphereExtendByVec(igVolume *sphereVol, const igVec3f &point);
    static void igSphereTransform(igVolume *sphereVol, const igMatrix44f &matrix);
    static void igSphereEmpty(igVolume *sphereVol);
    static bool igSphereIsEmpty(const igVolume *sphereVol);
    static void igSphereGetCenter(const igVolume *sphereVol, igVec3f &c);
};
}
}

#endif
