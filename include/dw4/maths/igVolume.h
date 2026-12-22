#ifndef DW4_MATHS_IGVOLUME_H
#define DW4_MATHS_IGVOLUME_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igMath.h"

class igVec3f;
struct igMatrix44f;

namespace Gap {
namespace Math {
/* The base of the shapes that are tested against each other. The function for two of them is found by their classes.
 * 8 bytes. */
class igVolume : public igObject {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igVolume)
private:
    static igIntersectionFunctionList *_intersectionFunctions;
    static igExtendByFunctionList *_extendByFunctions;
    static igContainsFunctionList *_containsFunctions;
    static igRayIntersectionFunctionList *_rayIntersectionFunctions;
    static igExtendByRayFunctionList *_extendByRayFunctions;
    static igContainsRayFunctionList *_containsRayFunctions;
    static igExtendByVecFunctionList *_extendByVecFunctions;
    static igContainsVecFunctionList *_containsVecFunctions;
    static igTransformFunctionList *_transformFunctions;
    static igEmptyFunctionList *_emptyFunctions;
    static igIsEmptyFunctionList *_isEmptyFunctions;
    static igGetCenterFunctionList *_getCenterFunctions;
public:
    static igIntersectionFunction *getIntersectionFunction(igMetaObject *meta1, igMetaObject *meta2);
    static void setIntersectionFunction(igMetaObject *meta1, igMetaObject *meta2, igIntersectionFunction *func);
    static igExtendByFunction *getExtendByFunction(igMetaObject *meta1, igMetaObject *meta2);
    static void setExtendByFunction(igMetaObject *meta1, igMetaObject *meta2, igExtendByFunction *func);
    static void setContainsFunction(igMetaObject *meta1, igMetaObject *meta2, igContainsFunction *func);
    static igRayIntersectionFunction *getRayIntersectionFunction(igMetaObject *meta);
    static void setRayIntersectionFunction(igMetaObject *meta, igRayIntersectionFunction *func);
    static void setExtendByRayFunction(igMetaObject *meta, igExtendByRayFunction *func);
    static void setContainsRayFunction(igMetaObject *meta, igContainsRayFunction *func);
    static igExtendByVecFunction *getExtendByVecFunction(igMetaObject *meta);
    static void setExtendByVecFunction(igMetaObject *meta, igExtendByVecFunction *func);
    static igContainsVecFunction *getContainsVecFunction(igMetaObject *meta);
    static void setContainsVecFunction(igMetaObject *meta, igContainsVecFunction *func);
    static igTransformFunction *getTransformFunction(igMetaObject *meta);
    static void setTransformFunction(igMetaObject *meta, igTransformFunction *func);
    static void setEmptyFunction(igMetaObject *meta, igEmptyFunction *func);
    static void setIsEmptyFunction(igMetaObject *meta, igIsEmptyFunction *func);
    static igGetCenterFunction *getGetCenterFunction(igMetaObject *meta);
    static void setGetCenterFunction(igMetaObject *meta, igGetCenterFunction *func);
    static bool igVolumeIntersectVolume(const igVolume *v1, const igVolume *v2);
    static bool igVolumeIntersectRay(const igVolume *v, const igRay *ray);
    static IG_MATH_CONTAINMENT_RESULTS igVolumeContainsVolume(const igVolume *v1, const igVolume *v2);
    static IG_MATH_CONTAINMENT_RESULTS igVolumeContainsRay(const igVolume *v, const igRay *r);
    static IG_MATH_CONTAINMENT_RESULTS igVolumeContainsVec(const igVolume *v, const igVec3f &p);
    static void igVolumeExtendByVolume(igVolume *v1, const igVolume *v2);
    static void igVolumeExtendByRay(igVolume *v, const igRay *ray);
    static void igVolumeExtendByVec(igVolume *v, const igVec3f &point);
    static void igVolumeTransform(igVolume *v, const igMatrix44f &matrix);
    static void igVolumeEmpty(igVolume *v);
    static bool igVolumeIsEmpty(const igVolume *v);
    static void igVolumeGetCenter(const igVolume *v, igVec3f &c);
    static void userRegister();
    static void registerClass(igMetaObject *meta);
    static void userUnregister();
private:
    static void arkRegisterUser();
    static void arkUnregisterUser(); /* our name */
public:
    static igSmartPointer<igVolumeList> getRegisteredVolumesCopy(igMemoryPool *pool);
    void transform(const igMatrix44f &matrix);
    void getCenter(igVec3f &center) const;
    IG_MATH_CONTAINMENT_RESULTS contains(const igVec3f &point) const;
    bool intersect(const igVolume *volume) const;
    bool intersect(const igRay *ray) const;
    void extendBy(const igVolume *volume);
    void extendBy(const igVec3f &pt);
    void extendBy(const igVec3f *points, int num);
};
}
}

#endif
