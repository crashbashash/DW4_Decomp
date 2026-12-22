#ifndef DW4_GAME_BECRIFXXBDATA_H
#define DW4_GAME_BECRIFXXBDATA_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* 56 bytes */
class beCriFxXbData : public igObject {
public:
    int _lRoom;                                    /* +8 */
    int _lRoomHF;                                  /* +12 */
    float _flRoomRolloffFactor;                    /* +16 */
    float _flDecayTime;                            /* +20 */
    float _flDecayHFRatio;                         /* +24 */
    int _lReflections;                             /* +28 */
    float _flReflectionsDelay;                     /* +32 */
    int _lReverb;                                  /* +36 */
    float _flReverbDelay;                          /* +40 */
    float _flDiffusion;                            /* +44 */
    float _flDensity;                              /* +48 */
    float _flHFReference;                          /* +52 */
    IG_OBJECT_DEFINE(beCriFxXbData)
private:
    static igMetaField *k_lRoom;
public:
    static igMetaField *k_lRoomHF;
    static igMetaField *k_flRoomRolloffFactor;
    static igMetaField *k_flDecayTime;
    static igMetaField *k_flDecayHFRatio;
    static igMetaField *k_lReflections;
    static igMetaField *k_flReflectionsDelay;
    static igMetaField *k_lReverb;
    static igMetaField *k_flReverbDelay;
    static igMetaField *k_flDiffusion;
    static igMetaField *k_flDensity;
    static igMetaField *k_flHFReference;
};
}
}

#endif
