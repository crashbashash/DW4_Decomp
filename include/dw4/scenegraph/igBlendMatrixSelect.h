#ifndef DW4_SCENEGRAPH_IGBLENDMATRIXSELECT_H
#define DW4_SCENEGRAPH_IGBLENDMATRIXSELECT_H

#include "dw4/scenegraph/igAttrSet.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igMatrix44f.h"

namespace Gap {
namespace Sg {
/* Geometry that blends by several bones: the numbers of the bones it takes from the figure's palette. 172 bytes. */
class igBlendMatrixSelect : public igAttrSet {
public:
    igSmartPointer<igIntList> _blendMatrixIndices; /* +40 */
    igMatrix44f _skeletonTransform;                /* +44 */
    igMatrix44f _skeletonInverseTransform;         /* +108 */
    IG_OBJECT_DEFINE(igBlendMatrixSelect)
protected:
    static igMetaField *k_blendMatrixIndices;
public:
    static igMetaField *k_skeletonTransform;
    static igMetaField *k_skeletonInverseTransform;
    inline void setBlendMatrixIndices(igIntList *blendMatrixIndicesParam) { _blendMatrixIndices = blendMatrixIndicesParam; }
    inline const igIntList *getBlendMatrixIndices() const { return _blendMatrixIndices; }
    inline void setBlendMatrixIndexCount(int count) { _blendMatrixIndices->setCount(count); }
    inline int getBlendMatrixIndexCount() const { return _blendMatrixIndices->getCount(); }
    inline void setBlendMatrixIndex(int blendMatrixNumber, int index) { _blendMatrixIndices->set(blendMatrixNumber, index); }
    inline int getBlendMatrixIndex(int blendMatrixNumber) const { return _blendMatrixIndices->get(blendMatrixNumber); }
    inline void setSkeletonTransform(const igMatrix44f &transform, const igMatrix44f &inverseTransform) {
        _skeletonTransform = transform;
        _skeletonInverseTransform = inverseTransform;
    }
};
}
}

#endif
