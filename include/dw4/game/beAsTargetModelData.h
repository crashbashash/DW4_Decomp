#ifndef DW4_GAME_BEASTARGETMODELDATA_H
#define DW4_GAME_BEASTARGETMODELDATA_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beActionStarterDataList.h"

namespace Gap {
namespace Bec {
/* The actions of one figure that start an effect. 16 bytes. */
class beAsTargetModelData : public igNamedObject {
public:
    igSmartPointer<beActionStarterDataList> _dataList; /* +12 */
    IG_OBJECT_DEFINE(beAsTargetModelData)
private:
    static igMetaField *k_dataList;
};
}
}

#endif
