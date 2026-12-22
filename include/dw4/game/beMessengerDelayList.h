#ifndef DW4_GAME_BEMESSENGERDELAYLIST_H
#define DW4_GAME_BEMESSENGERDELAYLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beMessengerDelay.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beMessengerDelayList : public Core::igTObjectList<beMessengerDelay> {
public:
    IG_OBJECT_DEFINE(beMessengerDelayList)
};
}
}

#endif
