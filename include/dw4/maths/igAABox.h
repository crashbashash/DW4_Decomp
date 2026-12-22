#ifndef DW4_MATHS_IGAABOX_H
#define DW4_MATHS_IGAABOX_H

#include "dw4/maths/igVolume.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMath.h"
#include "dw4/maths/igVec3f.h"

struct igMatrix44f;

namespace Gap {
namespace Math {
/* A box along the axes, by its lowest and its highest corner. 32 bytes. */
class igAABox : public igVolume {
public:
    igVec3f _min;                                  /* +8 */
    igVec3f _max;                                  /* +20 */
    IG_OBJECT_DEFINE(igAABox)
private:
    static igMetaField *k_min;
    static igMetaField *k_max;
public:
    static void userRegister();
private:
    static void arkRegisterUser();
public:
    void getCorners(igVec3f *corners) const;
    void getCorner(IG_MATH_SPATIAL_REGION which, igVec3f &corner) const;
    inline void empty() { _min[0] = _min[1] = _min[2] = IGMAXFLOAT; _max[0] = _max[1] = _max[2] = -IGMAXFLOAT; }
    inline bool isEmpty() const { return _min[0] > _max[0]; }
    inline void getCenter(igVec3f &center) const { center.combine(0.5f, _min, 0.5f, _max); }
    void transform(const igMatrix44f &matrix);
    static bool igAABoxIntersectAABox(const igVolume *aaBoxVol1, const igVolume *aaBoxVol2);
    static bool igAABoxIntersectPlane(const igVolume *aaBoxVol, const igVolume *planeVol);
    static bool igAABoxIntersectSphere(const igVolume *aaBoxVol, const igVolume *sphereVol);
    static bool igAABoxIntersectRay(const igVolume *aaBoxVol, const igRay *ray);
    static IG_MATH_CONTAINMENT_RESULTS igAABoxContainsPlane(const igVolume *aaBoxVol, const igVolume *planeVol);
    static IG_MATH_CONTAINMENT_RESULTS igAABoxContainsAABox(const igVolume *aaBoxVol1, const igVolume *aaBoxVol2);
    static IG_MATH_CONTAINMENT_RESULTS igAABoxContainsSphere(const igVolume *aaBoxVol, const igVolume *sphereVol);
    static IG_MATH_CONTAINMENT_RESULTS igAABoxContainsRay(const igVolume *aaBoxVol, const igRay *ray);
    static IG_MATH_CONTAINMENT_RESULTS igAABoxContainsVec(const igVolume *aaBoxVol, const igVec3f &point);
    static void igAABoxExtendByRay(igVolume *aaBoxVol, const igRay *ray);
    static void igAABoxExtendByAABox(igVolume *aaBoxVol1, const igVolume *aaBoxVol2);
    static void igAABoxExtendBySphere(igVolume *aaBoxVol, const igVolume *sphereVol);
    static void igAABoxExtendByVec(igVolume *aaBoxVol, const igVec3f &point);
    static void igAABoxTransform(igVolume *aaBoxVol, const igMatrix44f &matrix);
    static void igAABoxEmpty(igVolume *aaBoxVol);
    static bool igAABoxIsEmpty(const igVolume *aaBoxVol);
    static void igAABoxGetCenter(const igVolume *aaBoxVol, igVec3f &center);
};
}
}

#endif
