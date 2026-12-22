#ifndef DW4_MATHS_IGMATH_H
#define DW4_MATHS_IGMATH_H

#include <math.h>
#include "dw4/support/gap_classes.h"

/* The maths library's enums, function types and float helpers (alchemy-kit_202309 igMath/igMath.h). */

namespace Gap {
namespace Math {
/* The channels of a transform key, as a mask. */
enum IG_MATH_TRANSFORM {
    IG_MATH_TRANSFORM_TRANSLATION = 1,
    IG_MATH_TRANSFORM_QUATERNION_ROTATION = 2,
    IG_MATH_TRANSFORM_EULER_ROTATION = 4,
    IG_MATH_TRANSFORM_SCALE = 8
};

enum IG_MATH_INTERPOLATION {
    IG_MATH_INTERPOLATION_NONE,
    IG_MATH_INTERPOLATION_LINEAR,
    IG_MATH_INTERPOLATION_BEZIER,
    IG_MATH_INTERPOLATION_SLERP
};

enum IG_MATH_CONTAINMENT_RESULTS {
    IG_MATH_CONTAINMENT_RESULTS_NONE,
    IG_MATH_CONTAINMENT_RESULTS_PARTIAL,
    IG_MATH_CONTAINMENT_RESULTS_ALL
};

/* An octant by the signs of its x, y and z. */
enum IG_MATH_SPATIAL_REGION {
    IG_MATH_SPATIAL_REGION_XP_YP_ZP,
    IG_MATH_SPATIAL_REGION_XP_YP_ZN,
    IG_MATH_SPATIAL_REGION_XP_YN_ZP,
    IG_MATH_SPATIAL_REGION_XP_YN_ZN,
    IG_MATH_SPATIAL_REGION_XN_YP_ZP,
    IG_MATH_SPATIAL_REGION_XN_YP_ZN,
    IG_MATH_SPATIAL_REGION_XN_YN_ZP,
    IG_MATH_SPATIAL_REGION_XN_YN_ZN
};

/* The formats of a packed colour: its bytes in the order they are in memory. */
enum IG_MATH_COLORSPACE_FORMAT {
    IG_MATH_COLORSPACE_FORMAT_ABGR,
    IG_MATH_COLORSPACE_FORMAT_RGBA,
    IG_MATH_COLORSPACE_FORMAT_ARGB,
    IG_MATH_COLORSPACE_FORMAT_BGR,
    IG_MATH_COLORSPACE_FORMAT_RGB,
    IG_MATH_COLORSPACE_FORMAT_HSV,
    IG_MATH_COLORSPACE_FORMAT_BGRA
};
}
}

/* The other libraries and the game write the names bare. */
namespace Gap {
using namespace Math;
}
using namespace Gap::Math;

class igVec3f;
class igVec4f;
struct igMatrix44f;
namespace Gap {
namespace Math {
class igRay;
class igVolume;
}
}

/* The functions igVolume dispatches to by the classes of its operands, the elements of the function lists. */
typedef bool (igIntersectionFunction)(const igVolume *object1, const igVolume *object2);
typedef void (igExtendByFunction)(igVolume *extended, const igVolume *extender);
typedef IG_MATH_CONTAINMENT_RESULTS (igContainsFunction)(const igVolume *container,
                                                         const igVolume *contained);
typedef bool (igRayIntersectionFunction)(const igVolume *volume, const igRay *ray);
typedef void (igExtendByRayFunction)(igVolume *extended, const igRay *extender);
typedef IG_MATH_CONTAINMENT_RESULTS (igContainsRayFunction)(const igVolume *container,
                                                            const igRay *contained);
typedef void (igExtendByVecFunction)(igVolume *extended, const igVec3f &extender);
typedef IG_MATH_CONTAINMENT_RESULTS (igContainsVecFunction)(const igVolume *container,
                                                            const igVec3f &contained);
typedef void (igTransformFunction)(igVolume *volume, const igMatrix44f &matrix);
typedef void (igEmptyFunction)(igVolume *volume);
typedef bool (igIsEmptyFunction)(const igVolume *volume);
typedef void (igGetCenterFunction)(const igVolume *volume, igVec3f &center);

/* Skins vectorCount points through the bone matrices by weightCount weights and bone indices each; outVectors steps
 * by outStride bytes. */
typedef void (*igVectorBlendingFunctionPtr)(const igVec4f *inVectors, const unsigned int vectorCount,
                                            const float *weights, const unsigned char *indices,
                                            const unsigned int weightCount, const igMatrix44f *matrices,
                                            igVec3f *outVectors, unsigned int outStride);
/* Morphs vectorCount points by targetCount targets, each scaled by its coefficient; outVectors steps by outStride
 * bytes. */
typedef void (*igVectorMorphingFunctionPtr)(const igVec3f *inVectors, const igVec3f **targets, const float *coeff,
                                            const unsigned int vectorCount, const unsigned int targetCount,
                                            igVec3f *outVectors, unsigned int outStride);

typedef igIntersectionFunction *igIntersectionFunctionPtr;
typedef igExtendByFunction *igExtendByFunctionPtr;
typedef igContainsFunction *igContainsFunctionPtr;
typedef igRayIntersectionFunction *igRayIntersectionFunctionPtr;
typedef igExtendByRayFunction *igExtendByRayFunctionPtr;
typedef igContainsRayFunction *igContainsRayFunctionPtr;
typedef igExtendByVecFunction *igExtendByVecFunctionPtr;
typedef igContainsVecFunction *igContainsVecFunctionPtr;
typedef igTransformFunction *igTransformFunctionPtr;
typedef igEmptyFunction *igEmptyFunctionPtr;
typedef igIsEmptyFunction *igIsEmptyFunctionPtr;
typedef igGetCenterFunction *igGetCenterFunctionPtr;

/* The largest float, and the difference below which two floats count as equal. */
#define IGMAXFLOAT 3.402823466e+38f
#define IGMINVALUE 5e-7f

/* Pi (the kit's igMath.h). */
#define IGPI (3.1415926535897932)
#define IGPIf (3.141592654f)
#define IG_DEGREES_PER_RADIAN 57.295779513f

#define IGMIN(a, b) ((a) < (b) ? (a) : (b))
#define IGMAX(a, b) ((a) > (b) ? (a) : (b))

/* A single-precision float and its fields. */
union igIeeeFloat {
    float value;
    struct {
        unsigned int mantissa : 23;
        unsigned int exponent : 8;
        unsigned int sign : 1;
    } number;
};

static inline bool igIsNegativef(float value) { return ((igIeeeFloat &)value).number.sign != 0; }
static inline bool igIsPositivef(float value) { return !igIsNegativef(value); }

/* The kit's igMath/igMath.h defines it where the C library's header does not. */
#ifndef FLT_MAX
#define FLT_MAX (3.40282347e+38F)
#endif
/* The smallest normal float. */
#ifndef FLT_MIN
#define FLT_MIN (1.17549435e-38F)
#endif

/* The absolute value, by clearing the sign bit. */
static inline float igAbsf(float value) {
    ((igIeeeFloat &)value).number.sign = 0;
    return value;
}

static inline float igAsinf(float a) { return asinf(IGMIN(IGMAX(a, -1.0f), 1.0f)); }
static inline float igDegreesToRadiansf(float angle) { return 0.017453293f * angle; }
static inline float igRadiansToDegreesf(float angle) { return IG_DEGREES_PER_RADIAN * angle; }
static inline float degToRad(const float degrees) { return 0.017453293f * degrees; }

extern "C" {
/* Parses elementCount numbers, optionally bracketed, from `string` into `array`, each elementSize bytes wide and read
 * as floats when isFloat is set; returns the characters consumed, 0 on failure. */
int igConvertStringToArray(const char *string, void *array, int elementCount, int elementSize, int isFloat);
}

#endif
