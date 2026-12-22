#ifndef DW4_GAME_NDMW_BENDMWLOADINTF2DEGISTATELIST_H
#define DW4_GAME_NDMW_BENDMWLOADINTF2DEGISTATELIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2DegiState.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beNDMWLoadIntf2DegiStateList : public Core::igTObjectList<beNDMWLoadIntf2DegiState> {
public:
    IG_OBJECT_DEFINE(beNDMWLoadIntf2DegiStateList)
};
}
}

#endif
