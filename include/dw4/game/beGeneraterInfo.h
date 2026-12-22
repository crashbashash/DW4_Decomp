#ifndef DW4_GAME_BEGENERATERINFO_H
#define DW4_GAME_BEGENERATERINFO_H

#include "dw4/game/beBaseInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beGeneraterDataList.h"

namespace Gap {
namespace Bec {
/* 32 bytes */
class beGeneraterInfo : public beBaseInfo {
public:
    igSmartPointer<beGeneraterDataList> _dataList_; /* +28 */
    IG_OBJECT_DEFINE(beGeneraterInfo)
    static igMetaField *k_dataList;
};
}
}

#endif
