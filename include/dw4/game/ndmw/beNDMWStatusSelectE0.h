#ifndef DW4_GAME_NDMW_BENDMWSTATUSSELECTE0_H
#define DW4_GAME_NDMW_BENDMWSTATUSSELECTE0_H

#include "dw4/game/ndmw/beNDMWWindowSelect.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* A question with its answers in the message window. 112 bytes. */
class beNDMWStatusSelectE0 : public beNDMWWindowSelect {
public:
    IG_OBJECT_DEFINE(beNDMWStatusSelectE0)
    virtual void setup();
};
}
}

#endif
