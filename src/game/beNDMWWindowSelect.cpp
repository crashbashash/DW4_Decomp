#include "dw4/support/reflected.h"
#include "dw4/game/ndmw/beNDMWWindowSelect.h"
#include "dw4/core/StringPool.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/ndmw/beNDMWStatusSelect00.h"
#include "dw4/game/ndmw/beNDMWStatusSelect01.h"
#include "dw4/game/ndmw/beNDMWStatusSelectE0.h"
#include "dw4/game/ndmw/beNDMWStatusSelectE1.h"
#include "dw4/game/ndmw/beNDMWWindow.h"

extern "C" char SELECTCTRL[];
extern "C" char NOCANCEL[];
extern "C" char GENERATE_4[];
extern "C" char GETSELECT[];
extern "C" char ISEND[];
extern "C" char FO2TOP[];
extern "C" char ISFO2TOP[];
extern "C" char i_stmenu01[];
extern "C" char SQ_3LINEUPOPEN[];
extern "C" char SQ_3LINEDOWNOPEN[];
extern "C" char SQ_4LINEOPEN[];
extern "C" char SQ_CLOSE_4[];
extern "C" char STWINFONT08[];
extern "C" char STWINFONT09[];
extern "C" char STWINFONT29_2[];
extern "C" char font000[];
extern "C" char font001[];
extern "C" char font002[];
extern "C" char font003[];
extern "C" char font100[];
extern "C" char txt_status_lua[];
extern "C" char i_stcursor01[];
extern "C" char i_stcursor02[];
extern "C" char i_stmesscr[];

namespace Gap {
namespace Bec {

void beNDMWWindowSelect::update() {
    switch (_st0) {
    case 0:
        setup();
        _messenger->selectReceivers(SELECTCTRL, _infoName, _playerNo);
        _messenger->appendInt(_selectMax);
        _messenger->appendInt(_startPoint);
        _messenger->appendVec3(igVec3f(_offsetPos));
        if (_isNoCancel) {
            _messenger->appendString(NOCANCEL);
        }
        if (getDecideList()) {
            for (int i = 0; i < getDecideList()->_count; i++) {
                _messenger->appendBool(getDecideList()->get(i));
            }
        }
        _messenger->dispatchSelected(GENERATE_4);
        _st0++;
        _st3 = 0;
        _st2 = 0;
        _st1 = 0;
    case 1:
        _messenger->sendNamed(SELECTCTRL, _infoName, _playerNo, GETSELECT);
        {
            int selected = _messenger->getInt(0);
            _mother->_retCode = selected;
        }
        _messenger->sendNamed(SELECTCTRL, _infoName, _playerNo, ISEND);
        if (_messenger->getBool(0) == 0) {
            break;
        }
        _st0++;
        _st3 = 0;
        _st2 = 0;
        _st1 = 0;
    case 2:
        playQueuedModelClose();
        clearQueuedText();
        _st0++;
        _st3 = 0;
        _st2 = 0;
        _st1 = 0;
    case 3:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    case 4:
        if (canRequestFO2TOP()) {
            _messenger->selectReceivers(SELECTCTRL, _infoName, _playerNo);
            _messenger->appendInt(_selectMax);
            if (getDecideList()) {
                for (int i = 0; i < _decideList->_count; i++) {
                    _messenger->appendBool((*(igBoolList **)&_decideList)->get(i));
                }
            }
            _messenger->dispatchSelected(FO2TOP);
            _messenger->sendNamed(SELECTCTRL, _infoName, _playerNo, GETSELECT);
            {
            int selected = _messenger->getInt(0);
            _mother->_retCode = selected;
        }
        }
        _st0 = 1;
        _st3 = 0;
        _st2 = 0;
        _st1 = 0;
        break;
    }
}

bool beNDMWWindowSelect::canRequestFO2TOP() {
    _messenger->sendNamed(SELECTCTRL, (const char *)_infoName, _playerNo, ISFO2TOP);
    return !_messenger->getBool(0);
}

void beNDMWStatusSelect00::setup() {
    presentModelAtOrigin(i_stmenu01, 0, SQ_3LINEUPOPEN, SQ_CLOSE_4);
    _textCloseTypeList->append(STWINFONT08);
    _textCloseNameList->append(font000);
    _textCloseTypeList->append(STWINFONT08);
    _textCloseNameList->append(font001);
    _textCloseTypeList->append(STWINFONT08);
    _textCloseNameList->append(font002);
    runMessageScript(txt_status_lua, 0xF);
    _infoName = i_stcursor02;
    _selectMax = 3;
    _offsetPos[0] = -83.0f;
    _offsetPos[1] = 209.0f;
    _offsetPos[2] = 0.0f;
    _isNoCancel = 0;
}

void beNDMWStatusSelect01::setup() {
    {
    /* the model sequence to open with: empty unless the entry code selects one */
    igStringRef sequence;
    switch (_entCode) {
    case 0x1F:
    case 0x5B:
        sequence = SQ_3LINEDOWNOPEN;
        _selectMax = 3;
        break;
    case 0x3D:
        sequence = SQ_4LINEOPEN;
        _selectMax = 4;
        break;
    }
    presentModelAtOrigin(i_stmenu01, 0, sequence.p, SQ_CLOSE_4);
    }
    queueText(STWINFONT29_2, font100, " ", "LEFT");
    queueText(STWINFONT09, font000, " ", "LEFT");
    queueText(STWINFONT09, font001, " ", "LEFT");
    queueText(STWINFONT09, font002, " ", "LEFT");
    queueText(STWINFONT09, font003, " ", "LEFT");
    if (_entCode > 0) {
        runMessageScript(txt_status_lua, _entCode);
    }
    _infoName = i_stcursor02;
    _offsetPos[0] = -83.0f;
    _offsetPos[1] = 172.0f;
    _offsetPos[2] = 0.0f;
    _isNoCancel = 0;
}

void beNDMWStatusSelectE0::setup() {
    queueText(STWINFONT29_2, font100, " ", "LEFT");
    queueText(STWINFONT29_2, font000, " ", "LEFT");
    queueText(STWINFONT29_2, font001, " ", "LEFT");
    queueText(STWINFONT29_2, font002, " ", "LEFT");
    if (_entCode > 0) {
        runMessageScript(txt_status_lua, _entCode);
    }
    _infoName = i_stmesscr;
    _offsetPos[0] = 0;
    _offsetPos[1] = 0;
    _offsetPos[2] = 0;
    _startPoint = 0;
    _isNoCancel = 0;
}

void beNDMWStatusSelectE1::setup() {
    _infoName = i_stcursor01;
    _isNoCancel = 0;
}
}
}
