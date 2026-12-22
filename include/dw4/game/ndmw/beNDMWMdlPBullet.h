#ifndef DW4_GAME_NDMW_BENDMWMDLPBULLET_H
#define DW4_GAME_NDMW_BENDMWMDLPBULLET_H

#include "dw4/game/beModelCtrl.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Players' bullets and techniques. 44 bytes. */
class beNDMWMdlPBullet : public beModelCtrl {
public:
    IG_OBJECT_DEFINE(beNDMWMdlPBullet)
    virtual bool isKind(const char *kind);
    virtual void onGenerate(beBaseInfoRam *ram);
    virtual void registerReceiver(beBaseInfoRam *ram);
};
}
}

#endif
