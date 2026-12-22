#ifndef DW4_GAME_BEMODELCTRLINFORIDEON3_H
#define DW4_GAME_BEMODELCTRLINFORIDEON3_H

#include "dw4/game/beModelCtrlInfoRideOn.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec3f.h"

struct igMatrix44f;

namespace Gap {
namespace Bec {
/* Quicksand, which pulls whoever stands on it towards its middle. 112 bytes. */
class beModelCtrlInfoRideOn3 : public beModelCtrlInfoRideOn {
public:
    igVec3f _worldPosition;                        /* +84 */
    float _minSpeed;                               /* +96 */
    float _maxSpeed;                               /* +100 */
    float _minKyori;                               /* +104 */
    float _maxKyori;                               /* +108 */
    IG_OBJECT_DEFINE(beModelCtrlInfoRideOn3)
    static igMetaField *k_modelRamNo;
    static igMetaField *k_worldPosition;
    static igMetaField *k_minSpeed;
    static igMetaField *k_maxSpeed;
    static igMetaField *k_minKyori;
    static igMetaField *k_maxKyori;
    virtual void move(igMatrix44f *matrix);
};
}
}

#endif
