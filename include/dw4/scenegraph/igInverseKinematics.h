#ifndef DW4_IGINVERSEKINEMATICS_H
#define DW4_IGINVERSEKINEMATICS_H

#include "dw4/support/reflected.h"

namespace Gap {
namespace Sg {
class igJoint;

/* The inverse kinematics classes of Alchemy's scene graph. The game registers none of them and no kit header has
 * them; the members are the ones the scene graph's traversals read. */
class igInverseKinematicsHandle : public Gap::Sg::igTransform {
public:
    int _reserved108[2];
    igSmartPointer<igNodeList> _joints;                                                    /* +116 the chain, from its root */
};

/* A node that bends the chains its handles hold. */
class igInverseKinematicsSolver : public Gap::Sg::igNode {
public:
    igSmartPointer<igNodeList> _handles;                                                   /* +28 */
    virtual void solve();                                                                  /* slot 33 */
};
}
}

extern "C" Gap::Sg::igJoint *igInverseKinematicsHandle_GetJoint(Gap::Sg::igInverseKinematicsHandle *handle, int index);

#endif
