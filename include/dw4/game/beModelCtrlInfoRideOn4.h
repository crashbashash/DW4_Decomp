#ifndef DW4_GAME_BEMODELCTRLINFORIDEON4_H
#define DW4_GAME_BEMODELCTRLINFORIDEON4_H

#include "dw4/game/beModelCtrlInfoRideOn.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec3f.h"

struct igMatrix44f;

namespace Gap {
namespace Bec {
/* A slippery floor: each step is blended with the one before, so that the model on it slides on. 120 bytes. */
class beModelCtrlInfoRideOn4 : public beModelCtrlInfoRideOn {
public:
    igVec3f _oldPlayerPos;                         /* +84 */
    igVec3f _vector;                               /* +96 */
    float _scalar;                                 /* +108 */
    float _limitter;                               /* +112 */
    int _isFirst;                                  /* +116 */
    IG_OBJECT_DEFINE(beModelCtrlInfoRideOn4)
    static igMetaField *k_modelRamNo;
    static igMetaField *k_oldPlayerPos;
    static igMetaField *k_vector;
    static igMetaField *k_scalar;
    static igMetaField *k_limitter;
    static igMetaField *k_isFirst;
    virtual void move(igMatrix44f *matrix);
};
}
}

#endif
