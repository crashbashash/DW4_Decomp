#ifndef DW4_SCENEGRAPH_IGINVERSEKINEMATICS_H
#define DW4_SCENEGRAPH_IGINVERSEKINEMATICS_H

#include "dw4/core/igMetaField.h"
#include "dw4/scenegraph/igTransform.h"
#include "dw4/scenegraph/igJoint.h"

namespace Gap {
namespace Sg {

/* The inverse kinematics classes of Alchemy's scene graph. The game registers none of them and no kit header has
 * them; the members are the ones the scene graph's traversals read. */
class igInverseKinematicsHandle : public igTransform {
public:
    static igMetaObject *_Meta;
    static igMetaField *k_matrix;
    static inline igMetaObject *getClassMeta() { return _Meta; }
    igJoint *getJoint(int index) const;
    /* the matrix the handle was last drawn with */
    inline igMatrix44f *getDrawnMatrix() { return (igMatrix44f *)((char *)this + k_matrix->_offset); }
    int _reserved108[2];
    igSmartPointer<igNodeList> _joints;                                                    /* +116 the chain, from its root */
};

/* The first joint of such a chain. */
class igInverseKinematicsJoint : public igJoint {
public:
    static igMetaObject *_Meta;
    static igMetaField *k_matrix;
    static inline igMetaObject *getClassMeta() { return _Meta; }
    /* the matrix the chain started from */
    inline igMatrix44f *getStartMatrix() { return (igMatrix44f *)((char *)this + k_matrix->_offset); }
};

/* A node that bends the chains its handles hold. */
class igInverseKinematicsSolver : public igNode {
public:
    static igMetaObject *_Meta;
    static inline igMetaObject *getClassMeta() { return _Meta; }
    igSmartPointer<igNodeList> _handles;                                                   /* +28 */
    virtual void solve();                                                                  /* slot 33 */
};
}
}

#endif
