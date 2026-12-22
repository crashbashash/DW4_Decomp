#ifndef DW4_SCENEGRAPH_IGTEXTUREMATRIXATTRPOOL_H
#define DW4_SCENEGRAPH_IGTEXTUREMATRIXATTRPOOL_H

#include "dw4/scenegraph/igTObjectPool.h"
#include "dw4/attrs/igTextureMatrixAttr.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Sg {
/* 32 bytes */
class igTextureMatrixAttrPool : public Sg::igTObjectPool<igTextureMatrixAttr> {
public:
    IG_OBJECT_DEFINE(igTextureMatrixAttrPool)
};
}
}

#endif
