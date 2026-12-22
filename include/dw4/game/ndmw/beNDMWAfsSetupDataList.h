#ifndef DW4_GAME_NDMW_BENDMWAFSSETUPDATALIST_H
#define DW4_GAME_NDMW_BENDMWAFSSETUPDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/ndmw/beNDMWAfsSetupData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beNDMWAfsSetupDataList : public Core::igTObjectList<beNDMWAfsSetupData> {
public:
    IG_OBJECT_DEFINE(beNDMWAfsSetupDataList)
};
}
}

#endif
