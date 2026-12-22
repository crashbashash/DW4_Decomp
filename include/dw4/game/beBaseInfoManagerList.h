#ifndef DW4_GAME_BEBASEINFOMANAGERLIST_H
#define DW4_GAME_BEBASEINFOMANAGERLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beBaseInfoManager.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beBaseInfoManagerList : public Core::igTObjectList<beBaseInfoManager> {
public:
    IG_OBJECT_DEFINE(beBaseInfoManagerList)
};
}
}

#endif
