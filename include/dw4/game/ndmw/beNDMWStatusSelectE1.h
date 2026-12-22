#ifndef DW4_GAME_NDMW_BENDMWSTATUSSELECTE1_H
#define DW4_GAME_NDMW_BENDMWSTATUSSELECTE1_H

#include "dw4/game/ndmw/beNDMWWindowSelect.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* A cursor over lines that the window itself shows. 112 bytes. */
class beNDMWStatusSelectE1 : public beNDMWWindowSelect {
public:
    IG_OBJECT_DEFINE(beNDMWStatusSelectE1)
    virtual void setup();
};
}
}

#endif
