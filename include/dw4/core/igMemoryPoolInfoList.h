#ifndef DW4_CORE_IGMEMORYPOOLINFOLIST_H
#define DW4_CORE_IGMEMORYPOOLINFOLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igMemoryPoolInfo.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igMemoryPoolInfoList : public Core::igTObjectList<igMemoryPoolInfo> {
public:
    IG_OBJECT_DEFINE(igMemoryPoolInfoList)
};
}
}

#endif
