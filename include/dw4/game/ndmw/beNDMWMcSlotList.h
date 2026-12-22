#ifndef DW4_GAME_NDMW_BENDMWMCSLOTLIST_H
#define DW4_GAME_NDMW_BENDMWMCSLOTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/ndmw/beNDMWMcSlot.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beNDMWMcSlotList : public Core::igTObjectList<beNDMWMcSlot> {
public:
    IG_OBJECT_DEFINE(beNDMWMcSlotList)
};
}
}

#endif
