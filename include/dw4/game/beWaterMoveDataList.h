#ifndef DW4_GAME_BEWATERMOVEDATALIST_H
#define DW4_GAME_BEWATERMOVEDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beWaterMoveData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beWaterMoveDataList : public Core::igTObjectList<beWaterMoveData> {
public:
    IG_OBJECT_DEFINE(beWaterMoveDataList)
};
}
}

#endif
