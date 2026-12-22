#ifndef DW4_SCENEGRAPH_IGANIMATIONDATABASE_H
#define DW4_SCENEGRAPH_IGANIMATIONDATABASE_H

#include "dw4/core/igInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igAnimationCombinerList.h"
#include "dw4/scenegraph/igAnimationList.h"
#include "dw4/scenegraph/igAppearanceList.h"
#include "dw4/scenegraph/igSkeletonList.h"
#include "dw4/scenegraph/igSkinList.h"

namespace Gap {
namespace Sg {
/* The figures of a file in parts: skeletons, animations, skins, appearances and combiners. 40 bytes. */
class igAnimationDatabase : public igInfo {
public:
    igSmartPointer<igSkeletonList> _skeletonList;  /* +20 */
    igSmartPointer<igAnimationList> _animationList; /* +24 */
    igSmartPointer<igSkinList> _skinList;          /* +28 */
    igSmartPointer<igAppearanceList> _appearanceList; /* +32 */
    igSmartPointer<igAnimationCombinerList> _combinerList; /* +36 */
    IG_OBJECT_DEFINE(igAnimationDatabase)
private:
    static igMetaField *k_skeletonList;
public:
    static igMetaField *k_animationList;
    static igMetaField *k_skinList;
    static igMetaField *k_appearanceList;
    static igMetaField *k_combinerList;
    inline void setSkeletonList(igSkeletonList *skeletonListParam) { _skeletonList = skeletonListParam; }
    inline igSkeletonList *getSkeletonList() const { return _skeletonList; }
    inline void setAnimationList(igAnimationList *animationListParam) { _animationList = animationListParam; }
    inline igAnimationList *getAnimationList() const { return _animationList; }
    inline void setSkinList(igSkinList *skinListParam) { _skinList = skinListParam; }
    inline igSkinList *getSkinList() const { return _skinList; }
    inline void setAppearanceList(igAppearanceList *appearanceListParam) { _appearanceList = appearanceListParam; }
    inline igAppearanceList *getAppearanceList() const { return _appearanceList; }
    inline void setCombinerList(igAnimationCombinerList *combinerListParam) { _combinerList = combinerListParam; }
    inline igAnimationCombinerList *getCombinerList() const { return _combinerList; }
    virtual bool attemptResolve(igDirectory *parentDir, void *ref);
    virtual void *resolve(const char *key);
private:
    bool resolveInList(igObjectList *list, igDirectory *file, igObject *object); /* our name */
};
}
}

#endif
