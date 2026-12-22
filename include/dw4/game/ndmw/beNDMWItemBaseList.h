#ifndef DW4_GAME_NDMW_BENDMWITEMBASELIST_H
#define DW4_GAME_NDMW_BENDMWITEMBASELIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/ndmw/beNDMWItemBase.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beNDMWItemBaseList : public Core::igTObjectList<beNDMWItemBase> {
public:
    IG_OBJECT_DEFINE(beNDMWItemBaseList)
};
}
}

#endif
