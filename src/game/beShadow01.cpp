#include "dw4/attrs/igTextureFunctionAttr.h"
#include "dw4/game/beShadow01.h"
#include "dw4/game/beTargetObj.h"
#include "dw4/gfx/igPsx2MultiTextureExt.h"
#include "dw4/maths/igVec3fMetaField.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/attrs/igLightAttr.h"
#include "dw4/core/igObject.h"
#include "dw4/game/stateSteps.h"

namespace Gap {
namespace Bec {

void beShadow01::prepare() {
    _svInfoList->removeAll();
    _svInfoList->setCapacity(0);
    _savePos.set(0.0f, 0.0f, 0.0f);
}

igMetaObject *beShadow01::getInfoMeta()
{
    return beShadow01Info::getClassMeta();
}

/* Adds the casters and receivers of the infos that arrived before a shader was there to info's shader, then
 * empties the list that kept them. */
void beShadow01::attachPendingInfos(beShadow01Info *info) {
    igProjectiveShadowShader *shader = info->_projShadowShader;
    int count = _svInfoList->getCount();
    for (int i = 0; i < count; i++) {
        beShadow01Info *pending = _svInfoList->get(i);
        if (pending->_casterNode != 0) {
            shader->_shadowCasters->append(pending->_casterNode);
        }
        if (pending->_receiverNode != 0) {
            shader->appendChild(pending->_receiverNode);
        }
    }
    _svInfoList->removeAll();
    _svInfoList->setCapacity(0);
}

/* Half the angle of the shadow's light, in degrees, and how far the shadow reaches to every side; a shader that comes with 5 gets the latter. */
#define SHADOW_HALF_ANGLE 22.5f
#define SMALL_EXTENT 5.0f
#define SHADOW_EXTENT 100.0f

/* Takes a shadow. One with a shader is set up and gets the casters and receivers that came before it; one without waits for the next shader. */
bool beShadow01::appendInfo(igInfo *info) {
    if (info->isOfType(beShadow01Info::getClassMeta())) {
        beShadow01Info *shadowInfo = (beShadow01Info *)info;
        igProjectiveShadowShader *shader = shadowInfo->_projShadowShader;
        if (shader != 0) {
            shader->_drawReceiver = 0;
            shader->_useOrthographic = 1;
            shader->_blurState = 0;
            shader->_cutoff = SHADOW_HALF_ANGLE;
            if (shader->_top == SMALL_EXTENT) {
                shader->_top = SHADOW_EXTENT;
                shader->_bottom = -SHADOW_EXTENT;
                shader->_right = SHADOW_EXTENT;
                shader->_left = -SHADOW_EXTENT;
            }
            attachPendingInfos(shadowInfo);
            beBaseInfoManager::appendInfo(info);
        } else {
            _svInfoList->append(shadowInfo);
        }
        return 1;
    }
    return 0;
}

/* Per-frame update: on the first frame attach the shadow casters and initialise the shader,
 * then keep the shadow light 200 units above the players' centre. */
void beShadow01::updateRam(beBaseInfoRam *ram) {
    beShadow01Info *info = (beShadow01Info *)ram->_parentInfo;
    igVec3f centre;
    switch (ram->_st0) {
    case 0: {
        attachPendingInfos(info);
        igProjectiveShadowShader *shader = info->_projShadowShader;

        shader->initializeInternalState();
        shader->getShadowTextureFunctionAttr()->_mode = igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_REPLACE;
        nextState(ram);
        break;
    }
    }
    if (beTargetObj::getPlayerCentre(centre)) {
        centre[1] += 200.0f;
        if (centre != getSavePos()) {
            igLightAttr *light = info->_projShadowShader->_light;
            const igVec3f &direction = ((igVec3fMetaField *)g_igLightAttr_directionMetaField)->get(light);
            light->setPosition(centre);
            light->_cachedPosition = centre;
            light->_cachedDirection = direction;
            _savePos = centre;
        }
    }
}
}
}
