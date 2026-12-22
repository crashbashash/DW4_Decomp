#ifndef DW4_SCENEGRAPH_IGBLENDMATRICESATTRPOOL_H
#define DW4_SCENEGRAPH_IGBLENDMATRICESATTRPOOL_H

#include "dw4/scenegraph/igTObjectPool.h"
#include "dw4/attrs/igBlendMatricesAttr.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Sg {
/* 32 bytes */
class igBlendMatricesAttrPool : public Sg::igTObjectPool<igBlendMatricesAttr> {
public:
    IG_OBJECT_DEFINE(igBlendMatricesAttrPool)
};
}
}

#endif
