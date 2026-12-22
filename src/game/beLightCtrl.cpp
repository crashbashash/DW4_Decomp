#include "dw4/support/reflected.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igMath.h"
#include "dw4/attrs/igLightAttrDispatchView.h"
#include "dw4/game/beLightCtrl.h"
#include "dw4/game/beLightCtrlInfo.h"
#include "dw4/game/beMessenger.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igNamedObject.h"

extern "C" char LIGHTCTRL[];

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
    beMessenger_RegisterReceiverFromInfo((::beMessenger *)_messenger, (::beBaseInfoRam *)ram, LIGHTCTRL);
}

void beLightCtrl::updateRam(beBaseInfoRam *ram)
{
}

int beLightCtrl::onMessageText(beBaseInfoRam *ramArg, const char *message) {
    ::beBaseInfoRam *ram = (::beBaseInfoRam *)ramArg;
    ::beLightCtrlInfo *info;
    igLightAttrDispatchView *light;
    igLightAttrDispatchView **lights;
    int name;
    ::igLightSet *lightSet;
    info = (::beLightCtrlInfo *)ram->_parentInfo;
    switch (beMessenger_ResolveEnumValue((::beMessenger *)_messenger, beLightCtrl_GetMsgActionEnum(), message)) {
    case 0: {
        name = (int)(beMessenger_GetString((::beMessenger *)_messenger, 0));
        igVec3f ambient = beMessenger_GetVec3((::beMessenger *)_messenger, 0);
        igVec3f diffuse = beMessenger_GetVec3((::beMessenger *)_messenger, 1);
        igVec3f specular = beMessenger_GetVec3((::beMessenger *)_messenger, 2);
        igVec4f colour;
        lightSet = (::igLightSet *)((Gap::Core::igObjectList *)info->_lightSetList)->search((igStringMetaField *)igNamedObject::k_name, (const char *)name);
        if (lightSet != 0) {
            lights = (igLightAttrDispatchView **)((::igLightList *)lightSet->_lights)->_data;
            light = *lights;
            colour[3] = 1.0f;
            colour.set(ambient);
            light->setAmbient(colour.vec);
            colour.set(diffuse);
            light->setDiffuse(colour.vec);
            colour.set(specular);
            light->setSpecular(colour.vec);
        }
        return 1;
    }
    default:
        return 0;
    }
}
}
}
