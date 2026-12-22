#ifndef DW4_GAME_NDMW_BENDMWLOADSLOTPLAYERLIST_H
#define DW4_GAME_NDMW_BENDMWLOADSLOTPLAYERLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/ndmw/beNDMWLoadSlotPlayer.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beNDMWLoadSlotPlayerList : public Core::igTObjectList<beNDMWLoadSlotPlayer> {
public:
    IG_OBJECT_DEFINE(beNDMWLoadSlotPlayerList)
};
}
}

#endif
