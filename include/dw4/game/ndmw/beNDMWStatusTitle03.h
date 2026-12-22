#ifndef DW4_GAME_NDMW_BENDMWSTATUSTITLE03_H
#define DW4_GAME_NDMW_BENDMWSTATUSTITLE03_H

#include "dw4/game/ndmw/beNDMWWindowTitle.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Which button does what. 80 bytes. */
class beNDMWStatusTitle03 : public beNDMWWindowTitle {
public:
    IG_OBJECT_DEFINE(beNDMWStatusTitle03)
    virtual void setup();
    void setCancelPromptEnabled(int enabled);
};
}
}

#endif
