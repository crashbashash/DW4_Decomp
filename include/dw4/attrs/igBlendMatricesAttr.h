#ifndef DW4_ATTRS_IGBLENDMATRICESATTR_H
#define DW4_ATTRS_IGBLENDMATRICESATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMatrix44f.h"

namespace Gap {
namespace Attrs {
/* The bone matrices that the next geometry blends by. 24 bytes. */
class igBlendMatricesAttr : public igVisualAttribute {
public:
    igMatrix44f *_matrixCache;                     /* +12 */
    unsigned int _currentMatrixCount;              /* +16 */
    unsigned int _matrixCacheCapacity;             /* +20 */
    IG_OBJECT_DEFINE(igBlendMatricesAttr)
protected:
    static igMetaField *k_matrixCache;
    static igMetaField *k_currentMatrixCount;
    static igMetaField *k_matrixCacheCapacity;
public:
    inline void setCurrentMatrixCount(unsigned int currentMatrixCountParam) { _currentMatrixCount = currentMatrixCountParam; }
    inline unsigned int getCurrentMatrixCount() const { return _currentMatrixCount; }
    inline igMatrix44f *getMatrixArray() const { return (igMatrix44f *)_matrixCache; }
    inline unsigned int getMatrixCacheCapacity() const { return _matrixCacheCapacity; }
    inline virtual void postFileRead() { if (_matrixCacheCapacity == 0) _matrixCacheCapacity = _currentMatrixCount; }
    virtual void apply(igVisualContext *vc);
    virtual void synchronizeDefault(igVisualContext *vc);
};
}
}

#endif
