#ifndef DW4_GAME_NDMW_BENDMWDEGIDATALIST_H
#define DW4_GAME_NDMW_BENDMWDEGIDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/ndmw/beNDMWDegiData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beNDMWDegiDataList : public Core::igTObjectList<beNDMWDegiData> {
public:
    IG_OBJECT_DEFINE(beNDMWDegiDataList)
};
}
}

#endif
