#include "dw4/game/beMessenger.h"
#include "dw4/game/beSwitchCtrl.h"
#include "dw4/game/beSwitchCtrlInfo.h"

/* beSwitchCtrl shows or hides a whole igSwitch, its info's _switchNode: the MsgAction message ALLON
 * enables every child of the switch and ALLOF disables every child. */

namespace Gap {
namespace Bec {

void beSwitchCtrl::prepare()
{
}

igMetaObject *beSwitchCtrl::getInfoMeta()
{
    return beSwitchCtrlInfo::getClassMeta();
}

void beSwitchCtrl::onAddRam(beBaseInfoRam *ram)
{
    _messenger->registerReceiverFromInfo(ram, "SWITCHCTRL");
}

void beSwitchCtrl::updateRam(beBaseInfoRam *ram)
{
}

bool beSwitchCtrl::onMessageText(beBaseInfoRam *ram, const char *message)
{
    beSwitchCtrlInfo *info = (beSwitchCtrlInfo *)ram->_parentInfo;

    switch (_messenger->resolveEnumValue(getMsgActionMetaEnum(), message)) {
    case ALLON:
        info->_switchNode->activateAllChildren();
        return 1;
    case ALLOF:
        info->_switchNode->deactivateAllChildren();
        return 1;
    default:
        return 0;
    }
}
}
}
