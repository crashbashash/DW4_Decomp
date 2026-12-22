#include "dw4/game/beLightCtrl.h"
#include "dw4/game/beLightCtrlInfo.h"
#include "dw4/game/beMessenger.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igMath.h"
#include "dw4/attrs/igLightAttr.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igNamedObject.h"

namespace Gap {
namespace Bec {

void beLightCtrl::prepare()
{
}

igMetaObject *beLightCtrl::getInfoMeta()
{
    return beLightCtrlInfo::getClassMeta();
}

void beLightCtrl::onAddRam(beBaseInfoRam *ram)
{
    _messenger->registerReceiverFromInfo(ram, "LIGHTCTRL");
}

void beLightCtrl::updateRam(beBaseInfoRam *ram)
{
}

bool beLightCtrl::onMessageText(beBaseInfoRam *ram, const char *message) {
    beLightCtrlInfo *info = (beLightCtrlInfo *)ram->_parentInfo;
    switch (_messenger->resolveEnumValue(getMsgActionMetaEnum(), message)) {
    case SETCOLOR: {
        const char *name = _messenger->getString(0);
        igVec3f ambient = _messenger->getVec3(0);
        igVec3f diffuse = _messenger->getVec3(1);
        igVec3f specular = _messenger->getVec3(2);
        igVec4f colour;
        igLightSet *lightSet = info->_lightSetList->search((igStringMetaField *)igNamedObject::k_name, name);
        if (lightSet != 0) {
            igLightAttr *light = lightSet->_lights->get(0);
            colour[3] = 1.0f;
            colour.set(ambient);
            light->setAmbient(colour);
            colour.set(diffuse);
            light->setDiffuse(colour);
            colour.set(specular);
            light->setSpecular(colour);
        }
        return 1;
    }
    default:
        return 0;
    }
}
}
}
