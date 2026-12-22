#ifndef DW4_GAME_NDMW_BENDMWSTATUSSELECT01_H
#define DW4_GAME_NDMW_BENDMWSTATUSSELECT01_H

#include "dw4/game/ndmw/beNDMWWindowSelect.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The second menu of the status screen: equipment, techniques or folder. 112 bytes. */
class beNDMWStatusSelect01 : public beNDMWWindowSelect {
public:
    IG_OBJECT_DEFINE(beNDMWStatusSelect01)
    virtual void setup();
};
}
}

#endif
