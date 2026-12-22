#ifndef DW4_GAME_BEGROUPKEEPLIST_H
#define DW4_GAME_BEGROUPKEEPLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beGroupKeep.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beGroupKeepList : public Core::igTObjectList<beGroupKeep> {
public:
    IG_OBJECT_DEFINE(beGroupKeepList)
};
}
}

#endif
