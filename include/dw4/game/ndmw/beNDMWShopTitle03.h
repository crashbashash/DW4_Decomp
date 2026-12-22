#ifndef DW4_GAME_NDMW_BENDMWSHOPTITLE03_H
#define DW4_GAME_NDMW_BENDMWSHOPTITLE03_H

#include "dw4/game/ndmw/beNDMWWindowTitle.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The empty message window of the shops. 80 bytes. */
class beNDMWShopTitle03 : public beNDMWWindowTitle {
public:
    IG_OBJECT_DEFINE(beNDMWShopTitle03)
    virtual void setup();
};
}
}

#endif
