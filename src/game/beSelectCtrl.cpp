#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/listAppend.h"
#include "dw4/game/beSelectCtrl.h"
#include "dw4/core/igDataLists.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include <stdio.h>
#include <string.h>
#include "dw4/support/emptyString.h"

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

/* bePadData::_lStk direction bits and bePadData::_button D-pad and face buttons. */
enum PadBits {
    STICK_UP = 0x1,
    STICK_RIGHT = 0x2,
    STICK_DOWN = 0x4,
    STICK_LEFT = 0x8,
    PAD_UP = 0x10,
    PAD_RIGHT = 0x20,
    PAD_DOWN = 0x40,
    PAD_LEFT = 0x80,
    PAD_DIRECTIONS = 0xF0,
    PAD_CIRCLE = 0x2000,
    PAD_CROSS = 0x4000
};

#define INFO_NAME info->getName()
#define SELECT_MODEL() { int ramNo = ram->_ramNo; _messenger->selectReceivers("MODELCTRL", INFO_NAME, ramNo); }
#define SEND_MODEL(sequence) { int ramNo = ram->_ramNo; _messenger->sendNamed("MODELCTRL", INFO_NAME, ramNo, sequence); }
#define SEND_SAVED_SEQUENCE() { const char *sequence = work->_svSeqName; int ramNo = ram->_ramNo; _messenger->sendNamed("MODELCTRL", INFO_NAME, ramNo, sequence); }
/* Asks the model whether it still plays the named sequence; the reply is the first bool. */
#define ASK_PLAYING(sequence) \
    SELECT_MODEL() \
    _messenger->appendString(sequence); \
    _messenger->dispatchSelected("ISSEQNAME");
#define PLAY_CURSOR_NG() \
    _messenger->selectGroup("SOUND"); \
    _messenger->appendString("CURSOR_NG"); \
    _messenger->dispatchSelected("PLAY");
#define SAVE_SEQUENCE(text) work->_svSeqName = text;
#define NEXT_STATE(ram) { (ram)->_st0 = (ram)->_st0 + 1; (ram)->_st3 = 0; (ram)->_st2 = 0; (ram)->_st1 = 0; }
#define NEXT_STEP(ram) { (ram)->_st1 = (ram)->_st1 + 1; (ram)->_st3 = 0; (ram)->_st2 = 0; }
#define ENTER_STATE(ram, state) { (ram)->_st0 = state; (ram)->_st3 = 0; (ram)->_st2 = 0; (ram)->_st1 = 0; }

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

void beSelectCtrl::onAddRam(beBaseInfoRam *infoArg)
{
    _messenger->registerReceiverFromInfo(infoArg, "SELECTCTRL");
}
}
}

static inline int waitOf(const beBaseInfoRam *ram) { return ram->_st2; }

namespace Gap {
namespace Bec {

void beSelectCtrl::updateRam(beBaseInfoRam *ram) {
    beBaseInfo *info;
    char slideText[16];
    char upText[16];
    char downText[16];
    char onText[16];
    int dpad;
    beSelectCtrlInfoRamData *data;
    int stick;
    int state;
    bool moved;
    beSelectCtrlInfoWork *work;
    bePadData *pad;
    bool left;
    bool right;
    int value;
    int selectNo;
    unsigned pressed;
    bool up;
    bool down;

    if (ram->_isRun == 0) return;
    info = ram->_parentInfo;
    data = (beSelectCtrlInfoRamData *)ram->getData("ONE");
    work = data->_work.p;
    pad = _padManager->getPadForPlayer(ram->_ramNo);
    state = ram->_st0;
    pressed = pad->_trigger;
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
            NEXT_STEP(ram)
            return;
        case 1:
            ASK_PLAYING("SQ_OPEN")
            if (_messenger->getBool(0) != 1) {
                sprintf(slideText, "SQ_LINESL%02d", data->_selectNo);
                SEND_MODEL(slideText)
                NEXT_STATE(ram)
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
                    value = data->_isTateSelect;
                    if ((value != 0 && up) || (value == 0 && left)) {
                        if (selectNo != 0) {
                            selectNo = selectNo - 1;
                            moved = true;
                            sprintf(upText, "SQ_LINEUP%02d", selectNo);
                            SAVE_SEQUENCE(upText)
                        }
                    } else if (((value != 0 && down) || (value == 0 && right)) && selectNo != work->_selectMax - 1) {
                        selectNo = selectNo + 1;
                        moved = true;
                        sprintf(downText, "SQ_LINEDW%02d", selectNo);
                        SAVE_SEQUENCE(downText)
                    }
                    if (moved) {
                        data->_selectNo = selectNo;
                        SEND_SAVED_SEQUENCE()
                        ram->_st3 = ram->_st3 + 1;
                    }
                    break;
                default:
                    ASK_PLAYING(work->_svSeqName.p)
                    if (!_messenger->getBool(0)) ram->_st3 = 0;
                }
            }
            if (pressed & PAD_CIRCLE) {
                if (work->_isCancel != 0) {
                    data->_selectNo = -1;
                    NEXT_STATE(ram)
                    return;
                }
                PLAY_CURSOR_NG()
                ram->_st1 = 2;
                ram->_st3 = 0;
                ram->_st2 = 0;
                return;
            }
            if (pressed & PAD_CROSS) {
                igBoolList *decide = work->_decideList;
                if (decide != 0 && decide->_data[(unsigned)data->_selectNo] == 0) {
                    PLAY_CURSOR_NG()
                    ram->_st1 = 2;
                    ram->_st3 = 0;
                    ram->_st2 = 0;
                    return;
                }
                sprintf(onText, "SQ_LINEON%02d", data->_selectNo);
                SAVE_SEQUENCE(onText)
                SEND_SAVED_SEQUENCE()
                NEXT_STEP(ram)
                return;
            }
            break;
        case 1:
            ASK_PLAYING(work->_svSeqName.p)
            if (!_messenger->getBool(0)) {
                NEXT_STATE(ram)
                return;
            }
            break;
        case 2:
            if (waitOf(ram) < 0x10) {
                ram->_st2 = ram->_st2 + 1;
                ram->_st3 = 0;
                return;
            }
            ram->_st1 = 0;
            ram->_st3 = 0;
            ram->_st2 = 0;
            return;
        }
        break;
    case STATE_CLOSE:
        switch (ram->_st1) {
        case 0:
            work->_svSeqName = data->_selectNo != -1 ? "SQ_CLOSE" : "SQ_CANCEL";

            SEND_SAVED_SEQUENCE()
            NEXT_STEP(ram)
            return;
        case 1:
            ASK_PLAYING(work->_svSeqName.p)
            if (!_messenger->getBool(0)) {
                NEXT_STATE(ram)
                return;
            }
            break;
        }
        break;
    case STATE_FO2TOP:
        switch (ram->_st1) {
        case 0:
            SEND_MODEL("SQ_FO2TOP")
            NEXT_STEP(ram)
            return;
        case 1:
            ASK_PLAYING("SQ_FO2TOP")
            if (!_messenger->getBool(0)) {
                ENTER_STATE(ram, STATE_SELECT)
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
    int count;
    beSelectCtrlInfoRamData *data;
    beSelectCtrlInfoWork *work;
    beSelectCtrlInfoWork *created;
    data = (beSelectCtrlInfoRamData *)ram->getData("ONE");
    work = data->_work;
    switch (_messenger->resolveEnumValue(getMsgActionMetaEnum(), message)) {
    case GENERATE:
        ram->_isRun = 1;
        ENTER_STATE(ram, STATE_OPEN)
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
        count = _messenger->getBoolCount();
        if (count != 0 && count == created->_selectMax) {
            igSmartPointer<igBoolList> decide(igBoolList::_instantiateRefFromPool(userPool(this)));
            created->_decideList = decide.p;
            for (int i = 0; i < count; i++) {
                appendTo(decide.p, _messenger->getBool(i));
            }
        }
        return 1;
    case ISSELECTNOW:
        if (ram->_isRun != 0) {
            if (ram->_st0 == STATE_CLOSE || ram->_st0 == STATE_END) {
                _messenger->appendBool(0);
            } else {
                _messenger->appendBool(1);
            }
        } else {
            _messenger->appendBool(0);
        }
        return 1;
    case ISEND:
        if (ram->_isRun != 0) {
            _messenger->appendBool(0);
        } else {
            _messenger->appendBool(1);
        }
        return 1;
    case GETSELECT:
        _messenger->appendInt(data->_selectNo);
        return 1;
    case ISFO2TOP:
        if (ram->_st0 == STATE_SELECT && ram->_st1 == 0) {
            _messenger->appendBool(0);
        } else {
            _messenger->appendBool(1);
        }
        return 1;
    case FO2TOP:
        if (ram->_st0 == STATE_SELECT && ram->_st1 == 0) {
            data->_selectNo = 0;
            if (_messenger->getIntCount() > 0) {
                work->_selectMax = _messenger->getInt(0);
                count = _messenger->getBoolCount();
                if (count != 0 && count == work->_selectMax) {
                    igSmartPointer<igBoolList> decide(igBoolList::_instantiateRefFromPool(userPool(this)));
                    work->_decideList = decide.p;
                    for (int i = 0; i < count; i++) {
                        appendTo(decide.p, _messenger->getBool(i));
                    }
                }
            }
            ENTER_STATE(ram, STATE_FO2TOP)
            _messenger->appendBool(1);
        } else {
            _messenger->appendBool(0);
        }
        return 1;
    case REMOVE:
        data->_selectNo = -1;
        ENTER_STATE(ram, STATE_CLOSE)
    default:
        return 0;
    }
}
}
}
