#ifndef DW4_SCENEGRAPH_IGMODELVIEWMATRIXATTRPOOL_H
#define DW4_SCENEGRAPH_IGMODELVIEWMATRIXATTRPOOL_H

#include "dw4/scenegraph/igTObjectPool.h"
#include "dw4/attrs/igModelViewMatrixAttr.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Sg {
/* 32 bytes */
class igModelViewMatrixAttrPool : public Sg::igTObjectPool<igModelViewMatrixAttr> {
public:
    IG_OBJECT_DEFINE(igModelViewMatrixAttrPool)
};
}
}

#endif
