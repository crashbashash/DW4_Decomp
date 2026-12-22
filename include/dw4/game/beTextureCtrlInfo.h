#ifndef DW4_GAME_BETEXTURECTRLINFO_H
#define DW4_GAME_BETEXTURECTRLINFO_H

#include "dw4/game/beBaseInfo.h"
#include "dw4/core/igNamedObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* 36 bytes */
class beTextureCtrlInfo : public beBaseInfo {
public:
    bool _isTexture;                               /* +28 */
    char _pad29[3];
    igSmartPointer<igNamedObjectList> _dataList_;  /* +32 */
    IG_OBJECT_DEFINE(beTextureCtrlInfo)
    static igMetaField *k_isTexture;
    static igMetaField *k_dataList;
};
}
}

#endif
