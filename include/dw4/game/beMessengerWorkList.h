#ifndef DW4_GAME_BEMESSENGERWORKLIST_H
#define DW4_GAME_BEMESSENGERWORKLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beMessengerWork.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beMessengerWorkList : public Core::igTObjectList<beMessengerWork> {
public:
    IG_OBJECT_DEFINE(beMessengerWorkList)
};
}
}

#endif
