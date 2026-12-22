#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/game/ndmw/beNDMWStageCtlInfo.h"
#include "dw4/core/igStringObj.h"
#include <string.h>

namespace Gap {
namespace Bec {

void beNDMWStageCtl::prepare()
{
}

void beNDMWStageCtl::onAddRam(beBaseInfoRam *ram)
{
    _messenger->registerReceiver(ram, "STAGECTL", 0, -1);
}

igMetaObject *beNDMWStageCtl::getInfoMeta()
{
    return beNDMWStageCtlInfo::getClassMeta();
}

void beNDMWStageCtl::updateRam(beBaseInfoRam *ram) {
    bePadData *pad;
    bool ok;
    switch (ram->_st0) {
    case 0: {
        if (_system->_isSResetEnable == 0) return;
        pad = ((bePadManager *)(_insight->getManagerByType(bePadManager::getClassMeta())))->getPadForPlayer(0);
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
        _messenger->sendGroup("SOUND", "BGMSTOP");
        _messenger->sendGroup("SOUND", "ENVSTOP");
        _messenger->sendGroup("SOUND", "SESTOP");
        _messenger->sendGroup("SUBWND", "ISRUN");
        if (_messenger->getBool(0) != 0) {
            _messenger->sendGroup("SUBWND", "REMOVE");
            _insight->_window->getVisualContext()->setClearColor(0xFF000000);
            _messenger->selectGroup("LAYERCTL");
            _messenger->appendString("ALL");
            _messenger->appendString("DISPOFF");
            _messenger->dispatchSelected("SWITCH");
        }
        ram->_st0++;
        ram->_st3 = 0; ram->_st2 = 0; ram->_st1 = 0;
        return;
    case 2:
        _messenger->sendGroup("SUBWND", "ISRUN");
        if (_messenger->getBool(0) != 0) return;
        _messenger->selectGroup("LAYERCTL");
        _messenger->appendString("ALL");
        _messenger->appendString("DISPOFF");
        _messenger->dispatchSelected("SWITCH");
        _messenger->sendGroup("MODELCTRL", "ONFREEZE");
        _messenger->sendGroup("GENERATER", "ONFREEZE");
        _messenger->setFreezeTime(1);
    case 3:
    case 4:
        ram->_st0++;
        ram->_st3 = 0; ram->_st2 = 0; ram->_st1 = 0;
        return;
    case 5:
        _messenger->selectGroup("STAGECTL");
        _messenger->appendString("stagis10");
        _messenger->dispatchSelected("NEXTSTAGE");
        break;
    }
}

bool beNDMWStageCtl::onMessage(beBaseInfoRam *ram, beMessengerWork *message) {
    switch (_messenger->resolveEnumValue(getMessageMetaEnum(), message->_message)) {
    case NEXTSTAGE: {
        igSmartPointer<igStringObj> stageName(_system->_globalStrObj, kRetainReference);
        const char *nextStage = _messenger->getString(0);
        stageName->set(nextStage);
        stageName->append(".igb");
        _insight->_window->getVisualContext()->setClearColor(0xFF000000);
        _messenger->sendGroup("SOUND", "SESTOP");
        _messenger->sendGroup("SOUND", "ENVSTOP");
        const char *text = stageName->getBuffer();
        beSystem *system = _system;
        system->_nextStage = text;
        _system->_isStageLoop = 0;
        return 1;
    }
    case PADINPUT:
        if (_messenger->getStringCount() > 0) {
            const char *command = _messenger->getString(0);
            bePadManager *padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
            if (strcmp(command, "ENABLE") == 0) {
                padManager->_isPadDisable = 0;
            } else if (strcmp(command, "DISABLE") == 0) {
                padManager->_isPadDisable = 1;
            } else if (strcmp(command, "STATUS") == 0) {
                _messenger->clearBool();
                _messenger->appendBool(padManager->_isPadDisable);
            }
        }
        return 1;
    case ISRESETSTART:
        _messenger->appendBool(ram->_st0 != 0);
        return 1;
    default:
        return 0;
    }
}
}
}
