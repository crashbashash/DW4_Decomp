#ifndef DW4_GAME_BEGENERATERITEMDATALIST_H
#define DW4_GAME_BEGENERATERITEMDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beGeneraterItemData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beGeneraterItemDataList : public Core::igTObjectList<beGeneraterItemData> {
public:
    IG_OBJECT_DEFINE(beGeneraterItemDataList)
};
}
}

#endif
