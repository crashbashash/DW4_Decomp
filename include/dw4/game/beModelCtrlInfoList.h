#ifndef DW4_GAME_BEMODELCTRLINFOLIST_H
#define DW4_GAME_BEMODELCTRLINFOLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beModelCtrlInfo.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beModelCtrlInfoList : public Core::igTObjectList<beModelCtrlInfo> {
public:
    IG_OBJECT_DEFINE(beModelCtrlInfoList)
};
}
}

#endif
