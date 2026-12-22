#ifndef DW4_GAME_NDMW_BENDMWMDLENEMY_H
#define DW4_GAME_NDMW_BENDMWMDLENEMY_H

#include "dw4/game/ndmw/beNDMWMdlPEBase.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The enemies. 44 bytes. */
class beNDMWMdlEnemy : public beNDMWMdlPEBase {
public:
    IG_OBJECT_DEFINE(beNDMWMdlEnemy)
    virtual bool isKind(const char *kind);
    virtual void onGenerate(beBaseInfoRam *ram);
    virtual void registerReceiver(beBaseInfoRam *ram);
    virtual void onSequenceChange(beBaseInfoRam *ram);
};
}
}

#endif
