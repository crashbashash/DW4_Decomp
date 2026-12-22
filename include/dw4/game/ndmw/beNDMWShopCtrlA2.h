#ifndef DW4_GAME_NDMW_BENDMWSHOPCTRLA2_H
#define DW4_GAME_NDMW_BENDMWSHOPCTRLA2_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Opens a booster pack and shows the cards in it. 84 bytes. */
class beNDMWShopCtrlA2 : public beNDMWWindowCtrl {
public:
    IG_OBJECT_DEFINE(beNDMWShopCtrlA2)
    virtual void update();
};
}
}

#endif
