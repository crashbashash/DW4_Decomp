#ifndef DW4_SCENEGRAPH_IGPROJECTIONMATRIXATTRPOOL_H
#define DW4_SCENEGRAPH_IGPROJECTIONMATRIXATTRPOOL_H

#include "dw4/scenegraph/igTObjectPool.h"
#include "dw4/attrs/igProjectionMatrixAttr.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Sg {
/* 32 bytes */
class igProjectionMatrixAttrPool : public Sg::igTObjectPool<igProjectionMatrixAttr> {
public:
    IG_OBJECT_DEFINE(igProjectionMatrixAttrPool)
};
}
}

#endif
