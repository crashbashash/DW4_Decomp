#ifndef DW4_GAME_BEMETERCTRLINFO_H
#define DW4_GAME_BEMETERCTRLINFO_H

#include "dw4/game/beBaseInfo.h"
#include "dw4/core/igNamedObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* 32 bytes */
class beMeterCtrlInfo : public beBaseInfo {
public:
    igSmartPointer<igNamedObjectList> _oneDataList; /* +28 */
    IG_OBJECT_DEFINE(beMeterCtrlInfo)
    static igMetaField *k_oneDataList;
};
}
}

#endif
