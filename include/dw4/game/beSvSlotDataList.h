#ifndef DW4_GAME_BESVSLOTDATALIST_H
#define DW4_GAME_BESVSLOTDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beSvSlotData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beSvSlotDataList : public Core::igTObjectList<beSvSlotData> {
public:
    IG_OBJECT_DEFINE(beSvSlotDataList)
};
}
}

#endif
