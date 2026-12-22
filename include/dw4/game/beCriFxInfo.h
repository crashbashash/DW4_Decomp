#ifndef DW4_GAME_BECRIFXINFO_H
#define DW4_GAME_BECRIFXINFO_H

#include "dw4/core/igInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beCriFxXbData.h"

namespace Gap {
namespace Bec {
/* 36 bytes */
class beCriFxInfo : public igInfo {
public:
    igStringRef _target;                           /* +20 */
    int _reverb;                                   /* +24 */
    int _delay;                                    /* +28 */
    igSmartPointer<beCriFxXbData> _xbFxParam;      /* +32 */
    IG_OBJECT_DEFINE(beCriFxInfo)
    static igMetaField *k_target;
    static igMetaField *k_reverb;
    static igMetaField *k_delay;
    static igMetaField *k_xbFxParam;
};
}
}

#endif
