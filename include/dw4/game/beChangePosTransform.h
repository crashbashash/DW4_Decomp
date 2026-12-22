#ifndef DW4_GAME_BECHANGEPOSTRANSFORM_H
#define DW4_GAME_BECHANGEPOSTRANSFORM_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Bec {
/* Keeps a node of the stage in the middle between the players, as long as none is more than 40 units from it.
 * 44 bytes. */
class beChangePosTransform : public beBaseInfoManager {
public:
    igVec3f _oldPos;                               /* +32 */
    IG_OBJECT_DEFINE(beChangePosTransform)
    static igMetaField *k_oldPos;
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
};
}
}

#endif
