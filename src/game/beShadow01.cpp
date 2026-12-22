#include "dw4/support/reflected.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/attrs/igLightAttrDispatchView.h"
#include "dw4/game/beBaseInfoManager.h"
#include "dw4/game/beShadow01.h"
#include "dw4/game/beShadow01Info.h"
#include "dw4/game/beTargetObj.h"
#include "dw4/core/igDataLists.h"
#include "dw4/scenegraph/igGroup.h"
#include "dw4/attrs/igLightAttr.h"
#include "dw4/core/igObject.h"
#include "dw4/scenegraph/igProjectiveShadowShader.h"

extern "C" igMetaObject *beShadow01_GetMeta(void);
struct ReleaseRef { static inline void go(igObject *object) {
    igObject::release(object);
} };

namespace Gap {
namespace Bec {

void beShadow01::prepare() {
    _svInfoList->removeAll();
    _svInfoList->setCapacity(0);
    _savePos.set(0.0f, 0.0f, 0.0f);
}

igMetaObject *beShadow01::getInfoMeta()
{
    return Gap::Bec::beShadow01Info::getClassMeta();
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

bool beShadow01::appendInfo(igInfo *info) {
    if (info->isOfType(Gap::Bec::beShadow01Info::getClassMeta())) {
        beShadow01Info *shadowInfo = (beShadow01Info *)info;
        igProjectiveShadowShader *shader = shadowInfo->_projShadowShader;
        if (shader != 0) {
            shader->_drawReceiver = 0;
            shader->_useOrthographic = 1;
            shader->_blurState = 0;
            shader->_cutoff = 22.5f;
            if (shader->_top == 5.0f) {
                shader->_top = 100.0f;
                shader->_bottom = -100.0f;
                shader->_right = 100.0f;
                shader->_left = -100.0f;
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
}
}

/* True when the vectors differ in any component. */
static inline bool Vec3Differs(const igVec3f &a, const igVec3f &b) {
    return a[0] != b[0] || a[1] != b[1] || a[2] != b[2];
}

/* Copy a three-float vector; the source pointer shares &centre.y / &centre.z between the two copies. */
static inline void Vec3Copy(float *dst, const float *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

namespace Gap {
namespace Bec {

/* Per-frame update: on the first frame attach the shadow casters and initialise the shader,
 * then keep the shadow light 200 units above the players' centre. */
void beShadow01::updateRam(beBaseInfoRam *ram) {
    beShadow01Info *info = (beShadow01Info *)ram->_parentInfo;
    igVec3f centre;

    switch (ram->_st0) { /* the step counter: one first-frame step (retail beqz/b pair of a switch) */
    case 0: {
        igProjectiveShadowShader *shader;
        attachPendingInfos(info);
        shader = info->_projShadowShader;
        shader->initializeInternalState();
        shader->getShadowTextureFunctionAttr()->_mode = 0;
        ram->_st0++;
        ram->_st3 = 0;
        ram->_st2 = 0;
        ram->_st1 = 0;
        break;
    }
    }
    if (beTargetObj_GetPlayerCentre(centre.vec)) {
        centre[1] += 200.0f;
        /* matching construct: fdiff — the saved-position reference is a variable of its own, so its address
         * (addiu a0,s2,36) is kept for the second and third compares. */
        igVec3f &saved = _savePos;
        if (Vec3Differs(centre, saved)) {
            ::igLightAttr *light = (::igLightAttr *)info->_projShadowShader->_light.get();
            float *direction = (float *)((char *)light + g_igLightAttr_directionMetaField->_offset);
            ((igLightAttrDispatchView *)light)->setPosition(centre.vec);
            Vec3Copy(light->_cachedPosition, centre.vec);
            Vec3Copy(light->_cachedDirection, direction);
            Vec3Copy(_savePos.vec, centre.vec);
        }
    }
}
}
}

igMetaObject *beShadow01_GetMeta(void)
{
    return Gap::Bec::beShadow01::getClassMeta();
}
