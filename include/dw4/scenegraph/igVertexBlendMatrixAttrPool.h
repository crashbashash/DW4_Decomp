#ifndef DW4_SCENEGRAPH_IGVERTEXBLENDMATRIXATTRPOOL_H
#define DW4_SCENEGRAPH_IGVERTEXBLENDMATRIXATTRPOOL_H

#include "dw4/scenegraph/igTObjectPool.h"
#include "dw4/attrs/igVertexBlendMatrixAttr.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Sg {
/* 32 bytes */
class igVertexBlendMatrixAttrPool : public Sg::igTObjectPool<igVertexBlendMatrixAttr> {
public:
    IG_OBJECT_DEFINE(igVertexBlendMatrixAttrPool)
};
}
}

#endif
