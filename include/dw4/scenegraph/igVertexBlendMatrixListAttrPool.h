#ifndef DW4_SCENEGRAPH_IGVERTEXBLENDMATRIXLISTATTRPOOL_H
#define DW4_SCENEGRAPH_IGVERTEXBLENDMATRIXLISTATTRPOOL_H

#include "dw4/scenegraph/igTObjectPool.h"
#include "dw4/attrs/igVertexBlendMatrixListAttr.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Sg {
/* 32 bytes */
class igVertexBlendMatrixListAttrPool : public Sg::igTObjectPool<igVertexBlendMatrixListAttr> {
public:
    IG_OBJECT_DEFINE(igVertexBlendMatrixListAttrPool)
};
}
}

#endif
