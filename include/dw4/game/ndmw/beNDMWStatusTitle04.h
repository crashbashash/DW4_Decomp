#ifndef DW4_GAME_NDMW_BENDMWSTATUSTITLE04_H
#define DW4_GAME_NDMW_BENDMWSTATUSTITLE04_H

#include "dw4/game/ndmw/beNDMWWindowTitle.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The name of the present screen. 80 bytes. */
class beNDMWStatusTitle04 : public beNDMWWindowTitle {
public:
    IG_OBJECT_DEFINE(beNDMWStatusTitle04)
    virtual void setup();
};
}
}

#endif
