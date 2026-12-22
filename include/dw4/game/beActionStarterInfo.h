#ifndef DW4_GAME_BEACTIONSTARTERINFO_H
#define DW4_GAME_BEACTIONSTARTERINFO_H

#include "dw4/game/beBaseInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beAsTargetModelDataList.h"

namespace Gap {
namespace Bec {
/* One effect model and the actions of all figures it belongs to. Its name is the model to start. 32 bytes. */
class beActionStarterInfo : public beBaseInfo {
public:
    igSmartPointer<beAsTargetModelDataList> _modelList; /* +28 */
    IG_OBJECT_DEFINE(beActionStarterInfo)
    static igMetaField *k_modelList;
};
}
}

#endif
