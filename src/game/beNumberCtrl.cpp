#include "dw4/attrs/igGeometryAttr.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beNumberCtrl.h"
#include "dw4/game/beNumberCtrlInfo.h"
#include "dw4/game/beNumberCtrlInfoRam.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igComponentEditInfo.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igObject.h"
#include "dw4/game/stateSteps.h"

namespace Gap {
namespace Bec {

void beNumberCtrl::prepare()
{
}

igMetaObject *beNumberCtrl::getInfoMeta()
{
    return beNumberCtrlInfo::getClassMeta();
}

/* beBaseInfoRam::_st0 of a number. The last two are never set; in them it stands still. */
enum { NUMBER_BEGIN, NUMBER_SHOWN, NUMBER_UNUSED_2, NUMBER_UNUSED_3 };

/* Counts the displayed number toward the real one by the change step, one step a frame. */
void beNumberCtrl::updateRam(beBaseInfoRam *ramArg) {
    beNumberCtrlInfoRam *ram = (beNumberCtrlInfoRam *)ramArg;
    switch (ram->_st0) {
    case NUMBER_BEGIN:
    default:
        if (ram->_work == 0) {
            igSmartPointer<beNumberCtrlInfoWork> created = beNumberCtrlInfoWork::_instantiateRefFromPool(userPool(this));
            ram->_work = created;
        }
        nextState(ram);
    case NUMBER_SHOWN: {
        int next;
        beNumberCtrlInfoWork *work = ram->_work;
        if (work->_dispNum != work->_realNum) {
            next = work->_dispNum + work->_changeNum;
            if (work->_changeNum > 0) {
                if (work->_realNum < next) next = work->_realNum;
            } else if (work->_changeNum < 0) {
                if (next < work->_realNum) next = work->_realNum;
            } else {
                next = work->_realNum;
            }
            displayNumber(ram, next, 0);
            work->_dispNum = next;
        }
        break;
    }
    case NUMBER_UNUSED_2:
        break;
    case NUMBER_UNUSED_3:
        break;
    }
}

static inline beNumVerDataList *Digits(const beNumberCtrlInfoRam &ram) { return ram._numList; }
static inline float LeftEdge(int digit, const float width) { return (float)digit * width; }

/* The vertex array of the number's geometry: the first attribute's. */
static inline igVertexArray *VertexArray(const beNumberCtrlInfoRam *ram) {
    igGeometryAttr *geometryAttr = (igGeometryAttr *)ram->_geometry->_attributes->get(0);
    return geometryAttr->_vertexArray;
}

/* Shows `number`: each digit takes its decimal digit, lowest first (leading zeros 0 or blank by
 * _mode, a negative number all of them), and each digit's six corners take the texture coordinates
 * of its cell in the digit strip. */
void beNumberCtrl::displayNumber(beNumberCtrlInfoRam *ram, int number, int reserved) {
    if (number >= 0) {
        int digit;
        for (int i = 0; i < Digits(*ram)->getCount(); i++) {
            if (number != 0 || i == 0) digit = number % 10;
            else if (ram->_mode == 0) digit = 0;
            else digit = -1;
            Digits(*ram)->get(i)->_disp = digit;
            number /= 10;
        }
    } else {
        for (int i = 0; i < Digits(*ram)->getCount(); i++) {
            if (ram->_mode == 0) Digits(*ram)->get(i)->_disp = 0;
            else Digits(*ram)->get(i)->_disp = -1;
        }
    }
    igVertexArray *array = VertexArray(ram);
    igComponentEditInfo texCoords;
    texCoords._componentType.setType(IG_GFX_TEXTURE_COORD);
    texCoords._startIndex = 0;
    texCoords._numComponents = array->_numVerts;
    array->getEditableComponent(&texCoords, 0);
    int stride = texCoords._stride;
    for (int i = 0; i < Digits(*ram)->getCount(); i++) {
        for (int k = 0; k < 6; k++) {
            beNumVerData *digit = Digits(*ram)->get(i);
            beNumVerInsideData *corner = digit->_verDataList->get(k);
            float *uv = (float *)((char *)texCoords._componentData + stride * corner->_index);
            if (digit->_disp >= 0) {
                switch (corner->_kind) {
                case 0:
                    uv[0] = LeftEdge(digit->_disp, ram->_offsetNext);
                    uv[1] = 0.0f;
                    break;
                case 1:
                    uv[0] = ram->_offsetNext + LeftEdge(digit->_disp, ram->_offsetNext);
                    uv[1] = 0.0f;
                    break;
                case 2:
                    uv[0] = LeftEdge(digit->_disp, ram->_offsetNext);
                    uv[1] = 1.0f;
                    break;
                case 3:
                    uv[0] = ram->_offsetNext + LeftEdge(digit->_disp, ram->_offsetNext);
                    uv[1] = 1.0f;
                    break;
                }
            } else {
                uv[0] = 0.0f;
                uv[1] = 0.0f;
            }
        }
    }
    array->commitComponentEdits(texCoords, 0);
}

/* The step a frame for closing `difference`: one per 128 plus one, at most 99, never a multiple
 * of ten so the lowest digit keeps turning. */
int beNumberCtrl::calcChangeNum(int difference) {
    int step = 0;
    if (difference > 0) {
        step = difference / 128 + 1;
        if (step >= 100) step = 99;
        if (step % 10 == 0) step++;
    } else if (difference < 0) {
        step = difference / 128 - 1;
        if (step < -99) step = -99;
        if (step % 10 == 0) step--;
    }
    return step;
}

/* Registers the ram with the messenger under NUMBERCTRL, by its info's name and its ram number. */
void beNumberCtrl::onAddRam(beBaseInfoRam *ram) {
    int ramNo = ram->_ramNo;
    const char *name = ram->_parentInfo->getName();
    _messenger->registerReceiver(ram, "NUMBERCTRL", name, ramNo);
}

/* GETVALUE answers the real number; SETVALUE shows a number at once, ADDVALUE adds to the real
 * number and has the display count toward it. */
bool beNumberCtrl::onMessage(beBaseInfoRam *ramArg, beMessengerWork *work) {
    beNumberCtrlInfoRam *ram = (beNumberCtrlInfoRam *)ramArg;
    const char *message = work->_message;
    _messenger->resolveEnumValue(getMessageMetaEnum(), message);
    beNumberCtrlInfoWork *counter = ram->_work;
    switch (_messenger->resolveEnumValue(getMessageMetaEnum(), message)) {
    case GETVALUE:
        if (counter != 0) _messenger->appendInt(counter->_realNum);
        return 1;
    case SETVALUE: {
        if (counter == 0) {
            igSmartPointer<beNumberCtrlInfoWork> created = beNumberCtrlInfoWork::_instantiateRefFromPool(userPool(this));
            ram->_work = created;
            counter = created;
        }
        if (_messenger->getIntCount() == 0) return 1;
        int value = _messenger->getInt(0);
        if (value < 0) value = 0;
        if (ram->_maxValue < value) value = ram->_maxValue;
        displayNumber(ram, value, 0);
        counter->_dispNum = value;
        counter->_realNum = value;
        counter->_changeNum = 0;
        return 1;
    }
    case ADDVALUE: {
        if (counter == 0) {
            igSmartPointer<beNumberCtrlInfoWork> created = beNumberCtrlInfoWork::_instantiateRefFromPool(userPool(this));
            ram->_work = created;
            counter = created;
        }
        if (_messenger->getIntCount() == 0) return 1;
        int realNum = counter->_realNum;
        counter->_realNum = realNum + _messenger->getInt(0);
        if (counter->_realNum < 0) counter->_realNum = 0;
        if (ram->_maxValue < counter->_realNum) counter->_realNum = ram->_maxValue;
        counter->_changeNum = calcChangeNum(counter->_realNum - counter->_dispNum);
        return 1;
    }
    default:
        return 0;
    }
}
}
}
