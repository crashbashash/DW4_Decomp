#ifndef DW4_GAME_BELAYERINFO_H
#define DW4_GAME_BELAYERINFO_H

#include "dw4/game/beBaseInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beLayerGroupList.h"

namespace Gap {
namespace Bec {
/* The names of a stage's layers. 32 bytes. */
class beLayerInfo : public beBaseInfo {
public:
    igSmartPointer<beLayerGroupList> _groups;      /* +28 */
    IG_OBJECT_DEFINE(beLayerInfo)
    static igMetaField *k_groups;
};
}
}

#endif
