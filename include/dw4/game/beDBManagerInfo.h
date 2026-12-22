#ifndef DW4_GAME_BEDBMANAGERINFO_H
#define DW4_GAME_BEDBMANAGERINFO_H

#include "dw4/game/beBaseInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beDataBase.h"

namespace Gap {
namespace Bec {
/* One database of the loaded language. 32 bytes. */
class beDBManagerInfo : public beBaseInfo {
public:
    igSmartPointer<beDataBase> _dataBase;          /* +28 */
    IG_OBJECT_DEFINE(beDBManagerInfo)
    static igMetaField *k_dataBase;
};
}
}

#endif
