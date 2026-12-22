#ifndef DW4_SCENEGRAPH_IGSKELETON_H
#define DW4_SCENEGRAPH_IGSKELETON_H

#include "dw4/scenegraph/igAnimationHierarchy.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igSkeletonBoneInfoList.h"

struct igMatrix44f;

namespace Gap {
namespace Sg {
/* The bones of a figure by name, each with its parent, its place and the inverse of its joint matrix. 28 bytes. */
class igSkeleton : public igAnimationHierarchy {
public:
    igSmartPointer<igSkeletonBoneInfoList> _boneInfoList; /* +16 */
    igMatrix44f *_invJointArray;                   /* +20 */
    int _jointCount;                               /* +24 */
    IG_OBJECT_DEFINE(igSkeleton)
protected:
    static igMetaField *k_boneInfoList;
public:
    static igMetaField *k_invJointArray;
    static igMetaField *k_jointCount;
    inline void setBoneInfoList(igSkeletonBoneInfoList *boneInfoListParam) { _boneInfoList = boneInfoListParam; }
    inline igSkeletonBoneInfoList *getBoneInfoList() const { return _boneInfoList; }
    inline igMatrix44f *getInvJointArray() const { return _invJointArray; }
    inline void setJointCount(int jointCountParam) { _jointCount = jointCountParam; }
    virtual void update(igCommonTraversal *traversal, igActor *actor, const igMatrix44f *animResultArray, igMatrix44f *boneMatrixResultArray, igMatrix44f *blendMatrixResultArray, igAnimationModifierList *modifierList);
    virtual int getBoneCount() const;
    inline virtual int getJointCount() const { return _jointCount; }
    inline virtual const char *getBoneName(int index) const { return _boneInfoList->get(index)->getName(); }
    virtual int findBoneIndex(const char *boneName) const;
    inline virtual int getParent(int childIndex) const { return _boneInfoList->get(childIndex)->_parentIdx; }
    virtual int getChild(int parentIndex, int &startIndex) const;
    virtual int getChildCount(int boneIndex) const;
    virtual int getSpecifiedChild(int boneIndex, int number) const;
};
}
}

#endif
