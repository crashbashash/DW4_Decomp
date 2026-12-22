#ifndef DW4_GAME_BEUNICODEOBJLIST_H
#define DW4_GAME_BEUNICODEOBJLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beUnicodeObj.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beUnicodeObjList : public Core::igTObjectList<beUnicodeObj> {
public:
    IG_OBJECT_DEFINE(beUnicodeObjList)
};
}
}

#endif
