#include "dw4/support/reflected.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beSwitchCtrl.h"
#include "dw4/game/beSwitchCtrlInfo.h"
#include "dw4/scenegraph/igSwitch.h"

/* beSwitchCtrl shows or hides a whole igSwitch, its info's _switchNode: the MsgAction message ALLON
 * enables every child of the switch and ALLOF disables every child. */

enum MsgAction { MSG_ALLON, MSG_ALLOF };

extern "C" char SWITCHCTRL[];

namespace Gap {
namespace Bec {

void beSwitchCtrl::prepare()
{
}

igMetaObject *beSwitchCtrl::getInfoMeta()
{
    return beSwitchCtrlInfo::getClassMeta();
}

void beSwitchCtrl::onAddRam(beBaseInfoRam *ramArg)
{
    ::beBaseInfoRam *ram = (::beBaseInfoRam *)ramArg;
    beMessenger_RegisterReceiverFromInfo((::beMessenger *)_messenger, ram, SWITCHCTRL);
}

void beSwitchCtrl::updateRam(beBaseInfoRam *ram)
{
}

int beSwitchCtrl::onMessageText(beBaseInfoRam *ramArg, char const *messageArg)
{
    ::beBaseInfoRam *ram = (::beBaseInfoRam *)ramArg;
    int message = (int)messageArg;
    ::beSwitchCtrlInfo *info = (::beSwitchCtrlInfo *)ram->_parentInfo;

    switch (beMessenger_ResolveEnumValue((::beMessenger *)_messenger, beSwitchCtrl_GetMessageEnum(), (const char *)message)) {
    case MSG_ALLON:
        ((Gap::Sg::igSwitch *)info->_switchNode)->activateAllChildren();
        return 1;
    case MSG_ALLOF:
        ((Gap::Sg::igSwitch *)info->_switchNode)->deactivateAllChildren();
        return 1;
    default:
        return 0;
    }
}
}
}
