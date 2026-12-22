#ifndef DW4_GAME_NDMW_BENDMWSHOPCTRLEDITBIT_H
#define DW4_GAME_NDMW_BENDMWSHOPCTRLEDITBIT_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Enters an amount of BIT digit by digit, for the bank and for donations. 92 bytes. */
class beNDMWShopCtrlEditBit : public beNDMWWindowCtrl {
public:
    int _editBit;                                  /* +84 */
    int _editMax;                                  /* +88 */
    IG_OBJECT_DEFINE(beNDMWShopCtrlEditBit)
private:
    static igMetaField *k_editBit;
public:
    static igMetaField *k_editMax;
    virtual void update();
};
}
}

#endif
