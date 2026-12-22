#ifndef DW4_GAME_BEACTIONSTARTERDATA2_H
#define DW4_GAME_BEACTIONSTARTERDATA2_H

#include "dw4/game/beActionStarterData.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Bec {
/* An effect of an action, as beActionStarterData, that is also turned. 48 bytes. */
class beActionStarterData2 : public beActionStarterData {
public:
    igVec3f _rotation;                             /* +36 */
    IG_OBJECT_DEFINE(beActionStarterData2)
private:
    static igMetaField *k_rotation;
};
}
}

#endif
