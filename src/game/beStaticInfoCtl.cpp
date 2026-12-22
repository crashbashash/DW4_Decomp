#include "dw4/game/beMessenger.h"
#include "dw4/game/beStaticInfo.h"
#include "dw4/game/beStaticInfoCtl.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igObject.h"
#include "dw4/support/emptyString.h"

namespace Gap {
namespace Bec {

void beStaticInfoCtl::end() {
    _staticInfoList->removeAll();
    beBaseInfoManager::end();
}

void beStaticInfoCtl::prepare() {
    if (_messenger == 0) {
        _messenger = (beMessenger *)_insight->getManagerByType(beMessenger::getClassMeta());
    }
}

igMetaObject *beStaticInfoCtl::getInfoMeta()
{
    return beStaticInfo::getClassMeta();
}

void beStaticInfoCtl::updateRam(beBaseInfoRam *ram)
{
}

void beStaticInfoCtl::onAddRam(beBaseInfoRam *ram) {
    beBaseInfo *info = ram->_parentInfo;
    while (!_messenger) {
        prepare();
    }
    beMessenger *messenger = _messenger;
    int ramNo = ram->_ramNo;
    messenger->registerReceiver(ram, "STATICINFO", info->getName(), ramNo);
    _staticInfoList->append(info);
}

bool beStaticInfoCtl::onMessage(beBaseInfoRam *ram, beMessengerWork *work) {
    switch (_messenger->resolveEnumValue(getMessageMetaEnum(), work->_message)) {
    case GETINFOLIST:
        _messenger->appendObject((igObject *)_staticInfoList);
        break;
    default:
        return 0;
    }
    return 1;
}
}
}
