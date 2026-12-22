#ifndef DW4_SCENEGRAPH_IGINVERSEKINEMATICS_H
#define DW4_SCENEGRAPH_IGINVERSEKINEMATICS_H

#include "dw4/core/igMetaField.h"
#include "dw4/scenegraph/igTransform.h"
#include "dw4/scenegraph/igJoint.h"

namespace Gap {
namespace Sg {

/* The inverse kinematics classes of Alchemy's scene graph. The game registers none of them and no kit header has
 * them; the members are the ones the scene graph's traversals read, named as in the game's GameCube version, which registers
 * them. */
class igInverseKinematicsHandle : public igTransform {
public:
    static igMetaObject *_Meta;
    static igMetaField *k_globalTransform;
    static inline igMetaObject *getClassMeta() { return _Meta; }
    igJoint *getJoint(int index) const;
    /* the matrix the handle was last drawn with */
    inline igMatrix44f *getGlobalTransform() { return (igMatrix44f *)((char *)this + k_globalTransform->_offset); }
    igJoint *_firstJoint;
    igJoint *_endJoint;
    igSmartPointer<igNodeList> _ikChain;                                                   /* +116 the joints, from the root */
};

/* The first joint of such a chain. */
class igInverseKinematicsJoint : public igJoint {
public:
    static igMetaObject *_Meta;
    static igMetaField *k_exclusiveTransform;
    static inline igMetaObject *getClassMeta() { return _Meta; }
    /* The matrix ahead of the joint's own, where the chain starts. The GameCube version has two more matrices in the class,
     * _initialMatrix and _ikSolution; this is the one that leaves the joint itself out. */
    inline igMatrix44f *getExclusiveTransform() { return (igMatrix44f *)((char *)this + k_exclusiveTransform->_offset); }
};

/* A node that bends the chains its handles hold. */
class igInverseKinematicsSolver : public igNode {
public:
    static igMetaObject *_Meta;
    static inline igMetaObject *getClassMeta() { return _Meta; }
    igSmartPointer<igNodeList> _ikHandles;                                                 /* +28 */
    virtual void solve();                                                                  /* slot 33 */
};
}
}

#endif
