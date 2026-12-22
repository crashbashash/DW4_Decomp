#include "dw4/support/reflected.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/bePoint01.h"
#include "dw4/game/bePoint01Info.h"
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
    _messenger->registerReceiverFromInfo((beBaseInfoRam *)ram, PLAYERPOINT_4);
}

void bePoint01::updateRam(beBaseInfoRam *ram)
{
}
void bePoint01::getMatrix(bePoint01Info *info, int pointIndex, int childIndex) {
    beGroupKeepList *points = info->_dataList_;
    if (points->getCount() - 1 < pointIndex) {
        pointIndex = 0;
    }
    beGroupKeep *point = points->get(pointIndex);
    if (point != 0) {
        _messenger->appendMatrix(((igTransform *)point->_childList->get(childIndex))->_m);
        return;
    }
    _messenger->appendMatrix(igMatrix44f(g_matrix44Identity));
}

int bePoint01::onMessage(beBaseInfoRam *ram, beMessengerWork *work) {
    bePoint01Info *info = (bePoint01Info *)ram->_parentInfo;
    switch (_messenger->resolveEnumValue((igMetaEnum *)(bePoint01_GetMsgActionEnum()), (const char *)work->_message)) {
    case 0:
        info->_switch->_childMask->setAll();
        return 1;
    case 1:
        info->_switch->_childMask->clearAll();
        return 1;
    case 2: {
        int pointNo = _pointNo;
        getMatrix(info, pointNo, _messenger->getInt(1));
        return 1;
    }
    case 3: {
        int pointNo = _messenger->getInt(0);
        getMatrix(info, pointNo, _messenger->getInt(1));
        return 1;
    }
    case 4: {
        beGroupKeepList *points = info->_dataList_;
        int count = points->getCount();
        for (int i = 0; i < count; i++) {
            _messenger->appendString(points->get(i)->getName());
        }
        return 1;
    }
    case 5:
        _pointNo = _messenger->getInt(0);
        return 1;
    case 6:
        _messenger->appendInt(_pointNo);
        return 1;
    default:
        return 0;
    }
}
}
}
