#ifndef DW4_GAME_BEMESSENGERGROUPLIST_H
#define DW4_GAME_BEMESSENGERGROUPLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beMessengerGroup.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beMessengerGroupList : public Core::igTObjectList<beMessengerGroup> {
public:
    IG_OBJECT_DEFINE(beMessengerGroupList)
};
}
}

#endif
