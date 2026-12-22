#ifndef DW4_GAME_BEPARTICLECTRL2INFO_H
#define DW4_GAME_BEPARTICLECTRL2INFO_H

#include "dw4/game/beBaseInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igSwitch.h"

namespace Gap {
namespace Bec {
/* One particle effect and how long it runs. 48 bytes. */
class beParticleCtrl2Info : public beBaseInfo {
public:
    igSmartPointer<igSwitch> _mainSwitch;          /* +28 */
    igSmartPointer<igSwitch> _subSwitch;           /* +32 */
    float _endTimeFloat;                           /* +36 */
    long long _endTimeLong;                        /* +40 */
    IG_OBJECT_DEFINE(beParticleCtrl2Info)
    static igMetaField *k_mainSwitch;
    static igMetaField *k_subSwitch;
    static igMetaField *k_endTimeFloat;
    static igMetaField *k_endTimeLong;
};
}
}

#endif
