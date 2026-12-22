#ifndef DW4_GAME_BEGENERATERITEMDATAONELIST_H
#define DW4_GAME_BEGENERATERITEMDATAONELIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beGeneraterItemDataOne.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beGeneraterItemDataOneList : public Core::igTObjectList<beGeneraterItemDataOne> {
public:
    IG_OBJECT_DEFINE(beGeneraterItemDataOneList)
};
}
}

#endif
