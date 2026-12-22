#ifndef DW4_GAME_NDMW_BENDMWSTATUSTITLE00_H
#define DW4_GAME_NDMW_BENDMWSTATUSTITLE00_H

#include "dw4/game/ndmw/beNDMWWindowTitle.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The background of the status screen. 80 bytes. */
class beNDMWStatusTitle00 : public beNDMWWindowTitle {
public:
    IG_OBJECT_DEFINE(beNDMWStatusTitle00)
    virtual void setup();
};
}
}

#endif
