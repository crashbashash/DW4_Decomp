#ifndef DW4_SCENEGRAPH_IGANIMATIONCOMBINERBONEINFOPOOL_H
#define DW4_SCENEGRAPH_IGANIMATIONCOMBINERBONEINFOPOOL_H

#include "dw4/scenegraph/igTObjectPool.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igAnimationCombinerBoneInfo.h"

namespace Gap {
namespace Sg {
/* 32 bytes */
class igAnimationCombinerBoneInfoPool : public Sg::igTObjectPool<igAnimationCombinerBoneInfo> {
public:
    IG_OBJECT_DEFINE(igAnimationCombinerBoneInfoPool)
};
}
}

#endif
