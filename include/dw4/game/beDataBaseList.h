#ifndef DW4_GAME_BEDATABASELIST_H
#define DW4_GAME_BEDATABASELIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beDataBase.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beDataBaseList : public Core::igTObjectList<beDataBase> {
public:
    IG_OBJECT_DEFINE(beDataBaseList)
};
}
}

#endif
