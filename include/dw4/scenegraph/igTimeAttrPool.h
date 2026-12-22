#ifndef DW4_SCENEGRAPH_IGTIMEATTRPOOL_H
#define DW4_SCENEGRAPH_IGTIMEATTRPOOL_H

#include "dw4/scenegraph/igTObjectPool.h"
#include "dw4/attrs/igTimeAttr.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Sg {
/* 32 bytes */
class igTimeAttrPool : public Sg::igTObjectPool<igTimeAttr> {
public:
    IG_OBJECT_DEFINE(igTimeAttrPool)
};
}
}

#endif
