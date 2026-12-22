#ifndef DW4_GAME_NDMW_BENDMWSTATUSTITLE01_H
#define DW4_GAME_NDMW_BENDMWSTATUSTITLE01_H

#include "dw4/game/ndmw/beNDMWWindowTitle.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The player's face, name and values. 80 bytes. */
class beNDMWStatusTitle01 : public beNDMWWindowTitle {
public:
    IG_OBJECT_DEFINE(beNDMWStatusTitle01)
    virtual void setup();
    void showDigimonFace();
    void showStatusLayout();
    void showShopLayout();
};
}
}

#endif
