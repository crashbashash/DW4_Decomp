#ifndef DW4_GAME_NDMW_BENDMWMDLMAPCURSOR_H
#define DW4_GAME_NDMW_BENDMWMDLMAPCURSOR_H

#include "dw4/game/beModelCtrl.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The players' marks on the map. 44 bytes. */
class beNDMWMdlMapCursor : public beModelCtrl {
public:
    IG_OBJECT_DEFINE(beNDMWMdlMapCursor)
    virtual bool isKind(const char *kind);
    virtual void onGenerate(beBaseInfoRam *ram);
    virtual void onUpdateRam(beBaseInfoRam *ram);
};
}
}

#endif
