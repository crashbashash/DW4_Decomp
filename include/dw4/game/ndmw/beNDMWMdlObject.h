#ifndef DW4_GAME_NDMW_BENDMWMDLOBJECT_H
#define DW4_GAME_NDMW_BENDMWMDLOBJECT_H

#include "dw4/game/beModelCtrl.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Every model without a kind of its own: doors, buttons and traps of a stage, windows, numbers and cursors.
 * 44 bytes. */
class beNDMWMdlObject : public beModelCtrl {
public:
    IG_OBJECT_DEFINE(beNDMWMdlObject)
    virtual bool isKind(const char *kind);
    virtual void onGenerate(beBaseInfoRam *ram);
    virtual void registerReceiver(beBaseInfoRam *ram);
};
}
}

#endif
