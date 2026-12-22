#ifndef DW4_GAME_BEDATAOBJLISTLIST_H
#define DW4_GAME_BEDATAOBJLISTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beDataObjList.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beDataObjListList : public Core::igTObjectList<beDataObjList> {
public:
    IG_OBJECT_DEFINE(beDataObjListList)
};
}
}

#endif
