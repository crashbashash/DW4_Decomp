#include "dw4/game/beMessenger.h"
#include "dw4/game/beMeterCtrl.h"
#include "dw4/game/beMeterCtrlInfo.h"
#include "dw4/game/beMeterCtrlOneData.h"
#include "dw4/game/listAppend.h"
#include "dw4/core/igObject.h"
#include "dw4/game/stateSteps.h"

namespace Gap {
namespace Bec {

/* Called when the manager begins and when its infos go. Others look up a manager or let go of their things here; this one has neither. */
void beMeterCtrl::prepare()
{
}

igMetaObject *beMeterCtrl::getInfoMeta()
{
    return beMeterCtrlInfo::getClassMeta();
}

void beMeterCtrl::onAddRam(beBaseInfoRam *ram)
{
    _messenger->registerReceiverFromInfo(ram, "METERCTRL");
}

/* The times at which a meter's animation stands, in nanoseconds: the bar is empty at one second and full at three, a digit d stands at d + 1
 * seconds. */
#define METER_EMPTY 1000000000LL
#define METER_FULL 3000000000LL
#define DIGIT_TIME 1000000000LL

static inline float RatioTime(const float maxValue)
{
    return (float)(METER_FULL - METER_EMPTY) / maxValue;
}

static inline float PerFrame(const float value)
{
    return value / 60.0f;
}

void beMeterCtrl::setupMaxValue(beMeterCtrlOneData *data)
{
    int digits = 1;
    int value = (int)data->_maxValueF;

    while (1) {
        value /= 10;
        if (value == 0) {
            break;
        }
        digits++;
    }
    data->_ketaKazu = digits;
    data->_ratioTimeValueF = RatioTime(data->_maxValueF);
    data->_addMaxValueF = PerFrame(data->_maxValueF);
    if (data->_addMaxValueF < 1.0f) {
        data->_addMaxValueF = 1.0f;
    }
    data->_isChange = 1;
}

/* Sets the meter's target value from a percentage of its maximum; any non-zero percentage shows at least 1. */
static inline void SetNowPercent(beMeterCtrlOneData *one, float percent) {
    bool nonZero = (percent != 0.0f);
    float value = percent * one->_maxValueF / 100.0f;
    if (value < 1.0f && nonZero) value = 1.0f;
    one->_nowValueF = value;
}

/* Sets the meter up on its first update, follows the linked HP record, moves the shown value toward the target
 * by at most _addMaxValueF a frame and, when it changed, rewrites the node's time list: one time for a bar meter,
 * one per digit for a number. */
void beMeterCtrl::updateRam(beBaseInfoRam *ram) {
    beMeterCtrlOneData *one = (beMeterCtrlOneData *)((beMeterCtrlInfo *)ram->_parentInfo)->_oneDataList->get(ram->_ramNo);
    switch (ram->_st0) {
    case 0:
        setupMaxValue(one);
        nextState(ram);
        break;
    }
    if (one->_hp != 0) {
        SetNowPercent(one, one->_hp->_data * 100 / one->_mHp->_data);
    }
    float diff = one->_nowValueF - one->_dspValueF;
    float shown;
    if (diff != 0.0f) {
        one->_isChange = 1;
        bool rising = true;
        if (diff < 0.0f) {
            diff = -diff;
            rising = false;
        }
        if (diff > one->_addMaxValueF) diff = one->_addMaxValueF;
        if (rising) shown = diff + one->_dspValueF; else shown = one->_dspValueF - diff;
        if (shown < 0.0f) shown = 0.0f; else if (shown > one->_maxValueF) shown = one->_maxValueF;
        if (one->_isNotchMode) {
            bool nonZero = (shown != 0.0f);
            shown = (float)(int)shown;
            if (shown == 0.0f && nonZero) shown = 1.0f;
        }
        one->_dspValueF = shown;
    }
    if (one->_isChange) {
        igLongList *times;
        one->_isChange = 0;
        times = one->_node->_timeList;
        times->_count = 0;
        if (one->_node->_isMeter) {
            shown = one->_dspValueF;
            if (shown <= 0.0f) {
                appendTo(times, METER_EMPTY);
                one->_dspValueF = 0;
            } else {
                float max = one->_maxValueF;
                if (shown >= max) {
                    appendTo(times, METER_FULL);
                    one->_dspValueF = one->_maxValueF;
                } else {
                    long long time = (long long)(shown * one->_ratioTimeValueF);
                    if (shown > 0.0f && time < one->_nonZeroTimeL) time = one->_nonZeroTimeL;
                    else if (shown < max && time > one->_nonMaxTimeL) time = one->_nonMaxTimeL;
                    appendTo(times, time + METER_EMPTY);
                }
            }
        } else {
            int rest = (int)one->_dspValueF;
            int i;
            for (i = 0; i < one->_ketaKazu; i++) {
                appendTo(times, (long long)(rest % 10) * DIGIT_TIME + DIGIT_TIME);
                rest /= 10;
                if (one->_isZeroSupp && rest == 0) break;
            }
        }
    }
}

bool beMeterCtrl::onMessageText(beBaseInfoRam *ram, const char *message) {
    beMeterCtrlOneData *one = (beMeterCtrlOneData *)((beMeterCtrlInfo *)ram->_parentInfo)->_oneDataList->get(ram->_ramNo);
    switch (_messenger->resolveEnumValue(getMsgActionMetaEnum(), message)) {
    case GETVALUE:
        _messenger->appendFloat(one->_nowValueF);
        return 1;
    case SETVALUE: {
        float value = _messenger->getFloat(0);
        one->_nowValueF = value;
        one->_dspValueF = value;
        one->_isChange = 1;
        return 1;
    }
    case ADDVALUE: {
        float value = _messenger->getFloat(0);
        value += one->_nowValueF;
        if (value > one->_maxValueF) value = one->_maxValueF; else if (value < 0.0f) value = 0.0f;
        one->_nowValueF = value;
        return 1;
    }
    case GETPERCENT:
        _messenger->appendFloat(one->_nowValueF / one->_maxValueF);
        return 1;
    case SETPERCENT:
        if (one->_hp == 0) {
            SetNowPercent(one, _messenger->getFloat(0));
        }
        return 1;
    case ADDPERCENT: {
        float maxValue = one->_maxValueF;
        float value = _messenger->getFloat(0);
        value = value * maxValue / 100.0f;
        value += one->_nowValueF;
        if (value > one->_maxValueF) value = one->_maxValueF; else if (value < 0.0f) value = 0.0f;
        one->_nowValueF = value;
        return 1;
    }
    case SETMAXVALUE:
        one->_maxValueF = _messenger->getFloat(0);
        setupMaxValue(one);
        return 1;
    case SETMODELHP: {
        const char *modelName = _messenger->getString(0);
        int ramNo = _messenger->getInt(0);
        _messenger->pushArgContext();
        _messenger->sendNamed("MODELCTRL", modelName, ramNo, "GETHP");
        one->_hp = (beDataObjInt *)_messenger->getObject(0);
        one->_mHp = (beDataObjInt *)_messenger->getObject(1);
        _messenger->popArgContext();
        return 1;
    }
    default:
        return 0;
    }
}
}
}
