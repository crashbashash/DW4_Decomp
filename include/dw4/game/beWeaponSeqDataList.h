#ifndef DW4_GAME_BEWEAPONSEQDATALIST_H
#define DW4_GAME_BEWEAPONSEQDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beWeaponSeqData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beWeaponSeqDataList : public Core::igTObjectList<beWeaponSeqData> {
public:
    IG_OBJECT_DEFINE(beWeaponSeqDataList)
};
}
}

#endif
