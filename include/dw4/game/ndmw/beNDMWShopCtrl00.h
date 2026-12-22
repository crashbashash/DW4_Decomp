#ifndef DW4_GAME_NDMW_BENDMWSHOPCTRL00_H
#define DW4_GAME_NDMW_BENDMWSHOPCTRL00_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The window all shops open in: its titles, then the shop itself. 84 bytes. */
class beNDMWShopCtrl00 : public beNDMWWindowCtrl {
public:
    IG_OBJECT_DEFINE(beNDMWShopCtrl00)
    virtual void update();
};
}
}

#endif
