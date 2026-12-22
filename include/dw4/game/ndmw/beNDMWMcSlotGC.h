#ifndef DW4_GAME_NDMW_BENDMWMCSLOTGC_H
#define DW4_GAME_NDMW_BENDMWMCSLOTGC_H

#include "dw4/game/ndmw/beNDMWMcSlot.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* 32 bytes */
class beNDMWMcSlotGC : public beNDMWMcSlot {
public:
    int _fileKaz;                                  /* +24 */
    int _detail;                                   /* +28 */
    IG_OBJECT_DEFINE(beNDMWMcSlotGC)
    static igMetaField *k_fileKaz;
    static igMetaField *k_detail;
};
}
}

#endif
