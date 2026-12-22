#ifndef DW4_GAME_BEMODELCTRLINFO_H
#define DW4_GAME_BEMODELCTRLINFO_H

#include "dw4/game/beBaseInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* A kind of model and whose it is: a player's, an enemy's, a bullet, an item. 32 bytes. */
class beModelCtrlInfo : public beBaseInfo {
public:
    igStringRef _kindString;                       /* +28 */
    IG_OBJECT_DEFINE(beModelCtrlInfo)
    static igMetaField *k_kindString;
};
}
}

#endif
