#ifndef DW4_GAME_NDMW_BENDMWWINDOWTITLE_H
#define DW4_GAME_NDMW_BENDMWWINDOWTITLE_H

#include "dw4/game/ndmw/beNDMWWindow.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* A window that only shows something. 80 bytes. */
class beNDMWWindowTitle : public beNDMWWindow {
public:
    IG_ABSTRACT_OBJECT_DEFINE(beNDMWWindowTitle)
    virtual void update();
    virtual void setup() = 0;
};
}
}

#endif
