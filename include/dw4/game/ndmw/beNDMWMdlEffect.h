#ifndef DW4_GAME_NDMW_BENDMWMDLEFFECT_H
#define DW4_GAME_NDMW_BENDMWMDLEFFECT_H

#include "dw4/game/beModelCtrl.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Effects, which start on the model that makes them. 44 bytes. */
class beNDMWMdlEffect : public beModelCtrl {
public:
    IG_OBJECT_DEFINE(beNDMWMdlEffect)
    virtual bool isKind(const char *kind);
    virtual void onGenerate(beBaseInfoRam *ram);
    virtual void registerReceiver(beBaseInfoRam *ram);
};
}
}

#endif
