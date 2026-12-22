#ifndef DW4_GAME_BECAMERACTRLINFO_H
#define DW4_GAME_BECAMERACTRLINFO_H

#include "dw4/game/beBaseInfo.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* One camera of a stage: the one that follows the players, or that of a scene. 32 bytes. */
class beCameraCtrlInfo : public beBaseInfo {
public:
    igSmartPointer<igObject> _data;                /* +28 */
    IG_OBJECT_DEFINE(beCameraCtrlInfo)
    static igMetaField *k_data;
};
}
}

#endif
