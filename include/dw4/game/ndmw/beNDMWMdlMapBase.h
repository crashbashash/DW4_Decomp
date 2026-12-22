#ifndef DW4_GAME_NDMW_BENDMWMDLMAPBASE_H
#define DW4_GAME_NDMW_BENDMWMDLMAPBASE_H

#include "dw4/game/beModelCtrl.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The map of a dungeon, moved so that the middle of the players stays in place. 44 bytes. */
class beNDMWMdlMapBase : public beModelCtrl {
public:
    IG_OBJECT_DEFINE(beNDMWMdlMapBase)
    virtual bool isKind(const char *kind);
    virtual void onGenerate(beBaseInfoRam *ram);
    virtual void registerReceiver(beBaseInfoRam *ram);
    virtual void onUpdateRam(beBaseInfoRam *ram);
};
}
}

#endif
