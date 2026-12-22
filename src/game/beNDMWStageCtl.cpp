#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/StringPool.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/ndmw/beNDMWStageCtl.h"
#include "dw4/game/ndmw/beNDMWStageCtlInfo.h"
#include "dw4/game/bePadManager.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igStringObj.h"
#include <string.h>

#pragma push
#pragma readonly_strings on

namespace Gap {
namespace Bec {

void beNDMWStageCtl::prepare()
{
}

void beNDMWStageCtl::onAddRam(beBaseInfoRam *ram)
{
    beMessenger_RegisterReceiver((::beMessenger *)_messenger, (::beBaseInfoRam *)ram, "STAGECTL", 0, -1);
}

igMetaObject *beNDMWStageCtl::getInfoMeta()
{
    return beNDMWStageCtlInfo::getClassMeta();
}

void beNDMWStageCtl::updateRam(beBaseInfoRam *ram) {
    ::bePadData *pad;
    bool ok;
    switch (ram->_st0) {
    case 0: {
        if (_system->_isSResetEnable == 0) return;
        pad = bePadManager_GetPadForPlayer((::bePadManager *)_insight->getManagerByType(Gap::Bec::bePadManager::getClassMeta()), 0);
        int pressed = pad->_trigger;
        int held = pad->_button;
        ok = (pressed & 8) != 0 && (held & 1) != 0; /* Start while Select is held */
        if (!ok) return;
        ram->_st0++;
        ram->_st3 = 0; ram->_st2 = 0; ram->_st1 = 0;
        return;
    }
    case 1:
        if (_system->_isSResetEnable == 0) {
            ram->_st0 = 0;
            ram->_st3 = 0; ram->_st2 = 0; ram->_st1 = 0;
            return;
        }
        beMessenger_SendGroup((::beMessenger *)_messenger, "SOUND", "BGMSTOP");
        beMessenger_SendGroup((::beMessenger *)_messenger, "SOUND", "ENVSTOP");
        beMessenger_SendGroup((::beMessenger *)_messenger, "SOUND", "SESTOP");
        beMessenger_SendGroup((::beMessenger *)_messenger, "SUBWND", "ISRUN");
        if (beMessenger_GetBool((::beMessenger *)_messenger, 0) != 0) {
            beMessenger_SendGroup((::beMessenger *)_messenger, "SUBWND", "REMOVE");
            _insight->_window->getVisualContext()->setClearColor(0xFF000000);
            beMessenger_SelectGroup((::beMessenger *)_messenger, "LAYERCTL");
            beMessenger_AppendString((::beMessenger *)_messenger, "ALL");
            beMessenger_AppendString((::beMessenger *)_messenger, "DISPOFF");
            beMessenger_DispatchSelected((::beMessenger *)_messenger, "SWITCH");
        }
        ram->_st0++;
        ram->_st3 = 0; ram->_st2 = 0; ram->_st1 = 0;
        return;
    case 2:
        beMessenger_SendGroup((::beMessenger *)_messenger, "SUBWND", "ISRUN");
        if (beMessenger_GetBool((::beMessenger *)_messenger, 0) != 0) return;
        beMessenger_SelectGroup((::beMessenger *)_messenger, "LAYERCTL");
        beMessenger_AppendString((::beMessenger *)_messenger, "ALL");
        beMessenger_AppendString((::beMessenger *)_messenger, "DISPOFF");
        beMessenger_DispatchSelected((::beMessenger *)_messenger, "SWITCH");
        beMessenger_SendGroup((::beMessenger *)_messenger, "MODELCTRL", "ONFREEZE");
        beMessenger_SendGroup((::beMessenger *)_messenger, "GENERATER", "ONFREEZE");
        beMessenger_SetFreezeTime((::beMessenger *)_messenger, 1);
    case 3:
    case 4:
        ram->_st0++;
        ram->_st3 = 0; ram->_st2 = 0; ram->_st1 = 0;
        return;
    case 5:
        beMessenger_SelectGroup((::beMessenger *)_messenger, "STAGECTL");
        beMessenger_AppendString((::beMessenger *)_messenger, "stagis10");
        beMessenger_DispatchSelected((::beMessenger *)_messenger, "NEXTSTAGE");
        break;
    }
}

int beNDMWStageCtl::onMessage(beBaseInfoRam *ram, beMessengerWork *message) {
    switch (beMessenger_ResolveEnumValue((::beMessenger *)_messenger, beNDMWStageCtlInfo_GetMessageEnum(), (const char *)message->_message)) {
    case 0: {
        igSmartPointer<igStringObj> stageName((igStringObj *)_system->_globalStrObj, kRetainReference);
        igStringObj_Set(stageName.p, beMessenger_GetString((::beMessenger *)_messenger, 0));
        /* matching construct: variant search — held as its base type the name is a copy of its own and takes s2 */
        igObject *name = (igObject *)stageName.p;
        int length = ((igStringObj *)name)->_length;
        igStringObj_Insert((igStringObj *)name, (char *)".igb", length, strlen(".igb"));
        _insight->_window->getVisualContext()->setClearColor(0xFF000000);
        beMessenger_SendGroup((::beMessenger *)_messenger, "SOUND", "SESTOP");
        beMessenger_SendGroup((::beMessenger *)_messenger, "SOUND", "ENVSTOP");
        const char *text = stageName.p->_buffer == 0 ? g_stringObjEmptyText : (const char *)stageName.p->_buffer;
        beSystem *system = _system;
        (igStringRef &)system->_nextStage = text;
        _system->_isStageLoop = 0;
        return 1;
    }
    case 1:
        if (beMessenger_GetStringCount((::beMessenger *)_messenger) > 0) {
            const char *command = beMessenger_GetString((::beMessenger *)_messenger, 0);
            bePadManager *padManager = (bePadManager *)_insight->getManagerByType(Gap::Bec::bePadManager::getClassMeta());
            if (strcmp(command, "ENABLE") == 0) {
                padManager->_isPadDisable = 0;
            } else if (strcmp(command, "DISABLE") == 0) {
                padManager->_isPadDisable = 1;
            } else if (strcmp(command, "STATUS") == 0) {
                beMessenger_ClearBool((::beMessenger *)_messenger);
                beMessenger_AppendBool((::beMessenger *)_messenger, padManager->_isPadDisable);
            }
        }
        return 1;
    case 2:
        beMessenger_AppendBool((::beMessenger *)_messenger, ram->_st0 != 0);
        return 1;
    default:
        return 0;
    }
}
}
}

#pragma pop
