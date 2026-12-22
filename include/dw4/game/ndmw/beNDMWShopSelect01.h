#ifndef DW4_GAME_NDMW_BENDMWSHOPSELECT01_H
#define DW4_GAME_NDMW_BENDMWSHOPSELECT01_H

#include "dw4/game/ndmw/beNDMWWindowSelect.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The menus and yes-or-no questions of the shops. 112 bytes. */
class beNDMWShopSelect01 : public beNDMWWindowSelect {
public:
    IG_OBJECT_DEFINE(beNDMWShopSelect01)
    virtual void setup();
};
}
}

#endif
