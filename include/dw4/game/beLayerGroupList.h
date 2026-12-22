#ifndef DW4_GAME_BELAYERGROUPLIST_H
#define DW4_GAME_BELAYERGROUPLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beLayerGroup.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beLayerGroupList : public Core::igTObjectList<beLayerGroup> {
public:
    IG_OBJECT_DEFINE(beLayerGroupList)
};
}
}

#endif
