#include "dw4/support/reflected.h"
#include "dw4/core/igObjectDispatchView.h"
#include "dw4/core/igTDataList.h"
#include "dw4/game/beActionStarter.h"
#include "dw4/game/beActionStarterData2.h"
#include "dw4/game/beActionStarterInfo.h"
#include "dw4/game/beMessenger.h"
#include "dw4/support/emptyString.h"

extern "C" char ACTION_BROADCAST_2[];
extern "C" int MODELCTRL_10[4];
extern "C" int SETEFFECT_3[4];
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
    beMessenger_RegisterReceiver((::beMessenger *)_messenger, (::beBaseInfoRam *)ram, ACTION_BROADCAST_2, 0, -1);
}

igMetaObject *beActionStarter::getInfoMeta()
{
    return beActionStarterInfo::getClassMeta();
}

void beActionStarter::updateRam(beBaseInfoRam *ram)
{
}

int beActionStarter::onMessage(beBaseInfoRam *ramArg, beMessengerWork *workArg) {
    ::beActionStarterInfoRam *ram = (::beActionStarterInfoRam *)ramArg;
    ::beMessengerWork *work = (::beMessengerWork *)workArg;
    float offset[3];
    float rotation[3];
    ::beActionStarterInfo *info = (::beActionStarterInfo *)ram->_parentInfo;
    bool found = false;
    int commandName = work->_message;
    int infoName = work->_infoName;
    int ramNo = work->_ramNo;
    int modelIndex;
    igTDataList<ActionStarterModel *> *models = (igTDataList<ActionStarterModel *> *)info->_modelList;
    for (modelIndex = 0; modelIndex < models->count(); modelIndex++) {
        int *name = (int *)models->get(modelIndex)->_name;
        name = name != 0 ? name : (int *)emptyString;
        if (infoName == (int)name) {
            found = true;
            break;
        }
    }
    if (!found) {
        return 1;
    }
    {
        ::igDataList *commands = (::igDataList *)models->get(modelIndex)->_dataList;
        int commandIndex = 0;
        if (0 < commands->_count) {
            int offsetInList = 0;
            do {
                ::beActionStarterData2 *command = ((::beActionStarterData2 **)commands->_data)[offsetInList];
                int *name = (int *)command->_name;
                name = name != 0 ? name : (int *)emptyString;
                if ((int)name == commandName) {
                    int *infoNameString;
                    beMessenger_SelectReceivers((::beMessenger *)_messenger, (const char *)&MODELCTRL_10[0], (const char *)infoName, ramNo);
                    infoNameString = (int *)info->_name;
                    infoNameString = infoNameString != 0 ? infoNameString : (int *)emptyString;
                    beMessenger_AppendString((::beMessenger *)_messenger, (const char *)infoNameString);
                    beMessenger_AppendString((::beMessenger *)_messenger, (const char *)command->_message);
                    beMessenger_AppendFloat((::beMessenger *)_messenger, (float)command->_delay);
                    offset[0] = command->_offset[0];
                    offset[1] = command->_offset[1];
                    offset[2] = command->_offset[2];
                    beMessenger_AppendVec3((::beMessenger *)_messenger, offset);
                    beMessenger_AppendBool((::beMessenger *)_messenger, command->_isSeqDead);
                    beMessenger_AppendBool((::beMessenger *)_messenger, command->_isPositionLock);
                    {
                        igMetaObject *rotatedMeta = Gap::Bec::beActionStarterData2::getClassMeta();
                        if (rotatedMeta == ((igObjectDispatchView *)command)->GetMeta()) {
                            rotation[0] = ((float *)&command->_rotation)[0];
                            rotation[1] = ((float *)&command->_rotation)[1];
                            rotation[2] = ((float *)&command->_rotation)[2];
                            beMessenger_AppendVec3((::beMessenger *)_messenger, rotation);
                        }
                    }
                    beMessenger_SetRunCheck((::beMessenger *)_messenger, 1);
                    beMessenger_DispatchSelected((::beMessenger *)_messenger, (const char *)&SETEFFECT_3[0]);
                }
                commandIndex += 1;
                offsetInList += 1;
            } while (commandIndex < commands->_count);
        }
    }
    return 1;
}

/* Slot 33 default: always 0. */
int beBaseInfoManager::onMessageText(beBaseInfoRam *ram, const char *message) {
    return 0;
}
}
}
