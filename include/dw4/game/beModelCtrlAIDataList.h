#ifndef DW4_GAME_BEMODELCTRLAIDATALIST_H
#define DW4_GAME_BEMODELCTRLAIDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beModelCtrlAIData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beModelCtrlAIDataList : public Core::igTObjectList<beModelCtrlAIData> {
public:
    IG_OBJECT_DEFINE(beModelCtrlAIDataList)
};
}
}

#endif
