#ifndef DW4_GAME_NDMW_BENDMWMCSLOTXBOX_H
#define DW4_GAME_NDMW_BENDMWMCSLOTXBOX_H

#include "dw4/game/ndmw/beNDMWMcSlot.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* 28 bytes */
class beNDMWMcSlotXbox : public beNDMWMcSlot {
public:
    igStringRef _mName;                            /* +24 */
    IG_OBJECT_DEFINE(beNDMWMcSlotXbox)
    static igMetaField *k_mName;
};
}
}

#endif
