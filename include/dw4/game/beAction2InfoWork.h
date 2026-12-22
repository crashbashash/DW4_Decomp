#ifndef DW4_GAME_BEACTION2INFOWORK_H
#define DW4_GAME_BEACTION2INFOWORK_H

#include "dw4/core/igObject.h"
#include "dw4/attrs/igBlendStateAttr.h"
#include "dw4/attrs/igColorAttr.h"
#include "dw4/attrs/igLightingStateAttr.h"
#include "dw4/attrs/igTextureStateAttr.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beAction2Data.h"

namespace Gap {
namespace Bec {
/* How far a figure has got in its action. 96 bytes. */
class beAction2InfoWork : public igObject {
public:
    igSmartPointer<beAction2Data> _comData;        /* +8 */
    int _comIndex;                                 /* +12 */
    bool _isNoHokan;                               /* +16 */
    bool _isMotion;                                /* +17 */
    char _pad18[2];
    int _motionSt0;                                /* +20 */
    bool _motionIsEnd;                             /* +24 */
    char _pad25[3];
    int _jointSt0;                                 /* +28 */
    long long _jointStartTimeL;                    /* +32 */
    long long _jointEndTimeL;                      /* +40 */
    bool _jointIsEnd;                              /* +48 */
    char _pad49[3];
    int _fadeSt0;                                  /* +52 */
    float _fadeLimitValue;                         /* +56 */
    float _fadeAddValue;                           /* +60 */
    float _fadeValue;                              /* +64 */
    int _waitSt0;                                  /* +68 */
    int _flashSt0;                                 /* +72 */
    bool _isFreeze;                                /* +76 */
    char _pad77[3];
    igSmartPointer<igColorAttr> _colorAttr;        /* +80 */
    igSmartPointer<igBlendStateAttr> _blendStateAttr; /* +84 */
    igSmartPointer<igTextureStateAttr> _textureStateAttr; /* +88 */
    igSmartPointer<igLightingStateAttr> _lightingStateAttr; /* +92 */
    IG_OBJECT_DEFINE(beAction2InfoWork)
private:
    static igMetaField *k_comData;
public:
    static igMetaField *k_comIndex;
    static igMetaField *k_isNoHokan;
    static igMetaField *k_isMotion;
    static igMetaField *k_motionSt0;
    static igMetaField *k_motionIsEnd;
    static igMetaField *k_jointSt0;
    static igMetaField *k_jointStartTimeL;
    static igMetaField *k_jointEndTimeL;
    static igMetaField *k_jointIsEnd;
    static igMetaField *k_fadeSt0;
    static igMetaField *k_fadeLimitValue;
    static igMetaField *k_fadeAddValue;
    static igMetaField *k_fadeValue;
    static igMetaField *k_waitSt0;
    static igMetaField *k_flashSt0;
    static igMetaField *k_isFreeze;
    static igMetaField *k_colorAttr;
    static igMetaField *k_blendStateAttr;
    static igMetaField *k_textureStateAttr;
    static igMetaField *k_lightingStateAttr;
};
}
}

#endif
