#ifndef DW4_GAME_NDMW_BENDMWSHOPSELECT52_H
#define DW4_GAME_NDMW_BENDMWSHOPSELECT52_H

#include "dw4/game/ndmw/beNDMWWindowSelect.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The cursor for how many pieces. 112 bytes. */
class beNDMWShopSelect52 : public beNDMWWindowSelect {
public:
    IG_OBJECT_DEFINE(beNDMWShopSelect52)
    virtual void setup();
};
}
}

#endif
