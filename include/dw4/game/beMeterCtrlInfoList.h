#ifndef DW4_GAME_BEMETERCTRLINFOLIST_H
#define DW4_GAME_BEMETERCTRLINFOLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beMeterCtrlInfo.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beMeterCtrlInfoList : public Core::igTObjectList<beMeterCtrlInfo> {
public:
    IG_OBJECT_DEFINE(beMeterCtrlInfoList)
};
}
}

#endif
