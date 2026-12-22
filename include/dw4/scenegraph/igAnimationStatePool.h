#ifndef DW4_SCENEGRAPH_IGANIMATIONSTATEPOOL_H
#define DW4_SCENEGRAPH_IGANIMATIONSTATEPOOL_H

#include "dw4/scenegraph/igTObjectPool.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igAnimationState.h"

namespace Gap {
namespace Sg {
/* 32 bytes */
class igAnimationStatePool : public Sg::igTObjectPool<igAnimationState> {
public:
    IG_OBJECT_DEFINE(igAnimationStatePool)
};
}
}

#endif
