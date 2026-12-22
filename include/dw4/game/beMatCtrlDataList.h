#ifndef DW4_GAME_BEMATCTRLDATALIST_H
#define DW4_GAME_BEMATCTRLDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beMatCtrlData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beMatCtrlDataList : public Core::igTObjectList<beMatCtrlData> {
public:
    IG_OBJECT_DEFINE(beMatCtrlDataList)
};
}
}

#endif
