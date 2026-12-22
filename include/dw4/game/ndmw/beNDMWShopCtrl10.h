#ifndef DW4_GAME_NDMW_BENDMWSHOPCTRL10_H
#define DW4_GAME_NDMW_BENDMWSHOPCTRL10_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Shop: raises a player's values or ability chips for X-Data. 92 bytes. */
class beNDMWShopCtrl10 : public beNDMWWindowCtrl {
public:
    int _xdataMenu;                                /* +84 */
    int _parameter;                                /* +88 */
    IG_OBJECT_DEFINE(beNDMWShopCtrl10)
private:
    static igMetaField *k_xdataMenu;
public:
    static igMetaField *k_parameter;
    virtual void update();
};
}
}

#endif
