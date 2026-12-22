#ifndef DW4_GAME_BESEINFODATA_H
#define DW4_GAME_BESEINFODATA_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beSeDataList.h"

namespace Gap {
namespace Bec {
/* The actions of one figure that make a sound. 20 bytes. */
class beSeInfoData : public beBaseInfoData {
public:
    igSmartPointer<beSeDataList> _actionList;      /* +16 */
    IG_OBJECT_DEFINE(beSeInfoData)
private:
    static igMetaField *k_actionList;
};
}
}

#endif
