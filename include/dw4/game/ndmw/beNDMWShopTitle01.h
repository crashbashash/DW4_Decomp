#ifndef DW4_GAME_NDMW_BENDMWSHOPTITLE01_H
#define DW4_GAME_NDMW_BENDMWSHOPTITLE01_H

#include "dw4/game/ndmw/beNDMWWindowTitle.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The title of the shops: says which of the ten is open. 80 bytes. */
class beNDMWShopTitle01 : public beNDMWWindowTitle {
public:
    IG_OBJECT_DEFINE(beNDMWShopTitle01)
    virtual void setup();
};
}
}

#endif
