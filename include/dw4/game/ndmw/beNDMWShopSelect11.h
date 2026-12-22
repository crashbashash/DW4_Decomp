#ifndef DW4_GAME_NDMW_BENDMWSHOPSELECT11_H
#define DW4_GAME_NDMW_BENDMWSHOPSELECT11_H

#include "dw4/game/ndmw/beNDMWWindowSelect.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Asks which of the seven values to raise, with their prices in X-Data. 112 bytes. */
class beNDMWShopSelect11 : public beNDMWWindowSelect {
public:
    IG_OBJECT_DEFINE(beNDMWShopSelect11)
    virtual void setup();
    void refreshStatCosts();
};
}
}

#endif
