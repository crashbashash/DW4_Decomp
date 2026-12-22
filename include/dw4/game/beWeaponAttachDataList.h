#ifndef DW4_GAME_BEWEAPONATTACHDATALIST_H
#define DW4_GAME_BEWEAPONATTACHDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beWeaponAttachData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beWeaponAttachDataList : public Core::igTObjectList<beWeaponAttachData> {
public:
    IG_OBJECT_DEFINE(beWeaponAttachDataList)
};
}
}

#endif
