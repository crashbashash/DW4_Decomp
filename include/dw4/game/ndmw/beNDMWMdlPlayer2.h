#ifndef DW4_GAME_NDMW_BENDMWMDLPLAYER2_H
#define DW4_GAME_NDMW_BENDMWMDLPLAYER2_H

#include "dw4/game/beModelCtrl.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The backup chips: what is left of a beaten player, from which the others can raise him. 48 bytes. */
class beNDMWMdlPlayer2 : public beModelCtrl {
public:
    bePadManager *_padManager;                     /* +44 */
    IG_OBJECT_DEFINE(beNDMWMdlPlayer2)
    static igMetaField *k_padManager;
    virtual void begin();
    virtual bool isKind(const char *kind);
    virtual void onGenerate(beBaseInfoRam *ram);
    virtual void registerReceiver(beBaseInfoRam *ram);
    virtual void updateControl(beBaseInfoRam *ram);
    virtual bool onPreMessage(beBaseInfoRam *ram, const char *message);
};
}
}

#endif
