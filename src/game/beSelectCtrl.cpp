#include "dw4/game/beMessenger.h"
#include "dw4/game/bePadManager.h"
#include "dw4/game/beSelectCtrl.h"
#include "dw4/game/beSelectCtrlInfo.h"
#include "dw4/game/beSelectCtrlInfoRamData.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/listAppend.h"
#include "dw4/core/igDataLists.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include <stdio.h>
#include <string.h>
#include "dw4/support/emptyString.h"
#include "dw4/game/stateSteps.h"
#include "dw4/game/padBits.h"

/* SELECTCTRL: a cursor over a row of choices drawn by a MODELCTRL model. The update opens the model,
 * moves the cursor with the stick or D-pad, plays the decide or cancel sequence and closes it again;
 * the message handler starts a selection and answers the script's questions about it. */

/* beBaseInfoRam::_st0 of a running selection. */
enum SelectState {
    STATE_OPEN = 0,
    STATE_SELECT = 1,
    STATE_CLOSE = 2,
    STATE_END = 3,
    STATE_FO2TOP = 10
};

/* Frames a refused choice blocks the next one. */
#define REFUSED_WAIT 16

/* What updateRam asks of the window's model, named after the info.
 * matching construct: macros, for as inline functions with the manager and the info updateRam takes 2888 bytes against 2864 */
#define SELECT_MODEL() { int ramNo = ram->_ramNo; _messenger->selectReceivers("MODELCTRL", info->getName(), ramNo); }
#define SEND_MODEL(sequence) { int ramNo = ram->_ramNo; _messenger->sendNamed("MODELCTRL", info->getName(), ramNo, sequence); }
#define SEND_SAVED_SEQUENCE() { const char *sequence = work->_svSeqName; int ramNo = ram->_ramNo; _messenger->sendNamed("MODELCTRL", info->getName(), ramNo, sequence); }
/* Asks the model whether it still plays the named sequence; the reply is the first bool. */
#define ASK_PLAYING(sequence) \
    SELECT_MODEL() \
    _messenger->appendString(sequence); \
    _messenger->dispatchSelected("ISSEQNAME");
/* The sound of a choice that cannot be made. */
static inline void playCursorNg(beSelectCtrl *self) {
    self->_messenger->selectGroup("SOUND");
    self->_messenger->appendString("CURSOR_NG");
    self->_messenger->dispatchSelected("PLAY");
}

namespace Gap {
namespace Bec {

void beSelectCtrl::prepare()
{
    if (_padManager == 0) {
        _padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
    }
}

igMetaObject *beSelectCtrl::getInfoMeta()
{
    return beSelectCtrlInfo::getClassMeta();
}

void beSelectCtrl::onAddRam(beBaseInfoRam *ram)
{
    _messenger->registerReceiverFromInfo(ram, "SELECTCTRL");
}

static inline int waitOf(const beBaseInfoRam *ram) { return ram->_st2; }

void beSelectCtrl::updateRam(beBaseInfoRam *ram) {
    beBaseInfo *info;
    char slideText[16];
    char upText[16];
    char downText[16];
    int dpad;
    beSelectCtrlInfoRamData *data;
    int stick;
    bool moved;
    beSelectCtrlInfoWork *work;
    bool left;
    bool right;
    int isVertical;
    int selectNo;
    bool up;
    bool down;

    if (!ram->_isRun) return;
    info = ram->_parentInfo;
    data = (beSelectCtrlInfoRamData *)ram->getData("ONE");
    work = data->_work.p;
    bePadData *pad = _padManager->getPadForPlayer(ram->_ramNo);
    int state = ram->_st0;
    unsigned pressed = pad->_trigger;
    stick = pad->_lStk;
    dpad = pad->_button & PAD_DIRECTIONS;
    switch (state) {
    case STATE_OPEN:
        switch (ram->_st1) {
        case 0:
            SELECT_MODEL()
            _messenger->appendVec3(igVec3f(work->_offsetPos));
            _messenger->appendString("SQ_OPEN");
            _messenger->dispatchSelected("GENERATE");
            nextStep(ram);
            return;
        case 1:
            ASK_PLAYING("SQ_OPEN")
            if (_messenger->getBool(0) != 1) {
                sprintf(slideText, "SQ_LINESL%02d", data->_selectNo);
                SEND_MODEL(slideText)
                nextState(ram);
                return;
            }
            break;
        }
        break;
    case STATE_SELECT:
        switch (ram->_st1) {
        case 0:
            if (stick != 0 || dpad != 0) {
                switch (ram->_st3) {
                case 0:
                    selectNo = data->_selectNo;
                    moved = false;
                    left = true;
                    if (!(stick & STICK_LEFT) && !(dpad & PAD_LEFT)) left = false;
                    right = true;
                    if (!(stick & STICK_RIGHT) && !(dpad & PAD_RIGHT)) right = false;
                    up = true;
                    if (!(stick & STICK_UP) && !(dpad & PAD_UP)) up = false;
                    down = true;
                    if (!(stick & STICK_DOWN) && !(dpad & PAD_DOWN)) down = false;
                    isVertical = data->_isTateSelect;
                    if ((isVertical && up) || (!isVertical && left)) {
                        if (selectNo != 0) {
                            selectNo--;
                            moved = true;
                            sprintf(upText, "SQ_LINEUP%02d", selectNo);
                            work->_svSeqName = upText;
                        }
                    } else if (((isVertical && down) || (!isVertical && right)) && selectNo != work->_selectMax - 1) {
                        selectNo++;
                        moved = true;
                        sprintf(downText, "SQ_LINEDW%02d", selectNo);
                        work->_svSeqName = downText;
                    }
                    if (moved) {
                        data->_selectNo = selectNo;
                        SEND_SAVED_SEQUENCE()
                        ram->_st3++;
                    }
                    break;
                default:
                    ASK_PLAYING(work->_svSeqName)
                    if (!_messenger->getBool(0)) ram->_st3 = 0;
                }
            }
            if (pressed & PAD_CIRCLE) {
                if (work->_isCancel) {
                    data->_selectNo = -1;
                    nextState(ram);
                    return;
                }
                playCursorNg(this);
                setStep(ram, 2);
                return;
            }
            if (pressed & PAD_CROSS) {
                igBoolList *decide = work->_decideList;
                if (decide != 0 && decide->_data[(unsigned)data->_selectNo] == 0) {
                    playCursorNg(this);
                    setStep(ram, 2);
                    return;
                }
                char onText[16];
                sprintf(onText, "SQ_LINEON%02d", data->_selectNo);
                work->_svSeqName = onText;
                SEND_SAVED_SEQUENCE()
                nextStep(ram);
                return;
            }
            break;
        case 1:
            ASK_PLAYING(work->_svSeqName)
            if (!_messenger->getBool(0)) {
                nextState(ram);
                return;
            }
            break;
        case 2:
            if (waitOf(ram) < REFUSED_WAIT) {
                nextSubStep(ram);
                return;
            }
            setStep(ram, 0);
            return;
        }
        break;
    case STATE_CLOSE:
        switch (ram->_st1) {
        case 0:
            work->_svSeqName = data->_selectNo != -1 ? "SQ_CLOSE" : "SQ_CANCEL";

            SEND_SAVED_SEQUENCE()
            nextStep(ram);
            return;
        case 1:
            ASK_PLAYING(work->_svSeqName)
            if (!_messenger->getBool(0)) {
                nextState(ram);
                return;
            }
            break;
        }
        break;
    case STATE_FO2TOP:
        switch (ram->_st1) {
        case 0:
            SEND_MODEL("SQ_FO2TOP")
            nextStep(ram);
            return;
        case 1:
            ASK_PLAYING("SQ_FO2TOP")
            if (!_messenger->getBool(0)) {
                setState(ram, STATE_SELECT);
                return;
            }
            break;
        }
        break;
    default:
        ram->_isRun = 0;
        data->_work = 0;
        break;
    }
}

bool beSelectCtrl::onMessageText(beBaseInfoRam *ram, const char *message) {
    beSelectCtrlInfoWork *created;
    beSelectCtrlInfoRamData *data = (beSelectCtrlInfoRamData *)ram->getData("ONE");
    beSelectCtrlInfoWork *work = data->_work;
    switch (_messenger->resolveEnumValue(getMsgActionMetaEnum(), message)) {
    case GENERATE: {
        ram->_isRun = 1;
        setState(ram, STATE_OPEN);
        {
            igSmartPointer<beSelectCtrlInfoWork> newWork(beSelectCtrlInfoWork::_instantiateRefFromPool(userPool(this)));
            data->_work = newWork;
            created = newWork;
        }
        data->_selectNo = 0;
        if (_messenger->getIntCount() != 0) {
            created->_selectMax = _messenger->getInt(0);
            if (_messenger->getIntCount() == 2) {
                data->_selectNo = _messenger->getInt(1);
            }
        } else {
            created->_selectMax = data->_maxSelect;
        }
        if (_messenger->getVec3Count() != 0) {
            created->_offsetPos = _messenger->getVec3(0);
        } else {
            created->_offsetPos = g_vec3Zero;
        }
        if (_messenger->getStringCount() != 0) {
            if (strcmp(_messenger->getString(0), "NOCANCEL") == 0) {
                created->_isCancel = 0;
            }
        }
        int count = _messenger->getBoolCount();
        if (count != 0 && count == created->_selectMax) {
            igSmartPointer<igBoolList> decide(igBoolList::_instantiateRefFromPool(userPool(this)));
            created->_decideList = decide.p;
            for (int i = 0; i < count; i++) {
                appendTo(decide.p, _messenger->getBool(i));
            }
        }
        return true;
    }
    case ISSELECTNOW:
        if (ram->_isRun) {
            if (ram->_st0 == STATE_CLOSE || ram->_st0 == STATE_END) {
                _messenger->appendBool(false);
            } else {
                _messenger->appendBool(true);
            }
        } else {
            _messenger->appendBool(false);
        }
        return true;
    case ISEND:
        if (ram->_isRun) {
            _messenger->appendBool(false);
        } else {
            _messenger->appendBool(true);
        }
        return true;
    case GETSELECT:
        _messenger->appendInt(data->_selectNo);
        return true;
    case ISFO2TOP:
        if (ram->_st0 == STATE_SELECT && ram->_st1 == 0) {
            _messenger->appendBool(false);
        } else {
            _messenger->appendBool(true);
        }
        return true;
    case FO2TOP:
        if (ram->_st0 == STATE_SELECT && ram->_st1 == 0) {
            data->_selectNo = 0;
            if (_messenger->getIntCount() > 0) {
                work->_selectMax = _messenger->getInt(0);
                int count = _messenger->getBoolCount();
                if (count != 0 && count == work->_selectMax) {
                    igSmartPointer<igBoolList> decide(igBoolList::_instantiateRefFromPool(userPool(this)));
                    work->_decideList = decide;
                    for (int i = 0; i < count; i++) {
                        appendTo(decide.p, _messenger->getBool(i));
                    }
                }
            }
            setState(ram, STATE_FO2TOP);
            _messenger->appendBool(true);
        } else {
            _messenger->appendBool(false);
        }
        return true;
    case REMOVE:
        data->_selectNo = -1;
        setState(ram, STATE_CLOSE);
    default:
        return false;
    }
}
}
}
