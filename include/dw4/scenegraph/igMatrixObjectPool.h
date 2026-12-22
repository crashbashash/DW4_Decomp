#ifndef DW4_SCENEGRAPH_IGMATRIXOBJECTPOOL_H
#define DW4_SCENEGRAPH_IGMATRIXOBJECTPOOL_H

#include "dw4/scenegraph/igTObjectPool.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/datapump/igMatrixObject.h"

namespace Gap {
namespace Sg {
/* 32 bytes */
class igMatrixObjectPool : public Sg::igTObjectPool<igMatrixObject> {
public:
    IG_OBJECT_DEFINE(igMatrixObjectPool)
};
}
}

#endif
