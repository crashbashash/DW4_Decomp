#include "dw4/support/reflected.h"
#include "dw4/game/beBaseInfoManagerDispatchView.h"
#include "dw4/game/beBaseInfoManager.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beStaticInfo.h"
#include "dw4/game/beStaticInfoCtl.h"
#include "dw4/core/igDataLists.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igObject.h"
#include "dw4/support/emptyString.h"

extern "C" igMetaObject *beStaticInfoCtl_GetMeta(void);
extern "C" char STATICINFO_2[];

namespace Gap {
namespace Bec {

void beStaticInfoCtl::end() {
    _staticInfoList->removeAll();
    beBaseInfoManager::end();
}

void beStaticInfoCtl::prepare() {
    if (_messenger == 0) {
        _messenger = (beMessenger *)_insight->getManagerByType(g_beMessenger_metaObject);
    }
}

igMetaObject *beStaticInfoCtl::getInfoMeta()
{
    return Gap::Bec::beStaticInfo::getClassMeta();
}

void beStaticInfoCtl::updateRam(beBaseInfoRam *ram)
{
}

void beStaticInfoCtl::onAddRam(beBaseInfoRam *ram) {
    beBaseInfo *info = ram->_parentInfo;
    /* matching construct: the reference is tested through a bool conversion; retail materialises the flag
       (sltu, xori) before each branch, where a test of the pointer branches on the field itself */
    while (!(bool)_messenger) {
        prepare();
    }
    beMessenger *messenger = _messenger;
    int ramNo = ram->_ramNo;
    beMessenger_RegisterReceiver(messenger, (::beBaseInfoRam *)ram, STATICINFO_2, info->getName(), ramNo);
    _staticInfoList->append(info);
}

int beStaticInfoCtl::onMessage(beBaseInfoRam *ram, beMessengerWork *work) {
    switch (beMessenger_ResolveEnumValue(_messenger, beStaticInfoCtl_GetMessageEnum(), (const char *)work->_message)) {
    case 0:
        beMessenger_AppendObject(_messenger, (::igObject *)_staticInfoList.get());
        break;
    default:
        return 0;
    }
    return 1;
}
}
}

igMetaObject *beStaticInfoCtl_GetMeta(void)
{
    return Gap::Bec::beStaticInfoCtl::getClassMeta();
}
