#ifndef DW4_SCENEGRAPH_IGSKELETONBONEINFOLIST_H
#define DW4_SCENEGRAPH_IGSKELETONBONEINFOLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igSkeletonBoneInfo.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igSkeletonBoneInfoList : public Core::igTObjectList<igSkeletonBoneInfo> {
public:
    IG_OBJECT_DEFINE(igSkeletonBoneInfoList)
};
}
}

#endif
