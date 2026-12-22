#include "dw4/game/beChangePosTransform.h"
#include "dw4/game/beChangePosTransformInfo.h"
#include "dw4/game/beChangePosTransformInfoRam.h"
#include "dw4/game/beMessenger.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/game/stateSteps.h"

namespace Gap {
namespace Bec {

/* Called when the manager begins and when its infos go. Others look up a manager or let go of their things here; this one has neither. */
void beChangePosTransform::prepare()
{
}

igMetaObject *beChangePosTransform::getInfoMeta()
{
    return beChangePosTransformInfo::getClassMeta();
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

/* State 0 puts the transform at the players' centre. State 1 follows the centre while every player is within
 * 40 units of it on the ground plane, and otherwise holds the last position. */
void beChangePosTransform::updateRam(beBaseInfoRam *ram)
{
    beChangePosTransformInfoRam *info = (beChangePosTransformInfoRam *)ram;
    igVec3f translations[4];
    switch (info->_st0) {
    case 0: {
        igVec3f centre = g_vec3Zero;
        _messenger->sendGroup("PLAYER", "GETMATRIX");
        if (_messenger->getMatrixCount() != 0) {
            int count = _messenger->getMatrixCount();
            for (int i = 0; i < count; i++) {
                igVec3f translation;
                igMatrix44f playerMatrix = _messenger->getMatrix(i);
                playerMatrix.getTranslation(translation);
                centre[0] += translation[0];
                centre[1] += translation[1];
                centre[2] += translation[2];
            }
            DivideByCount(centre, count);
        }
        igMatrix44f &transformMatrix = info->_transform->_m;
        _oldPos = centre;
        transformMatrix.setTranslation(centre);
        nextState(info);
        break;
    }
    case 1: {
        _messenger->sendGroup("PLAYER", "GETMATRIX");
        if (_messenger->getMatrixCount() != 0) {
            igVec3f centre = g_vec3Zero;
            int count = _messenger->getMatrixCount();
            for (int i = 0; i < count; i++) {
                igMatrix44f playerMatrix = _messenger->getMatrix(i);
                playerMatrix.getTranslation(translations[i]);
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
            igMatrix44f &transformMatrix = info->_transform->_m;
            if (allNear == false) {
                transformMatrix.setTranslation(_oldPos);
            } else {
                _oldPos = centre;
                transformMatrix.setTranslation(centre);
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
