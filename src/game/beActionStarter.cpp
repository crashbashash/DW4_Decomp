#include "dw4/support/reflected.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igTDataList.h"
#include "dw4/support/emptyString.h"

/* One entry of an info's model list: the model's name and the data list of its commands. */
struct ActionStarterModel {
    int _vtable;
    unsigned int _refCount;
    int _name;
    int _dataList;
};

namespace Gap {
namespace Bec {

void beActionStarter::prepare()
{
}

void beActionStarter::onAddRam(beBaseInfoRam *ram)
{
    _messenger->registerReceiver(ram, "ACTION_BROADCAST", 0, -1);
}

igMetaObject *beActionStarter::getInfoMeta()
{
    return beActionStarterInfo::getClassMeta();
}

void beActionStarter::updateRam(beBaseInfoRam *ram)
{
}

bool beActionStarter::onMessage(beBaseInfoRam *ram, beMessengerWork *work) {
    beActionStarterInfo *info = (beActionStarterInfo *)ram->_parentInfo;
    bool found = false;
    const char *commandName = work->_message;
    const char *infoName = work->_infoName;
    int ramNo = work->_ramNo;
    int modelIndex;
    beAsTargetModelDataList *models = info->_modelList;
    for (modelIndex = 0; modelIndex < models->getCount(); modelIndex++) {
        /* both names come from the string pool, so the addresses tell */
        if (infoName == models->get(modelIndex)->getName()) {
            found = true;
            break;
        }
    }
    if (!found) {
        return 1;
    }
    beActionStarterDataList *commands = models->get(modelIndex)->_dataList;
    for (int i = 0; i < commands->getCount(); i++) {
        beActionStarterData2 *command = (beActionStarterData2 *)commands->get(i);
        if (command->getName() == commandName) {
            _messenger->selectReceivers("MODELCTRL", infoName, ramNo);
            _messenger->appendString(info->getName());
            _messenger->appendString(command->_message);
            _messenger->appendFloat((float)command->_delay);
            _messenger->appendVec3(igVec3f(command->_offset));
            _messenger->appendBool(command->_isSeqDead);
            _messenger->appendBool(command->_isPositionLock);
            if (beActionStarterData2::getClassMeta() == command->getMeta()) {
                _messenger->appendVec3(igVec3f(command->_rotation));
            }
            _messenger->setRunCheck(1);
            _messenger->dispatchSelected("SETEFFECT");
        }
    }
    return 1;
}

/* Slot 33 default: always 0. */
bool beBaseInfoManager::onMessageText(beBaseInfoRam *ram, const char *message) {
    return 0;
}
}
}
