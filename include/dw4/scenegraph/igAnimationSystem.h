#ifndef DW4_SCENEGRAPH_IGANIMATIONSYSTEM_H
#define DW4_SCENEGRAPH_IGANIMATIONSYSTEM_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igAnimationHierarchy.h"

struct igMatrix44f;

namespace Gap {
namespace Sg {
/* Gives a figure its bone matrices. 16 bytes. */
class igAnimationSystem : public igNamedObject {
public:
    igSmartPointer<igAnimationHierarchy> _animHierarchy; /* +12 */
    IG_ABSTRACT_OBJECT_DEFINE(igAnimationSystem)
protected:
    static igMetaField *k_animHierarchy;
public:
    inline virtual bool configured() const { return _animHierarchy != 0; }
    virtual igMatrix44f *update(igTraversal *traversal, igActor *actor) = 0;
    inline int getBoneCount() { return _animHierarchy->getBoneCount(); }
    inline int getJointCount() { return _animHierarchy->getJointCount(); }
    virtual bool getHierarchyUpdated() const = 0;
    virtual void setHierarchyUpdated(bool flag) = 0;
    virtual igMatrix44f *getBoneMatrixArray() = 0;
    virtual igMatrix44f *getBoneMatrix(unsigned int index) = 0;
    virtual igMatrix44f *getBlendMatrixArray() = 0;
    virtual igMatrix44f *getBlendMatrix(unsigned int index) = 0;
};
}
}

#endif
