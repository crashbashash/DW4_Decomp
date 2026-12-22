#ifndef DW4_MATHS_IGINTERSECT_H
#define DW4_MATHS_IGINTERSECT_H

#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Math {
class igRay;

/* Ray tests against geometry (alchemy-kit_202309 igMath/igIntersect.h). */
class igIntersect {
public:
    /* The ray against the triangle v0, v1, v2, counting the faces `sides` (an igRay::ISET_SIDES) names: the distance
     * to the hit, whose point and unit normal are written, or a negative number for a miss. */
    static float intersectRay(const igRay *ray, const igVec3f &v0, const igVec3f &v1, const igVec3f &v2, igVec3f &pt,
                              igVec3f &norm, unsigned int sides);
};
}
}

#endif
