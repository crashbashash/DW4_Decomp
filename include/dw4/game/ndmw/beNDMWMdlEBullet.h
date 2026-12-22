#ifndef DW4_GAME_NDMW_BENDMWMDLEBULLET_H
#define DW4_GAME_NDMW_BENDMWMDLEBULLET_H

#include "dw4/game/beModelCtrl.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Enemies' bullets and techniques. 44 bytes. */
class beNDMWMdlEBullet : public beModelCtrl {
public:
    IG_OBJECT_DEFINE(beNDMWMdlEBullet)
    virtual bool isKind(const char *kind);
    virtual void onGenerate(beBaseInfoRam *ram);
    virtual void registerReceiver(beBaseInfoRam *ram);
};
}
}

#endif
