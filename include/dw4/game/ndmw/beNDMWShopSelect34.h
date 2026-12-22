#ifndef DW4_GAME_NDMW_BENDMWSHOPSELECT34_H
#define DW4_GAME_NDMW_BENDMWSHOPSELECT34_H

#include "dw4/game/ndmw/beNDMWWindowSelect.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The cursor over the digits of an amount. 112 bytes. */
class beNDMWShopSelect34 : public beNDMWWindowSelect {
public:
    IG_OBJECT_DEFINE(beNDMWShopSelect34)
    virtual void setup();
    void showValueDigits(int mode, int value);
    void showPaddedDigits(int value, unsigned int digits, const char *slotFormat);
};
}
}

#endif
