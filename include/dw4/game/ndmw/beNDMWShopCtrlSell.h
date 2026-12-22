#ifndef DW4_GAME_NDMW_BENDMWSHOPCTRLSELL_H
#define DW4_GAME_NDMW_BENDMWSHOPCTRLSELL_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Asks what to sell: devices or disks. 84 bytes. */
class beNDMWShopCtrlSell : public beNDMWWindowCtrl {
public:
    IG_OBJECT_DEFINE(beNDMWShopCtrlSell)
    virtual void update();
    void moveRowCursor(int row);
};
}
}

#endif
