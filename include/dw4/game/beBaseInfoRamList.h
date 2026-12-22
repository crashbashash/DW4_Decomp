#ifndef DW4_GAME_BEBASEINFORAMLIST_H
#define DW4_GAME_BEBASEINFORAMLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beBaseInfoRam.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beBaseInfoRamList : public Core::igTObjectList<beBaseInfoRam> {
public:
    IG_OBJECT_DEFINE(beBaseInfoRamList)
};
}
}

#endif
