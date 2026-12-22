#ifndef DW4_GAME_BETIMERDATALIST_H
#define DW4_GAME_BETIMERDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beTimerData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beTimerDataList : public Core::igTObjectList<beTimerData> {
public:
    IG_OBJECT_DEFINE(beTimerDataList)
};
}
}

#endif
