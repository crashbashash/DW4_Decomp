#ifndef DW4_SCENEGRAPH_IGLIGHTSTATEATTRPOOL_H
#define DW4_SCENEGRAPH_IGLIGHTSTATEATTRPOOL_H

#include "dw4/scenegraph/igTObjectPool.h"
#include "dw4/attrs/igLightStateAttr.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Sg {
/* 32 bytes */
class igLightStateAttrPool : public Sg::igTObjectPool<igLightStateAttr> {
public:
    IG_OBJECT_DEFINE(igLightStateAttrPool)
};
}
}

#endif
