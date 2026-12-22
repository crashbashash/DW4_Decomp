#ifndef DW4_GAME_BEMODELCTRLMOVEOBJECTLIST_H
#define DW4_GAME_BEMODELCTRLMOVEOBJECTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beModelCtrlMoveObject.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beModelCtrlMoveObjectList : public Core::igTObjectList<beModelCtrlMoveObject> {
public:
    IG_OBJECT_DEFINE(beModelCtrlMoveObjectList)
};
}
}

#endif
