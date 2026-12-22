#ifndef DW4_GAME_NDMW_BENDMWSHOPTITLE00_H
#define DW4_GAME_NDMW_BENDMWSHOPTITLE00_H

#include "dw4/game/ndmw/beNDMWWindowTitle.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The background of the shops. 80 bytes. */
class beNDMWShopTitle00 : public beNDMWWindowTitle {
public:
    IG_OBJECT_DEFINE(beNDMWShopTitle00)
    virtual void setup();
};
}
}

#endif
