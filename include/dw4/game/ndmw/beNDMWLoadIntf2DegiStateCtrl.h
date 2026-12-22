#ifndef DW4_GAME_NDMW_BENDMWLOADINTF2DEGISTATECTRL_H
#define DW4_GAME_NDMW_BENDMWLOADINTF2DEGISTATECTRL_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2DegiStateList.h"

namespace Gap {
namespace Bec {
/* The windows with a Digimon's values that a player sees at once on the load screens. 20 bytes. */
class beNDMWLoadIntf2DegiStateCtrl : public beBaseInfoData {
public:
    igSmartPointer<beNDMWLoadIntf2DegiStateList> _statDataList; /* +16 */
    IG_OBJECT_DEFINE(beNDMWLoadIntf2DegiStateCtrl)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_statDataList;
};
}
}

#endif
