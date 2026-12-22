#ifndef DW4_GAME_BEMODELCTRLINFORIDEON2_H
#define DW4_GAME_BEMODELCTRLINFORIDEON2_H

#include "dw4/game/beModelCtrlInfoRideOn.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec3f.h"

struct igMatrix44f;

namespace Gap {
namespace Bec {
/* A conveyor, which moves whoever stands on it. 96 bytes. */
class beModelCtrlInfoRideOn2 : public beModelCtrlInfoRideOn {
public:
    igVec3f _vector;                               /* +84 */
    IG_OBJECT_DEFINE(beModelCtrlInfoRideOn2)
    static igMetaField *k_modelRamNo;
    static igMetaField *k_vector;
    virtual void move(igMatrix44f *matrix);
};
}
}

#endif
