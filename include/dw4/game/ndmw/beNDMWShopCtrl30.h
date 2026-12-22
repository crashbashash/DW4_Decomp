#ifndef DW4_GAME_NDMW_BENDMWSHOPCTRL30_H
#define DW4_GAME_NDMW_BENDMWSHOPCTRL30_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Shop: the bank, for devices and BIT. 88 bytes. */
class beNDMWShopCtrl30 : public beNDMWWindowCtrl {
public:
    int _bankMenu;                                 /* +84 */
    IG_OBJECT_DEFINE(beNDMWShopCtrl30)
private:
    static igMetaField *k_bankMenu;
public:
    virtual void update();
};
}
}

#endif
