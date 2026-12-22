#ifndef DW4_SCENEGRAPH_IGANIMATIONHIERARCHY_H
#define DW4_SCENEGRAPH_IGANIMATIONHIERARCHY_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

class igVec3f;
struct igMatrix44f;

namespace Gap {
namespace Sg {
/* The bones of a figure and which hangs on which. 16 bytes. */
class igAnimationHierarchy : public igNamedObject {
public:
    igVec3f *_boneTranslationArray;                /* +12 */
    IG_ABSTRACT_OBJECT_DEFINE(igAnimationHierarchy)
protected:
    static igMetaField *k_boneTranslationArray;
public:
    virtual void update(igCommonTraversal *traversal, igActor *actor, const igMatrix44f *animResultArray, igMatrix44f *boneMatrixResultArray, igMatrix44f *blendMatrixResultArray, igAnimationModifierList *modifierList) = 0;
    virtual int getBoneCount() const = 0;
    virtual int getJointCount() const = 0;
    virtual const char *getBoneName(int index) const = 0;
    virtual int findBoneIndex(const char *boneName) const = 0;
    virtual int getParent(int childIndex) const = 0;
    virtual int getChild(int parentIndex, int &startIndex) const = 0;
    virtual int getChildCount(int boneIndex) const = 0;
    virtual int getSpecifiedChild(int boneIndex, int number) const = 0;
};
}
}

#endif
