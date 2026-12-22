#ifndef DW4_GAME_BELIGHTCTRLINFO_H
#define DW4_GAME_BELIGHTCTRLINFO_H

#include "dw4/game/beBaseInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/igLightSetList.h"

namespace Gap {
namespace Bec {
/* 32 bytes */
class beLightCtrlInfo : public beBaseInfo {
public:
    igSmartPointer<igLightSetList> _lightSetList;  /* +28 */
    IG_OBJECT_DEFINE(beLightCtrlInfo)
    static igMetaField *k_lightSetList;
};
}
}

#endif
