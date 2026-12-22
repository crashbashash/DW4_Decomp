#ifndef DW4_GAME_BEPOINT01INFO_H
#define DW4_GAME_BEPOINT01INFO_H

#include "dw4/game/beBaseInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beGroupKeepList.h"
#include "dw4/scenegraph/igSwitch.h"

namespace Gap {
namespace Bec {
/* 36 bytes */
class bePoint01Info : public beBaseInfo {
public:
    igSmartPointer<igSwitch> _switch;              /* +28 */
    igSmartPointer<beGroupKeepList> _dataList_;    /* +32 */
    IG_OBJECT_DEFINE(bePoint01Info)
    static igMetaField *k_switch;
    static igMetaField *k_dataList;
};
}
}

#endif
