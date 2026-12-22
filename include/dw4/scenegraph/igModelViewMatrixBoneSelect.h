#ifndef DW4_SCENEGRAPH_IGMODELVIEWMATRIXBONESELECT_H
#define DW4_SCENEGRAPH_IGMODELVIEWMATRIXBONESELECT_H

#include "dw4/scenegraph/igGroup.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Sg {
/* 36 bytes */
class igModelViewMatrixBoneSelect : public igGroup {
public:
    int _matrixIndex;                              /* +32 */
    IG_OBJECT_DEFINE(igModelViewMatrixBoneSelect)
private:
    static igMetaField *k_matrixIndex;
public:
    inline void setMatrixIndex(int index) { _matrixIndex = index; }
    inline int getMatrixIndex() const { return _matrixIndex; }
};
}
}

#endif
