#ifndef DW4_SCENEGRAPH_IGJOINT_H
#define DW4_SCENEGRAPH_IGJOINT_H

#include "dw4/datapump/igMatrixObject.h"
#include "dw4/scenegraph/igTransform.h"

namespace Gap {
namespace Sg {

/* The kit's joint (alchemy-kit_202309 igSg/igJoint.h): a transform with the inverse of its original one and the
 * matrix object that blends the vertices it moves. DW4 does not register the class. */
class igJoint : public igTransform {
public:
    igMatrix44f _inverseOriginalTransform;                                                 /* +108 */
    igSmartPointer<igMatrixObject> _blendingMatrix;                                        /* +172 */
    static igMetaObject *_Meta;
    static igMetaField *k_inverseOriginalTransform;
    static inline igMetaObject *getClassMeta() { return _Meta; }
    inline const igMatrix44f *getInverseOriginalTransform() const { return (const igMatrix44f *)((const char *)this + k_inverseOriginalTransform->_offset); }
    void traverseJoint(igCommonTraversal *traversal, const igMatrix44f &combinedTransform, long long time);
};
}
}

#endif
