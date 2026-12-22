#ifndef DW4_GAME_BEBASEINFOLIST_H
#define DW4_GAME_BEBASEINFOLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beBaseInfo.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beBaseInfoList : public Core::igTObjectList<beBaseInfo> {
public:
    IG_OBJECT_DEFINE(beBaseInfoList)
};
}
}

#endif
