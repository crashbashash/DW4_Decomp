#include "dw4/support/reflected.h"
#pragma push
#pragma readonly_strings on
#include "dw4/maths/igVec3f.h"
#include "dw4/game/beChangePosTransform.h"
#include "dw4/game/beChangePosTransformInfo.h"
#include "dw4/game/beMessenger.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igMathConstants.h"

extern "C" igMetaObject *beChangePosTransform_GetMeta(void);

namespace Gap {
namespace Bec {

void beChangePosTransform::prepare()
{
}

igMetaObject *beChangePosTransform::getInfoMeta()
{
    return Gap::Bec::beChangePosTransformInfo::getClassMeta();
}
}
}

static inline void DivideByCount(igVec3f &v, int count)
{
    switch (count) {
    case 0:
    case 1:
        break;
    case 2:
        v[0] /= 2.0f;
        v[1] /= 2.0f;
        v[2] /= 2.0f;
        break;
    case 3:
        v[0] /= 3.0f;
        v[1] /= 3.0f;
        v[2] /= 3.0f;
        break;
    case 4:
        v[0] /= 4.0f;
        v[1] /= 4.0f;
        v[2] /= 4.0f;
        break;
    }
}

static inline bool IsFar(const igVec3f &a, const igVec3f &b)
{
    return (a[0] - b[0]) * (a[0] - b[0]) + (a[1] - b[1]) * (a[1] - b[1]) + (a[2] - b[2]) * (a[2] - b[2]) >= 40.0f * 40.0f;
}

namespace Gap {
namespace Bec {

/* State 0 puts the transform at the players' centre. State 1 follows the centre while every player is within
 * 40 units of it on the ground plane, and otherwise holds the last position. */
void beChangePosTransform::updateRam(beBaseInfoRam *ram)
{
    beChangePosTransformInfoRam *info = (beChangePosTransformInfoRam *)ram;
    igVec3f translations[4];
    switch (info->_st0) {
    case 0: {
        igVec3f centre = g_vec3Zero;
        beMessenger_SendGroup(_messenger, "PLAYER", "GETMATRIX");
        if (beMessenger_GetMatrixCount(_messenger) != 0) {
            int count = beMessenger_GetMatrixCount(_messenger);
            for (int i = 0; i < count; i++) {
                float playerMatrix[16];
                igVec3f translation;
                beMessenger_GetMatrix(playerMatrix, _messenger, i);
                igMatrix44f_GetTranslation(playerMatrix, (float *)&translation);
                centre[0] += translation[0];
                centre[1] += translation[1];
                centre[2] += translation[2];
            }
            DivideByCount(centre, count);
        }
        float *transformMatrix = info->_transform->_m.m;
        _oldPos = centre;
        igMatrix44f_SetTranslation(transformMatrix, centre.vec);
        info->_st0++;
        info->_st3 = 0;
        info->_st2 = 0;
        info->_st1 = 0;
        break;
    }
    case 1: {
        beMessenger_SendGroup(_messenger, "PLAYER", "GETMATRIX");
        if (beMessenger_GetMatrixCount(_messenger) != 0) {
            igVec3f centre = g_vec3Zero;
            int count = beMessenger_GetMatrixCount(_messenger);
            for (int i = 0; i < count; i++) {
                float playerMatrix[16];
                beMessenger_GetMatrix(playerMatrix, _messenger, i);
                igMatrix44f_GetTranslation(playerMatrix, (float *)&translations[i]);
                centre[0] += translations[i][0];
                centre[1] += translations[i][1];
                centre[2] += translations[i][2];
            }
            DivideByCount(centre, count);
            bool allNear = true;
            igVec3f flat = centre;
            flat[1] = 0.0f;
            for (int i = 0; i < count; i++) {
                translations[i][1] = 0.0f;
                if (IsFar(translations[i], flat)) {
                    allNear = false;
                    break;
                }
            }
            float *transformMatrix = info->_transform->_m.m;
            /* matching construct: hand search — `== false` tests the flag as an int (andi 0xff); `!allNear` does not */
            if (allNear == false) {
                igMatrix44f_SetTranslation(transformMatrix, _oldPos.vec);
            } else {
                _oldPos = centre;
                igMatrix44f_SetTranslation(transformMatrix, centre.vec);
            }
        }
        break;
    }
    case 2:
    case 3:
        break;
    }
}
}
}

igMetaObject *beChangePosTransform_GetMeta(void)
{
    return Gap::Bec::beChangePosTransform::getClassMeta();
}

#pragma pop
