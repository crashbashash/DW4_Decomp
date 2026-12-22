#ifndef DW4_IGJOINT_H
#define DW4_IGJOINT_H

#include "dw4/support/reflected.h"

namespace Gap {
namespace Sg {

/* The kit's joint (alchemy-kit_202309 igSg/igJoint.h): a transform with the inverse of its original one and the
 * matrix object that blends the vertices it moves. DW4 does not register the class. */
class igJoint : public Gap::Sg::igTransform {
public:
    igMatrix44f _inverseOriginalTransform;                                                 /* +108 */
    igSmartPointer<igMatrixObject> _blendingMatrix;                                        /* +172 */
    void traverseJoint(igCommonTraversal *traversal, const igMatrix44f &combinedTransform, long long time);
};
}
}

#endif
