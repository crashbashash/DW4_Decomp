#ifndef DW4_GAME_BESWITCHCTRLINFO_H
#define DW4_GAME_BESWITCHCTRLINFO_H

#include "dw4/game/beBaseInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igSwitch.h"

namespace Gap {
namespace Bec {
/* 32 bytes */
class beSwitchCtrlInfo : public beBaseInfo {
public:
    igSmartPointer<igSwitch> _switchNode;          /* +28 */
    IG_OBJECT_DEFINE(beSwitchCtrlInfo)
    static igMetaField *k_switchNode;
};
}
}

#endif
