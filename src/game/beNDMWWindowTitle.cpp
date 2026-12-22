/* The title windows of the status screens: the shared beNDMWWindowTitle update, and the model and
 * text setup of beNDMWStatusTitle00..04 (background, Digimon face, account and title plates). */
#include "dw4/game/beDataObjInt.h"
#include "dw4/game/beDataObjList.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/ndmw/beNDMWStatusTitle00.h"
#include "dw4/game/ndmw/beNDMWStatusTitle01.h"
#include "dw4/game/ndmw/beNDMWStatusTitle02.h"
#include "dw4/game/ndmw/beNDMWStatusTitle03.h"
#include "dw4/game/ndmw/beNDMWStatusTitle04.h"
#include "dw4/game/ndmw/windowMessages.h"
#include "dw4/game/ndmw/beNDMWWindow.h"
#include "dw4/game/stateSteps.h"
#include "dw4/game/ndmw/statusMessages.h"
#include "dw4/game/ndmw/species.h"
#include "dw4/game/ndmw/textFields.h"

namespace Gap {
namespace Bec {

/* A null-terminated list of the STWINFONT06 text elements a layout switches (font030..font071). */
typedef struct FontNameList { const char *name[29]; } FontNameList;
extern "C" {
FontNameList g_statusLayoutFontNames = { {
    "font030", "font031", "font032", "font033", "font034", "font035", "font036", "font037", "font038", "font039",
    "font060", "font061", "font000", "font001", "font010", "font011", "font040", "font041", "font042", "font043",
    "font044", "font045", "font046", "font047", "font048", "font049", "font070", "font071", 0
} };
FontNameList g_shopLayoutFontNames = { {
    "font030", "font031", "font032", "font033", "font034", "font035", "font036", "font037", "font038", "font039",
    "font060", "font061", "font000", "font001", "font010", "font011", "font040", "font041", "font042", "font043",
    "font044", "font045", "font046", "font047", "font048", "font049", "font070", "font071", 0
} };
}

/* Shared title update: st0 0 runs the title's Setup, 2 plays the queued closes and asks the children
 * to close, 3 waits for the close to finish and ends the run. */
void beNDMWWindowTitle::update() {
    switch (_st0) {
    case WINDOW_OPEN:
        setup();
        nextState(this);
        break;
    case WINDOW_RUN:
        break;
    case WINDOW_CLOSE:
        beginClose(this);
        break;
    case WINDOW_WAIT_CLOSED:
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
    CLOSE_TEXT_LATER(this, "STWINFONT06", "font030");
    CLOSE_TEXT_LATER(this, "STWINFONT06", "font031");
    CLOSE_TEXT_LATER(this, "STWINFONT06", "font032");
    CLOSE_TEXT_LATER(this, "STWINFONT06", "font033");
    CLOSE_TEXT_LATER(this, "STWINFONT06", "font034");
    CLOSE_TEXT_LATER(this, "STWINFONT06", "font035");
    CLOSE_TEXT_LATER(this, "STWINFONT06", "font036");
    CLOSE_TEXT_LATER(this, "STWINFONT06", "font037");
    CLOSE_TEXT_LATER(this, "STWINFONT06", "font038");
    CLOSE_TEXT_LATER(this, "STWINFONT06", "font039");
    CLOSE_TEXT_LATER(this, "STWINFONT06", "font060");
    CLOSE_TEXT_LATER(this, "STWINFONT06", "font061");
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
    runMessageScript("txt_status.lua", STATUS_MSG_STAT_NAMES);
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
    playQueuedModelClose();
    _modelCloseInfoNameList->removeAll();
    _modelCloseRamNoList->_count = 0;
    _modelCloseSeqNameList->removeAll();
    sendSubWindow(this, "UPDATE");
    beDataObjList *player = getPlayer(this);
    {
        igStringRef sequence;
        unsigned int digimonNo = player->searchInt("DIGIMONNO")->_data;
        switch (digimonNo) {
        case SPECIES_AGUMON:
        default: sequence = "SQ_agumonOPEN"; break;
        case SPECIES_VEEMON: sequence = "SQ_vmonOPEN"; break;
        case SPECIES_GUILMON: sequence = "SQ_girumonOPEN"; break;
        case SPECIES_DORUMON: sequence = "SQ_dorumonOPEN"; break;
        case SPECIES_WEREGARURUMON: sequence = "SQ_weregaruOPEN"; break;
        case SPECIES_HERCULES_KABUTERIMON: sequence = "SQ_hekabutOPEN"; break;
        case SPECIES_WARGREYMON: sequence = "SQ_wargreyOPEN"; break;
        case SPECIES_CLAVIS_ANGEMON: sequence = "SQ_angelrOPEN"; break;
        case SPECIES_BEELZEMON_BLAST_MODE: sequence = "SQ_beelzebOPEN"; break;
        case SPECIES_ALPHAMON: sequence = "SQ_alphaOPEN"; break;
        case SPECIES_BLACK_WARGREYMON: sequence = "SQ_bwargreyOPEN"; break;
        case SPECIES_IMPERIALDRAMON_FIGHTER_MODE: sequence = "SQ_impdrafmOPEN"; break;
        case SPECIES_IMPERIALDRAMON_PALADIN_MODE: sequence = "SQ_impdrapmOPEN"; break;
        case SPECIES_METALGARURUMON: sequence = "SQ_metalgaruOPEN"; break;
        case SPECIES_GALLANTMON_CRIMSON_MODE: sequence = "SQ_dukecrimOPEN"; break;
        case SPECIES_SUSANOOMON: sequence = "SQ_susanooOPEN"; break;
        }
        presentModel("i_stdigiface", _playerNo, sequence.p, "SQ_CLOSE", igVec3f(AT_FACE));
    }
}

/* Status layout: the Digimon face and the status base plate, with every layout font shown and the
 * STWINFONT04 font001 element shown. */
void beNDMWStatusTitle01::showStatusLayout() {
    showDigimonFace();
    presentModelAtOrigin("i_stbase", _playerNo, "SQ_LOPEN", "SQ_CLOSE");
    FontNameList fonts = g_statusLayoutFontNames;
    const char **font = fonts.name;
    if (*font != 0) {
        do {
            switchCell(this, "STWINFONT06", *font, "DISPON");
            font++;
        } while (*font != 0);
    }
    switchCell(this, "STWINFONT04", "font001", "DISPON");
}

/* Shop layout: the Digimon face on the shop base plate, with every layout font and the STWINFONT04
 * font001 element hidden. */
void beNDMWStatusTitle01::showShopLayout() {
    showDigimonFace();
    presentModelAtOrigin("j_shbase", _playerNo, "SQ_OPEN", "SQ_CLOSE");
    FontNameList fonts = g_shopLayoutFontNames;
    const char **font = fonts.name;
    if (fonts.name[0] != 0) {
        do {
            switchCell(this, "STWINFONT06", *font, "DISPOFF");
            font += 1;
        } while (*font != 0);
    }
    switchCell(this, "STWINFONT04", "font001", "DISPOFF");
}

/* Message window plate. */
void beNDMWStatusTitle02::setup() {
    presentModelAtOrigin("i_messwn", 0, "SQ_STOPEN", "SQ_STCLOSE");
}

/* Button-guide plate: queues its three STWINFONT34 texts (font000 Select, font001 Confirm, font002
 * Cancel) for closing and runs txt_status.lua call 0, which fills them. */
void beNDMWStatusTitle03::setup() {
    presentModelAtOrigin("i_staccount", 0, "SQ_OPEN", "SQ_CLOSE");
    CLOSE_TEXT_LATER(this, "STWINFONT34", "font000");
    CLOSE_TEXT_LATER(this, "STWINFONT34", "font001");
    CLOSE_TEXT_LATER(this, "STWINFONT34", "font002");
    runMessageScript("txt_status.lua", STATUS_MSG_KEY_HELP);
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
    CLOSE_TEXT_LATER(this, "STWINFONT12", "font000");
    runMessageScript("txt_status.lua", _entCode);
}
}
}
