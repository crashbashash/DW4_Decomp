#ifndef DW4_GAME_BEACTIONSTARTERDATALIST_H
#define DW4_GAME_BEACTIONSTARTERDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beActionStarterData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beActionStarterDataList : public Core::igTObjectList<beActionStarterData> {
public:
    IG_OBJECT_DEFINE(beActionStarterDataList)
};
}
}

#endif
