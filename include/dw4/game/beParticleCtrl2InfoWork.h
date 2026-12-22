#ifndef DW4_GAME_BEPARTICLECTRL2INFOWORK_H
#define DW4_GAME_BEPARTICLECTRL2INFOWORK_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beModelCtrlNode2.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Bec {
/* 24 bytes */
class beParticleCtrl2InfoWork : public igObject {
public:
    igSmartPointer<beModelCtrlNode2> _positionLockNode; /* +8 */
    igVec3f _positionLockOffset;                   /* +12 */
    IG_OBJECT_DEFINE(beParticleCtrl2InfoWork)
private:
    static igMetaField *k_positionLockNode;
public:
    static igMetaField *k_positionLockOffset;
};
}
}

#endif
