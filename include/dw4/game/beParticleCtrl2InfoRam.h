#ifndef DW4_GAME_BEPARTICLECTRL2INFORAM_H
#define DW4_GAME_BEPARTICLECTRL2INFORAM_H

#include "dw4/game/beBaseInfoRam.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/ParticleTimer.h"
#include "dw4/game/beParticleCtrl2InfoWork.h"
#include "dw4/scenegraph/igTransform.h"

namespace Gap {
namespace Bec {
/* 56 bytes */
class beParticleCtrl2InfoRam : public beBaseInfoRam {
public:
    igSmartPointer<igTransform> _transform;        /* +44 */
    igSmartPointer<ParticleTimer> _particleTimer;  /* +48 */
    igSmartPointer<beParticleCtrl2InfoWork> _work; /* +52 */
    IG_OBJECT_DEFINE(beParticleCtrl2InfoRam)
    static igMetaField *k_transform;
    static igMetaField *k_particleTimer;
    static igMetaField *k_work;
};
}
}

#endif
