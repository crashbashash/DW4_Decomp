#ifndef DW4_GAME_BEMODELCTRLAIMAPLIST_H
#define DW4_GAME_BEMODELCTRLAIMAPLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beModelCtrlAIMap.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beModelCtrlAIMapList : public Core::igTObjectList<beModelCtrlAIMap> {
public:
    IG_OBJECT_DEFINE(beModelCtrlAIMapList)
};
}
}

#endif
