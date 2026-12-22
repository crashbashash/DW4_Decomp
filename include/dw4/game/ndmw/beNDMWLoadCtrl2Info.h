#ifndef DW4_GAME_NDMW_BENDMWLOADCTRL2INFO_H
#define DW4_GAME_NDMW_BENDMWLOADCTRL2INFO_H

#include "dw4/game/beBaseInfo.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* 32 bytes */
class beNDMWLoadCtrl2Info : public beBaseInfo {
public:
    igSmartPointer<igObjectList> _nameSelList;     /* +28 */
    IG_OBJECT_DEFINE(beNDMWLoadCtrl2Info)
private:
    static igMetaField *k_nameSelList;
};
}
}

#endif
