#include "dw4/game/beMessenger.h"
#include "dw4/game/ndmw/beNDMWStatusSelect00.h"
#include "dw4/game/ndmw/beNDMWStatusSelect01.h"
#include "dw4/game/ndmw/beNDMWStatusSelectE0.h"
#include "dw4/game/ndmw/beNDMWStatusSelectE1.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/game/ndmw/beNDMWWindow.h"
#include "dw4/game/stateSteps.h"
#include "dw4/game/ndmw/statusMessages.h"
#include "dw4/game/ndmw/textFields.h"

namespace Gap {
namespace Bec {

void beNDMWWindowSelect::update() {
    switch (_st0) {
    case WINDOW_OPEN:
        setup();
        _messenger->selectReceivers("SELECTCTRL", _infoName, _playerNo);
        _messenger->appendInt(_selectMax);
        _messenger->appendInt(_startPoint);
        _messenger->appendVec3(igVec3f(_offsetPos));
        if (_isNoCancel) {
            _messenger->appendString("NOCANCEL");
        }
        if (getDecideList()) {
            for (int i = 0; i < getDecideList()->getCount(); i++) {
                _messenger->appendBool(getDecideList()->get(i));
            }
        }
        _messenger->dispatchSelected("GENERATE");
        nextState(this);
    case WINDOW_RUN:
        _messenger->sendNamed("SELECTCTRL", _infoName, _playerNo, "GETSELECT");
        {
            int selected = _messenger->getInt(0);
            _mother->_retCode = selected;
        }
        _messenger->sendNamed("SELECTCTRL", _infoName, _playerNo, "ISEND");
        if (_messenger->getBool(0) == 0) {
            break;
        }
        nextState(this);
    case WINDOW_CLOSE:
        playQueuedModelClose();
        clearQueuedText();
        nextState(this);
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    case WINDOW_RELOAD:
        if (canRequestFO2TOP()) {
            _messenger->selectReceivers("SELECTCTRL", _infoName, _playerNo);
            _messenger->appendInt(_selectMax);
            if (getDecideList()) {
                for (int i = 0; i < _decideList->getCount(); i++) {
                    _messenger->appendBool((*(igBoolList **)&_decideList)->get(i));
                }
            }
            _messenger->dispatchSelected("FO2TOP");
            _messenger->sendNamed("SELECTCTRL", _infoName, _playerNo, "GETSELECT");
            {
            int selected = _messenger->getInt(0);
            _mother->_retCode = selected;
        }
        }
        setState(this, WINDOW_RUN);
        break;
    }
}

bool beNDMWWindowSelect::canRequestFO2TOP() {
    _messenger->sendNamed("SELECTCTRL", _infoName, _playerNo, "ISFO2TOP");
    return !_messenger->getBool(0);
}

/* The main menu's three rows. */
void beNDMWStatusSelect00::setup() {
    presentModelAtOrigin("i_stmenu01", 0, "SQ_3LINEUPOPEN", "SQ_CLOSE");
    CLOSE_TEXT_LATER(this, FIELD_MAIN_MENU, "font000");
    CLOSE_TEXT_LATER(this, FIELD_MAIN_MENU, "font001");
    CLOSE_TEXT_LATER(this, FIELD_MAIN_MENU, "font002");
    runMessageScript("txt_status.lua", STATUS_MSG_MAIN_MENU);
    _infoName = "i_stcursor02";
    _selectMax = 3;
    _offsetPos[0] = -83.0f;
    _offsetPos[1] = 209.0f;
    _offsetPos[2] = 0.0f;
    _isNoCancel = 0;
}

/* The menu of a page; _entCode is the message with its rows. */
void beNDMWStatusSelect01::setup() {
    {
    /* the model sequence to open with: empty unless the entry code selects one */
    igStringRef sequence;
    switch (_entCode) {
    case STATUS_MSG_EQUIPMENT_MENU:
    case STATUS_MSG_TECHNIQUE_MENU:
        sequence = "SQ_3LINEDOWNOPEN";
        _selectMax = 3;
        break;
    case STATUS_MSG_FOLDER_MENU:
        sequence = "SQ_4LINEOPEN";
        _selectMax = 4;
        break;
    }
    presentModelAtOrigin("i_stmenu01", 0, sequence.p, "SQ_CLOSE");
    }
    queueText(FIELD_MESSAGE, "font100", " ", "LEFT");
    queueText(FIELD_SUB_MENU, "font000", " ", "LEFT");
    queueText(FIELD_SUB_MENU, "font001", " ", "LEFT");
    queueText(FIELD_SUB_MENU, "font002", " ", "LEFT");
    queueText(FIELD_SUB_MENU, "font003", " ", "LEFT");
    if (_entCode > 0) {
        runMessageScript("txt_status.lua", _entCode);
    }
    _infoName = "i_stcursor02";
    _offsetPos[0] = -83.0f;
    _offsetPos[1] = 172.0f;
    _offsetPos[2] = 0.0f;
    _isNoCancel = 0;
}

/* A menu of up to three rows in the message line: the answers to a question, or what can be done with a slot. _entCode is the message with its
 * rows, 0 when the owner writes them itself. */
void beNDMWStatusSelectE0::setup() {
    queueText(FIELD_MESSAGE, "font100", " ", "LEFT");
    queueText(FIELD_MESSAGE, "font000", " ", "LEFT");
    queueText(FIELD_MESSAGE, "font001", " ", "LEFT");
    queueText(FIELD_MESSAGE, "font002", " ", "LEFT");
    if (_entCode > 0) {
        runMessageScript("txt_status.lua", _entCode);
    }
    _infoName = "i_stmesscr";
    _offsetPos[0] = 0;
    _offsetPos[1] = 0;
    _offsetPos[2] = 0;
    _startPoint = 0;
    _isNoCancel = 0;
}

/* A cursor over a list that its owner draws; the owner also sets the place and the number of rows. */
void beNDMWStatusSelectE1::setup() {
    _infoName = "i_stcursor01";
    _isNoCancel = 0;
}
}
}
