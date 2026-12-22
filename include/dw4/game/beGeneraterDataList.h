#ifndef DW4_GAME_BEGENERATERDATALIST_H
#define DW4_GAME_BEGENERATERDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beGeneraterData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beGeneraterDataList : public Core::igTObjectList<beGeneraterData> {
public:
    IG_OBJECT_DEFINE(beGeneraterDataList)
};
}
}

#endif
