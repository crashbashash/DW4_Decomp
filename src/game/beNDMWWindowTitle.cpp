/* The title windows of the status screens: the shared beNDMWWindowTitle update, and the model and
 * text setup of beNDMWStatusTitle00..04 (background, Digimon face, account and title plates). */
#include "dw4/support/reflected.h"
#include "dw4/game/ndmw/beNDMWStatusTitle01.h"
#include "dw4/game/ndmw/beNDMWStatusTitle03.h"
#include "dw4/core/StringPool.h"
#include "dw4/game/beDBManager.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/ndmw/beNDMWStatusTitle00.h"
#include "dw4/game/ndmw/beNDMWStatusTitle02.h"
#include "dw4/game/ndmw/beNDMWStatusTitle04.h"
#include "dw4/game/ndmw/beNDMWWindow.h"
#include "dw4/game/ndmw/beNDMWWindowTitle.h"

namespace Gap {
namespace Bec {

/* A null-terminated list of the STWINFONT06 text elements a layout switches (font030..font071). */
typedef struct FontNameList { const char *name[29]; } FontNameList;
extern "C" {
FontNameList g_statusLayoutFontNames = { { "font030", "font031", "font032", "font033", "font034", "font035", "font036", "font037", "font038", "font039", "font060", "font061", "font000", "font001", "font010", "font011", "font040", "font041", "font042", "font043", "font044", "font045", "font046", "font047", "font048", "font049", "font070", "font071", 0 } };
FontNameList g_shopLayoutFontNames = { { "font030", "font031", "font032", "font033", "font034", "font035", "font036", "font037", "font038", "font039", "font060", "font061", "font000", "font001", "font010", "font011", "font040", "font041", "font042", "font043", "font044", "font045", "font046", "font047", "font048", "font049", "font070", "font071", 0 } };
}

/* Shared title update: st0 0 runs the title's Setup, 2 plays the queued closes and asks the children
 * to close, 3 waits for the close to finish and ends the run. */
void beNDMWWindowTitle::update() {
    switch (_st0) {
    case 0:
        setup();
        _st0++;
        _st3 = 0;
        _st2 = 0;
        _st1 = 0;
        break;
    case 1:
        break;
    case 2:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        _st0++;
        _st3 = 0;
        _st2 = 0;
        _st1 = 0;
        break;
    case 3:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* Status background: the back plate and the background clear. */
void beNDMWStatusTitle00::setup() {
    presentModelAtOrigin("i_stback", 0, "SQ_OPEN", "SQ_CLOSE");
    presentModelAtOrigin("i_bgclear", 0, "SQ_OPEN", "SQ_CLOSE");
}

/* Player title setup: queues the twelve STWINFONT06 layout texts (font030..font039, font060,
 * font061) for closing, fills the STWINFONT02/04/06 header and value texts with a blank, runs
 * txt_status.lua call 3, then shows the status layout (entry code 0) or the shop layout. */
void beNDMWStatusTitle01::setup() {
    _textCloseTypeList->append("STWINFONT06");
    _textCloseNameList->append("font030");
    _textCloseTypeList->append("STWINFONT06");
    _textCloseNameList->append("font031");
    _textCloseTypeList->append("STWINFONT06");
    _textCloseNameList->append("font032");
    _textCloseTypeList->append("STWINFONT06");
    _textCloseNameList->append("font033");
    _textCloseTypeList->append("STWINFONT06");
    _textCloseNameList->append("font034");
    _textCloseTypeList->append("STWINFONT06");
    _textCloseNameList->append("font035");
    _textCloseTypeList->append("STWINFONT06");
    _textCloseNameList->append("font036");
    _textCloseTypeList->append("STWINFONT06");
    _textCloseNameList->append("font037");
    _textCloseTypeList->append("STWINFONT06");
    _textCloseNameList->append("font038");
    _textCloseTypeList->append("STWINFONT06");
    _textCloseNameList->append("font039");
    _textCloseTypeList->append("STWINFONT06");
    _textCloseNameList->append("font060");
    _textCloseTypeList->append("STWINFONT06");
    _textCloseNameList->append("font061");
    queueText("STWINFONT02", "font000", " ", "LEFT");
    queueText("STWINFONT04", "font000", " ", "CENTER");
    queueText("STWINFONT04", "font001", " ", "LEFT");
    queueText("STWINFONT06", "font000", " ", "RIGHT");
    queueText("STWINFONT06", "font001", " ", "RIGHT");
    queueText("STWINFONT06", "font010", " ", "RIGHT");
    queueText("STWINFONT06", "font011", " ", "RIGHT");
    queueText("STWINFONT06", "font040", " ", "RIGHT");
    queueText("STWINFONT06", "font041", " ", "RIGHT");
    queueText("STWINFONT06", "font042", " ", "RIGHT");
    queueText("STWINFONT06", "font043", " ", "RIGHT");
    queueText("STWINFONT06", "font044", " ", "RIGHT");
    queueText("STWINFONT06", "font045", " ", "RIGHT");
    queueText("STWINFONT06", "font046", " ", "RIGHT");
    queueText("STWINFONT06", "font047", " ", "RIGHT");
    queueText("STWINFONT06", "font048", " ", "RIGHT");
    queueText("STWINFONT06", "font049", " ", "RIGHT");
    queueText("STWINFONT06", "font070", " ", "RIGHT");
    queueText("STWINFONT06", "font071", " ", "RIGHT");
    runMessageScript("txt_status.lua", 3);
    if (_entCode == 0) {
        showStatusLayout();
    } else {
        showShopLayout();
    }
}

/* Replaces the window's queued model closes with the face of the current player's Digimon: plays
 * and empties the close lists, refreshes the sub-window and game RAM for the player, then presents
 * i_stdigiface opening on the sequence of that Digimon (DIGIMONNO 0..15; anything else Agumon). */
void beNDMWStatusTitle01::showDigimonFace() {
    unsigned int digimonNo;
    ::igObject *player;

    playQueuedModelClose();
    _modelCloseInfoNameList->removeAll();
    _modelCloseRamNoList->_count = 0;
    _modelCloseSeqNameList->removeAll();
    _messenger->selectGroup("SUBWND");
    _messenger->appendInt(_playerNo);
    _messenger->dispatchSelected("UPDATE");
    _messenger->selectGroup("GAMERAM");
    _messenger->appendInt(_playerNo);
    _messenger->dispatchSelected("GETPLAYER");
    player = (::igObject *)_messenger->getObject(0);
    {
        igStringRef sequence;
        digimonNo = igProperty_GetRecord(player, "DIGIMONNO")->_data;
        switch (digimonNo) {
        default: sequence = "SQ_agumonOPEN"; break;
        case 1:  sequence = "SQ_vmonOPEN"; break;
        case 2:  sequence = "SQ_girumonOPEN"; break;
        case 3:  sequence = "SQ_dorumonOPEN"; break;
        case 4:  sequence = "SQ_weregaruOPEN"; break;
        case 5:  sequence = "SQ_hekabutOPEN"; break;
        case 6:  sequence = "SQ_wargreyOPEN"; break;
        case 7:  sequence = "SQ_angelrOPEN"; break;
        case 8:  sequence = "SQ_beelzebOPEN"; break;
        case 9:  sequence = "SQ_alphaOPEN"; break;
        case 10: sequence = "SQ_bwargreyOPEN"; break;
        case 11: sequence = "SQ_impdrafmOPEN"; break;
        case 12: sequence = "SQ_impdrapmOPEN"; break;
        case 13: sequence = "SQ_metalgaruOPEN"; break;
        case 14: sequence = "SQ_dukecrimOPEN"; break;
        case 15: sequence = "SQ_susanooOPEN"; break;
        }
        presentModel("i_stdigiface", _playerNo, (const char *)sequence.p, "SQ_CLOSE", igVec3f(-410.0f, 240.0f, 0.0f));
    }
}

/* Status layout: the Digimon face and the status base plate, with every layout font shown and the
 * STWINFONT04 font001 element shown. */
void beNDMWStatusTitle01::showStatusLayout() {
    FontNameList fonts;
    const char **font;
    showDigimonFace();
    presentModelAtOrigin("i_stbase", _playerNo, "SQ_LOPEN", "SQ_CLOSE");
    fonts = g_statusLayoutFontNames;
    font = fonts.name;
    if (*font != 0) {
        do {
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("STWINFONT06");
            _messenger->appendString(*font);
            _messenger->appendString("DISPON");
            _messenger->dispatchSelected("SWITCH");
            font++;
        } while (*font != 0);
    }
    _messenger->selectGroup("TEXTCTL");
    _messenger->appendString("STWINFONT04");
    _messenger->appendString("font001");
    _messenger->appendString("DISPON");
    _messenger->dispatchSelected("SWITCH");
}

/* Shop layout: the Digimon face on the shop base plate, with every layout font and the STWINFONT04
 * font001 element hidden. */
void beNDMWStatusTitle01::showShopLayout() {
    FontNameList fonts;
    const char **font;
    showDigimonFace();
    presentModelAtOrigin("j_shbase", _playerNo, "SQ_OPEN", "SQ_CLOSE");
    fonts = g_shopLayoutFontNames;
    font = fonts.name;
    if (fonts.name[0] != 0) {
        do {
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("STWINFONT06");
            _messenger->appendString(*font);
            _messenger->appendString("DISPOFF");
            _messenger->dispatchSelected("SWITCH");
            font += 1;
        } while (*font != 0);
    }
    _messenger->selectGroup("TEXTCTL");
    _messenger->appendString("STWINFONT04");
    _messenger->appendString("font001");
    _messenger->appendString("DISPOFF");
    _messenger->dispatchSelected("SWITCH");
}

/* Message window plate. */
void beNDMWStatusTitle02::setup() {
    presentModelAtOrigin("i_messwn", 0, "SQ_STOPEN", "SQ_STCLOSE");
}

/* Button-guide plate: queues its three STWINFONT34 texts (font000 Select, font001 Confirm, font002
 * Cancel) for closing and runs txt_status.lua call 0, which fills them. */
void beNDMWStatusTitle03::setup() {
    presentModelAtOrigin("i_staccount", 0, "SQ_OPEN", "SQ_CLOSE");
    _textCloseTypeList->append("STWINFONT34");
    _textCloseNameList->append("font000");
    _textCloseTypeList->append("STWINFONT34");
    _textCloseNameList->append("font001");
    _textCloseTypeList->append("STWINFONT34");
    _textCloseNameList->append("font002");
    runMessageScript("txt_status.lua", 0);
}

/* Colours the plate's Cancel prompt (font002): DEFAULTCOLOR when enabled, CANCELCOLOR otherwise. */
void beNDMWStatusTitle03::setCancelPromptEnabled(int enabled) {
    _messenger->selectGroup("TEXTCTL");
    _messenger->appendString("STWINFONT34");
    _messenger->appendString("font002");
    if (enabled != 0) {
        _messenger->dispatchSelected("DEFAULTCOLOR");
        return;
    }
    _messenger->dispatchSelected("CANCELCOLOR");
}

/* Title plate: queues its STWINFONT12 font000 text for closing and runs txt_status.lua with the
 * window's entry code as the call number. */
void beNDMWStatusTitle04::setup() {
    presentModelAtOrigin("i_sttitle", 0, "SQ_OPEN", "SQ_CLOSE");
    _textCloseTypeList->append("STWINFONT12");
    _textCloseNameList->append("font000");
    runMessageScript("txt_status.lua", _entCode);
}
}
}
