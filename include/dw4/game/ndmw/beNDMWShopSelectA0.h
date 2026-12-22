#ifndef DW4_GAME_NDMW_BENDMWSHOPSELECTA0_H
#define DW4_GAME_NDMW_BENDMWSHOPSELECTA0_H

#include "dw4/game/ndmw/beNDMWWindowSelect.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The cursor over the pages of the card album. 112 bytes. */
class beNDMWShopSelectA0 : public beNDMWWindowSelect {
public:
    IG_OBJECT_DEFINE(beNDMWShopSelectA0)
    virtual void setup();
};
}
}

#endif
