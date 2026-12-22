#ifndef DW4_ATTRS_IGBLENDMATRIXPALETTEATTR_H
#define DW4_ATTRS_IGBLENDMATRIXPALETTEATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMatrix44f.h"

namespace Gap {
namespace Attrs {
/* Bone matrices for the next geometry, with the numbers of the bones they are taken from. 28 bytes. */
class igBlendMatrixPaletteAttr : public igVisualAttribute {
public:
    igMatrix44f *_matrixCache;                     /* +12 */
    int *_matrixIndices;                           /* +16 */
    unsigned int _currentMatrixCount;              /* +20 */
    unsigned int _capacity;                        /* +24 */
    IG_OBJECT_DEFINE(igBlendMatrixPaletteAttr)
protected:
    static igMetaField *k_matrixCache;
    static igMetaField *k_matrixIndices;
    static igMetaField *k_currentMatrixCount;
    static igMetaField *k_capacity;
public:
    inline unsigned int getCurrentMatrixCount() const { return _currentMatrixCount; }
    inline igMatrix44f *getMatrixArray() const { return (igMatrix44f *)_matrixCache; }
    inline unsigned int getCapacity() const { return _capacity; }
    inline virtual void postFileRead() { if (_capacity == 0) _capacity = _currentMatrixCount; }
    virtual void apply(igVisualContext *vc);
    virtual void synchronizeDefault(igVisualContext *vc);
};
}
}

#endif
