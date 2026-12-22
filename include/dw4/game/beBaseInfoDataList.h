#ifndef DW4_GAME_BEBASEINFODATALIST_H
#define DW4_GAME_BEBASEINFODATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beBaseInfoData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beBaseInfoDataList : public Core::igTObjectList<beBaseInfoData> {
public:
    IG_OBJECT_DEFINE(beBaseInfoDataList)
};
}
}

#endif
