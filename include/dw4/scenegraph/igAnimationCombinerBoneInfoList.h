#ifndef DW4_SCENEGRAPH_IGANIMATIONCOMBINERBONEINFOLIST_H
#define DW4_SCENEGRAPH_IGANIMATIONCOMBINERBONEINFOLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igAnimationCombinerBoneInfo.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igAnimationCombinerBoneInfoList : public Core::igTObjectList<igAnimationCombinerBoneInfo> {
public:
    IG_OBJECT_DEFINE(igAnimationCombinerBoneInfoList)
};
}
}

#endif
