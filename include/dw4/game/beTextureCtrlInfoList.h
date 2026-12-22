#ifndef DW4_GAME_BETEXTURECTRLINFOLIST_H
#define DW4_GAME_BETEXTURECTRLINFOLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beTextureCtrlInfo.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beTextureCtrlInfoList : public Core::igTObjectList<beTextureCtrlInfo> {
public:
    IG_OBJECT_DEFINE(beTextureCtrlInfoList)
};
}
}

#endif
