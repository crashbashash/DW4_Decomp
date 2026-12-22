#ifndef DW4_GAME_NDMW_BENDMWSTATUSSELECT00_H
#define DW4_GAME_NDMW_BENDMWSTATUSSELECT00_H

#include "dw4/game/ndmw/beNDMWWindowSelect.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The first menu of the status screen. 112 bytes. */
class beNDMWStatusSelect00 : public beNDMWWindowSelect {
public:
    IG_OBJECT_DEFINE(beNDMWStatusSelect00)
    virtual void setup();
};
}
}

#endif
