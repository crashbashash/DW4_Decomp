#ifndef DW4_GAME_BEHITLANDRESULTDATALIST_H
#define DW4_GAME_BEHITLANDRESULTDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beHitLandResultData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beHitLandResultDataList : public Core::igTObjectList<beHitLandResultData> {
public:
    IG_OBJECT_DEFINE(beHitLandResultDataList)
};
}
}

#endif
