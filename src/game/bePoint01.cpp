#include "dw4/support/reflected.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/bePoint01.h"
#include "dw4/game/bePoint01Info.h"
#include "dw4/scenegraph/igBitMask.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/support/emptyString.h"
#include "dw4/maths/igMatrix44f.h"

extern "C" char PLAYERPOINT_4[];

namespace Gap {
namespace Bec {

void bePoint01::prepare()
{
}

igMetaObject *bePoint01::getInfoMeta()
{
    return Gap::Bec::bePoint01Info::getClassMeta();
}

void bePoint01::onAddRam(beBaseInfoRam *ram)
{
    beMessenger_RegisterReceiverFromInfo((::beMessenger *)_messenger, (::beBaseInfoRam *)ram, PLAYERPOINT_4);
}

void bePoint01::updateRam(beBaseInfoRam *ram)
{
}
void bePoint01::getMatrix(bePoint01Info *info, int pointIndex, int childIndex) {
    float identity[16];
    beGroupKeepList *points = info->_dataList_;
    if (points->getCount() - 1 < pointIndex) {
        pointIndex = 0;
    }
    beGroupKeep *point = points->get(pointIndex);
    if (point != 0) {
        beMessenger_AppendMatrix((::beMessenger *)_messenger, &((igTransform *)point->_childList->get(childIndex))->_m);
        return;
    }
    igMatrix44f_CopyMatrix(identity, (float *)&g_matrix44Identity);
    beMessenger_AppendMatrix((::beMessenger *)_messenger, identity);
}

int bePoint01::onMessage(beBaseInfoRam *ram, beMessengerWork *work) {
    bePoint01Info *info = (bePoint01Info *)ram->_parentInfo;
    switch (beMessenger_ResolveEnumValue((::beMessenger *)_messenger, bePoint01_GetMsgActionEnum(), (const char *)work->_message)) {
    case 0:
        info->_switch->_childMask->setAll();
        return 1;
    case 1:
        info->_switch->_childMask->clearAll();
        return 1;
    case 2: {
        int pointNo = _pointNo;
        getMatrix(info, pointNo, beMessenger_GetInt((::beMessenger *)_messenger, 1));
        return 1;
    }
    case 3: {
        int pointNo = beMessenger_GetInt((::beMessenger *)_messenger, 0);
        getMatrix(info, pointNo, beMessenger_GetInt((::beMessenger *)_messenger, 1));
        return 1;
    }
    case 4: {
        beGroupKeepList *points = info->_dataList_;
        int count = points->getCount();
        for (int i = 0; i < count; i++) {
            beMessenger_AppendString((::beMessenger *)_messenger, points->get(i)->getName());
        }
        return 1;
    }
    case 5:
        _pointNo = beMessenger_GetInt((::beMessenger *)_messenger, 0);
        return 1;
    case 6:
        beMessenger_AppendInt((::beMessenger *)_messenger, _pointNo);
        return 1;
    default:
        return 0;
    }
}
}
}
