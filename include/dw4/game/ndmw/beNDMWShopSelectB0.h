#ifndef DW4_GAME_NDMW_BENDMWSHOPSELECTB0_H
#define DW4_GAME_NDMW_BENDMWSHOPSELECTB0_H

#include "dw4/game/ndmw/beNDMWWindowSelect.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Asks what to sell, devices or disks. 112 bytes. */
class beNDMWShopSelectB0 : public beNDMWWindowSelect {
public:
    IG_OBJECT_DEFINE(beNDMWShopSelectB0)
    virtual void setup();
};
}
}

#endif
