#ifndef DW4_GAME_NDMW_BENDMWSHINKAOBJECTLIST_H
#define DW4_GAME_NDMW_BENDMWSHINKAOBJECTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/ndmw/beNDMWShinkaObject.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beNDMWShinkaObjectList : public Core::igTObjectList<beNDMWShinkaObject> {
public:
    IG_OBJECT_DEFINE(beNDMWShinkaObjectList)
};
}
}

#endif
