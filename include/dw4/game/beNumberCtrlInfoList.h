#ifndef DW4_GAME_BENUMBERCTRLINFOLIST_H
#define DW4_GAME_BENUMBERCTRLINFOLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beNumberCtrlInfo.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beNumberCtrlInfoList : public Core::igTObjectList<beNumberCtrlInfo> {
public:
    IG_OBJECT_DEFINE(beNumberCtrlInfoList)
};
}
}

#endif
