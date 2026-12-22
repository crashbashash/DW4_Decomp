#ifndef DW4_MATHS_IGPLANE_H
#define DW4_MATHS_IGPLANE_H

#include "dw4/maths/igVolume.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMath.h"
#include "dw4/maths/igVec3f.h"

struct igMatrix44f;

namespace Gap {
namespace Math {
/* A plane, by its normal and its offset along it. 28 bytes. */
class igPlane : public igVolume {
public:
    igVec3f _norm;                                 /* +8 */
    float _offset;                                 /* +20 */
    IG_MATH_SPATIAL_REGION _octant;                /* +24 */
    IG_OBJECT_DEFINE(igPlane)
private:
    static igMetaField *k_norm;
    static igMetaField *k_offset;
    static igMetaField *k_octant;
public:
    static void userRegister();
private:
    static void arkRegisterUser();
public:
    inline IG_MATH_SPATIAL_REGION getNegativeOctant() const { return (IG_MATH_SPATIAL_REGION)(~(unsigned int)_octant & 7); }
    void transform(const igMatrix44f &matrix);
    static bool igPlaneIntersectAABox(const igVolume *planeVol, const igVolume *aaBoxVol);
    static bool igPlaneIntersectSphere(const igVolume *planeVol, const igVolume *sphereVol);
    static bool igPlaneIntersectPlane(const igVolume *planeVol1, const igVolume *planeVol2);
    static bool igPlaneIntersectRay(const igVolume *planeVol, const igRay *ray);
    static IG_MATH_CONTAINMENT_RESULTS igPlaneContainsPlane(const igVolume *planeVol1, const igVolume *planeVol2);
    static IG_MATH_CONTAINMENT_RESULTS igPlaneContainsAABox(const igVolume *planeVol, const igVolume *aaBoxVol);
    static IG_MATH_CONTAINMENT_RESULTS igPlaneContainsSphere(const igVolume *planeVol, const igVolume *sphereVol);
    static IG_MATH_CONTAINMENT_RESULTS igPlaneContainsRay(const igVolume *planeVol, const igRay *ray);
    static IG_MATH_CONTAINMENT_RESULTS igPlaneContainsVec(const igVolume *planeVol, const igVec3f &point);
    static void igPlaneExtendByAnyVolume(igVolume *planeVol, const igVolume *anything);
    static void igPlaneExtendByAABox(igVolume *planeVol, const igVolume *aaBoxVol);
    static void igPlaneExtendBySphere(igVolume *planeVol, const igVolume *sphereVol);
    static void igPlaneExtendByRay(igVolume *planeVol, const igRay *ray);
    static void igPlaneExtendByVec(igVolume *planeVol, const igVec3f &point);
    static void igPlaneTransform(igVolume *planeVol, const igMatrix44f &matrix);
    static void igPlaneEmpty(igVolume *planeVol);
    static bool igPlaneIsEmpty(const igVolume *planeVol);
    static void igPlaneGetCenter(const igVolume *planeVol, igVec3f &c);
};
}
}

#endif
