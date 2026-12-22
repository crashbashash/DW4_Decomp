#ifndef DW4_GAME_NDMW_BENDMWSHOPSELECT03_H
#define DW4_GAME_NDMW_BENDMWSHOPSELECT03_H

#include "dw4/game/ndmw/beNDMWWindowSelect.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* A message in the talk window, to be closed with a button. 112 bytes. */
class beNDMWShopSelect03 : public beNDMWWindowSelect {
public:
    IG_OBJECT_DEFINE(beNDMWShopSelect03)
    virtual void setup();
};
}
}

#endif
