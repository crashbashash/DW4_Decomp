#ifndef DW4_GAME_BEASTARGETMODELDATALIST_H
#define DW4_GAME_BEASTARGETMODELDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beAsTargetModelData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beAsTargetModelDataList : public Core::igTObjectList<beAsTargetModelData> {
public:
    IG_OBJECT_DEFINE(beAsTargetModelDataList)
};
}
}

#endif
