#ifndef DW4_GAME_BEMODELCTRLINFODATAAIM_H
#define DW4_GAME_BEMODELCTRLINFODATAAIM_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beModelCtrlAIMapList.h"

namespace Gap {
namespace Bec {
/* The AI maps of an enemy. 20 bytes. */
class beModelCtrlInfoDataAIM : public beBaseInfoData {
public:
    igSmartPointer<beModelCtrlAIMapList> _aIMapList; /* +16 */
    IG_OBJECT_DEFINE(beModelCtrlInfoDataAIM)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_aIMapList;
};
}
}

#endif
