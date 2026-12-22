#ifndef DW4_GAME_NDMW_BENDMWSTATUSTITLE02_H
#define DW4_GAME_NDMW_BENDMWSTATUSTITLE02_H

#include "dw4/game/ndmw/beNDMWWindowTitle.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The empty message window. 80 bytes. */
class beNDMWStatusTitle02 : public beNDMWWindowTitle {
public:
    IG_OBJECT_DEFINE(beNDMWStatusTitle02)
    virtual void setup();
};
}
}

#endif
