#ifndef DW4_GAME_BELUAINFO_H
#define DW4_GAME_BELUAINFO_H

#include "dw4/game/beBaseInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beLuaDataList.h"

namespace Gap {
namespace Bec {
/* The scripts a file of a stage brings. 32 bytes. */
class beLuaInfo : public beBaseInfo {
public:
    igSmartPointer<beLuaDataList> _dataList_;      /* +28 */
    IG_OBJECT_DEFINE(beLuaInfo)
    static igMetaField *k_dataList;
};
}
}

#endif
