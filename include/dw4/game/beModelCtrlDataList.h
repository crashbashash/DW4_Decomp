#ifndef DW4_GAME_BEMODELCTRLDATALIST_H
#define DW4_GAME_BEMODELCTRLDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beModelCtrlData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beModelCtrlDataList : public Core::igTObjectList<beModelCtrlData> {
public:
    IG_OBJECT_DEFINE(beModelCtrlDataList)
};
}
}

#endif
