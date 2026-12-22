#include "dw4/game/beMessenger.h"
#include "dw4/game/bePoint01.h"
#include "dw4/game/bePoint01Info.h"
#include "dw4/scenegraph/igTransform.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/support/emptyString.h"
#include "dw4/maths/igMatrix44f.h"

namespace Gap {
namespace Bec {

void bePoint01::prepare()
{
}

igMetaObject *bePoint01::getInfoMeta()
{
    return bePoint01Info::getClassMeta();
}

void bePoint01::onAddRam(beBaseInfoRam *ram)
{
    _messenger->registerReceiverFromInfo(ram, "PLAYERPOINT");
}

void bePoint01::updateRam(beBaseInfoRam *ram)
{
}

/* Answers the matrix of a generation point's child; the first point's when the number is past the end. */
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

bool bePoint01::onMessage(beBaseInfoRam *ram, beMessengerWork *work) {
    bePoint01Info *info = (bePoint01Info *)ram->_parentInfo;
    switch (_messenger->resolveEnumValue(getMsgActionMetaEnum(), work->_message)) {
    case SHOWPOLYGON:
        info->_switch->_childMask->setAll();
        return 1;
    case HIDEPOLYGON:
        info->_switch->_childMask->clearAll();
        return 1;
    case GETMATRIX: {
        int pointNo = _pointNo;
        getMatrix(info, pointNo, _messenger->getInt(1));
        return 1;
    }
    case GETMATRIXDIRECT: {
        int pointNo = _messenger->getInt(0);
        getMatrix(info, pointNo, _messenger->getInt(1));
        return 1;
    }
    case GETPOINTNAME: {
        beGroupKeepList *points = info->_dataList_;
        int count = points->getCount();
        for (int i = 0; i < count; i++) {
            _messenger->appendString(points->get(i)->getName());
        }
        return 1;
    }
    case SETGENERATEPOS:
        _pointNo = _messenger->getInt(0);
        return 1;
    case GETGENERATEPOS:
        _messenger->appendInt(_pointNo);
        return 1;
    default:
        return 0;
    }
}
}
}
