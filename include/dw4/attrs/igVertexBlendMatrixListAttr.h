#ifndef DW4_ATTRS_IGVERTEXBLENDMATRIXLISTATTR_H
#define DW4_ATTRS_IGVERTEXBLENDMATRIXLISTATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/datapump/igMatrixObjectList.h"
#include "dw4/maths/igMatrix44f.h"

namespace Gap {
namespace Attrs {
/* The matrices for vertex blending, together with the skeleton's own transform. 156 bytes. */
class igVertexBlendMatrixListAttr : public igVisualAttribute {
public:
    bool _isSkeletonTransformIdentity;             /* +12 */
    bool _isSkeletonTransformSet;                  /* +13 */
    char _pad14[2];
    igMatrix44f *_matrixCache;                     /* +16 */
    int _currentMatrixCount;                       /* +20 */
    igSmartPointer<igMatrixObjectList> _matrixList; /* +24 */
    igMatrix44f _skeletonTransform;                /* +28 */
    igMatrix44f _skeletonInverseTransform;         /* +92 */
    IG_OBJECT_DEFINE(igVertexBlendMatrixListAttr)
private:
    static igMetaField *k_matrixList;
public:
    static igMetaField *k_skeletonTransform;
    static igMetaField *k_skeletonInverseTransform;
    static igMetaField *k_matrixCache;
    static igMetaField *k_isSkeletonTransformIdentity;
    static igMetaField *k_isSkeletonTransformSet;
    static igMetaField *k_currentMatrixCount;
    virtual void releaseDefaults();
    virtual void apply(igVisualContext *vc);
    virtual void synchronizeDefault(igVisualContext *vc);
    void setSkeletonTransform(const igMatrix44f &transform, const igMatrix44f &inverseTransform);
    inline int getMatrixCount() const { return _matrixList->getCount(); }
    inline void setMatrixPointer(int matrixIndex, igMatrixObject *matrixPointer) { _matrixList->set(matrixIndex, matrixPointer); }
    inline igMatrixObject *getMatrixPointer(int matrixIndex) const { return _matrixList->get(matrixIndex); }
    inline void getSkeletonTransform(const igMatrix44f *&transform, const igMatrix44f *&inverseTransform) const {
        transform = (const igMatrix44f *)((const char *)this + k_skeletonTransform->_offset);
        inverseTransform = (const igMatrix44f *)((const char *)this + k_skeletonInverseTransform->_offset);
    }
    inline void setMatrixCount(int matrixCount) {
        _matrixList->setCount(matrixCount);
        _matrixList->setCapacityToCount();
        if (_currentMatrixCount < matrixCount) {
            _matrixCache = (igMatrix44f *)Gap::Core::igMemory::igReallocAligned((Gap::igMemoryRef)_matrixCache, sizeof(igMatrix44f) * matrixCount, 16);
            _currentMatrixCount = matrixCount;
        }
    }
};
}
}

#endif
