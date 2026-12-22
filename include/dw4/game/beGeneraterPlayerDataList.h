#ifndef DW4_GAME_BEGENERATERPLAYERDATALIST_H
#define DW4_GAME_BEGENERATERPLAYERDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beGeneraterPlayerData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beGeneraterPlayerDataList : public Core::igTObjectList<beGeneraterPlayerData> {
public:
    IG_OBJECT_DEFINE(beGeneraterPlayerDataList)
};
}
}

#endif
