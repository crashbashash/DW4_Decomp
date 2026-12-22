#ifndef DW4_SCENEGRAPH_IGANIMATIONCOMBINERBONEINFOLISTLIST_H
#define DW4_SCENEGRAPH_IGANIMATIONCOMBINERBONEINFOLISTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igAnimationCombinerBoneInfoList.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igAnimationCombinerBoneInfoListList : public Core::igTObjectList<igAnimationCombinerBoneInfoList> {
public:
    IG_OBJECT_DEFINE(igAnimationCombinerBoneInfoListList)
};
}
}

#endif
