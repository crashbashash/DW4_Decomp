#ifndef DW4_GAME_BECAMERACTRLINFORAMSHAKE_H
#define DW4_GAME_BECAMERACTRLINFORAMSHAKE_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Bec {
/* A shake of the camera that is going on. 64 bytes. */
class beCameraCtrlInfoRamShake : public beBaseInfoData {
public:
    bool _isFirst;                                 /* +16 */
    char _pad17[3];
    igVec3f _svEyePos;                             /* +20 */
    igVec3f _svIntPos;                             /* +32 */
    igStringRef _moveCode;                         /* +44 */
    float _value;                                  /* +48 */
    float _oneTime;                                /* +52 */
    float _endTime;                                /* +56 */
    int _movePoint;                                /* +60 */
    IG_OBJECT_DEFINE(beCameraCtrlInfoRamShake)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_isFirst;
    static igMetaField *k_svEyePos;
    static igMetaField *k_svIntPos;
    static igMetaField *k_moveCode;
    static igMetaField *k_value;
    static igMetaField *k_oneTime;
    static igMetaField *k_endTime;
    static igMetaField *k_movePoint;
};
}
}

#endif
