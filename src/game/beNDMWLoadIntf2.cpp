#include "dw4/game/beDataBase.h"
#include "dw4/game/beDataObjBool.h"
#include "dw4/game/beDataObjInt.h"
#include "dw4/game/beDataObjList.h"
#include "dw4/game/beFont.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beUnicodeObj.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2CommonIntf.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2ComMdlCtrl.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2CtrlData.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2DataSelIntf.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2DegiStateCtrl.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2Diffselect.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2Info.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2MakeChr.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2MesWin.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2NameSel.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2SelSlot.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2TextOrder.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/game/saveResult.h"
#include "dw4/game/padBits.h"
#include "dw4/game/ndmw/loadMessages.h"
#include "dw4/game/gameLimits.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2.h"
#include "dw4/game/ndmw/beNDMWLoadSavePlWork.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/be.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igObject.h"
#include <stdio.h>
#include <string.h>
#include "dw4/game/stateSteps.h"
#include "dw4/support/version.h"








/* One row of the name-entry letter grid (row = tate, column = yoko): letterCount full-width UTF-16
 * letters. Rows 0-3 are lower case, upper case, digits and symbols, 4-23 hiragana and katakana,
 * 24-27 the Latin rows again and 28-29 accented letters. */
struct NameEntryLetterRow { int letterCount; unsigned short letters[32]; };

/* One entry of the slot screen: the slot-cursor sequence that points at it (SQ_SELECT..) and its
 * index in beNDMWMcUtilCtrl::_slot. g_slotMarkSelectSeqs lists the multitap layout (ports 1A-1D,
 * then slot 2), g_slotModeSelectSeqs the two-slot layout. */
struct SlotCursorEntry { const char *sequence; int mcSlot; };

using namespace Gap::Bec;

extern "C" {
const char *g_saveAreaWindowNames[4] = { "j_saveareawin01", "j_saveareawin02", "j_saveareawin03", "j_saveareawin04" };
const char *g_saveAreaLineSelectSeqs[4] = { "SQ_LINESL00", "SQ_LINESL01", "SQ_LINESL02", "SQ_LINESL03" };
const char *g_saveAreaLineOnSeqs[4] = { "SQ_LINEON00", "SQ_LINEON01", "SQ_LINEON02", "SQ_LINEON03" };
NameEntryLetterRow g_nameEntryLetterRows[30] = {
    /* a to z */
    {26, {0xFF41, 0xFF42, 0xFF43, 0xFF44, 0xFF45, 0xFF46, 0xFF47, 0xFF48, 0xFF49, 0xFF4A, 0xFF4B, 0xFF4C, 0xFF4D,
        0xFF4E, 0xFF4F, 0xFF50, 0xFF51, 0xFF52, 0xFF53, 0xFF54, 0xFF55, 0xFF56, 0xFF57, 0xFF58, 0xFF59, 0xFF5A}},
    /* A to Z */
    {26, {0xFF21, 0xFF22, 0xFF23, 0xFF24, 0xFF25, 0xFF26, 0xFF27, 0xFF28, 0xFF29, 0xFF2A, 0xFF2B, 0xFF2C, 0xFF2D,
        0xFF2E, 0xFF2F, 0xFF30, 0xFF31, 0xFF32, 0xFF33, 0xFF34, 0xFF35, 0xFF36, 0xFF37, 0xFF38, 0xFF39, 0xFF3A}},
    /* 0 to 9 */
    {10, {0xFF10, 0xFF11, 0xFF12, 0xFF13, 0xFF14, 0xFF15, 0xFF16, 0xFF17, 0xFF18, 0xFF19}},
    /* & ! ? ~, the long-vowel bar, the middle dot and the colon */
    {7, {0xFF06, 0xFF01, 0xFF1F, 0xFF5E, 0x30FC, 0x30FB, 0xFF1A}},
    /* hiragana a i u e o, small a i u e o */
    {10, {0x3042, 0x3044, 0x3046, 0x3048, 0x304A, 0x3041, 0x3043, 0x3045, 0x3047, 0x3049}},
    /* hiragana ka to ko, ga to go */
    {10, {0x304B, 0x304D, 0x304F, 0x3051, 0x3053, 0x304C, 0x304E, 0x3050, 0x3052, 0x3054}},
    /* hiragana sa to so, za to zo */
    {10, {0x3055, 0x3057, 0x3059, 0x305B, 0x305D, 0x3056, 0x3058, 0x305A, 0x305C, 0x305E}},
    /* hiragana ta to to, small tsu, da to do, small tsu again */
    {12, {0x305F, 0x3061, 0x3064, 0x3066, 0x3068, 0x3063, 0x3060, 0x3062, 0x3065, 0x3067, 0x3069, 0x3063}},
    /* hiragana na to no */
    {5, {0x306A, 0x306B, 0x306C, 0x306D, 0x306E}},
    /* hiragana ha to ho, ba to bo, pa to po */
    {15, {0x306F, 0x3072, 0x3075, 0x3078, 0x307B, 0x3070, 0x3073, 0x3076, 0x3079, 0x307C, 0x3071, 0x3074, 0x3077,
        0x307A, 0x307D}},
    /* hiragana ma to mo */
    {5, {0x307E, 0x307F, 0x3080, 0x3081, 0x3082}},
    /* hiragana ya yu yo, small ya yu yo */
    {6, {0x3084, 0x3086, 0x3088, 0x3083, 0x3085, 0x3087}},
    /* hiragana ra to ro */
    {5, {0x3089, 0x308A, 0x308B, 0x308C, 0x308D}},
    /* hiragana wa wo n, two spaces */
    {5, {0x308F, 0x3092, 0x3093, 0x3000, 0x3000}},
    /* katakana a i u e o, small a i u e o */
    {10, {0x30A2, 0x30A4, 0x30A6, 0x30A8, 0x30AA, 0x30A1, 0x30A3, 0x30A5, 0x30A7, 0x30A9}},
    /* katakana ka to ko, ga to go */
    {10, {0x30AB, 0x30AD, 0x30AF, 0x30B1, 0x30B3, 0x30AC, 0x30AE, 0x30B0, 0x30B2, 0x30B4}},
    /* katakana sa to so, za to zo */
    {10, {0x30B5, 0x30B7, 0x30B9, 0x30BB, 0x30BD, 0x30B6, 0x30B8, 0x30BA, 0x30BC, 0x30BE}},
    /* katakana ta to to, small tsu, da to do, small tsu again */
    {12, {0x30BF, 0x30C1, 0x30C4, 0x30C6, 0x30C8, 0x30C3, 0x30C0, 0x30C2, 0x30C5, 0x30C7, 0x30C9, 0x30C3}},
    /* katakana na to no */
    {5, {0x30CA, 0x30CB, 0x30CC, 0x30CD, 0x30CE}},
    /* katakana ha to ho, ba to bo, pa to po */
    {15, {0x30CF, 0x30D2, 0x30D5, 0x30D8, 0x30DB, 0x30D0, 0x30D3, 0x30D6, 0x30D9, 0x30DC, 0x30D1, 0x30D4, 0x30D7,
        0x30DA, 0x30DD}},
    /* katakana ma to mo */
    {5, {0x30DE, 0x30DF, 0x30E0, 0x30E1, 0x30E2}},
    /* katakana ya yu yo, small ya yu yo */
    {6, {0x30E4, 0x30E6, 0x30E8, 0x30E3, 0x30E5, 0x30E7}},
    /* katakana ra to ro */
    {5, {0x30E9, 0x30EA, 0x30EB, 0x30EC, 0x30ED}},
    /* katakana wa wo n, two spaces */
    {5, {0x30EF, 0x30F2, 0x30F3, 0x3000, 0x3000}},
    /* a to z */
    {26, {0xFF41, 0xFF42, 0xFF43, 0xFF44, 0xFF45, 0xFF46, 0xFF47, 0xFF48, 0xFF49, 0xFF4A, 0xFF4B, 0xFF4C, 0xFF4D,
        0xFF4E, 0xFF4F, 0xFF50, 0xFF51, 0xFF52, 0xFF53, 0xFF54, 0xFF55, 0xFF56, 0xFF57, 0xFF58, 0xFF59, 0xFF5A}},
    /* A to Z */
    {26, {0xFF21, 0xFF22, 0xFF23, 0xFF24, 0xFF25, 0xFF26, 0xFF27, 0xFF28, 0xFF29, 0xFF2A, 0xFF2B, 0xFF2C, 0xFF2D,
        0xFF2E, 0xFF2F, 0xFF30, 0xFF31, 0xFF32, 0xFF33, 0xFF34, 0xFF35, 0xFF36, 0xFF37, 0xFF38, 0xFF39, 0xFF3A}},
    /* 0 to 9 */
    {10, {0xFF10, 0xFF11, 0xFF12, 0xFF13, 0xFF14, 0xFF15, 0xFF16, 0xFF17, 0xFF18, 0xFF19}},
    /* & ! ? ~, the long-vowel bar, the middle dot and the colon */
    {7, {0xFF06, 0xFF01, 0xFF1F, 0xFF5E, 0x30FC, 0x30FB, 0xFF1A}},
#if VERSION >= VERSION_EUR
    /* kanji in whose places the European fonts draw the letters of the two rows below; the fourth of the capitals
     * stands for E diaeresis here */
    {28, {0x70BA, 0x754F, 0x7570, 0x963F, 0x54C0, 0x611B, 0x6328, 0x59F6, 0x9022, 0x8475, 0x831C, 0x7A50, 0x60AA,
        0x63E1, 0x6E25, 0x65ED, 0x8466, 0x82A6, 0x9BF5, 0x6893, 0x5727, 0x65A1, 0x6271, 0x5B9B, 0x59D0, 0x867B, 0x98F4,
        0x7D62}},
    {28, {0x7DBE, 0x9B8E, 0x6216, 0x7C9F, 0x88B7, 0x5B89, 0x5EB5, 0x6309, 0x6697, 0x6848, 0x95C7, 0x978D, 0x674F,
        0x4EE5, 0x4F0A, 0x4F4D, 0x4F9D, 0x5049, 0x56F2, 0x5937, 0x59D4, 0x5A01, 0x5C09, 0x60DF, 0x610F, 0x6170, 0x6613,
        0x6905}}
#else
    /* Latin-1: punctuation, then A tilde to i diaeresis */
    {28, {0x00A1, 0x00A3, 0x00A7, 0x00B5, 0x00BF, 0x00C3, 0x00C4, 0x00C5, 0x00C6, 0x00C7, 0x00D1, 0x00D5, 0x00D6,
        0x00D8, 0x00DC, 0x00DF, 0x00E0, 0x00E2, 0x00E3, 0x00E4, 0x00E7, 0x00E8, 0x00E9, 0x00EA, 0x00EB, 0x00EC, 0x00EE,
        0x00EF}},
    /* A bug of the original: the fourth of the capitals should be E diaeresis (0x00CB, as in the table of beFont.cpp); I
     * acute is there twice, and a name cannot have the other */
    /* Latin-1: n tilde to u diaeresis, then the rest with an acute, a circumflex, a diaeresis or a grave, and the degree sign */
    {28, {0x00F1, 0x00F2, 0x00F4, 0x00F5, 0x00F6, 0x00F9, 0x00FB, 0x00FC, 0x00E1, 0x00ED, 0x00F3, 0x00FA, 0x00C2,
        0x00CA, 0x00D4, 0x00CD, 0x00CF, 0x00C1, 0x00C9, 0x00CD, 0x00D3, 0x00DA, 0x00C0, 0x00C8, 0x00CC, 0x00D2, 0x00D9,
        0x00B0}}
#endif
};
SlotCursorEntry g_slotMarkSelectSeqs[5] = { {"SQ_SELECT1A", 0}, {"SQ_SELECT1B", 2}, {"SQ_SELECT1C", 3}, {"SQ_SELECT1D", 4}, {"SQ_SELECT02", 1} };
SlotCursorEntry g_slotModeSelectSeqs[2] = { {"SQ_SELECT01", 0}, {"SQ_SELECT02", 1} };
/* where each player's load window stands: a quarter of the screen */
float g_interfaceKindPositions[4][3] = {
    {-315.0f, 240.0f, 0.0f},
    {-5.0f, 240.0f, 0.0f},
    {-315.0f, 20.0f, 0.0f},
    {-5.0f, 20.0f, 0.0f}
};
const char *g_starterSelectModelNames[4] = { "h_agumon", "h_vmon", "h_girumon", "h_dorumon" };
const char *g_starterPlayerModelNames[4] = { "p_agumon", "p_vmon", "p_girumon", "p_dorumon" };
}

/* The request a beNDMWLoadIntf2DegiState is carrying out (_st0). */
enum DegiStateRequest {
    DEGI_STATE_IDLE = 0,
    DEGI_STATE_OPEN = 1,
    DEGI_STATE_CLOSE = 2,
    DEGI_STATE_CHANGE = 3
};

/* The Digimon record the state shows: kind 0 is save area _dataNo of the player's memory-card
 * slot, any other kind the player's in-game record. */
static inline beNDMWDegiData *ShownDegiData(beNDMWLoadIntf2DegiState *self, beNDMWLoadCtrl2CommonIntf *common) {
    if (self->_kind == 0) {
        beNDMWLoadSavePlWork *work = common->_flagWork->get(self->_plNo);
        beNDMWLoadSlotPlayer *slot = work->_haveSaveData;
        return slot->_saveDataList->get(self->_dataNo);
    }
    return common->_gameUseData->get(self->_plNo);
}

/* Stores in *index the row of g_playerModelRow whose model is the record's kind; leaves *index
 * alone when no row is. */
static inline void FindPlayerModel(beNDMWDegiData *data, int *index) {
    for (int row = 0; row < SPECIES_COUNT; row++) {
        if (strcmp(g_playerModelRow[row].model, data->_dmkind) == 0) {
            *index = row;
            break;
        }
    }
}

/* Records whether the shown record is in use (_isUseData). */
static inline void NoteUseData(beNDMWLoadIntf2DegiState *self, beNDMWDegiData *data) {
    if (data->_isUse == 1) {
        self->_isUseData = 1;
    } else {
        self->_isUseData = 0;
    }
}

/* The text cells of a status window, for the upper window and the lower one: the names in CHRSELFONT03, the kinds and
 * levels in CHRSELFONT04, the four point values in CHRSELFONT05. */
enum UpperStatusCell {
    UPPER_NAME = 0, UPPER_LEVEL = 0, UPPER_KIND = 10, UPPER_HP = 0, UPPER_MAX_HP = 10, UPPER_MP = 1, UPPER_MAX_MP = 11
};
enum LowerStatusCell {
    LOWER_NAME = 10, LOWER_LEVEL = 1, LOWER_KIND = 11, LOWER_HP = 2, LOWER_MAX_HP = 12, LOWER_MP = 3, LOWER_MAX_MP = 13
};

/* Writes the record's name (the text after the leading marker unit of _dmNameUni, at most eight
 * characters) into status text slot nameSlot. */
static inline void DrawName(beNDMWLoadIntf2DegiState *self, beNDMWDegiData *data, int nameSlot) {
    igSmartPointer<beUnicodeObj> text = beUnicodeObj::_instantiateRefFromPool(userPool(self));
    text->allocateBuffer(8);
    unsigned short *dst = text.p->_buffer;
    const unsigned short *name = data->_dmNameUni;
    int i;
    for (i = 0; i < 8; i++) {
        dst[i] = name[i + 1];
        if (dst[i] == 0) break;
    }
    for (; i < 8; i++) {
        dst[i] = 0;
    }
    self->_textOrder->configureUnicode("CHRSELFONT03", self->_plNo, nameSlot, text.p, TEXT_LEFT, TEXT_COLOR_DEFAULT);
}

/* Writes the database name of the record's Digimon kind into status text slot kindSlot. */
static inline void DrawKindName(beNDMWLoadIntf2DegiState *self, beNDMWDegiData *data, int kindSlot) {
    int modelIndex;
    self->_messenger->sendNamed("DATABASE", "shinka", 0, "GETDATABASE");
    beDataBase *database = (beDataBase *)self->_messenger->getObject(0);
    FindPlayerModel(data, &modelIndex);  /* A bug of the original: modelIndex stays unset when no row matches. */
    self->_textOrder->configureFont("CHRSELFONT04", self->_plNo, kindSlot, database->getRecordString(modelIndex, "NAME"), TEXT_LEFT, TEXT_COLOR_DEFAULT);
}

/* Writes the record's level, HP/max HP and MP/max MP as numbers into their status text slots. */
static inline void DrawStats(beNDMWLoadIntf2DegiState *self, beNDMWDegiData *data, int levelSlot, int hpSlot, int maxHpSlot, int mpSlot, int maxMpSlot) {
    char number[32];
    sprintf(number, "%d", data->_lv);
    self->_textOrder->configureFont("CHRSELFONT04", self->_plNo, levelSlot, number, TEXT_CENTER, TEXT_COLOR_DEFAULT);
    sprintf(number, "%d", data->_hp);
    self->_textOrder->configureFont("CHRSELFONT05", self->_plNo, hpSlot, number, TEXT_RIGHT, TEXT_COLOR_DEFAULT);
    sprintf(number, "%d", data->_maxHp);
    self->_textOrder->configureFont("CHRSELFONT05", self->_plNo, maxHpSlot, number, TEXT_RIGHT, TEXT_COLOR_DEFAULT);
    sprintf(number, "%d", data->_mp);
    self->_textOrder->configureFont("CHRSELFONT05", self->_plNo, mpSlot, number, TEXT_RIGHT, TEXT_COLOR_DEFAULT);
    sprintf(number, "%d", data->_maxMp);
    self->_textOrder->configureFont("CHRSELFONT05", self->_plNo, maxMpSlot, number, TEXT_RIGHT, TEXT_COLOR_DEFAULT);
}

/* Opens a window of the player's face/status model at the model controller's position. */
static inline void OpenWindow(beNDMWLoadIntf2DegiState *self, const char *window, const char *openSequence) {
    beNDMWLoadIntf2ComMdlCtrl *ctrl = self->_comMdlCtrl;
    self->_comMdlCtrl->startAt(self->_plNo, window, openSequence, ctrl->_pos, 1);
}

static inline void PlayWindow(beNDMWLoadIntf2DegiState *self, const char *window, const char *sequence) {
    self->_comMdlCtrl->play(self->_plNo, window, sequence, 0);
}

static inline void CloseWindow(beNDMWLoadIntf2DegiState *self, const char *window, const char *closeSequence) {
    self->_comMdlCtrl->close(self->_plNo, window, closeSequence, 1);
}

namespace Gap {
namespace Bec {

void beNDMWLoadIntf2DegiState::init(int plNo, beNDMWLoadCtrl2CommonIntf *commonIntf, beNDMWLoadIntf2TextOrder *textOrder, beNDMWLoadIntf2ComMdlCtrl *comMdlCtrl, beMessenger *messenger, int dispPos) {
    _comMdlCtrl = comMdlCtrl;
    _commonIntf = commonIntf;
    _textOrder = textOrder;
    _plNo = plNo;
    _messenger = messenger;
    _dispPos = dispPos;
    _isEnd = 0;
    setState(this, DEGI_STATE_IDLE);
}
}
}

#include "dw4/maths/igVec3f.h"
/* beNDMWLoadIntf2CtrlData::_st0: the screen a player is on. */
enum LoadScreen {
  LOAD_SCREEN_OPEN = 0,
  LOAD_SCREEN_WAIT_PAD = 1,
  LOAD_SCREEN_JOIN = 2,
  LOAD_SCREEN_NEW_OR_LOAD = 3,
  LOAD_SCREEN_CHOOSE_DIGIMON = 4,
  LOAD_SCREEN_NAME = 5,
  LOAD_SCREEN_SLOT = 6,
  LOAD_SCREEN_SAVE_DATA = 7,
  LOAD_SCREEN_START = 8
};
/* The step of the save-data screen that leaves it after the memory card was pulled out (_isCutConnect):
 * the player's Digimon record is replaced by a fresh one and the slot screen reopens. */
enum { SAVE_DATA_STEP_CARD_PULLED = 100 };
/* The steps (_st1) of LOAD_SCREEN_NEW_OR_LOAD. */
enum NewOrLoadStep { NEW_OR_LOAD_OPEN, NEW_OR_LOAD_WAIT_OPEN, NEW_OR_LOAD_CHOOSE, NEW_OR_LOAD_GO_ON, NEW_OR_LOAD_CANCEL };
/* The steps of LOAD_SCREEN_START: the player's record, waiting for the others, going back a screen, and the START button. */
enum StartStep { START_MAKE_RECORD, START_WAIT_OTHERS, START_GO_BACK, START_PRESS_START };
/* _sysStat1 in STAGE_CLOSE. */
enum CloseStep { CLOSE_WINDOWS, CLOSE_WAIT_WINDOWS, CLOSE_WAIT_STATUS, CLOSE_DONE };
/* The difficulties there are to choose from, as hostLoad.lua gives them in _difficultMax. */
enum DifficultyMenu { DIFFICULTY_NORMAL_ONLY, DIFFICULTY_TO_HARD, DIFFICULTY_TO_VERY_HARD };
/* The starters of g_starterSelectModelNames; the screen begins with the last one, Dorumon. */
enum { STARTER_COUNT = 4 };
/* The step functions of beNDMWLoadCtrl2CommonIntf count their own steps in the _sysStat they are told: here _sysStat3. */
enum { COUNT_IN_SYS_STAT3 = 3 };
/* Goes on to the next count of _st3, the innermost of the four a screen counts its steps in (stateSteps.h). */
static inline void NextTick(beNDMWLoadIntf2CtrlData *c) { c->_st3++; }
/* A message of this player. */
static inline int TextId(beBaseInfoRam *host, int message) { return playerMessage(host->_ramNo, message); }
/* Shows the starter's name: its row in the "shinka" database is the row of g_playerModelRow whose
 * model is the starter's player model (all four starters are in it, so the search always ends in one). */
static inline void ShowStarterName(beNDMWLoadIntf2 *self, beNDMWLoadIntf2TextOrder *textOrder,
    beBaseInfoRam *host, beNDMWLoadIntf2MakeChr *creation) {
  int row;
  self->_messenger->sendNamed("DATABASE", "shinka", 0, "GETDATABASE");
  beDataBase *database = (beDataBase *)self->_messenger->getObject(0);
  for (int index = 0; index < SPECIES_COUNT; index++) {
    if (strcmp(g_playerModelRow[index].model, g_starterPlayerModelNames[creation->_chaSelDegi]) == 0) {
      row = index;
      break;
    }
  }
  textOrder->configureFont("CHRSELFONT14", host->_ramNo, 0, database->getRecordString(row, "NAME"), TEXT_CENTER, TEXT_COLOR_DEFAULT);
}
/* Plays the exit of the starter's select-screen model if it is shown and running. */
static inline void ExitStarterModel(beNDMWLoadIntf2 *self, beBaseInfoRam *host,
    beNDMWLoadIntf2CtrlData *control, beNDMWLoadIntf2MakeChr *creation) {
  if (!control->_isNoSelMdl) {
    self->_messenger->sendNamed("MODELCTRL", g_starterSelectModelNames[creation->_chaSelDegi], host->_ramNo, "ISRUN");
    if (self->_messenger->getBool(0) == 1) {
      self->_messenger->sendNamed("MODELCTRL", g_starterSelectModelNames[creation->_chaSelDegi], host->_ramNo, "SQ_EXIT");
    }
  }
}
/* Sends a GAMERAM request about this player (the player number is its only argument). */
static inline void RequestGameRam(beNDMWLoadIntf2 *self, beBaseInfoRam *host, const char *request) {
  self->_messenger->selectGroup("GAMERAM");
  self->_messenger->appendInt(host->_ramNo);
  self->_messenger->dispatchSelected(request);
}
/* The memory card's controller. */
static inline beNDMWMcUtilCtrl *McUtil(beNDMWLoadCtrl2CommonIntf *common) {
  return common->_mcUtilCtrl;
}
/* The first boolean reply of the last messenger request, or 0 when there is none. */
static inline bool FirstBoolReply(beNDMWLoadIntf2 *self) {
  if (self->_messenger->getBoolCount() > 0)
    return self->_messenger->getBool(0);
  else
    return 0;
}
/* Copies the typed name into the new name object's 8-character buffer, zero-padding the rest. */
static inline void CopyTypedName(unsigned short *destination, beNDMWLoadIntf2NameSel *nameEntry) {
  int count;
  for (count = 0; count < 8; count++) {
    destination[count] = nameEntry->_name[count];
    if (nameEntry->_name[count] == 0)
      break;
  }
  for (; count < 8; ++count)
    destination[count] = 0;
}
/* The message for a card without this game's data. The PS2 set says there is no game file, the others that the card is not
 * initialized. */
static inline int NoGameDataMessage(const beBaseInfoRam *host, int hardware) {
  int id = -1;
  switch (hardware) {
  case HARDWARE_PS2: id = (host->_ramNo << 16) | (CARD_MSG_PS2 + CARD_MSG_NO_GAME_FILE); break;
  case HARDWARE_GAMECUBE: id = (host->_ramNo << 16) | (CARD_MSG_GAMECUBE + CARD_MSG_NOT_INITIALIZED); break;
  case HARDWARE_XBOX: id = (host->_ramNo << 16) | (CARD_MSG_XBOX + CARD_MSG_NOT_INITIALIZED); break;
  }
  return id;
}
/* The host player's pad. */
static inline bePadData *HostPad(bePadManager *manager, beBaseInfoRam *host) {
  return manager->getPadForPlayer(host->_ramNo);
}
/* Allows or blocks the console reset around a memory-card operation (the soft reset only when not
 * reached from the title). */
static inline void SetResetEnable(beNDMWLoadIntf2 *self, beNDMWLoadCtrl2CommonIntf *common, bool enable) {
  if (!common->_isTitle) {
    self->_system_->_isSResetEnable = enable;
  }
  self->_system_->_isResetEnable = enable;
}
/* Draws the marks of the slots again after a failure; a card that is gone loses its own. */
static inline void MarkSlots(beNDMWLoadIntf2SelSlot *slots, int cardResult) {
  if (cardResult == APIRES_CONNECT_NOT) {
    slots->refreshSlotMarks(slots->_mcSelPoint);
  } else {
    slots->refreshSlotMarks(-1);
  }
}
/* Lights up the arrow that was pressed and changes the name's window and the face to the new starter's. */
static inline void PlayStarterChange(beNDMWLoadIntf2ComMdlCtrl *models, beBaseInfoRam *host, beNDMWLoadIntf2MakeChr *creation, const char *arrow) {
  models->play(host->_ramNo, arrow, "SQ_ON00", 1);
  models->play(host->_ramNo, "j_namewin02", "SQ_LINECG00", 0);
  models->play(host->_ramNo, "j_digifacewin", g_playerModelRow[creation->_chaSelDegi].faceSequence, 0);
}
/* The texts of a question about the memory card and of its answers, for this console. A text's id has the player in its bits 16
 * to 19 and the console's set of card messages below (loadMessages.h). */
static inline void QuestionTexts(beBaseInfoRam *host, int hardware, int notice, int question, int &noticeText, int &questionText) {
  switch (hardware) {
  case HARDWARE_PS2:
    noticeText = (host->_ramNo << 16) | (CARD_MSG_PS2 + notice);
    questionText = (host->_ramNo << 16) | (CARD_MSG_PS2 + question);
    break;
  case HARDWARE_GAMECUBE:
    noticeText = (host->_ramNo << 16) | (CARD_MSG_GAMECUBE + notice);
    questionText = (host->_ramNo << 16) | (CARD_MSG_GAMECUBE + question);
    break;
  case HARDWARE_XBOX:
    noticeText = (host->_ramNo << 16) | (CARD_MSG_XBOX + notice);
    questionText = (host->_ramNo << 16) | (CARD_MSG_XBOX + question);
    break;
  }
}
/* Tells the player what is waited for: `message`, or `messageNoCancel` when he cannot go back. A text's id has the player in its
 * bits 16 to 19. */
static inline void ShowReadyMessage(beNDMWLoadIntf2MesWin *messages, beBaseInfoRam *host, beNDMWLoadIntf2CtrlData *control, int message, int messageNoCancel) {
  if (control->_isRdyCancel == 1) {
    messages->requestMessage((host->_ramNo << 16) | message);
  } else {
    messages->requestMessage((host->_ramNo << 16) | messageNoCancel);
  }
}
/* Asks for the starter's select-screen model and whether it runs; FirstBoolReply has the answer. */
static inline void GenerateStarterModel(beNDMWLoadIntf2 *self, beBaseInfoRam *host, beNDMWLoadIntf2MakeChr *creation) {
  self->_messenger->sendNamed("MODELCTRL", g_starterSelectModelNames[creation->_chaSelDegi], host->_ramNo, "GENERATE");
  self->_messenger->sendNamed("MODELCTRL", g_starterSelectModelNames[creation->_chaSelDegi], host->_ramNo, "ISRUN");
}
/* Plays a window's closing sequence; isCloseQueueEmpty tells when it is over. */
static inline void CloseWindow(beNDMWLoadIntf2ComMdlCtrl *models, beBaseInfoRam *host, const char *window, const char *sequence) {
  models->close(host->_ramNo, window, sequence, 1);
}
/* Plays a sequence of an open window; isOpenQueueEmpty tells when it is over. */
static inline void PlayWindow(beNDMWLoadIntf2ComMdlCtrl *models, beBaseInfoRam *host, const char *window, const char *sequence) {
  models->play(host->_ramNo, window, sequence, 1);
}
/* What follows when the game's file could not be made or read: a card without a format is offered one, anything else is told. */
static inline void CreateOrReadFailed(beNDMWLoadSavePlWork *cardWork, int cardResult) {
  switch (cardResult) {
  case APIRES_NEED_FORMAT:
    cardWork->_sysStat1 = CARD_STEP_ASK_FORMAT;
    cardWork->_sysStat2 = cardWork->_sysStat3 = 0;
    break;
  case APIRES_ENP_MEM:
  case APIRES_ENP_FILE:
    cardWork->_sysStat0 = STAGE_CARD_ERROR;
    cardWork->_sysStat1 = cardWork->_sysStat2 = cardWork->_sysStat3 = 0;
    cardWork->_utilReturn = UTIL_GIVEN_UP;
    break;
  default:
  case APIRES_NG:
  case APIRES_NO_DATA:
  case APIRES_NOT_USE:
  case APIRES_NOT_RDY:
  case APIRES_BREAK_SDT:
  case APIRES_ANOTHER:
  case APIRES_CONNECT_NOT:
    cardWork->_sysStat0 = STAGE_CARD_ERROR;
    cardWork->_sysStat1 = cardWork->_sysStat2 = cardWork->_sysStat3 = 0;
    cardWork->_utilReturn = UTIL_GIVEN_UP;
    break;
  }
}
namespace Gap {
namespace Bec {

/* Per-frame master update of the Game Start interface for one player (`host`): looks up the named
 * working set under host->_dataList ("COMMONINTF", "CTRL", "MAKECHR", ...), samples that player's pad,
 * and advances the player's stage (_sysStat0: screens, system message, close, card utility, utility
 * error, utility done, resume) and, while the screens run, the CtrlData screen state machine (open,
 * wait for a pad, join, new or load, Digimon choice, name, slot, save data, start).
 * matching construct: the function is so large that the compiler only expands the inline functions it calls itself. What
 * those call inline mostly stays a call. So the helpers above use bare fields, and a screen cannot be a function of its own (101 words
 * for the name, 157 for the opening, 2346 and more for the others that were tried), nor can the fresh record made in
 * three places (2166 words). */

void beNDMWLoadIntf2::updateRam(beBaseInfoRam *host) {

  if (host->_dataList.p == 0)
    return;
  beNDMWLoadCtrl2CommonIntf *common = (beNDMWLoadCtrl2CommonIntf *)host->getData("COMMONINTF");
  beNDMWLoadIntf2CtrlData *control = (beNDMWLoadIntf2CtrlData *)host->getData("CTRL");
  beNDMWLoadIntf2MakeChr *creation = (beNDMWLoadIntf2MakeChr *)host->getData("MAKECHR");
  beNDMWLoadIntf2ComMdlCtrl *models = (beNDMWLoadIntf2ComMdlCtrl *)host->getData("COMMDLCTRL");
  beNDMWLoadIntf2MesWin *messages = (beNDMWLoadIntf2MesWin *)host->getData("MESWIN");
  beNDMWLoadIntf2SelSlot *slots = (beNDMWLoadIntf2SelSlot *)host->getData("SELSLOT");
  beNDMWLoadIntf2NameSel *nameEntry = (beNDMWLoadIntf2NameSel *)host->getData("NAMESEL");
  beNDMWLoadIntf2TextOrder *textOrder = (beNDMWLoadIntf2TextOrder *)host->getData("TEXTORDER");
  beNDMWLoadIntf2DegiStateCtrl *status = (beNDMWLoadIntf2DegiStateCtrl *)host->getData("DEGISTATECTRL");
  beNDMWLoadIntf2DataSelIntf *dataSelection = (beNDMWLoadIntf2DataSelIntf *)host->getData("DATASELINTF");
  beNDMWLoadIntf2Diffselect *difficulty = (beNDMWLoadIntf2Diffselect *)host->getData("DIFFSELECT");
  models->poll();
  messages->update();
  /* This frame's input for the player: pad trigger/repeat bits plus the
   * four direction flags (D-pad or left stick); only read while the
   * player's work has _isCtrl. */
  int padTrigger = 0;
  bool moveUp = false;
  bool moveDown = false;
  bool moveLeft = false;
  bool moveRight = false;
  if (common->getFlagWork()->get(host->getRamNo())->getIsCtrl() == 1) {
    bePadData *pad = _padManager->getPadForPlayer(host->getRamNo());
    padTrigger = pad->_trigger;
    int padRepeat = pad->_repeat;
    int stickEdge = pad->_lTrg | pad->_lRpt;
    /* matching construct: up as the other three directions is 16 bytes short (13 words as if/else). */
    bool upHeld = true;
    if ((stickEdge & STICK_UP) == 0 && ((padTrigger | padRepeat) & PAD_UP) == 0) upHeld = false;
    moveUp = upHeld;
    moveDown = (stickEdge & STICK_DOWN) != 0 || ((padTrigger | padRepeat) & PAD_DOWN) != 0;
    moveLeft = (stickEdge & STICK_LEFT) != 0 || ((padTrigger | padRepeat) & PAD_LEFT) != 0;
    moveRight = (stickEdge & STICK_RIGHT) != 0 || ((padTrigger | padRepeat) & PAD_RIGHT) != 0;
  }
  if (control->_isSystem != 0)
    return;
  switch (common->getFlagWork()->get(host->getRamNo())->getSysStat0()) {
  /* Another player has the memory card: "Please wait" covers this one's screens, which go on for _sysCount0 frames so that
   * what moves comes to rest, and then stand still. Who has not joined yet is not made to wait. */
  case STAGE_WAIT: {
    bool countdownExpired = false;
    switch (common->getFlagWork()->get(host->getRamNo())->getSysStat1()) {
    case 0:
      if (control->_st0 == LOAD_SCREEN_JOIN) {
        setStage(common->getFlagWork()->get(host->getRamNo()), STAGE_SCREENS);
      } else {
        messages->requestSystemMessage(TextId(host, LOAD_MSG_PLEASE_WAIT));
        setStageStep(common->getFlagWork()->get(host->getRamNo()), 1);
      }
      break;
    case 1: {
      beNDMWLoadSavePlWork *countdownWork = common->getFlagWork()->get(host->getRamNo());
      int countdown = countdownWork->_sysCount0 - 1;
      countdownWork->_sysCount0 = countdown;
      if (countdown <= 0) {
        common->getFlagWork()->get(host->getRamNo())->_sysCount0 = 0;
        countdownExpired = true;
      }
      break;
    }
    }
    if (countdownExpired == 1)
      break;
  }
    /* The screens keep running under the system message. */
  case STAGE_SCREENS:
    switch (control->_st0) {
    /* Screen 0: open the character-select base window and fetch the
     * player's GAMERAM record ("GETPLAYER", ISUSE). A used slot opens the
     * message window and goes straight to screen 8; otherwise the host
     * (player 0) starts at screen 3 and the others at screen 2 (pad
     * connected) or 1. */
    case LOAD_SCREEN_OPEN:
      switch (control->_st1) {
      case 0: {
        models->startAt(host->getRamNo(), "j_chrselbase", "SQ_OPEN", models->_pos, 1);
        nextStep(control);
        break;
      }
      case 1:
        if (models->isOpenQueueEmpty() == 1) {
          nextStep(control);
        }
        break;
      case 2: {
        RequestGameRam(this, host, "GETPLAYER");
        beDataObjList *gamePlayer = (beDataObjList *)_messenger->getObject(0);
        /* ISUSE: the GAMERAM record already holds a character. */
        if (gamePlayer->searchBool("ISUSE")->_data == 1) {
          common->getGameUseData()->get(host->getRamNo())->loadFromProperties(gamePlayer);
          nextStep(control);
        } else {
          if (host->getRamNo() == 0) {
            setState(control, LOAD_SCREEN_NEW_OR_LOAD);
          } else if (HostPad((bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta()), host)->getIsConnect()) {
            setState(control, LOAD_SCREEN_JOIN);
          } else {
            setState(control, LOAD_SCREEN_WAIT_PAD);
          }
          control->_isRdyCancel = 1;
        }
        break;
      }
      case 3: {
        models->startAt(host->getRamNo(), "j_chrselmesswin", "SQ_OPEN", models->_pos, 1);
        messages->requestOpen();
        common->getFlagWork()->get(host->getRamNo())->setIsEntry(true);
        nextStep(control);
        break;
      }
      case 4:
        if (models->isOpenQueueEmpty() == 1) {
          control->_isRdyCancel = 0;
          setState(control, LOAD_SCREEN_START);
        }
        break;
      }
      break;
    /* Screen 1: wait until this player's pad is connected, then join
     * (screen 2). */
    case LOAD_SCREEN_WAIT_PAD:
      if (common->getFlagWork()->get(host->getRamNo())->getIsCtrl() == 1 && HostPad((bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta()), host)->getIsConnect()) {
        setState(control, LOAD_SCREEN_JOIN);
      }
      break;
    /* Screen 2: join window (linewin01, LOAD_MSG_JOIN) for players 2-4.
     * Cross enters ("SQ_LINEON00") and continues at screen 3; a missing pad
     * closes it ("SQ_CLOSE") and returns to screen 1. */
    case LOAD_SCREEN_JOIN:
      switch (control->_st1) {
      case 0: {
        models->startAt(host->getRamNo(), "j_linewin01", "SQ_OPEN", models->_pos, 1);
        nextStep(control);
        break;
      }
      case 1:
        if (models->isOpenQueueEmpty() == 1) {
          textOrder->publishIdLines(TextId(host, LOAD_MSG_JOIN), 0);
          nextStep(control);
        }
        break;
      case 2: {
        bool decided = false;
        if (common->getFlagWork()->get(host->getRamNo())->getIsCtrl() == 1) {
          if (HostPad((bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta()), host)->getIsConnect()) {
            if (padTrigger & PAD_CROSS) {
              common->getFlagWork()->get(host->getRamNo())->setIsEntry(true);
              decided = true;
              control->_isEntry = 1;
            }
          } else {
            decided = true;
          }
        } else {
          decided = true;
        }
        if (decided == 1) {
          if (control->_isEntry == 1) {
            CloseWindow(models, host, "j_linewin01", "SQ_LINEON00");
          } else {
            CloseWindow(models, host, "j_linewin01", "SQ_CLOSE");
          }
          textOrder->clearIdLines(TextId(host, LOAD_MSG_JOIN));
          nextStep(control);
        }
        break;
      }
      case 3:
        if (models->isCloseQueueEmpty() == 1) {
          if (control->_isEntry == 1) {
            setState(control, LOAD_SCREEN_NEW_OR_LOAD);
          } else {
            setState(control, LOAD_SCREEN_WAIT_PAD);
          }
        }
        break;
      }
      break;
    /* Screen 3: new-or-load question (linewin02, LOAD_MSG_NEW_OR_CALL). Up/down move _newLoadSel and Cross picks it: 0 creates a
     * character (screen 4), 1 loads a slot (screen 6). */
    case LOAD_SCREEN_NEW_OR_LOAD:
      switch (control->_st1) {
      case NEW_OR_LOAD_OPEN: {
        if (!control->_isMesWin) {
          models->startAt(host->getRamNo(), "j_chrselmesswin", "SQ_OPEN", models->_pos, 1);
          messages->requestOpen();
          control->_isMesWin = 1;
        }
        common->getFlagWork()->get(host->getRamNo())->setIsEntry(true);
        models->startAt(host->getRamNo(), "j_linewin02", "SQ_OPEN", models->_pos, 1);
        control->_newLoadSel = 0;
        nextStep(control);
        break;
      }
      case NEW_OR_LOAD_WAIT_OPEN:
        if (control->_st2 == 0 &&
            models->isSequence(host->getRamNo(), "j_linewin02", "SQ_OPEN") == 0) {
          textOrder->publishIdLines(TextId(host, LOAD_MSG_NEW_OR_CALL), 0);
          nextSubStep(control);
          int player = host->getRamNo();
          if (player == 0) {
            messages->requestMessage(playerMessage(player, LOAD_MSG_KEYS));
          } else {
            messages->requestMessage(playerMessage(player, LOAD_MSG_KEYS_WITH_CANCEL));
          }
        }
        if (models->isOpenQueueEmpty() == 1) {
          nextStep(control);
        }
        break;
      case NEW_OR_LOAD_CHOOSE:
        switch (control->_st2) {
        case 0:
          if (moveUp) {
            int selection = control->_newLoadSel - 1;
            if (selection < 0) {
              selection = 0;
            } else {
              PlayWindow(models, host, "j_linewin02", "SQ_LINEUP00");
            }
            control->_newLoadSel = selection;
            nextSubStep(control);
          } else if (moveDown) {
            int selection = control->_newLoadSel + 1;
            if (1 < selection) {
              selection = 1;
            } else {
              PlayWindow(models, host, "j_linewin02", "SQ_LINEDW01");
            }
            control->_newLoadSel = selection;
            nextSubStep(control);
          } else if (padTrigger & PAD_CROSS) {
            if (control->_newLoadSel == 0) {
              PlayWindow(models, host, "j_linewin02", "SQ_LINEON00");
            } else {
              PlayWindow(models, host, "j_linewin02", "SQ_LINEON01");
            }
            nextStep(control);
          } else if (padTrigger & PAD_CIRCLE) {
            int player = host->getRamNo();
            if (player != 0) {
              models->close(player, "j_linewin02",
                  "SQ_CANCEL", 1);
              CloseWindow(models, host, "j_chrselmesswin", "SQ_CLOSE");
              textOrder->clearIdLines(TextId(host, LOAD_MSG_NEW_OR_CALL));
              messages->requestClose();
              setStep(control, control->_st1 + 2); /* NEW_OR_LOAD_CANCEL */
            }
          }
          break;
        case 1:
          if (models->isOpenQueueEmpty() == 1) {
            setSubStep(control, 0);
          }
          break;
        }
        break;
      case NEW_OR_LOAD_GO_ON:
        if (models->isOpenQueueEmpty() == 1) {
          textOrder->clearIdLines(TextId(host, LOAD_MSG_NEW_OR_CALL));
          if (control->_newLoadSel == 0) {
            setState(control, LOAD_SCREEN_CHOOSE_DIGIMON);
          } else {
            setState(control, LOAD_SCREEN_SLOT);
          }
        }
        break;
      case NEW_OR_LOAD_CANCEL:
        if (models->isCloseQueueEmpty() == 1) {
          common->getFlagWork()->get(host->getRamNo())->setIsEntry(false);
          control->_isEntry = 0;
          setState(control, LOAD_SCREEN_JOIN);
          control->_isMesWin = 0;
        }
        break;
      }
      break;
    /* Screen 4: starter Digimon choice. Left/right cycle through
     * g_starterSelectModelNames, the preview model is generated through
     * MODELCTRL and the name is read from the "shinka" database row.
     * Cross goes on to the name entry (screen 5), Circle back to the
     * question (screen 3). */
    case LOAD_SCREEN_CHOOSE_DIGIMON:
      switch (control->_st1) {
      case 0: {
        models->startAt(host->getRamNo(), "j_digiselcursorleft", "SQ_OPEN", models->_pos, 1);
        models->startAt(host->getRamNo(), "j_digiselcursorright", "SQ_OPEN", models->_pos, 1);
        models->startAt(host->getRamNo(), "j_namewin02", "SQ_OPEN", models->_pos, 1);
        creation->_chaSelDegi = STARTER_COUNT - 1;
        messages->requestMessage(TextId(host, LOAD_MSG_SELECT_DIGIMON));
        ShowStarterName(this, textOrder, host, creation);
        models->startAt(host->getRamNo(), "j_digifacewin", g_playerModelRow[creation->_chaSelDegi].openSequence, models->_pos, 1);
        GenerateStarterModel(this, host, creation);
        bool modelRunning = FirstBoolReply(this);
        if (modelRunning == 1) {
          /* matching construct: written twice; in a function of their own the two vectors get another place on the stack (32 words). */
          igVec3f previewPosition(0.0f, 0.0f, 0.0f);
          igVec3f previewRotation(0.0f, 0.0f, 0.0f);
          _messenger->selectReceivers("MODELCTRL",
              g_starterSelectModelNames[creation->_chaSelDegi], host->getRamNo());
          _messenger->appendVec3(igVec3f(previewPosition));
          _messenger->appendVec3(igVec3f(previewRotation));
          _messenger->dispatchSelected("MOVETRANS");
          _messenger->sendNamed("MODELCTRL", g_starterSelectModelNames[creation->_chaSelDegi],
              host->getRamNo(), "SQ_ENTR");
          control->_isNoSelMdl = 0;
        } else {
          control->_isNoSelMdl = 1;
        }
        nextStep(control);
        control->_isCansel = 0;
        break;
      }
      case 1:
        if (models->isOpenQueueEmpty() == 1) {
          _messenger->sendNamed("MODELCTRL", "j_namewin02", host->getRamNo(), "SQ_LINESL00");
          nextStep(control);
        }
        break;
      case 2:
        switch (control->_st2) {
        case 0:
          if (moveRight) {
            ExitStarterModel(this, host, control, creation);
            int starter = creation->_chaSelDegi + 1;
            if (starter >= STARTER_COUNT) {
              starter = 0;
            }
            creation->_chaSelDegi = starter;
            ShowStarterName(this, textOrder, host, creation);
            PlayStarterChange(models, host, creation, "j_digiselcursorright");
            nextSubStep(control);
          } else if (moveLeft) {
            ExitStarterModel(this, host, control, creation);
            int starter = creation->_chaSelDegi - 1;
            if (starter < 0) {
              starter = STARTER_COUNT - 1;
            }
            creation->_chaSelDegi = starter;
            ShowStarterName(this, textOrder, host, creation);
            PlayStarterChange(models, host, creation, "j_digiselcursorleft");
            nextSubStep(control);
          } else {
            bool modelReady = false;
            _messenger->sendNamed("MODELCTRL",
                g_starterSelectModelNames[creation->_chaSelDegi], host->getRamNo(), "ISRUN");
            if (_messenger->getBoolCount() > 0) {
              modelReady = _messenger->getBool(0);
            } else if (control->_isNoSelMdl == 1) {
              modelReady = true;
            }
            if (modelReady == 1) {
              if (padTrigger & PAD_CROSS) {
                nextStep(control);
              } else if (padTrigger & PAD_CIRCLE) {
                control->_isCansel = 1;
                nextStep(control);
              }
            } else {
              GenerateStarterModel(this, host, creation);
              bool modelRunning = FirstBoolReply(this);
              if (modelRunning == 1) {
                igVec3f retryPosition(0.0f, 0.0f, 0.0f);
                igVec3f retryRotation(0.0f, 0.0f, 0.0f);
                _messenger->selectReceivers("MODELCTRL",
                    g_starterSelectModelNames[creation ->_chaSelDegi], host->getRamNo());
                _messenger->appendVec3(igVec3f(retryPosition));
                _messenger->appendVec3(igVec3f(retryRotation));
                _messenger->dispatchSelected("MOVETRANS");
                _messenger->sendNamed("MODELCTRL",
                    g_starterSelectModelNames[creation ->_chaSelDegi], host->getRamNo(), "SQ_ENTR");
                control->_isNoSelMdl = 0;
              } else {
                control->_isNoSelMdl = 1;
              }
            }
          }
          break;
        case 1:
          if (models->isOpenQueueEmpty() == 1) {
            setSubStep(control, 0);
          }
          break;
        }
        break;
      case 3:
        if (control->_isCansel) {
          CloseWindow(models, host, "j_namewin02", "SQ_CANCEL");
        } else {
          CloseWindow(models, host, "j_namewin02", "SQ_LINEON00");
        }
        if (!control->_isNoSelMdl) {
          models->close(host->getRamNo(), g_starterSelectModelNames[creation->_chaSelDegi], "SQ_EXIT", 1);
        }
        textOrder->clearFont("CHRSELFONT14", host->getRamNo(), 0);
        nextStep(control);
        break;
      case 4:
        if (models->isCloseQueueEmpty() == 1) {
          nextStep(control);
        }
        break;
      case 5:
        CloseWindow(models, host, "j_digifacewin", "SQ_CLOSE");
        CloseWindow(models, host, "j_digiselcursorleft", "SQ_CLOSE");
        CloseWindow(models, host, "j_digiselcursorright", "SQ_CLOSE");
        nextStep(control);
        break;
      case 6:
        if (models->isCloseQueueEmpty() == 1) {
          if (control->_isCansel == 1) {
            setState(control, LOAD_SCREEN_NEW_OR_LOAD);
          } else {
            setState(control, LOAD_SCREEN_NAME);
            nameEntry->init(1);
          }
        }
        break;
      }
      break;
    /* Screen 5: name entry (NameSel). A finished name (_isMakeName) goes
     * to screen 8 with _isNewMake set, a cancelled one back to screen 4.
     */
    case LOAD_SCREEN_NAME:
      switch (control->_st1) {
      case 0:
      default:
        nameEntry->_selDataNo = creation->_chaSelDegi;
        nextStep(control);
        messages->requestMessage(TextId(host, LOAD_MSG_ENTER_NAME));
        break;
      case 1:
        if (nameEntry->update(common->getFlagWork()->get(host->getRamNo())->getIsCtrl())) {
          if (nameEntry->_isMakeName == 1) {
            control->_isNewMake = 1;
            setState(control, LOAD_SCREEN_START);
          } else {
            setState(control, LOAD_SCREEN_CHOOSE_DIGIMON);
          }
        } else if (nameEntry->_isQuestion == 1) {
          nextStep(control);
        }
        break;
      case 2:
        messages->requestPrompt(TextId(host, LOAD_MSG_ASK_NAME));
        nextStep(control);
        break;
      case 3:
        if (messages->getIsCtrl() == 0) {
          nextStep(control);
        }
        break;
      case 4:
        messages->requestQuestion(TextId(host, LOAD_MSG_NAME_CHOICE), 0);
        nextStep(control);
        break;
      case 5:
        if (messages->getIsCtrl() == 0) {
          switch (messages->getCurPoint()) {
          case 0:
            nameEntry->setAnswer(1);
            break;
          case 1:
            messages->requestMessage(TextId(host, LOAD_MSG_ENTER_NAME));
            nameEntry->setAnswer(0);
            break;
          }
          setStep(control, 1);
        }
        break;
      }
      break;
    /* Screen 6: slot selection (SelSlot). A re-open request repeats
     * screen 6, cancel returns to screen 3, a chosen slot continues at
     * screen 7. */
    case LOAD_SCREEN_SLOT:
      switch (control->_st1) {
      case 0:
        switch (control->_st2) {
        case 0:
          common->removeAccessPlayer(host->getRamNo());
          slots->init();
          setState(slots, SELSLOT_OPEN);
          messages->requestMessage(cardMessage(host, common->_kindHard, CARD_MSG_SELECT_TO_CALL));
          nextSubStep(control);
          break;
        case 1:
          if (slots->open(-1) == 1) {
            setState(slots, SELSLOT_SELECT);
            nextStep(control);
          }
          break;
        }
        break;
      case 1:
        switch (control->_st2) {
        case 0:
          if (slots->updateSelection(common->getFlagWork()->get(host->getRamNo())->getIsCtrl(), 1) == 1) {
            if (slots->_isReOpenReq == 1) {
              nextStep(control);
            } else if (slots->_isCansel == 1) {
              nextStep(control);
            } else {
              nextSubStep(control);
            }
          }
          break;
        case 1:
          switch (control->_st3) {
          case 0:
            messages->requestMessage(cardMessage(host, common->_kindHard, CARD_MSG_ACCESSING));
            common->startUtilFor(host->getRamNo(), STAGE_LOAD_CARD);
            NextTick(control);
            break;
          case 1:
            switch (common->getFlagWork()->get(host->getRamNo())->getUtilReturn()) {
            case UTIL_OK:
              nextStep(control);
              break;
            case UTIL_GIVEN_UP:
            case UTIL_CARD_GONE:
              messages->requestMessage(cardMessage(host, common->_kindHard, CARD_MSG_SELECT_TO_CALL));
              slots->publishCursor();
              setStep(control, 1);
              break;
            case UTIL_FORMATTED:
              messages->requestMessage(cardMessage(host, common->_kindHard, CARD_MSG_SELECT_TO_CALL));
              slots->publishCursor();
              setStep(control, 1);
              break;
            }
            break;
          }
          break;
        }
        break;
      case 2:
        switch (control->_st2) {
        case 0:
          setState(slots, SELSLOT_CLOSE);
          nextSubStep(control);
          break;
        case 1:
          if (slots->close() == 1) {
            if (slots->_isReOpenReq == 1) {
              setState(control, LOAD_SCREEN_SLOT);
            } else if (slots->_isCansel == 1) {
              setState(control, LOAD_SCREEN_NEW_OR_LOAD);
            } else {
              setState(control, LOAD_SCREEN_SAVE_DATA);
            }
            messages->requestMesErase();
          }
          break;
        }
        break;
      }
      break;
    /* Screen 7: save-data selection (DataSelIntf). Cancel returns to the
     * slot screen, otherwise the flow continues at screen 8. */
    case LOAD_SCREEN_SAVE_DATA:
      switch (control->_st1) {
      case 0:
        dataSelection->init(host->getRamNo(), 0);
        nextStep(control);
        break;
      case 1:
        switch (control->_st2) {
        case 0:
          dataSelection->clearStatesFrom(0);
          nextSubStep(control);
          break;
        case 1:
          if (dataSelection->openSaveArea(0) == 1) {
            nextSubStep(control);
          }
          break;
        case 2:
          dataSelection->clearStatesFrom(0);
          nextSubStep(control);
          break;
        case 3:
          if (common->getFlagWork()->get(host->getRamNo())->getIsCutConnect() == 1) {
            dataSelection->clearStatesFrom(0);
            nextSubStep(control);
            control->_st3 = 1;
          } else if (dataSelection->updateSelection(0) == 1) {
            dataSelection->clearStatesFrom(0);
            nextSubStep(control);
            control->_st3 = 0;
          }
          break;
        case 4:
          if (dataSelection->closeAll(0) == 1) {
            switch (control->_st3) {
            case 0:
              nextStep(control);
              break;
            case 1:
              setStep(control, SAVE_DATA_STEP_CARD_PULLED);
              break;
            }
          }
          break;
        }
        break;
      case 2:
        if (dataSelection->_isCancel == 1) {
          setState(control, LOAD_SCREEN_SLOT);
        } else {
          control->_isNewMake = 0;
          setState(control, LOAD_SCREEN_START);
        }
        break;
      case SAVE_DATA_STEP_CARD_PULLED:
        switch (control->_st2) {
        case 0:
          dataSelection->clearStatesFrom(0);
          nextSubStep(control);
          break;
        case 1:
          if (dataSelection->closeAll(0) == 1) {
            {
              igMemoryPool *pool = choosePool(kIGMemoryPoolHandleUser1, getMemoryPool());
              igSmartPointer<beNDMWDegiData> freshData = beNDMWDegiData::_instantiateRefFromPool(pool);
              common->getGameUseData()->set(host->getRamNo(), freshData);
            }
            setState(control, LOAD_SCREEN_SLOT);
          }
          break;
        }
        break;
      }
      break;
    /* Screen 8: start. Builds the player record (a new character through
     * "GAMESTART"/"UNIQUE", or the saved one through
     * "GAMEDATAINIT"/"BASE2CURRENT"/ "RECALCPLAYER"), then the difficulty
     * choice and status display; START with every entered player ready
     * ends the interface (INTF_ENDED). */
    case LOAD_SCREEN_START:
      switch (control->_st1) {
      case START_MAKE_RECORD:
        switch (control->_st2) {
        case 0:
          switch (control->_st3) {
          case 0: {
            if (control->_isRdyCancel == 1) {
              if (control->_isNewMake == 1) {
                RequestGameRam(this, host, "GAMEDATAINIT");
                {
                  igSmartPointer<beUnicodeObj> nameRef(beUnicodeObj::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser0, getMemoryPool())));
                  nameRef->allocateBuffer(NAME_LENGTH);
                  CopyTypedName(nameRef->_buffer, nameEntry);
                  _messenger->selectGroup("GAMERAM");
                  _messenger->appendInt(host->getRamNo());
                  _messenger->appendString(g_playerModelRow[creation->_chaSelDegi].model);
                  _messenger->appendObject(nameRef);
                  _messenger->dispatchSelected("GAMESTART");
                }
                RequestGameRam(this, host, "GETPLAYER");
                beDataObjList *newPlayer = (beDataObjList *)_messenger->getObject(0);
                /* Stamp the new character with the low word of the world
                 * clock as its UNIQUE property. */
                long long worldTime = _insight->_worldTime;
                beDataObjInt *unique = newPlayer->searchInt("UNIQUE");
                unique->_data = (int)worldTime;
                common->getGameUseData()->get(host->getRamNo())->loadFromProperties(newPlayer);
              } else {
                RequestGameRam(this, host, "GAMEDATAINIT");
                {
                  igSmartPointer<beNDMWDegiData> savedData(common->getFlagWork()->get(host->getRamNo())->_haveSaveData->_saveDataList->get(dataSelection->getSvDataSelPoint()));
                  common->getGameUseData()->set(host->getRamNo(), savedData);
                  common->removeAccessPlayer(host->getRamNo());
                }
                RequestGameRam(this, host, "GETPLAYER");
                beDataObjList *loadedPlayer = (beDataObjList *)_messenger->getObject(0);
                beFont *font = (beFont *)_insight->getManagerByType(beFont::getClassMeta());
                common->getGameUseData()->get(host->getRamNo())->storeToProperties(loadedPlayer, font);
                const char *kindName = common->getGameUseData()->get(host->getRamNo())->_dmkind;
                _messenger->selectGroup("GAMERAM");
                _messenger->appendInt(host->getRamNo());
                _messenger->appendString(kindName);
                _messenger->dispatchSelected("BASE2CURRENT");
                RequestGameRam(this, host, "RECALCPLAYER");
              }
            }
            bool needsDifficulty = false;
            int difficultyMenu = DIFFICULTY_NORMAL_ONLY;
            if (host->getRamNo() == 0 && control->_isRdyCancel == 1) {
              common->_difficultMode = 0;
              _difficultMax = 0;
              g_mdlEntity = 0;
              ((beLua *)_insight->getManagerByType(beLua::getClassMeta()))->runNamedChunk("hostLoad.lua", 0);
              switch (_difficultMax) {
              case DIFFICULTY_NORMAL_ONLY:
                break;
              case DIFFICULTY_TO_HARD:
                needsDifficulty = true;
                difficultyMenu = DIFFICULTY_TO_HARD;
                break;
              case DIFFICULTY_TO_VERY_HARD:
                difficultyMenu = DIFFICULTY_TO_VERY_HARD;
                needsDifficulty = true;
                break;
              }
            }
            if (needsDifficulty == 0) {
              status->_statDataList->get(0)->requestOpen(1, host->getRamNo());
              nextSubStep(control);
            } else {
              switch (difficultyMenu) {
              case DIFFICULTY_TO_HARD:
                difficulty->init(0, host->getRamNo());
                break;
              case DIFFICULTY_TO_VERY_HARD:
                difficulty->init(1, host->getRamNo());
                break;
              }
              NextTick(control);
            }
            break;
          }
          case 1:
            if (difficulty->update(common->getFlagWork()->get(host->getRamNo())->getIsCtrl()) == 1) {
              if (difficulty->_isCancel == 1) {
                {
                  igMemoryPool *pool = choosePool(kIGMemoryPoolHandleUser1, getMemoryPool());
                  igSmartPointer<beNDMWDegiData> freshData = beNDMWDegiData::_instantiateRefFromPool(pool);
                  common->getGameUseData()->set(host->getRamNo(), freshData);
                }
                common->getFlagWork()->get(host->getRamNo())->setIsRdy(false);
                setState(control, LOAD_SCREEN_SLOT);
              } else {
                common->_difficultMode = difficulty->_selectPoint;
                status->_statDataList->get(0)->requestOpen(1, host->getRamNo());
                nextSubStep(control);
              }
            }
            break;
          }
          break;
        case 1:
          if (status->_statDataList->get(0)->update() == 1) {
            common->getFlagWork()->get(host->getRamNo())->setIsRdy(true);
            if (host->getRamNo() == 0) {
              if (AllEntriesReady(common->getFlagWork()) == 1) {
                setStep(control, START_PRESS_START);
              } else {
                setStep(control, START_WAIT_OTHERS);
              }
            } else {
              setStep(control, START_WAIT_OTHERS);
            }
          }
          break;
        }
        break;
      case START_WAIT_OTHERS:
        switch (control->_st2) {
        case 0:
          ShowReadyMessage(messages, host, control, LOAD_MSG_WAIT_FOR_PLAYERS, LOAD_MSG_WAIT_FOR_PLAYERS_NO_CANCEL);
          nextSubStep(control);
          break;
        case 1:
          switch (control->_st3) {
          case 0:
            if (host->getRamNo() == 0) {
              if (AllEntriesReady(common->getFlagWork()) == 1) {
                setStep(control, START_PRESS_START);
              } else if ((padTrigger & PAD_CIRCLE) && control->_isRdyCancel == 1) {
                common->getFlagWork()->get(host->getRamNo())->setIsRdy(false);
                nextStep(control);
              }
            } else {
              if (AllEntriesReady(common->getFlagWork()) == 1) {
                ShowReadyMessage(messages, host, control, LOAD_MSG_WAIT_FOR_START, LOAD_MSG_WAIT_FOR_START_NO_CANCEL);
                NextTick(control);
              } else if ((padTrigger & PAD_CIRCLE) && control->_isRdyCancel == 1) {
                common->getFlagWork()->get(host->getRamNo())->setIsRdy(false);
                nextStep(control);
              }
            }
            break;
          case 1:
            if (AllEntriesReady(common->getFlagWork()) == 0) {
              ShowReadyMessage(messages, host, control, LOAD_MSG_WAIT_FOR_PLAYERS, LOAD_MSG_WAIT_FOR_PLAYERS_NO_CANCEL);
              control->_st3 = 0;
            } else if ((padTrigger & PAD_CIRCLE) && control->_isRdyCancel == 1) {
              common->getFlagWork()->get(host->getRamNo())->setIsRdy(false);
              nextStep(control);
            }
            break;
          }
          break;
        }
        break;
      case START_GO_BACK:
        switch (control->_st2) {
        case 0:
          PlayWindow(models, host, "j_mainstatuswin", "SQ_CANCEL");
          nextSubStep(control);
          break;
        case 1:
          if (models->isOpenQueueEmpty() == 1) {
            nextSubStep(control);
          }
          break;
        case 2:
          status->_statDataList->get(0)->requestClose(CLOSE_PLAIN);
          nextSubStep(control);
          break;
        case 3:
          if (status->_statDataList->get(0)->update() == 1) {
            if (control->_isNewMake == 1) {
              setState(control, LOAD_SCREEN_NAME);
              nameEntry->init(0);
            } else {
              {
                igMemoryPool *pool = choosePool(kIGMemoryPoolHandleUser1, getMemoryPool());
                igSmartPointer<beNDMWDegiData> freshData = beNDMWDegiData::_instantiateRefFromPool(pool);
                common->getGameUseData()->set(host->getRamNo(), freshData);
              }
              setState(control, LOAD_SCREEN_SLOT);
            }
          }
          break;
        }
        break;
      case START_PRESS_START:
        switch (control->_st2) {
        case 0:
          ShowReadyMessage(messages, host, control, LOAD_MSG_PRESS_START, LOAD_MSG_PRESS_START_NO_CANCEL);
          nextSubStep(control);
          break;
        case 1:
          if ((padTrigger & PAD_CIRCLE) && control->_isRdyCancel == 1) {
            common->getFlagWork()->get(host->getRamNo())->setIsRdy(false);
            setStep(control, START_GO_BACK);
          } else {
            if (AllEntriesReady(common->getFlagWork()) == 1) {
              if (padTrigger & PAD_START) {
                common->_intfStat = INTF_ENDED;
                BlockPads(common->_flagWork);
                common->_system->_isSResetEnable = 0;
                nextSubStep(control);
              }
            } else {
              setStep(control, START_WAIT_OTHERS);
            }
          }
          break;

        case 3:
          break;
        }
        break;
      }
      break;
    }
    break;
  /* Stage 2: leaving. Close the windows of the screen that was active
   * once they are closed _isClose is set and the work moves
   * on to step 3. */
  case STAGE_CLOSE:
    switch (common->getFlagWork()->get(host->getRamNo())->getSysStat1()) {
    case CLOSE_WINDOWS:
      switch (control->_st0) {
      default:
        setStageStep(common->getFlagWork()->get(host->getRamNo()), CLOSE_WAIT_WINDOWS);
        break;
      case LOAD_SCREEN_JOIN:
        setStageStep(common->getFlagWork()->get(host->getRamNo()), CLOSE_WAIT_WINDOWS);
        break;
      case LOAD_SCREEN_START:
        CloseWindow(models, host, "j_chrselmesswin", "SQ_CLOSE");
        messages->requestClose();
        status->_statDataList->get(0)->requestConfirmClose();
        setStageStep(common->getFlagWork()->get(host->getRamNo()), CLOSE_WAIT_STATUS);
        break;
      }
      CloseWindow(models, host, "j_chrselbase", "SQ_CLOSE");
      break;
    case CLOSE_WAIT_WINDOWS:
      if (models->isCloseQueueEmpty() == 1) {
        common->getFlagWork()->get(host->getRamNo())->setIsClose(true);
        setStageStep(common->getFlagWork()->get(host->getRamNo()), CLOSE_DONE);
      }
      break;
    case CLOSE_WAIT_STATUS:
      if (status->_statDataList->get(0)->update() == 1 &&
          models->isCloseQueueEmpty() == 1) {
        common->getFlagWork()->get(host->getRamNo())->setIsClose(true);
        setStageStep(common->getFlagWork()->get(host->getRamNo()), CLOSE_DONE);
      }
      break;

    case CLOSE_DONE:
      break;
    }
    break;
  /* Stage 5: memory-card utility steps (common->getMcUtilCtrl()). Each step
   * calls one shared card helper per frame until it reports STEP_DONE or
   * STEP_FAILED. */
  case STAGE_LOAD_CARD:
    if (common->getMcUtilCtrl()->getIsUseUtil() == 1) {
      beNDMWLoadSavePlWork *cardWork = common->getFlagWork()->get(host->getRamNo());
      switch (cardWork->getSysStat1()) {
      case CARD_STEP_CHECK: {
        int stepResult = common->stepCheckMemoryCard(host->getRamNo(), messages, slots->_mcSelPoint, COUNT_IN_SYS_STAT3);
        switch (stepResult) {
        case STEP_RUNNING:
          break;
        case STEP_DONE:
          setStageStep(cardWork, CARD_STEP_ATTACH);
          break;
        case STEP_FAILED:
          switch (common->getMcUtilCtrl()->getResult()) {
          case APIRES_OK:
            setStageStep(cardWork, CARD_STEP_ATTACH);
            break;
          case APIRES_NEED_FORMAT:
            if (common->_kindHard == HARDWARE_GAMECUBE) {
              setStageStep(cardWork, CARD_STEP_ASK_FORMAT);
            } else {
              setStage(cardWork, STAGE_CARD_ERROR);
            }
            break;
          case APIRES_CONNECT_NOT:
            setStage(cardWork, STAGE_CARD_ERROR);
            break;
          default:
          case APIRES_NO_DATA:
          case APIRES_NG:
            setStage(cardWork, STAGE_CARD_ERROR);
            break;
          }
          break;
        }
        break;
      }
      case CARD_STEP_ASK_CREATE:
        if (common->getMcUtilCtrl()->_slot->get(slots->_mcSelPoint)->_isConnect != 1) {
          messages->cancel();
          setStage(cardWork, STAGE_CARD_DONE);
          cardWork->_utilReturn = UTIL_CARD_GONE;
        } else {
          int noticeText = -1;
          int questionText = -1;
          QuestionTexts(host, common->_kindHard, CARD_MSG_ASK_CREATE, CARD_MSG_CREATE_CHOICE, noticeText, questionText);
          int stepResult = common->stepNoticeQuestion(host->getRamNo(), messages, noticeText, questionText, 0, COUNT_IN_SYS_STAT3);
          switch (stepResult) {
          case STEP_RUNNING:
            break;
          case STEP_DONE:
            setStageStep(cardWork, CARD_STEP_CREATE);
            break;
          case STEP_FAILED:
            setStage(cardWork, STAGE_CARD_DONE);
            cardWork->_utilReturn = UTIL_GIVEN_UP;
            break;
          }
        }
        break;
      case CARD_STEP_CREATE:
        switch (cardWork->_sysStat2) {
        case 0:
          SetResetEnable(this, common, 0);
          setStageSubStep(cardWork, cardWork->getSysStat2() + 1);
          break;
        case 1: {
          int stepResult = common->stepCreateSaveFile(host->getRamNo(), messages, slots->_mcSelPoint, COUNT_IN_SYS_STAT3);
          switch (stepResult) {
          case STEP_RUNNING:
            break;
          case STEP_DONE:
            setStageStep(cardWork, CARD_STEP_ATTACH);
            break;
          case STEP_FAILED:
            CreateOrReadFailed(cardWork, common->getMcUtilCtrl()->getResult());
            break;
          }
          if (stepResult != STEP_RUNNING) {
            SetResetEnable(this, common, 1);
          }
          break;
        }
        }
        break;
      case CARD_STEP_ASK_FORMAT:
        if (common->getMcUtilCtrl()->_slot->get(slots->_mcSelPoint)->_isConnect != 1) {
          messages->cancel();
          setStage(cardWork, STAGE_CARD_DONE);
          cardWork->_utilReturn = UTIL_CARD_GONE;
        } else {
          int noticeText = -1;
          int questionText = -1;
          QuestionTexts(host, common->_kindHard, CARD_MSG_ASK_FORMAT, CARD_MSG_FORMAT_CHOICE, noticeText, questionText);
          int stepResult = common->stepNoticeQuestion(host->getRamNo(), messages, noticeText, questionText, 1, COUNT_IN_SYS_STAT3);
          switch (stepResult) {
          case STEP_RUNNING:
            break;
          case STEP_DONE:
            setStageStep(cardWork, CARD_STEP_FORMAT);
            break;
          case STEP_FAILED:
            setStage(cardWork, STAGE_CARD_DONE);
            cardWork->_utilReturn = UTIL_GIVEN_UP;
            break;
          }
        }
        break;
      case CARD_STEP_FORMAT:
        switch (cardWork->_sysStat2) {
        case 0:
          messages->requestMessage(cardMessage(host, common->_kindHard, CARD_MSG_FORMATTING));
          SetResetEnable(this, common, 0);
          setStageSubStep(cardWork, cardWork->getSysStat2() + 1);
          break;
        case 1: {
          int stepResult = common->stepFormatMemoryCard(host->getRamNo(), messages, slots->_mcSelPoint, COUNT_IN_SYS_STAT3);
          switch (stepResult) {
          case STEP_RUNNING:
            break;
          case STEP_DONE:
            cardWork->_utilReturn = UTIL_FORMATTED;
            setStage(cardWork, STAGE_CARD_DONE);
            break;
          case STEP_FAILED:
            switch (common->getMcUtilCtrl()->getResult()) {
            case APIRES_NO_DATA:
              setStage(cardWork, STAGE_CARD_ERROR);
              cardWork->_utilReturn = UTIL_CARD_GONE;
              break;
            default:
            case APIRES_NG:
            case APIRES_NOT_USE:
            case APIRES_NEED_FORMAT:
            case APIRES_NOT_RDY:
            case APIRES_BREAK_SDT:
            case APIRES_ENP_MEM:
            case APIRES_ENP_FILE:
            case APIRES_ANOTHER:
            case APIRES_CONNECT_NOT:
              cardWork->_utilReturn = UTIL_CARD_GONE;
              setStage(cardWork, STAGE_CARD_ERROR);
              break;
            }
            break;
          }
          if (stepResult != STEP_RUNNING) {
            SetResetEnable(this, common, 1);
          }
          break;
        }
        }
        break;
      case CARD_STEP_ATTACH: {
        beNDMWLoadSlotPlayer *slotPlayer = 0;
        for (int listIndex = 0; listIndex < common->getSlotSaveData()->getCount(); listIndex++) {
          int connection = common->getSlotSaveData()->get(listIndex)->_connectNO;
          if (connection == slots->_mcSelPoint) {
            slotPlayer = common->getSlotSaveData()->get(listIndex);
            break;
          }
        }
        if (slotPlayer == 0) {
          if (common->getMcUtilCtrl()->getIsUseUtil()) {
            nextStageStep(cardWork);
          }
        } else {
          slotPlayer->_accessPlList->append(host->getRamNo());
          cardWork->_haveSaveData = slotPlayer;
          setStage(cardWork, STAGE_CARD_DONE);
          cardWork->_utilReturn = UTIL_OK;
        }
        break;
      }
      case CARD_STEP_READ:
        switch (cardWork->_sysStat2) {
        case 0:
          setStageSubStep(cardWork, cardWork->getSysStat2() + 1);
          break;
        case 1: {
          int stepResult = common->stepReadMedia(host->getRamNo(), messages, slots->_mcSelPoint, COUNT_IN_SYS_STAT3);
          switch (stepResult) {
          case STEP_RUNNING:
            break;
          case STEP_DONE:
            setStage(cardWork, STAGE_CARD_DONE);
            cardWork->_utilReturn = UTIL_OK;
            break;
          case STEP_FAILED:
            CreateOrReadFailed(cardWork, common->getMcUtilCtrl()->getResult());
            break;
          }
          break;
        }
        }
        break;
      }
    }
    break;
  /* Stage 6: after a card utility ends, choose the message-window text from
   * the utility result (mcUtil->_result) and the hardware kind. */
  case STAGE_CARD_ERROR: {
    beNDMWLoadSavePlWork *resultWork = common->getFlagWork()->get(host->getRamNo());
    if (common->_kindHard == HARDWARE_XBOX) {
      slots->updateSelection(0, 0);
    }
    switch (resultWork->getSysStat1()) {
    default:
      break;
    case 0:
      switch (resultWork->_sysStat2) {
      case 0: {
        beNDMWMcUtilCtrl *mcUtil = common->getMcUtilCtrl();
        if (mcUtil->_isFormatRun == 1) {
          MarkSlots(slots, mcUtil->_result);
          messages->requestPrompt(cardMessage(host, common->_kindHard, CARD_MSG_WRITE_FAILED));
        } else if (common->getMcUtilCtrl()->_slot->get(slots->_mcSelPoint)->_isConnect == 1) {
          int cardResult = common->getMcUtilCtrl()->getResult();
          if (common->_kindHard != HARDWARE_XBOX) {
            MarkSlots(slots, cardResult);
          }
          switch (cardResult) {
          case APIRES_NEED_FORMAT:
            messages->requestPrompt(NoGameDataMessage(host, common->_kindHard));
            break;
          case APIRES_ENP_MEM:
            messages->requestPrompt(cardMessage(host, common->_kindHard, CARD_MSG_TOO_FULL));
            break;
          case APIRES_ENP_FILE:
            messages->requestPrompt(cardMessage(host, common->_kindHard, CARD_MSG_TOO_MANY_FILES));
            break;
          case APIRES_NOT_USE:
            messages->requestPrompt(cardMessage(host, common->_kindHard, CARD_MSG_DAMAGED));
            break;
          case APIRES_NOT_RDY:
            messages->requestPrompt(cardMessage(host, common->_kindHard, CARD_MSG_NOT_READY));
            break;
          case APIRES_BREAK_SDT:
            messages->requestPrompt(cardMessage(host, common->_kindHard, CARD_MSG_DATA_DAMAGED));
            break;
          case APIRES_CONNECT_NOT:
            messages->requestPrompt(cardMessage(host, common->_kindHard, CARD_MSG_NOT_INSERTED));
            break;
          case APIRES_NO_DATA:
            messages->requestPrompt(cardMessage(host, common->_kindHard, CARD_MSG_NO_GAME_FILE));
            break;
          case APIRES_NG:
          default:
            messages->requestPrompt(cardMessage(host, common->_kindHard, CARD_MSG_READ_FAILED));
            break;
          }
        } else {
          if (common->_kindHard != HARDWARE_XBOX) {
            slots->refreshSlotMarks(slots->_mcSelPoint);
          }
          messages->requestPrompt(cardMessage(host, common->_kindHard, CARD_MSG_NOT_INSERTED));
        }
        setStageSubStep(resultWork, resultWork->getSysStat2() + 1);
        break;
      }
      case 1:
        if (messages->getIsCtrl() == 0) {
          resultWork->_utilReturn = UTIL_GIVEN_UP;
          setStage(resultWork, STAGE_CARD_DONE);
        }
        break;
      }
      break;
    }
    break;
  }
  /* Stage 7: put the work records of all four players into stage 8. */
  case STAGE_CARD_DONE: {
    for (int player = 0; player < MAX_PLAYERS; player++) {
      setStage(common->getFlagWork()->get(player), STAGE_RESUME);
    }
    break;
  }
  /* Stage 8: clear the message window, reset this player's stages and hand
   * the pad back to the screens (_isCtrl = 1). */
  case STAGE_RESUME:
    messages->endSystemMessage();
    setStage(common->getFlagWork()->get(host->getRamNo()), STAGE_SCREENS);
    common->getFlagWork()->get(host->getRamNo())->setIsCtrl(true);
    break;
  }
}


void beNDMWLoadIntf2DegiState::requestOpen(int kind, int dataNo) {
    _kind = kind;
    _dataNo = dataNo;
    _isEnd = 0;
    setState(this, DEGI_STATE_OPEN);
}

void beNDMWLoadIntf2DegiState::requestChange(int kind, int dataNo) {
    _kind = kind;
    _dataNo = dataNo;
    _isEnd = 0;
    setState(this, DEGI_STATE_CHANGE);
}

void beNDMWLoadIntf2DegiState::requestClose(int closeKind) {
    _isEnd = 0;
    _closeKind = closeKind;
    setState(this, DEGI_STATE_CLOSE);
}

void beNDMWLoadIntf2DegiState::requestConfirmClose() {
    _isEnd = 0;
    _closeKind = CLOSE_CONFIRMED;
    setState(this, DEGI_STATE_CLOSE);
}

/* Fills the status window with the shown record, or shows its empty-window lines when the record
 * is unused; the two display positions use different text slots. */
void beNDMWLoadIntf2DegiState::drawStatusText() {
    beNDMWLoadCtrl2CommonIntf *common = _commonIntf;
    if (_dispPos == 0) {
        beNDMWDegiData *data = ShownDegiData(this, common);
        if (data->_isUse == 1) {
            DrawName(this, data, UPPER_NAME);
            DrawKindName(this, data, UPPER_KIND);
            DrawStats(this, data, UPPER_LEVEL, UPPER_HP, UPPER_MAX_HP, UPPER_MP, UPPER_MAX_MP);
        } else {
            _textOrder->publishIdLines(playerMessage(_plNo, LOAD_MSG_STATUS_NO_DATA), 0);
        }
    } else {
        beNDMWDegiData *data = ShownDegiData(this, common);
        if (data->_isUse == 1) {
            DrawName(this, data, LOWER_NAME);
            DrawKindName(this, data, LOWER_KIND);
            DrawStats(this, data, LOWER_LEVEL, LOWER_HP, LOWER_MAX_HP, LOWER_MP, LOWER_MAX_MP);
        } else {
            _textOrder->publishIdLines(playerMessage(_plNo, LOAD_MSG_CHECK_NO_DATA), 0);
        }
    }
}

/* Empties what drawStatusText wrote. The upper window empties the cells of both cases, the lower one only those of the case
 * _isUseData names now. That is enough there: only the upper window is ever asked to change to another record. */
void beNDMWLoadIntf2DegiState::clearStatusText() {
    if (_dispPos == 0) {
        _textOrder->clearFont("CHRSELFONT03", _plNo, UPPER_NAME);
        _textOrder->clearFont("CHRSELFONT04", _plNo, UPPER_LEVEL);
        _textOrder->clearFont("CHRSELFONT04", _plNo, UPPER_KIND);
        _textOrder->clearFont("CHRSELFONT05", _plNo, UPPER_HP);
        _textOrder->clearFont("CHRSELFONT05", _plNo, UPPER_MAX_HP);
        _textOrder->clearFont("CHRSELFONT05", _plNo, UPPER_MP);
        _textOrder->clearFont("CHRSELFONT05", _plNo, UPPER_MAX_MP);
        _textOrder->clearIdLines(playerMessage(_plNo, LOAD_MSG_STATUS_NO_DATA));
        return;
    }
    if (_isUseData == 1) {
        _textOrder->clearFont("CHRSELFONT03", _plNo, LOWER_NAME);
        _textOrder->clearFont("CHRSELFONT04", _plNo, LOWER_KIND);
        _textOrder->clearFont("CHRSELFONT04", _plNo, LOWER_LEVEL);
        _textOrder->clearFont("CHRSELFONT05", _plNo, LOWER_HP);
        _textOrder->clearFont("CHRSELFONT05", _plNo, LOWER_MAX_HP);
        _textOrder->clearFont("CHRSELFONT05", _plNo, LOWER_MP);
        _textOrder->clearFont("CHRSELFONT05", _plNo, LOWER_MAX_MP);
        return;
    }
    _textOrder->clearIdLines(playerMessage(_plNo, LOAD_MSG_CHECK_NO_DATA));
}

/* Each request ends with _isEnd set and the state back to idle; Update returns _isEnd. */
bool beNDMWLoadIntf2DegiState::update() {
    if (_isEnd == 1) {
        return 1;
    }
    beNDMWLoadCtrl2CommonIntf *common = _commonIntf;
    switch (_st0) {
    case DEGI_STATE_IDLE:
        break;
    case DEGI_STATE_OPEN:
        switch (_st1) {
        case 0: {
            beNDMWDegiData *data = ShownDegiData(this, common);
            NoteUseData(this, data);
            if (_isUseData == 1) {
                int modelIndex = 0;
                FindPlayerModel(data, &modelIndex);
                if (_dispPos == 0) {
                    OpenWindow(this, "j_digifacewin", g_playerModelRow[modelIndex].openSequence);
                    OpenWindow(this, "j_mainstatuswin", "SQ_OPEN");
                } else {
                    OpenWindow(this, "j_savecheckwin", g_playerModelRow[modelIndex].openSequence);
                }
            } else if (_dispPos == 0) {
                OpenWindow(this, "j_digifacewin", "SQ_nofaceOPEN");
                OpenWindow(this, "j_mainstatuswin", "SQ_NOOPEN");
            } else {
                OpenWindow(this, "j_savecheckwin", "SQ_nofaceOPEN");
            }
            nextStep(this);
            break;
        }
        case 1:
            if (_comMdlCtrl->isOpenQueueEmpty() == 1) {
                drawStatusText();
                _isEnd = 1;
                setState(this, DEGI_STATE_IDLE);
            }
            break;
        }
        break;
    case DEGI_STATE_CHANGE: {
        beNDMWDegiData *data = ShownDegiData(this, common);
        NoteUseData(this, data);
        if (_isUseData == 1) {
            int modelIndex = 0;
            FindPlayerModel(data, &modelIndex);
            if (_dispPos == 0) {
                PlayWindow(this, "j_digifacewin", g_playerModelRow[modelIndex].faceSequence);
                PlayWindow(this, "j_mainstatuswin", "SQ_WAIT");
            } else {
                PlayWindow(this, "j_savecheckwin", g_playerModelRow[modelIndex].faceSequence);
            }
        } else if (_dispPos == 0) {
            PlayWindow(this, "j_digifacewin", "SQ_noface");
            PlayWindow(this, "j_mainstatuswin", "SQ_NOWAIT");
        } else {
            PlayWindow(this, "j_savecheckwin", "SQ_noface");
        }
        clearStatusText();
        drawStatusText();
        _isEnd = 1;
        setState(this, DEGI_STATE_IDLE);
        break;
    }
    case DEGI_STATE_CLOSE:
        NoteUseData(this, ShownDegiData(this, common));
        switch (_st1) {
        case 0:
            if (_dispPos == 0) {
                CloseWindow(this, "j_digifacewin", "SQ_CLOSE");
                if (_isUseData == 1) {
                    switch (_closeKind) {
                    case CLOSE_PLAIN:
                        CloseWindow(this, "j_mainstatuswin", "SQ_CLOSE");
                        break;
                    case CLOSE_CONFIRMED:
                        CloseWindow(this, "j_mainstatuswin", "SQ_LINEON00");
                        break;
                    case CLOSE_CANCELLED:
                        CloseWindow(this, "j_mainstatuswin", "SQ_CANCEL");
                        break;
                    }
                } else {
                    CloseWindow(this, "j_mainstatuswin", "SQ_NOCLOSE");
                }
            } else {
                CloseWindow(this, "j_savecheckwin", "SQ_CLOSE");
            }
            clearStatusText();
            nextStep(this);
            break;
        case 1:
            if (_comMdlCtrl->isCloseQueueEmpty() == 1) {
                _isEnd = 1;
                setState(this, DEGI_STATE_IDLE);
            }
            break;
        }
        break;
    }
    return _isEnd;
}
}
}

/* beNDMWLoadIntf2DataSelIntf::_kind: what the player picks a save area for. */
enum DataSelKind {
    kDataSelLoad = 0, /* take the area's Digimon into the game */
    kDataSelSave = 1  /* write the player's Digimon into the area */
};
/* beNDMWLoadIntf2DataSelIntf::_mesKind: which prompt the message window shows. */
enum DataSelMesKind {
    kMesKindPrompt = 0,
    kMesKindInUse = 1
};
/* The save areas sit in a 2x2 grid: 0 1 over 2 3 (windows A B over C D). */
enum { kSaveAreaCount = 4, kPlayerCount = 4, kAreaNameLength = 8, kPlayerModelRowCount = 16 };
/* The two beNDMWLoadIntf2DegiState windows of _statDisp, and what beNDMWLoadIntf2DegiState::_kind
 * shows in them. */
enum StatusWindow { kUpperStatus = 0, kLowerStatus = 1 };
enum StatusSource { kStatusSaveArea = 0, kStatusGameUse = 1 };
/* The steps of beNDMWLoadIntf2DataSelIntf::updateSelection. */
enum SelectionStep {
    kSelectChoose = 0,
    kSelectWaitMove = 1,
    kSelectConfirm = 2,
    kSelectWaitConfirm = 3,
    kSelectCancel = 4,
    kSelectWaitCancel = 5,
    kSelectDone = 6
};

/* The id of a player's text: the player in bits 16 to 19, the message below. The second is the "NO DATA" of a save area without a
 * Digimon, whose four messages follow one another. */
static inline int PlayerTextId(int player, int token) { return (player << 16) | token; }
static inline int UnusedAreaTextId(int player, int area) { return (player << 16) | LOAD_MSG_AREA_1_NO_DATA | area; }

/* Reads the step a routine is at. The routines of the choice of an area call one another, each one level deeper, and every
 * level has a field of its own for its step: _st0 to _st3. The caller says which level it is. StoreStep sets the step, and
 * with it every deeper level starts anew.
 * matching construct: returned by value instead of through `step`, 16 words of showAccessPlayers differ */
static inline void LoadStep(beNDMWLoadIntf2DataSelIntf *self, int level, int &step) {
    switch (level) {
    default: step = self->_st0; break;
    case 1: step = self->_st1; break;
    case 2: step = self->_st2; break;
    case 3: step = self->_st3; break;
    }
}
static inline void StoreStep(beNDMWLoadIntf2DataSelIntf *self, int level, int step) {
    switch (level) {
    default: setState(self, step); break;
    case 1: setStep(self, step); break;
    case 2: setSubStep(self, step); break;
    case 3: self->_st3 = step; break;
    }
}

static inline beNDMWLoadSavePlWork *PlayerWork(beNDMWLoadCtrl2CommonIntf *common, int player) {
    return common->_flagWork->get(player);
}
static inline beNDMWLoadSlotPlayer *PlayerSlot(beNDMWLoadCtrl2CommonIntf *common, int player) {
    return PlayerWork(common, player)->_haveSaveData;
}
static inline beNDMWDegiData *SaveAreaData(beNDMWLoadCtrl2CommonIntf *common, int player, int area) {
    return PlayerSlot(common, player)->_saveDataList->get(area);
}
static inline beNDMWDegiData *GameUseData(beNDMWLoadCtrl2CommonIntf *common, int player) {
    return common->_gameUseData->get(player);
}
static inline beNDMWLoadIntf2DegiState *StatusWindowOf(beNDMWLoadIntf2DegiStateCtrl *statusCtrl, int which) {
    return statusCtrl->_statDataList->get(which);
}

/* Index of the player-model row whose model is the record's _dmkind (row 0 when none is). */
static inline int FindPlayerModelRow(beNDMWDegiData *data) {
    int row = 0;
    for (int index = 0; index < kPlayerModelRowCount; index++) {
        if (strcmp(g_playerModelRow[index].model, data->_dmkind) == 0) { row = index; break; }
    }
    return row;
}

/* Starts `sequence` on the model window `window`, placed at the model controller's position. */
static inline void OpenWindowAtModels(beNDMWLoadIntf2DataSelIntf *self, beNDMWLoadIntf2ComMdlCtrl *models, const char *window, const char *sequence) {
    models->startAt(self->_plNo, window, sequence, models->_pos, 1);
}

static inline void PlaySequence(beNDMWLoadIntf2ComMdlCtrl *models, int player, const char *window, const char *sequence) {
    models->play(player, window, sequence, 0);
}

/* Sets a Digimon record's name. */
static inline void SetName(beNDMWDegiData *data, const char *name) { data->_dmName = name; }

/* Clears `isFree` when another player already has the area's Digimon (same id and name) in play. */
static inline void CheckDigimonFree(beNDMWLoadIntf2DataSelIntf *self, beNDMWLoadCtrl2CommonIntf *common, beNDMWDegiData *area, bool &isFree) {
    for (int other = 0; other < kPlayerCount; other++) {
        if (other == self->_plNo) continue;
        beNDMWDegiData *inGame = GameUseData(common, other);
        if (inGame->_isUse != 1) continue;
        if (inGame->_id != area->_id) continue;
        const char *inGameName = inGame->_dmName;
        const char *areaName = area->_dmName;
        if (inGameName == 0 || areaName == 0) continue;
        if (strcmp(inGameName, areaName) == 0) { isFree = false; break; }
    }
}

/* Whether no other player already has the area's Digimon in play. */
static inline bool IsDigimonFree(beNDMWLoadIntf2DataSelIntf *self, beNDMWLoadCtrl2CommonIntf *common, beNDMWDegiData *area) {
    bool isFree = true;
    CheckDigimonFree(self, common, area, isFree);
    return isFree;
}

static inline void RequestPrompt(beNDMWLoadIntf2DataSelIntf *self, beNDMWLoadIntf2MesWin *mesWin, int mesKind, int message) {
    self->_mesKind = mesKind;
    mesWin->requestMessage(PlayerTextId(self->_plNo, message));
}

/* Fills `text` with the Digimon name of an area: the characters of _dmNameUni after its first, at
 * most kAreaNameLength of them, zero-padded. */
static inline void SetAreaName(igSmartPointer<beUnicodeObj> &text, beNDMWDegiData *data) {
    text->allocateBuffer(kAreaNameLength);
    unsigned short *name = text.p->_buffer;
    unsigned short *source = data->_dmNameUni;
    int length;
    for (length = 0; length < kAreaNameLength; length++) {
        name[length] = source[length + 1];
        if (name[length] == 0) break;
    }
    for (; length < kAreaNameLength; length++) name[length] = 0;
}

/* Opens the window of one of the player's save areas, with its Digimon's model when it is used. */
static inline void OpenSaveAreaWindow(beNDMWLoadIntf2DataSelIntf *self, beNDMWLoadIntf2ComMdlCtrl *models, int area, beNDMWDegiData *data) {
    if (data->_isUse == 1) {
        int row = FindPlayerModelRow(data);
        OpenWindowAtModels(self, models, g_saveAreaWindowNames[area], g_playerModelRow[row].openSequence);
    } else {
        OpenWindowAtModels(self, models, g_saveAreaWindowNames[area], "SQ_NOOPEN");
    }
}

/* Closes the four save-area windows and clears their name lines, if they are open. */
static inline void CloseSaveAreaWindows(beNDMWLoadIntf2DataSelIntf *self, beNDMWLoadIntf2ComMdlCtrl *models, beNDMWLoadIntf2TextOrder *textOrder) {
    if (self->_isSaveArea == 1) {
        models->close(self->_plNo, "j_saveareawin01", "SQ_CLOSE", 1);
        models->close(self->_plNo, "j_saveareawin02", "SQ_CLOSE", 1);
        models->close(self->_plNo, "j_saveareawin03", "SQ_CLOSE", 1);
        models->close(self->_plNo, "j_saveareawin04", "SQ_CLOSE", 1);
        textOrder->clearFont("CHRSELFONT08", self->_plNo, 0);
        textOrder->clearFont("CHRSELFONT08", self->_plNo, 1);
        textOrder->clearFont("CHRSELFONT08", self->_plNo, 2);
        textOrder->clearFont("CHRSELFONT08", self->_plNo, 3);
        self->_isSaveArea = 0;
    }
}

/* Writes the name of the Digimon in one of the player's save areas onto the area's window. */
static inline void ShowAreaName(beNDMWLoadIntf2DataSelIntf *self, beNDMWLoadIntf2TextOrder *textOrder, int area, beNDMWDegiData *data) {
    igSmartPointer<beUnicodeObj> name(beUnicodeObj::_instantiateRefFromPool(userPool(self)));
    SetAreaName(name, data);
    textOrder->configureUnicode("CHRSELFONT08", self->_plNo, area, name.p, TEXT_CENTER, TEXT_COLOR_DEFAULT);
}

namespace Gap {
namespace Bec {

void beNDMWLoadIntf2DataSelIntf::init(int player, int kind) {
    _plNo = player;
    _isEnd = 0;
    _kind = kind;
    _svDataSelPoint = 0;
    _isSaveArea = 0;
    _isUpStatWin = 0;
    _isDownStatWin = 0;
    _isSelCur = 0;
    StoreStep(this, 0, 0);
}

/* Sets the step of a level, and of every level below it, back to 0. The load and save screens call it with 0 before a routine
 * of this class, so that it begins at its first step. */
void beNDMWLoadIntf2DataSelIntf::clearStatesFrom(int level) {
    StoreStep(this, level, 0);
}

bool beNDMWLoadIntf2DataSelIntf::openSaveArea(int level) {
    /* matching construct: initialised where they are declared, the stack locals change places (8 words). */
    beNDMWLoadCtrl2CommonIntf *common = _commonIntf;
    beNDMWLoadIntf2MesWin *mesWin;
    beNDMWLoadIntf2DegiStateCtrl *statusCtrl;
    bool done;
    beNDMWLoadIntf2ComMdlCtrl *models = _comMdlCtrl;
    done = false;
    beNDMWLoadIntf2TextOrder *textOrder = _textOrder;
    mesWin = _mesWin;
    statusCtrl = _statDisp;
    int step;
    LoadStep(this, level, step);
    switch (step) {
    case 0: {
        /* matching construct: the search written out; FindPlayerModelRow gives other registers (13 words). */
        int row;
        for (int area = 0; area < kSaveAreaCount; area++) {
            beNDMWDegiData *data = SaveAreaData(common, _plNo, area);
            if (data->_isUse == 1) {
                if (*data->_dmkind != 0) {
                    row = 0;
                    for (int index = 0; index < kPlayerModelRowCount; index++) {
                        if (strcmp(g_playerModelRow[index].model, data->_dmkind) == 0) { row = index; break; }
                    }
                    OpenWindowAtModels(this, models, g_saveAreaWindowNames[area], g_playerModelRow[row].openSequence);
                } else {
                    data->_isUse = 0;
                    OpenWindowAtModels(this, models, g_saveAreaWindowNames[area], "SQ_NOOPEN");
                }
            } else {
                data->_isUse = 0;
                OpenWindowAtModels(this, models, g_saveAreaWindowNames[area], "SQ_NOOPEN");
            }
        }
        _isSaveArea = 1;
        OpenWindowAtModels(this, models, "j_saveareacursorr", "SQ_OPEN");
        _isSelCur = 1;
        if (_kind == kDataSelLoad) {
            beNDMWDegiData *selected = SaveAreaData(common, _plNo, _svDataSelPoint);
            bool isFree = true;
            if (selected->_isUse == 1) CheckDigimonFree(this, common, selected, isFree);
            if (isFree == 1) {
                RequestPrompt(this, mesWin, kMesKindPrompt, LOAD_MSG_SELECT_DIGIMON_TO_CALL);
            } else {
                RequestPrompt(this, mesWin, kMesKindInUse, LOAD_MSG_DIGIMON_IN_USE);
            }
            StatusWindowOf(statusCtrl, kUpperStatus)->requestOpen(kStatusSaveArea, _svDataSelPoint);
        } else {
            RequestPrompt(this, mesWin, kMesKindPrompt, LOAD_MSG_SELECT_SAVE_AREA);
            StatusWindowOf(statusCtrl, kUpperStatus)->requestOpen(kStatusGameUse, _plNo);
        }
        _isUpStatWin = 1;
        step++;
        break;
    }
    case 1:
        if (StatusWindowOf(statusCtrl, kUpperStatus)->update() == 1 && models->isOpenQueueEmpty() == 1) {
            for (int area = 0; area < kSaveAreaCount; area++) {
                beNDMWDegiData *data = SaveAreaData(common, _plNo, area);
                if (data->_isUse == 1) {
                    ShowAreaName(this, textOrder, area, data);
                } else {
                    data->_isUse = 0;
                    textOrder->publishIdLines(UnusedAreaTextId(_plNo, area), 0);
                }
            }
            done = true;
            step++;
        }
        break;
    case 2:
        done = true;
        break;
    }
    StoreStep(this, level, step);
    return done;
}

bool beNDMWLoadIntf2DataSelIntf::updateSelection(int level) {
    beNDMWLoadCtrl2CommonIntf *common = _commonIntf;
    beNDMWLoadIntf2ComMdlCtrl *models = _comMdlCtrl;
    int step;
    beNDMWLoadIntf2MesWin *mesWin = _mesWin;
    bool done = false;
    beNDMWLoadIntf2DegiStateCtrl *statusCtrl = _statDisp;
    LoadStep(this, level, step);
    int trigger = 0;
    int moveUp = false;
    bool moveDown = false;
    bool moveLeft = false;
    bool moveRight = false;
    if (PlayerWork(common, _plNo)->_isCtrl == 1) {
        bePadData *pad = _padManager->getPadForPlayer(_plNo);
        trigger = pad->_trigger;
        int repeat = pad->_repeat;
        int stick = pad->_lTrg | pad->_lRpt;
        /* matching construct: up as the other three directions is 8 bytes short (24 words as if/else). */
        bool pressedUp = true;
        if ((stick & STICK_UP) == 0 && ((trigger | repeat) & PAD_UP) == 0) pressedUp = false;
        moveUp = pressedUp;
        moveDown = (stick & STICK_DOWN) || ((trigger | repeat) & PAD_DOWN);
        moveLeft = (stick & STICK_LEFT) || ((trigger | repeat) & PAD_LEFT);
        moveRight = (stick & STICK_RIGHT) || ((trigger | repeat) & PAD_RIGHT);
    }
    switch (step) {
    case kSelectChoose: {
        int next;
        int current = _svDataSelPoint;
        next = current;
        if (moveUp) {
            if (current == 2) next = 0; else if (current == 3) next = 1;
        } else if (moveDown) {
            if (current == 0) next = 2; else if (current == 1) next = 3;
        } else if (moveRight) {
            if (current == 0) next = 1; else if (current == 2) next = 3;
        } else if (moveLeft) {
            if (current == 1) next = 0; else if (current == 3) next = 2;
        }
        if (next != current) {
            _svDataSelPoint = next;
            if (_kind == kDataSelLoad) StatusWindowOf(statusCtrl, kUpperStatus)->requestChange(kStatusSaveArea, _svDataSelPoint);
            PlaySequence(models, _plNo, "j_saveareacursorr", "SQ_MOVE");
            step = kSelectWaitMove;
        } else if (trigger & PAD_CROSS) {
            if (_kind == kDataSelLoad) {
                beNDMWDegiData *selected = SaveAreaData(common, _plNo, current);
                if (selected->_isUse == 1 && IsDigimonFree(this, common, selected) == 1) {
                    GameUseData(common, _plNo)->_isUse = 1;
                    GameUseData(common, _plNo)->_id = selected->_id;
                    SetName(GameUseData(common, _plNo), selected->_dmName);
                    _isCancel = 0;
                    step = kSelectConfirm;
                }
            } else {
                common->giveCtrlTo(_plNo);
                _isCancel = 0;
                step = kSelectConfirm;
            }
        } else if (trigger & PAD_CIRCLE) {
            step = kSelectCancel;
            _isCancel = 1;
        }
        if (_kind == kDataSelLoad) {
            StatusWindowOf(statusCtrl, kUpperStatus)->requestChange(kStatusSaveArea, _svDataSelPoint);
            beNDMWDegiData *selected = SaveAreaData(common, _plNo, _svDataSelPoint);
            if (selected->_isUse == 1) {
                if (IsDigimonFree(this, common, selected) == 1) {
                    if (_mesKind != kMesKindPrompt) RequestPrompt(this, mesWin, kMesKindPrompt, LOAD_MSG_SELECT_DIGIMON_TO_CALL);
                } else if (_mesKind != kMesKindInUse) {
                    RequestPrompt(this, mesWin, kMesKindInUse, LOAD_MSG_DIGIMON_IN_USE);
                }
            } else if (_mesKind != kMesKindPrompt) {
                RequestPrompt(this, mesWin, kMesKindPrompt, LOAD_MSG_SELECT_DIGIMON_TO_CALL);
            }
        }
        break;
    }
    case kSelectWaitMove:
        if (_kind == kDataSelLoad) {
            if (StatusWindowOf(statusCtrl, kUpperStatus)->update() != 1) break;
        }
        if (models->isOpenQueueEmpty() == 1) {
            PlaySequence(models, _plNo, "j_saveareacursorr", g_saveAreaLineSelectSeqs[_svDataSelPoint]);
            step = kSelectChoose;
        }
        break;
    case kSelectConfirm:
        models->close(_plNo, "j_saveareacursorr", g_saveAreaLineOnSeqs[_svDataSelPoint], 1);
        _isSelCur = 0;
        step = kSelectWaitConfirm;
        break;
    case kSelectWaitConfirm:
        if (models->isCloseQueueEmpty() == 1) step = kSelectDone;
        break;
    case kSelectCancel:
        models->close(_plNo, "j_saveareacursorr", "SQ_CANCEL", 1);
        _isSelCur = 0;
        step = kSelectWaitCancel;
        break;
    case kSelectWaitCancel:
        if (models->isCloseQueueEmpty() == 1) step = kSelectDone;
        break;
    case kSelectDone:
        done = true;
        break;
    }
    StoreStep(this, level, step);
    return done;
}

bool beNDMWLoadIntf2DataSelIntf::closeAll(int level) {
    beNDMWLoadIntf2ComMdlCtrl *models = _comMdlCtrl;
    beNDMWLoadIntf2TextOrder *textOrder = _textOrder;
    beNDMWLoadIntf2DegiStateCtrl *statusCtrl = _statDisp;
    bool done = false;
    int step;
    LoadStep(this, level, step);
    switch (step) {
    case 0:
        CloseSaveAreaWindows(this, models, textOrder);
        if (_isUpStatWin == 1) {
            StatusWindowOf(statusCtrl, kUpperStatus)->requestClose(CLOSE_PLAIN);
        }
        if (_isDownStatWin == 1) {
            StatusWindowOf(statusCtrl, kLowerStatus)->requestClose(CLOSE_PLAIN);
        }
        if (_isSelCur == 1) {
            models->close(_plNo, "j_saveareacursorr", "SQ_CLOSE", 1);
        }
        step++;
        break;
    case 1:
        if (_isUpStatWin == 1) {
            if (StatusWindowOf(statusCtrl, kUpperStatus)->update() != 1) break;
            _isUpStatWin = 0;
        }
        if (_isDownStatWin == 1) {
            if (StatusWindowOf(statusCtrl, kLowerStatus)->update() != 1) break;
            _isDownStatWin = 0;
        }
        if (models->isCloseQueueEmpty() == 1) {
            done = true;
            step++;
        }
        break;
    case 2:
        done = true;
        break;
    }
    StoreStep(this, level, step);
    return done;
}

bool beNDMWLoadIntf2DataSelIntf::showSelectedStatus(int level) {
    beNDMWLoadIntf2ComMdlCtrl *models = _comMdlCtrl;
    beNDMWLoadIntf2TextOrder *textOrder = _textOrder;
    beNDMWLoadIntf2DegiStateCtrl *statusCtrl = _statDisp;
    bool done = false;
    int step;
    LoadStep(this, level, step);
    switch (step) {
    case 0:
        CloseSaveAreaWindows(this, models, textOrder);
        step++;
        break;
    case 1:
        if (models->isCloseQueueEmpty() == 1) {
            step++;
            StatusWindowOf(statusCtrl, kLowerStatus)->requestOpen(kStatusSaveArea, _svDataSelPoint);
            _isDownStatWin = 1;
        }
        break;
    case 2:
        if (StatusWindowOf(statusCtrl, kLowerStatus)->update() == 1) {
            done = true;
            step++;
        }
        break;
    case 3: break;
    }
    StoreStep(this, level, step);
    return done;
}

/* matching construct: the two loops over the areas stand here and in openSlotSaveArea; as inline functions they differ by 310 words and
 * more for the windows, by 182 and more for the names. */
bool beNDMWLoadIntf2DataSelIntf::restoreSaveArea(int level) {
    beNDMWLoadCtrl2CommonIntf *common = _commonIntf;
    beNDMWLoadIntf2ComMdlCtrl *models = _comMdlCtrl;
    beNDMWLoadIntf2TextOrder *textOrder = _textOrder;
    beNDMWLoadIntf2DegiStateCtrl *statusCtrl = _statDisp;
    bool done = false;
    int step;
    LoadStep(this, level, step);
    switch (step) {
    case 0:
        StatusWindowOf(statusCtrl, kLowerStatus)->requestClose(CLOSE_PLAIN);
        _isDownStatWin = 0;
        step++;
        break;
    case 1:
        if (StatusWindowOf(statusCtrl, kLowerStatus)->update() == 1) step++;
        break;
    case 2: {
        for (int area = 0; area < kSaveAreaCount; area++) {
            OpenSaveAreaWindow(this, models, area, SaveAreaData(common, _plNo, area));
        }
        _isSaveArea = 1;
        step++;
        break;
    }
    case 3:
        if (models->isOpenQueueEmpty() == 1) {
            for (int area = 0; area < kSaveAreaCount; area++) {
                beNDMWDegiData *data = SaveAreaData(common, _plNo, area);
                if (data->_isUse == 1) {
                    ShowAreaName(this, textOrder, area, data);
                } else {
                    textOrder->publishIdLines(UnusedAreaTextId(_plNo, area), 0);
                }
            }
            step++;
        }
        break;
    case 4:
        done = true;
        break;
    }
    StoreStep(this, level, step);
    return done;
}

bool beNDMWLoadIntf2DataSelIntf::closeStatusWindows(int level) {
    beNDMWLoadIntf2DegiStateCtrl *statusCtrl = _statDisp;
    bool done = false;
    int step;
    LoadStep(this, level, step);
    switch (step) {
    case 0:
        StatusWindowOf(statusCtrl, kUpperStatus)->requestClose(CLOSE_PLAIN);
        StatusWindowOf(statusCtrl, kLowerStatus)->requestClose(CLOSE_PLAIN);
        _isDownStatWin = 0;
        step++;
        _isUpStatWin = 0;
        break;
    case 1:
        if (StatusWindowOf(statusCtrl, kUpperStatus)->update() == 1 && StatusWindowOf(statusCtrl, kLowerStatus)->update() == 1) {
            step++;
        }
        break;
    case 2:
        done = true;
        break;
    }
    StoreStep(this, level, step);
    return done;
}

bool beNDMWLoadIntf2DataSelIntf::openSlotSaveArea(int level) {
    /* matching construct: initialised where they are declared, the stack locals change places (6 words). */
    beNDMWLoadCtrl2CommonIntf *common = _commonIntf;
    beNDMWLoadIntf2DegiStateCtrl *statusCtrl;
    bool done;
    beNDMWLoadIntf2ComMdlCtrl *models = _comMdlCtrl;
    done = false;
    beNDMWLoadIntf2TextOrder *textOrder = _textOrder;
    statusCtrl = _statDisp;
    int step;
    LoadStep(this, level, step);
    switch (step) {
    case 0: {
        for (int area = 0; area < kSaveAreaCount; area++) {
            OpenSaveAreaWindow(this, models, area, SaveAreaData(common, _plNo, area));
        }
        _isSaveArea = 1;
        StatusWindowOf(statusCtrl, kUpperStatus)->requestOpen(kStatusGameUse, _plNo);
        _isUpStatWin = 1;
        step++;
        break;
    }
    case 1:
        if (models->isOpenQueueEmpty() == 1 && StatusWindowOf(statusCtrl, kUpperStatus)->update() == 1) {
            step++;
            for (int area = 0; area < kSaveAreaCount; area++) {
                beNDMWDegiData *data = SaveAreaData(common, _plNo, area);
                if (data->_isUse == 1) {
                    ShowAreaName(this, textOrder, area, data);
                } else {
                    textOrder->publishIdLines(UnusedAreaTextId(_plNo, area), 0);
                }
            }
        }
        break;
    case 2:
        done = true;
        break;
    }
    StoreStep(this, level, step);
    return done;
}

bool beNDMWLoadIntf2DataSelIntf::openAreaCursor(int level) {
    beNDMWLoadIntf2ComMdlCtrl *models = _comMdlCtrl;
    beNDMWLoadIntf2MesWin *mesWin = _mesWin;
    bool done = false;
    int step;
    LoadStep(this, level, step);
    switch (step) {
    case 0:
        if (!_isSelCur) {
            switch (_svDataSelPoint) {
            case 0: OpenWindowAtModels(this, models, "j_saveareacursorr", "SQ_AAREAOPEN"); break;
            case 1: OpenWindowAtModels(this, models, "j_saveareacursorr", "SQ_BAREAOPEN"); break;
            case 2: OpenWindowAtModels(this, models, "j_saveareacursorr", "SQ_CAREAOPEN"); break;
            case 3: OpenWindowAtModels(this, models, "j_saveareacursorr", "SQ_DAREAOPEN"); break;
            }
            _isSelCur = 1;
        }
        step++;
        break;
    case 1:
        if (models->isOpenQueueEmpty() == 1) {
            step++;
            if (_kind == kDataSelLoad) mesWin->requestMessage(PlayerTextId(_plNo, LOAD_MSG_SELECT_DIGIMON_TO_CALL));
            else mesWin->requestMessage(PlayerTextId(_plNo, LOAD_MSG_SELECT_SAVE_AREA));
        }
        break;
    case 2:
        done = true;
        break;
    }
    StoreStep(this, level, step);
    return done;
}

bool beNDMWLoadIntf2DataSelIntf::closeSaveArea(int level) {
    beNDMWLoadIntf2ComMdlCtrl *models = _comMdlCtrl;
    beNDMWLoadIntf2TextOrder *textOrder = _textOrder;
    bool done = false;
    int step;
    LoadStep(this, level, step);
    switch (step) {
    case 0:
        CloseSaveAreaWindows(this, models, textOrder);
        if (_isSelCur == 1) {
            models->close(_plNo, "j_saveareacursorr", "SQ_CLOSE", 1);
        }
        step++;
        break;
    case 1:
        if (models->isCloseQueueEmpty() == 1) {
            done = true;
            step++;
        }
        break;
    case 2:
        done = true;
        break;
    }
    StoreStep(this, level, step);
    return done;
}

bool beNDMWLoadIntf2DataSelIntf::showAccessPlayers(int level) {
    beNDMWLoadCtrl2CommonIntf *common = _commonIntf;
    beNDMWLoadIntf2ComMdlCtrl *models = _comMdlCtrl;
    beNDMWLoadIntf2TextOrder *textOrder = _textOrder;
    int step;
    LoadStep(this, level, step);
    int index;
    igIntList *accessPlayers = PlayerSlot(common, _plNo)->_accessPlList.p;
    for (index = 0; index < accessPlayers->_count; index++) {
        int player = accessPlayers->get(index);
        for (int area = 0; area < kSaveAreaCount; area++) {
            beNDMWDegiData *data = SaveAreaData(common, player, area);
            if (data->_isUse == 1) {
                int row = FindPlayerModelRow(data);
                PlaySequence(models, player, g_saveAreaWindowNames[area], g_playerModelRow[row].faceSequence);
                igSmartPointer<beUnicodeObj> name(beUnicodeObj::_instantiateRefFromPool(userPool(this)));
                SetAreaName(name, data);
                textOrder->configureUnicode("CHRSELFONT08", player, area, name.p, TEXT_CENTER, TEXT_COLOR_DEFAULT);
            } else {
                PlaySequence(models, player, g_saveAreaWindowNames[area], "SQ_NOOPEN");
                textOrder->publishIdLines(UnusedAreaTextId(player, area), 0);
            }
        }
    }
    StoreStep(this, level, step);
    return 1;
}
}
}

/* A Diffselect is a small line-choice window: kind 0 offers two lines ("j_linewin02"), kind 1 three
 * ("j_linewin03"). */
enum DiffselectKind {
    kDiffselectTwoLines = 0,
    kDiffselectThreeLines = 1
};
/* beNDMWLoadIntf2Diffselect's _st0: open the window, let the player choose a line, close the window. */
enum DiffselectPhase {
    kDiffselectOpen = 0,
    kDiffselectChoose = 1,
    kDiffselectClose = 2
};
/* beNDMWLoadIntf2NameSel::_langID: the letter rows, the name length and the language cursor window
 * (j_namecursorjp for Japanese, j_namecursorus otherwise). */
enum NameSelLanguage {
    kNameLangJapanese = 0,
    kNameLangEnglish = 1,
    kNameLangEuropean = 2
};
#if VERSION == VERSION_JPN
static const NameSelLanguage kNameLang = kNameLangJapanese;
#elif VERSION == VERSION_USA
static const NameSelLanguage kNameLang = kNameLangEnglish;
#else
static const NameSelLanguage kNameLang = kNameLangEuropean;
#endif
/* Rows of g_nameEntryLetterRows: Japanese uses rows 0-23, English 0-3, European 24-29. */
enum NameEntryRow {
    kRowLowerCase = 0,
    kRowHiragana = 4,
    kRowEuropeanFirst = 24,
#if VERSION >= VERSION_EUR
    kRowAccented = 25,
#else
    kRowAccented = 28,
#endif
    kRowCount = 30
};
/* beNDMWLoadIntf2NameSel::_letterState: how a character of the name is drawn (and whether it exists). */
enum NameSelLetterState {
    kLetterEmpty = 0,
    kLetterChoosing = 1,
    kLetterEntered = 2
};
/* beNDMWLoadIntf2NameSel::_st0. */
enum NameSelPhase {
    kNameSelOpen = 0,
    kNameSelTyping = 1,
    kNameSelFinishTyping = 2,
    kNameSelQuestion = 3,
    kNameSelGiveUp = 4,
    kNameSelShut = 5
};
/* beNDMWLoadIntf2NameSel::_st1 inside kNameSelTyping. */
enum NameSelTypingStep {
    kTypingInput = 0,
    kTypingAfterMove = 1,
    kTypingAfterErase = 2,
    kTypingAfterEnter = 3,
    kTypingAfterStart = 4
};
/* beNDMWLoadIntf2NameSel::_st1 inside kNameSelQuestion. */
enum NameSelQuestionStep {
    kQuestionAsk = 0,
    kQuestionWaitAnswer = 1,
    kQuestionAccept = 2,
    kQuestionAcceptWait = 3,
    kQuestionReject = 4,
    kQuestionRejectWait = 5
};
/* The letter window shows five columns of the current row. */
enum { kVisibleColumns = 5 };

static inline void DiffselectNextStep(beNDMWLoadIntf2Diffselect *self) {
    nextStep(self);
}

static inline void DiffselectNextPhase(beNDMWLoadIntf2Diffselect *self) {
    nextState(self);
}

namespace Gap {
namespace Bec {

void beNDMWLoadIntf2Diffselect::init(int kind, int plNo) {
    _selectPoint = 0;
    _result = 0;
    _plNo = plNo;
    _result = 0;
    _kind = kind;
    _isEnd = 0;
    _isCancel = 0;
    setState(this, 0);
    switch (_kind) {
    case kDiffselectTwoLines: _maxSel = 2; break;
    case kDiffselectThreeLines: _maxSel = 3; break;
    }
}

/* One step of the line choice: open the window and its text, move the cursor with up/down, Cross
 * takes the line into _result, Circle sets _isCancel; then close with the chosen line's sequence.
 * Returns _isEnd. */
bool beNDMWLoadIntf2Diffselect::update(bool usePad) {
    int up, down; /* matching construct: declared behind the pad words they take other registers (6 words) */
    if (_isEnd == 1) return 1;
    beNDMWLoadIntf2ComMdlCtrl *comMdl = _comMdlCtrl;
    beNDMWLoadIntf2TextOrder *textOrder = _textOrder;
    beNDMWLoadIntf2MesWin *mesWin = _mesWin;
    int trigger = 0;
    up = false;
    down = false;
    if (usePad == 1) {
        bePadData *pad = _padManager->getPadForPlayer(_plNo);
        trigger = pad->_trigger;
        int repeat = pad->_repeat;
        int stickEdge = pad->_lTrg | pad->_lRpt;
        bool upHeld = true;
        if ((stickEdge & STICK_UP) == 0 && ((trigger | repeat) & PAD_UP) == 0) upHeld = false;
        up = upHeld;
        down = (stickEdge & STICK_DOWN) || ((trigger | repeat) & PAD_DOWN);
    }
    switch (_st0) {
    case kDiffselectOpen:
        switch (_st1) {
        case 0:
            switch (_kind) {
            case kDiffselectTwoLines:
                comMdl->startAt(_plNo, "j_linewin02", "SQ_OPEN", comMdl->_pos, 1);
                break;
            case kDiffselectThreeLines:
                comMdl->startAt(_plNo, "j_linewin03", "SQ_OPEN", comMdl->_pos, 1);
                break;
            }
            DiffselectNextStep(this);
            break;
        case 1:
            if (comMdl->isOpenQueueEmpty() == 1) {
                switch (_kind) {
                case kDiffselectTwoLines: textOrder->publishIdLines((_plNo << 16) | LOAD_MSG_TWO_DIFFICULTIES, 0); break;
                case kDiffselectThreeLines: textOrder->publishIdLines((_plNo << 16) | LOAD_MSG_THREE_DIFFICULTIES, 0); break;
                }
                mesWin->requestMessage((_plNo << 16) | LOAD_MSG_SELECT_DIFFICULTY);
                DiffselectNextPhase(this);
            }
            break;
        }
        break;
    case kDiffselectChoose:
        switch (_st1) {
        case 0:
            if (up != 0) {
                _selectPoint = _selectPoint - 1;
                if (_selectPoint < 0) { _selectPoint = 0; }
                else {
                    switch (_kind) {
                    case kDiffselectTwoLines:
                        comMdl->play(_plNo, "j_linewin02", "SQ_LINEUP00", 1);
                        break;
                    case kDiffselectThreeLines:
                        if (_selectPoint == 0) comMdl->play(_plNo, "j_linewin03", "SQ_LINEUP00", 1);
                        else comMdl->play(_plNo, "j_linewin03", "SQ_LINEUP01", 1);
                        break;
                    }
                    DiffselectNextStep(this);
                }
            } else if (down != 0) {
                _selectPoint++;
                if (_maxSel - 1 < _selectPoint) { _selectPoint = _maxSel - 1; }
                else {
                    switch (_kind) {
                    case kDiffselectTwoLines:
                        comMdl->play(_plNo, "j_linewin02", "SQ_LINEDW01", 1);
                        break;
                    case kDiffselectThreeLines:
                        if (_selectPoint == 1) comMdl->play(_plNo, "j_linewin03", "SQ_LINEDW01", 1);
                        else comMdl->play(_plNo, "j_linewin03", "SQ_LINEDW02", 1);
                        break;
                    }
                    DiffselectNextStep(this);
                }
            } else if (trigger & PAD_CROSS) {
                _result = _selectPoint;
                DiffselectNextPhase(this);
            } else if (trigger & PAD_CIRCLE) {
                _isCancel = 1;
                DiffselectNextPhase(this);
            }
            break;
        case 1:
            if (comMdl->isOpenQueueEmpty() == 1) { setStep(this, 0); }
            break;
        }
        break;
    case kDiffselectClose:
        switch (_st1) {
        case 0:
            switch (_kind) {
            case kDiffselectTwoLines:
                textOrder->clearIdLines((_plNo << 16) | LOAD_MSG_TWO_DIFFICULTIES);
                if (!_isCancel) {
                    if (_selectPoint == 0) comMdl->close(_plNo, "j_linewin02", "SQ_LINEON00", 1);
                    else comMdl->close(_plNo, "j_linewin02", "SQ_LINEON01", 1);
                } else comMdl->close(_plNo, "j_linewin02", "SQ_CANCEL", 1);
                break;
            case kDiffselectThreeLines:
                textOrder->clearIdLines((_plNo << 16) | LOAD_MSG_THREE_DIFFICULTIES);
                if (!_isCancel) {
                    switch (_selectPoint) {
                    case 0: comMdl->close(_plNo, "j_linewin03", "SQ_LINEON00", 1); break;
                    case 1: comMdl->close(_plNo, "j_linewin03", "SQ_LINEON01", 1); break;
                    case 2: comMdl->close(_plNo, "j_linewin03", "SQ_LINEON02", 1); break;
                    }
                } else comMdl->close(_plNo, "j_linewin03", "SQ_CANCEL", 1);
                break;
            }
            DiffselectNextStep(this);
            break;
        case 1:
            if (comMdl->isCloseQueueEmpty() == 1) _isEnd = 1;
            break;
        }
        break;
    }
    return _isEnd;
}
}
}

/* Starts a fresh name: the first character's cursor goes to the row the language begins with, hiragana, small letters or
 * accented ones. */
static inline void NameSelBeginName(beNDMWLoadIntf2NameSel *nameSel, int startRow) {
    if (nameSel->_nameCurPos == -1) {
        nameSel->_enteredAt[0].tatePoint = startRow;
        nameSel->_enteredAt[0].yokoPoint = 0;
        nameSel->_enteredAt[0].yokoCurPos = 0;
        nameSel->_nameCurPos = 0;
    }
}

namespace Gap {
namespace Bec {

void beNDMWLoadIntf2NameSel::init(bool resetName) {
    int i;
    _langID = kNameLang;
    switch (_langID) {
    case kNameLangJapanese:
        _nameMojiMax = 6; _tateMax = kRowEuropeanFirst; _tateMin = kRowLowerCase;
        break;
    case kNameLangEnglish:
        _nameMojiMax = 8; _tateMax = kRowHiragana; _tateMin = kRowLowerCase;
        break;
    default:
        _nameMojiMax = 8; _tateMax = kRowCount; _tateMin = kRowEuropeanFirst;
        break;
    }
    if (resetName == 1) {
        for (i = 0; i < 6; i++) _unusedFlags[i] = 0;
        _nameCurPos = -1;
        for (i = 0; i < 9; i++) _letterState[i] = kLetterEmpty;
        for (int j = 0; j < 9; j++) _name[j] = 0;
    }
    switch (_langID) {
    case kNameLangJapanese:
        NameSelBeginName(this, kRowHiragana);
        break;
    case kNameLangEnglish:
        NameSelBeginName(this, kRowLowerCase);
        break;
    default:
    case kNameLangEuropean:
        NameSelBeginName(this, kRowAccented);
        break;
    }
    _tatePoint = _enteredAt[_nameCurPos].tatePoint;
    _yokoPoint = _enteredAt[_nameCurPos].yokoPoint;
    _yokoCurPos = _enteredAt[_nameCurPos].yokoCurPos;
    _letterState[_nameCurPos] = kLetterChoosing;
    _isEnd = 0; _isMakeName = 0; _isQuestion = 0; _isAnswer = 0; _isNameOK = 0; _isSideCur = 0;
    setState(this, 0);
}
}
}

/* A new text object for one letter of the name-entry fonts, from the owner's allocator when
 * g_useOwnerAllocator is set. */
static inline igTypeWrapperWithMemoryPool<beUnicodeObj> NameSelNewLetterText(beNDMWLoadIntf2NameSel *nameSel) {
    return beUnicodeObj::_instantiateRefFromPool(userPool(nameSel));
}

/* Shows one letter in text slot `slot` of the font line `font` of the player's text order; color 1
 * marks the character being chosen. */
static inline void NameSelShowLetter(beNDMWLoadIntf2NameSel *nameSel, const char *font, int slot, const unsigned short *letters, int index, int color) {
    igSmartPointer<beUnicodeObj> text(NameSelNewLetterText(nameSel));
    text->allocateBuffer(1);
    *text.p->_buffer = letters[index];
    nameSel->_textOrder->configureUnicode(font, nameSel->_ramNo, slot, text.p, 1, color);
}

namespace Gap {
namespace Bec {

/* The row column: the first letter of the previous, current and next row (wrapping inside the
 * language's rows). */
void beNDMWLoadIntf2NameSel::drawRowLetters(int clear) {
    switch (clear) {
    case 1:
        _textOrder->clearFont("CHRSELFONT10", _ramNo, 0);
        _textOrder->clearFont("CHRSELFONT10", _ramNo, 1);
        _textOrder->clearFont("CHRSELFONT10", _ramNo, 2);
        return;
    case 0: {
        int row = _tatePoint - 1;
        if (row < _tateMin) row = _tateMax - 1;
        NameSelShowLetter(this, "CHRSELFONT10", 0, g_nameEntryLetterRows[row].letters, 0, 0);
        row = _tatePoint;
        NameSelShowLetter(this, "CHRSELFONT10", 1, g_nameEntryLetterRows[row].letters, 0, 0);
        int nextRow = _tatePoint + 1;
        row = nextRow >= _tateMax ? _tateMin : nextRow;
        NameSelShowLetter(this, "CHRSELFONT10", 2, g_nameEntryLetterRows[row].letters, 0, 0);
    }
    }
}

/* The letter window: five letters of the current row starting at column _yokoPoint (wrapping
 * around the row). */
void beNDMWLoadIntf2NameSel::drawColumnLetters(int clear) {
    switch (clear) {
    case 1:
        _textOrder->clearFont("CHRSELFONT11", _ramNo, 0);
        _textOrder->clearFont("CHRSELFONT11", _ramNo, 1);
        _textOrder->clearFont("CHRSELFONT11", _ramNo, 2);
        _textOrder->clearFont("CHRSELFONT11", _ramNo, 3);
        _textOrder->clearFont("CHRSELFONT11", _ramNo, 4);
        return;
    case 0: {
        int firstColumn = _yokoPoint;
        for (int slot = 0; slot < kVisibleColumns; slot++) {
            int column = (firstColumn + slot) % g_nameEntryLetterRows[_tatePoint].letterCount;
            igSmartPointer<beUnicodeObj> text(NameSelNewLetterText(this));
            text->allocateBuffer(1);
            *text.p->_buffer = g_nameEntryLetterRows[_tatePoint].letters[column];
            _textOrder->configureUnicode("CHRSELFONT11", _ramNo, slot, text.p, TEXT_CENTER, TEXT_COLOR_DEFAULT);
        }
    }
    }
}

/* Shows the characters typed so far (the one being chosen highlighted) and clears the slots past
 * the end of the name; Japanese names have six slots, the others eight. */
void beNDMWLoadIntf2NameSel::drawEnteredName(int clear) {
    switch (_langID) {
    case kNameLangJapanese:
        switch (clear) {
        case 1:
            _textOrder->clearFont("CHRSELFONT12", _ramNo, 0);
            _textOrder->clearFont("CHRSELFONT12", _ramNo, 1);
            _textOrder->clearFont("CHRSELFONT12", _ramNo, 2);
            _textOrder->clearFont("CHRSELFONT12", _ramNo, 3);
            _textOrder->clearFont("CHRSELFONT12", _ramNo, 4);
            _textOrder->clearFont("CHRSELFONT12", _ramNo, 5);
            return;
        case 0: {
            int japaneseSlot;
            for (japaneseSlot = 0; japaneseSlot < 6; japaneseSlot++) {
                if (_name[japaneseSlot] == 0) break;
                switch (_letterState[japaneseSlot]) {
                case kLetterEmpty: break;
                default: break;
                case kLetterChoosing: NameSelShowLetter(this, "CHRSELFONT12", japaneseSlot, _name, japaneseSlot, 1); break;
                case kLetterEntered: NameSelShowLetter(this, "CHRSELFONT12", japaneseSlot, _name, japaneseSlot, 0); break;
                }
            }
            for (; japaneseSlot < 6; japaneseSlot++) _textOrder->clearFont("CHRSELFONT12", _ramNo, japaneseSlot);
            return;
        }
        }
        break;
    case kNameLangEnglish:
    default:
        switch (clear) {
        case 1:
            _textOrder->clearFont("CHRSELFONT13", _ramNo, 0);
            _textOrder->clearFont("CHRSELFONT13", _ramNo, 1);
            _textOrder->clearFont("CHRSELFONT13", _ramNo, 2);
            _textOrder->clearFont("CHRSELFONT13", _ramNo, 3);
            _textOrder->clearFont("CHRSELFONT13", _ramNo, 4);
            _textOrder->clearFont("CHRSELFONT13", _ramNo, 5);
            _textOrder->clearFont("CHRSELFONT13", _ramNo, 6);
            _textOrder->clearFont("CHRSELFONT13", _ramNo, 7);
            return;
        case 0: {
            int slot;
            for (slot = 0; slot < 8; slot++) {
                if (_name[slot] == 0) break;
                switch (_letterState[slot]) {
                case kLetterEmpty: break;
                default: break;
                case kLetterChoosing: NameSelShowLetter(this, "CHRSELFONT13", slot, _name, slot, 1); break;
                case kLetterEntered: NameSelShowLetter(this, "CHRSELFONT13", slot, _name, slot, 0); break;
                }
            }
            for (; slot < 8; slot++) _textOrder->clearFont("CHRSELFONT13", _ramNo, slot);
            break;
        }
        }
        break;
    }
}

/* The answer to the "is this name right?" question asked while _isQuestion is set. */
void beNDMWLoadIntf2NameSel::setAnswer(bool isNameOK) {
    _isNameOK = isNameOK;
    _isAnswer = 1;
}
}
}


static inline beNDMWLoadIntf2ComMdlCtrl *NameSelComMdl(beNDMWLoadIntf2NameSel *sel) {
    return sel->_comMdlCtrl;
}

/* Opens one of the name-entry windows at the model controller's position. */
static inline void NameSelOpen(beNDMWLoadIntf2NameSel *sel, const char *window, const char *sequence, bool track) {
    NameSelComMdl(sel)->startAt(sel->_ramNo, window, sequence, NameSelComMdl(sel)->_pos, track);
}

/* Opens the Digimon face window with the selected model's open sequence. */
static inline void NameSelOpenFace(beNDMWLoadIntf2NameSel *sel) {
    NameSelComMdl(sel)->startAt(sel->_ramNo, "j_digifacewin", g_playerModelRow[sel->_selDataNo].openSequence, NameSelComMdl(sel)->_pos, 1);
}

static inline void NameSelPlay(beNDMWLoadIntf2NameSel *sel, const char *window, const char *sequence, bool track) {
    NameSelComMdl(sel)->play(sel->_ramNo, window, sequence, track);
}

static inline void NameSelClose(beNDMWLoadIntf2NameSel *sel, const char *window, const char *sequence) {
    NameSelComMdl(sel)->close(sel->_ramNo, window, sequence, 1);
}

/* Opens the language's name cursor window on the character being chosen. */
static inline void NameSelOpenCursor(beNDMWLoadIntf2NameSel *sel) {
    char sequence[80];
    sprintf(sequence, "SQ_NAMESL0%d", sel->_nameCurPos);
    switch (sel->_langID) {
    case kNameLangJapanese: NameSelOpen(sel, "j_namecursorjp", sequence, 0); break;
    default: case kNameLangEnglish: NameSelOpen(sel, "j_namecursorus", sequence, 0); break;
    }
}

/* Plays a sequence on the language's name cursor window. */
static inline void NameSelPlayCursor(beNDMWLoadIntf2NameSel *sel, const char *sequence, bool track) {
    switch (sel->_langID) {
    case kNameLangJapanese: NameSelPlay(sel, "j_namecursorjp", sequence, track); break;
    default: case kNameLangEnglish: NameSelPlay(sel, "j_namecursorus", sequence, track); break;
    }
}

/* Plays the numbered cursor sequence (format + name position) on the language's cursor window. */
static inline void NameSelPlayCursorAt(beNDMWLoadIntf2NameSel *sel, const char *format, bool track) {
    char sequence[80];
    sprintf(sequence, format, sel->_nameCurPos);
    NameSelPlayCursor(sel, sequence, track);
}

static inline void NameSelCloseCursor(beNDMWLoadIntf2NameSel *sel, const char *sequence) {
    switch (sel->_langID) {
    case kNameLangJapanese: NameSelClose(sel, "j_namecursorjp", sequence); break;
    default: case kNameLangEnglish: NameSelClose(sel, "j_namecursorus", sequence); break;
    }
}

/* Moves the letter cursor ("j_namecursor02") to column _yokoCurPos of the letter window. */
static inline void NameSelMoveLetterCursor(beNDMWLoadIntf2NameSel *sel) {
    char sequence[80];
    sprintf(sequence, "SQ_SELECT0%d", sel->_yokoCurPos);
    NameSelPlay(sel, "j_namecursor02", sequence, 1);
}

/* Back from the question to typing: the cursor windows return to the character being chosen. */
static inline void NameSelShowCursorsAgain(beNDMWLoadIntf2NameSel *sel) {
    char sequence[80];
    sprintf(sequence, "SQ_NAMESL0%d", sel->_nameCurPos);
    NameSelPlayCursor(sel, sequence, 0);
    sprintf(sequence, "SQ_SELECT0%d", sel->_yokoCurPos);
    NameSelPlay(sel, "j_namecursor02", sequence, 1);
}

/* Puts the letter under the cursor into the name at the current position. */
static inline void NameSelTakeLetter(beNDMWLoadIntf2NameSel *nameSel) {
    nameSel->_name[nameSel->_nameCurPos] =
        g_nameEntryLetterRows[nameSel->_tatePoint].letters[(nameSel->_yokoPoint + nameSel->_yokoCurPos) % g_nameEntryLetterRows[nameSel->_tatePoint].letterCount];
}

/* Puts the cursor back where it stood when the current character was entered. */
static inline void NameSelRestoreCursor(beNDMWLoadIntf2NameSel *nameSel) {
    nameSel->_tatePoint = nameSel->_enteredAt[nameSel->_nameCurPos].tatePoint;
    nameSel->_yokoPoint = nameSel->_enteredAt[nameSel->_nameCurPos].yokoPoint;
    nameSel->_yokoCurPos = nameSel->_enteredAt[nameSel->_nameCurPos].yokoCurPos;
}

/* After a row change: the side arrows are live only when the row is wider than the letter window. */
static inline void NameSelShowSideArrows(beNDMWLoadIntf2NameSel *sel) {
    if (g_nameEntryLetterRows[sel->_tatePoint].letterCount > kVisibleColumns) {
        NameSelPlay(sel, "j_namecursorleft", "SQ_SELECT00", 0);
        NameSelPlay(sel, "j_namecursorright", "SQ_SELECT00", 0);
        sel->_isSideCur = 1;
    } else {
        NameSelPlay(sel, "j_namecursorleft", "SQ_NOSELECT", 0);
        NameSelPlay(sel, "j_namecursorright", "SQ_NOSELECT", 0);
        sel->_isSideCur = 0;
    }
}

static inline void NameSelNextStep(beNDMWLoadIntf2NameSel *sel) {
    nextStep(sel);
}

static inline void NameSelGoToStep(beNDMWLoadIntf2NameSel *sel, int step) {
    setStep(sel, step);
}

static inline void NameSelGoToPhase(beNDMWLoadIntf2NameSel *sel, int phase) {
    setState(sel, phase);
}

namespace Gap {
namespace Bec {

/* One step of the name-entry state machine (_st0 the phase, _st1 the step inside it): open the
 * windows; type (up/down change the row, left/right the column, Cross enters the letter, Circle
 * erases, START finishes); ask whether the name is right (_isQuestion until setAnswer); close
 * everything and set _isEnd (also when Circle erases past the first character). Returns _isEnd. */
bool beNDMWLoadIntf2NameSel::update(bool usePad) {
    /* matching construct: the order of the pad locals sets their registers (30 words in a plain order) */
    if (_isEnd == 1) return 1;
    int trigger = 0;    bool up;
 up = false;    bool down;
 down = false;    bool left;
 left = false;    bool right;
 right = false;
    if (usePad == 1) {
        bePadData *pad = _padManager->getPadForPlayer(_ramNo);
        trigger = pad->_trigger;
        int repeat = pad->_repeat;
        int stickEdge = pad->_lTrg | pad->_lRpt;
        bool upHeld = true;
        if ((stickEdge & STICK_UP) == 0 && ((trigger | repeat) & PAD_UP) == 0) upHeld = false;
        up = upHeld;
        down = (stickEdge & STICK_DOWN) || ((trigger | repeat) & PAD_DOWN);
        left = (stickEdge & STICK_LEFT) || ((trigger | repeat) & PAD_LEFT);
        right = (stickEdge & STICK_RIGHT) || ((trigger | repeat) & PAD_RIGHT);
    }
    switch (_st0) {
    case kNameSelOpen:
        switch (_st1) {
        case 0:
            NameSelOpenFace(this);
            NameSelOpen(this, "j_namecursor01", "SQ_OPEN", 1);
            NameSelOpen(this, "j_namecursor02", "SQ_OPEN", 1);
            NameSelOpen(this, "j_namewin01", "SQ_OPEN", 1);
            NameSelOpen(this, "j_namecursordown", "SQ_OPEN", 1);
            NameSelOpen(this, "j_namecursorup", "SQ_OPEN", 1);
            NameSelOpen(this, "j_namecursorleft", "SQ_OPEN", 1);
            NameSelOpen(this, "j_namecursorright", "SQ_OPEN", 1);
            _isSideCur = 1;
            NameSelTakeLetter(this);
            NameSelOpenCursor(this);
            drawRowLetters(0);
            drawColumnLetters(0);
            drawEnteredName(0);
            NameSelNextStep(this);
            break;
        case 1:
            if (NameSelComMdl(this)->isOpenQueueEmpty() == 1) NameSelNextStep(this);
            break;
        case 2:
            if (_nameCurPos >= _nameMojiMax) _nameCurPos = _nameMojiMax - 1;
            NameSelMoveLetterCursor(this);
            NameSelNextStep(this);
            break;
        case 3:
            if (NameSelComMdl(this)->isOpenQueueEmpty() == 1) NameSelGoToPhase(this, kNameSelTyping);
            break;
        }
        break;
    case kNameSelTyping:
        switch (_st1) {
        case kTypingInput:
            if (right) {
                _yokoCurPos++;
                if (_yokoCurPos >= kVisibleColumns) {
                    _yokoCurPos = kVisibleColumns - 1;
                    if (g_nameEntryLetterRows[_tatePoint].letterCount > kVisibleColumns) {
                        _yokoPoint++;
                        if (_yokoPoint >= g_nameEntryLetterRows[_tatePoint].letterCount) _yokoPoint = 0;
                        if (_isSideCur == 1) {
                            NameSelPlay(this, "j_namecursorright", "SQ_ON00", 1);
                            NameSelPlayCursorAt(this, "SQ_NAMECG0%d", 1);
                        }
                        drawColumnLetters(0);
                    }
                } else {
                    NameSelMoveLetterCursor(this);
                    NameSelPlayCursorAt(this, "SQ_NAMECG0%d", 1);
                }
                NameSelTakeLetter(this);
                drawEnteredName(0);
                NameSelNextStep(this);
            } else if (left) {
                _yokoCurPos--;
                if (_yokoCurPos < 0) {
                    _yokoCurPos = 0;
                    if (g_nameEntryLetterRows[_tatePoint].letterCount > kVisibleColumns) {
                        _yokoPoint--;
                        if (0 > _yokoPoint) _yokoPoint = g_nameEntryLetterRows[_tatePoint].letterCount - 1;
                        drawColumnLetters(0);
                        if (_isSideCur == 1) {
                            NameSelPlay(this, "j_namecursorleft", "SQ_ON00", 1);
                            NameSelPlayCursorAt(this, "SQ_NAMECG0%d", 1);
                        }
                    }
                } else {
                    NameSelMoveLetterCursor(this);
                    NameSelPlayCursorAt(this, "SQ_NAMECG0%d", 1);
                }
                NameSelTakeLetter(this);
                drawEnteredName(0);
                NameSelNextStep(this);
            } else if (up) {
                NameSelPlay(this, "j_namecursorup", "SQ_ON00", 1);
                NameSelPlayCursorAt(this, "SQ_NAMECG0%d", 1);
                _tatePoint--;
                if (_tatePoint < _tateMin) _tatePoint = _tateMax - 1;
                NameSelShowSideArrows(this);
                _yokoPoint = 0;
                NameSelTakeLetter(this);
                NameSelNextStep(this);
                drawEnteredName(0);
                drawRowLetters(0);
                drawColumnLetters(0);
            } else if (down) {
                NameSelPlay(this, "j_namecursordown", "SQ_ON00", 1);
                NameSelPlayCursorAt(this, "SQ_NAMECG0%d", 1);
                _tatePoint++;
                if (_tatePoint >= _tateMax) _tatePoint = _tateMin;
                NameSelShowSideArrows(this);
                _yokoPoint = 0;
                NameSelTakeLetter(this);
                NameSelNextStep(this);
                drawEnteredName(0);
                drawColumnLetters(0);
                drawRowLetters(0);
            } else if (trigger & PAD_CROSS) {
                if (_nameCurPos < _nameMojiMax) {
                    _enteredAt[_nameCurPos].tatePoint = _tatePoint;
                    _enteredAt[_nameCurPos].yokoPoint = _yokoPoint;
                    _enteredAt[_nameCurPos].yokoCurPos = _yokoCurPos;
                    _letterState[_nameCurPos] = kLetterEntered;
                    NameSelTakeLetter(this);
                    NameSelPlayCursorAt(this, "SQ_NAMEON0%d", 1);
                    _nameCurPos++;
                    _name[_nameCurPos + 1] = 0;
                    _letterState[_nameCurPos] = kLetterChoosing;
                    NameSelGoToStep(this, kTypingAfterEnter);
                }
                drawEnteredName(0);
            } else if (trigger & PAD_CIRCLE) {
                _name[_nameCurPos] = 0;
                _nameCurPos--;
                NameSelPlayCursor(this, "SQ_NAMECANCEL", 1);
                if (_nameCurPos < 0) {
                    _nameCurPos = -1;
                    NameSelGoToPhase(this, kNameSelGiveUp);
                } else {
                    NameSelRestoreCursor(this);
                    NameSelTakeLetter(this);
                    NameSelMoveLetterCursor(this);
                    drawColumnLetters(0);
                    drawRowLetters(0);
                    NameSelGoToStep(this, kTypingAfterErase);
                }
                drawEnteredName(0);
            } else if (trigger & PAD_START) {
                if (_nameCurPos > 0) {
                    NameSelPlayCursorAt(this, "SQ_NAMEON0%d", 1);
                    _name[_nameCurPos] = 0;
                    _nameCurPos--;
                    drawEnteredName(0);
                    NameSelGoToStep(this, kTypingAfterStart);
                }
            }
            break;
        case kTypingAfterMove:
            if (NameSelComMdl(this)->isOpenQueueEmpty() != 0) NameSelGoToStep(this, kTypingInput);
            break;
        case kTypingAfterErase:
            if (NameSelComMdl(this)->isOpenQueueEmpty() != 0) {
                NameSelPlayCursorAt(this, "SQ_NAMESL0%d", 0);
                _letterState[_nameCurPos] = kLetterChoosing;
                drawEnteredName(0);
                NameSelGoToStep(this, kTypingInput);
            }
            break;
        case kTypingAfterEnter:
            if (NameSelComMdl(this)->isOpenQueueEmpty() != 0) {
                if (_nameCurPos >= _nameMojiMax) {
                    _nameCurPos = _nameMojiMax - 1;
                    NameSelGoToPhase(this, kNameSelFinishTyping);
                } else {
                    NameSelPlayCursorAt(this, "SQ_NAMESL0%d", 0);
                    NameSelTakeLetter(this);
                    drawEnteredName(0);
                }
                {
                    for (int i = _nameCurPos + 1; i < _nameMojiMax; i++) _name[i] = 0;
                }
                NameSelGoToStep(this, kTypingInput);
            }
            break;
        case kTypingAfterStart:
            if (NameSelComMdl(this)->isOpenQueueEmpty() != 0) NameSelGoToPhase(this, kNameSelFinishTyping);
            break;
        }
        break;
    case kNameSelFinishTyping:
        switch (_st1) {
        case 0:
            NameSelPlayCursor(this, "SQ_LINESL00", 1);
            NameSelNextStep(this);
            break;
        case 1:
            if (NameSelComMdl(this)->isCloseQueueEmpty() == 1) NameSelGoToPhase(this, kNameSelQuestion);
            break;
        }
        break;
    case kNameSelQuestion:
        switch (_st1) {
        case kQuestionAsk:
            _isQuestion = 1;
            _isAnswer = 0;
            NameSelNextStep(this);
            break;
        case kQuestionWaitAnswer:
            if (_isAnswer == 1) {
                _isQuestion = 0;
                if (_isNameOK == 1) { NameSelNextStep(this); _isMakeName = 1; }
                else { _isMakeName = 0; NameSelGoToStep(this, kQuestionReject); }
            }
            break;
        case kQuestionAccept:
            NameSelCloseCursor(this, "SQ_LINEON00");
            NameSelNextStep(this);
            break;
        case kQuestionAcceptWait:
            if (NameSelComMdl(this)->isCloseQueueEmpty() == 1) NameSelGoToPhase(this, kNameSelShut);
            break;
        case kQuestionReject:
            NameSelRestoreCursor(this);
            _letterState[_nameCurPos] = kLetterChoosing;
            NameSelShowCursorsAgain(this);
            drawColumnLetters(0);
            drawRowLetters(0);
            drawEnteredName(0);
            NameSelNextStep(this);
            break;
        case kQuestionRejectWait:
            if (NameSelComMdl(this)->isCloseQueueEmpty() == 1) NameSelGoToPhase(this, kNameSelTyping);
            break;
        }
        break;
    case kNameSelGiveUp:
        switch (_st1) {
        case 0:
            NameSelCloseCursor(this, "SQ_CLOSE");
            NameSelNextStep(this);
            break;
        case 1:
            if (NameSelComMdl(this)->isCloseQueueEmpty() == 1) NameSelGoToPhase(this, kNameSelShut);
            break;
        }
        break;
    case kNameSelShut:
        switch (_st1) {
        case 0:
            drawRowLetters(1);
            drawColumnLetters(1);
            drawEnteredName(1);
            NameSelClose(this, "j_digifacewin", "SQ_CLOSE");
            NameSelClose(this, "j_namewin01", "SQ_CLOSE");
            NameSelClose(this, "j_namecursor01", "SQ_CLOSE");
            NameSelClose(this, "j_namecursor02", "SQ_CLOSE");
            NameSelClose(this, "j_namecursordown", "SQ_CLOSE");
            NameSelClose(this, "j_namecursorup", "SQ_CLOSE");
            NameSelClose(this, "j_namecursorleft", "SQ_CLOSE");
            NameSelClose(this, "j_namecursorright", "SQ_CLOSE");
            NameSelNextStep(this);
            break;
        case 1:
            if (NameSelComMdl(this)->isCloseQueueEmpty() == 1) _isEnd = 1;
            break;
        }
        break;
    }
    return _isEnd;
}
}
}

/* beNDMWLoadIntf2SelSlot::_mode: the two plain card slots, or a multitap in slot 1 (four
 * multitap ports and slot 2). */
enum SelSlotLayout {
    SLOT_LAYOUT_TWO_SLOTS = 0,
    SLOT_LAYOUT_MULTITAP = 1
};
/* The entries under the cursor in each layout, in the order they are shown. The screen's marks for a card are two models for
 * every player (slot 1, slot 2) and, with a multitap, one for each of its four places; slot 2 then uses the first of the two. */
enum { ENTRY_SLOT_1, ENTRY_SLOT_2, TWO_SLOT_ENTRIES };
enum { ENTRY_1A, ENTRY_1B, ENTRY_1C, ENTRY_1D, ENTRY_BESIDE_MULTITAP, MULTITAP_ENTRIES };
enum { SLOT_MARKS = 2, MULTITAP_MARKS = 5 }; /* how many of these models a player has */
/* The id of a text for the player of this screen: the player in bits 16 to 19, the message below. */
static inline int SlotTextId(beNDMWLoadIntf2SelSlot *self, int token) { return (self->_ramNo << 16) | token; }
static inline beNDMWLoadIntf2ComMdlCtrl *ModelCtrl(beNDMWLoadIntf2SelSlot *self) { return self->_comMdlCtrl; }
static inline beNDMWMcSlotList *McSlots(beNDMWLoadCtrl2CommonIntf *common) { return McUtil(common)->_slot.p; }
static inline beNDMWMcSlot *McSlotAt(beNDMWMcSlotList *slots, int index) { return slots->get(index); }

/* Model-controller slot of a window: each player owns perPlayer consecutive slots. */
static inline int ModelSlot(beNDMWLoadIntf2SelSlot *self, int perPlayer, int index) { return self->_ramNo * perPlayer + index; }

/* Opens a window at the model controller's position. */
static inline void OpenWindow(beNDMWLoadIntf2SelSlot *self, int perPlayer, int index, const char *model, const char *sequence, bool recordOpen) {
    ModelCtrl(self)->startAt(ModelSlot(self, perPlayer, index), model, sequence, ModelCtrl(self)->_pos, recordOpen);
}

/* Shows a card-present mark: opens its window, or replays the open sequence if it is already up. */
static inline void ShowMark(beNDMWLoadIntf2SelSlot *self, int perPlayer, int index, const char *model, const char *sequence) {
    if (ModelCtrl(self)->isRunning(ModelSlot(self, perPlayer, index), model) == 0) {
        ModelCtrl(self)->startAt(ModelSlot(self, perPlayer, index), model, sequence, ModelCtrl(self)->_pos, 0);
    } else {
        ModelCtrl(self)->play(ModelSlot(self, perPlayer, index), model, sequence, 0);
    }
}

static inline void HideMark(beNDMWLoadIntf2SelSlot *self, int perPlayer, int index, const char *model) {
    if (ModelCtrl(self)->isRunning(ModelSlot(self, perPlayer, index), model) == 1) {
        ModelCtrl(self)->close(ModelSlot(self, perPlayer, index), model, "SQ_CLOSE", 0);
    }
}

/* Opens the slot cursor on the selected entry. */
static inline void OpenCursor(beNDMWLoadIntf2SelSlot *self, SlotCursorEntry *entries) {
    ModelCtrl(self)->startAt(self->_ramNo, "j_slotcursor", entries[self->_selPoint].sequence, ModelCtrl(self)->_pos, 1);
}

/* Writes "no memory card" under the slots when the slot under the cursor is empty, or clears that line, and notes which of
 * the two holds in _mcStat (1 with a card). */
static inline void ShowNoCardText(beNDMWLoadIntf2SelSlot *self, beNDMWLoadCtrl2CommonIntf *common, SlotCursorEntry *entries, beNDMWLoadIntf2TextOrder *textOrder) {
    beNDMWMcSlotList *slots = McSlots(common);
    if (McSlotAt(slots, entries[self->_selPoint].mcSlot)->_isConnect != 1) {
        self->_mcStat = 0;
        textOrder->publishIdLines(SlotTextId(self, CARD_MSG_PS2 | CARD_MSG_SLOT_EMPTY), 0);
    } else {
        self->_mcStat = 1;
        textOrder->clearIdLines(SlotTextId(self, CARD_MSG_PS2 | CARD_MSG_SLOT_EMPTY));
    }
}

/* Shows or clears the "no memory card" line as the card under the cursor comes and goes. */
static inline void RefreshNoCardText(beNDMWLoadIntf2SelSlot *self, beNDMWLoadCtrl2CommonIntf *common, SlotCursorEntry *entries) {
    beNDMWLoadIntf2TextOrder *textOrder = self->_textOrder;
    beNDMWMcSlotList *slots;
    if (self->_mcStat == 0) {
        slots = McSlots(common);
        if (McSlotAt(slots, entries[self->_selPoint].mcSlot)->_isConnect == 1) {
            self->_mcStat = 1;
            textOrder->clearIdLines(SlotTextId(self, CARD_MSG_PS2 | CARD_MSG_SLOT_EMPTY));
        }
    } else {
        slots = McSlots(common);
        if (McSlotAt(slots, entries[self->_selPoint].mcSlot)->_isConnect != 1) {
            self->_mcStat = 0;
            textOrder->publishIdLines(SlotTextId(self, CARD_MSG_PS2 | CARD_MSG_SLOT_EMPTY), 0);
        }
    }
}

/* Publishes the name line of the entry under the cursor. */
static inline void ShowTwoSlotName(beNDMWLoadIntf2SelSlot *self, beNDMWLoadIntf2TextOrder *textOrder) {
    switch (self->_selPoint) {
    case ENTRY_SLOT_1:
        textOrder->publishIdLines(SlotTextId(self, CARD_MSG_PS2 | CARD_MSG_SLOT_1), 0);
        break;
    case ENTRY_SLOT_2:
        textOrder->publishIdLines(SlotTextId(self, CARD_MSG_PS2 | CARD_MSG_SLOT_2), 0);
        break;
    }
}

static inline void ShowMultitapName(beNDMWLoadIntf2SelSlot *self, beNDMWLoadIntf2TextOrder *textOrder) {
    switch (self->_selPoint) {
    case ENTRY_1A:
        textOrder->publishIdLines(SlotTextId(self, CARD_MSG_PS2 | CARD_MSG_SLOT_1A), 0);
        break;
    case ENTRY_1B:
        textOrder->publishIdLines(SlotTextId(self, CARD_MSG_PS2 | CARD_MSG_SLOT_1B), 0);
        break;
    case ENTRY_1C:
        textOrder->publishIdLines(SlotTextId(self, CARD_MSG_PS2 | CARD_MSG_SLOT_1C), 0);
        break;
    case ENTRY_1D:
        textOrder->publishIdLines(SlotTextId(self, CARD_MSG_PS2 | CARD_MSG_SLOT_1D), 0);
        break;
    case ENTRY_BESIDE_MULTITAP:
        textOrder->publishIdLines(SlotTextId(self, CARD_MSG_PS2 | CARD_MSG_SLOT_2), 0);
        break;
    }
}

static inline void PlayCursor(beNDMWLoadIntf2SelSlot *self, const char *sequence, bool wait) {
    ModelCtrl(self)->play(self->_ramNo, "j_slotcursor", sequence, wait);
}

/* Shows or hides the mark of an entry's card. Macros: as inline functions what they call stays a call. */
#define SHOW_TWO_SLOT_MARK(entry) \
    switch (entry) { \
    case ENTRY_SLOT_1: \
        ShowMark(this, SLOT_MARKS, 0, "j_slotmark02", "SQ_OPEN01"); \
        break; \
    case ENTRY_SLOT_2: \
        ShowMark(this, SLOT_MARKS, 1, "j_slotmark02", "SQ_OPEN02"); \
        break; \
    }

#define HIDE_TWO_SLOT_MARK(entry) \
    switch (entry) { \
    case ENTRY_SLOT_1: \
        HideMark(this, SLOT_MARKS, 0, "j_slotmark02"); \
        break; \
    case ENTRY_SLOT_2: \
        HideMark(this, SLOT_MARKS, 1, "j_slotmark02"); \
        break; \
    }

#define SHOW_MULTITAP_MARK(entry) \
    switch (entry) { \
    case ENTRY_1A: \
        ShowMark(this, MULTITAP_MARKS, 0, "j_slotmark01", "SQ_OPEN1A"); \
        break; \
    case ENTRY_1B: \
        ShowMark(this, MULTITAP_MARKS, 1, "j_slotmark01", "SQ_OPEN1B"); \
        break; \
    case ENTRY_1C: \
        ShowMark(this, MULTITAP_MARKS, 2, "j_slotmark01", "SQ_OPEN1C"); \
        break; \
    case ENTRY_1D: \
        ShowMark(this, MULTITAP_MARKS, 3, "j_slotmark01", "SQ_OPEN1D"); \
        break; \
    case ENTRY_BESIDE_MULTITAP: \
        ShowMark(this, SLOT_MARKS, 0, "j_slotmark02", "SQ_OPEN02"); \
        break; \
    }

#define HIDE_MULTITAP_MARK(entry) \
    switch (entry) { \
    case ENTRY_1A: \
        HideMark(this, MULTITAP_MARKS, 0, "j_slotmark01"); \
        break; \
    case ENTRY_1B: \
        HideMark(this, MULTITAP_MARKS, 1, "j_slotmark01"); \
        break; \
    case ENTRY_1C: \
        HideMark(this, MULTITAP_MARKS, 2, "j_slotmark01"); \
        break; \
    case ENTRY_1D: \
        HideMark(this, MULTITAP_MARKS, 3, "j_slotmark01"); \
        break; \
    case ENTRY_BESIDE_MULTITAP: \
        HideMark(this, SLOT_MARKS, 0, "j_slotmark02"); \
        break; \
    }

namespace Gap {
namespace Bec {

void beNDMWLoadIntf2SelSlot::reset() {
    _isOpen = 0;
    _isCansel = 0;
    _isEnd = 0;
    _isSelect = 0;
    _isEnd = 0;
    setState(this, 0);
}

/* Only the PS2 screen is built into this executable: the GameCube and Xbox cases set the size of the list here and do nothing
 * in the other functions of this class. */
void beNDMWLoadIntf2SelSlot::init() {
    beNDMWLoadCtrl2CommonIntf *common = _commonIntf;
    reset();
    _selPoint = 0;
    switch (common->_kindHard) {
    case HARDWARE_PS2:
        _selMax = PS2_CARD_SLOTS;
        _kindHard = HARDWARE_PS2;
        break;
    case HARDWARE_GAMECUBE:
        _selMax = GAMECUBE_CARD_SLOTS;
        _kindHard = HARDWARE_GAMECUBE;
        break;
    case HARDWARE_XBOX:
        _selMax = XBOX_CARD_SLOTS;
        _kindHard = HARDWARE_XBOX;
        break;
    }
}

/* The steps of opening, of the choice, and of closing. */
enum { OPEN_WINDOWS, OPEN_CURSOR, OPEN_WAIT };
enum { SELECT_INPUT, SELECT_MOVING, SELECT_CHOSEN };
enum { CLOSE_WINDOWS, CLOSE_WAIT };

/* Opens the choice of a memory card slot, with the cursor on entry `selPoint` or, for -1, where it was: first the windows,
 * laid out for a multitap when one is there, then the cursor, the marks of the slots with a card and the texts. Returns
 * whether all of it is open; to be called each frame until then. */
bool beNDMWLoadIntf2SelSlot::open(int selPoint) {
    if (_st0 != SELSLOT_OPEN) {
        return 0;
    }
    beNDMWLoadCtrl2CommonIntf *common = _commonIntf;
    /* matching construct: the PS2 label beside default; without it the function is 8 bytes short */
    switch (_kindHard) {
    case HARDWARE_PS2:
    default:
        switch (_st1) {
        case OPEN_WINDOWS:
            if (selPoint != -1) {
                _selPoint = selPoint;
            }
            if (!McUtil(common)->_isMtap) {
                OpenWindow(this, 1, 0, "j_slotbase", "SQ_OPENPS01", 1);
                _mode = SLOT_LAYOUT_TWO_SLOTS;
            } else {
                OpenWindow(this, 1, 0, "j_slotbase", "SQ_OPENPS02", 1);
                _mode = SLOT_LAYOUT_MULTITAP;
            }
            OpenWindow(this, 1, 0, "j_memoryiconwin", "SQ_OPEN", 1);
            _isReOpenReq = 0;
            nextStep(this);
            break;
        case OPEN_CURSOR:
            if (ModelCtrl(this)->isOpenQueueEmpty() == 1) {
                if (_mode == SLOT_LAYOUT_TWO_SLOTS) {
                    SlotCursorEntry *entries = g_slotModeSelectSeqs;
                    OpenCursor(this, entries);
                    for (int entry = 0; entry < TWO_SLOT_ENTRIES; entry++) {
                        if (McSlotAt(McSlots(common), entries[entry].mcSlot)->_isConnect == 1) {
                            SHOW_TWO_SLOT_MARK(entry)
                        }
                    }
                    beNDMWLoadIntf2TextOrder *textOrder = _textOrder;
                    textOrder->publishIdLines(SlotTextId(this, CARD_MSG_PS2 | CARD_MSG_SLOT_NAMES), 0);
                    ShowTwoSlotName(this, textOrder);
                    ShowNoCardText(this, common, entries, textOrder);
                    nextStep(this);
                } else {
                    SlotCursorEntry *entries = g_slotMarkSelectSeqs;
                    OpenCursor(this, entries);
                    for (int entry = 0; entry < MULTITAP_ENTRIES; entry++) {
                        if (McSlotAt(McSlots(common), entries[entry].mcSlot)->_isConnect == 1) {
                            SHOW_MULTITAP_MARK(entry)
                        }
                    }
                    beNDMWLoadIntf2TextOrder *textOrder = _textOrder;
                    textOrder->publishIdLines(SlotTextId(this, CARD_MSG_PS2 | CARD_MSG_SLOT_NAMES), 0);
                    ShowMultitapName(this, textOrder);
                    ShowNoCardText(this, common, entries, textOrder);
                    nextStep(this);
                }
            }
            break;
        case OPEN_WAIT:
            if (ModelCtrl(this)->isOpenQueueEmpty() == 1) {
                _isOpen = 1;
                nextState(this);
            }
            break;
        }
        break;
    case HARDWARE_GAMECUBE:
    case HARDWARE_XBOX:
        break;
    }
    return _isOpen;
}
}
}

/* Cross on a slot with a card hands the card to this player and picks the slot. */
static inline void ConfirmSlot(beNDMWLoadIntf2SelSlot *self, beNDMWLoadCtrl2CommonIntf *common, SlotCursorEntry *entries) {
    beNDMWMcSlotList *slots = McSlots(common);
    if (McSlotAt(slots, entries[self->_selPoint].mcSlot)->_isConnect == 1) {
        common->giveCtrlTo(self->_ramNo);
        self->_mcSelPoint = entries[self->_selPoint].mcSlot;
        PlayCursor(self, "SQ_ON", 1);
        setStep(self, SELECT_CHOSEN);
    }
}

static inline void CancelSelection(beNDMWLoadIntf2SelSlot *self) {
    self->_isCansel = 1;
    PlayCursor(self, "SQ_CANCEL", 1);
    setStep(self, SELECT_CHOSEN);
}

static inline void MoveCursorTo(beNDMWLoadIntf2SelSlot *self, int selPoint) {
    if (self->_selPoint != selPoint) {
        self->_selPoint = selPoint;
        PlayCursor(self, "SQ_MOVE", 1);
        nextStep(self);
    }
}

namespace Gap {
namespace Bec {

/* A frame of the choice: follows cards and multitap as they come and go, and with `usePad` moves the cursor, takes a slot or
 * cancels. Returns whether the choice is over: _isSelect with the card in _mcSelPoint, _isCansel, or _isReOpenReq when the
 * screen has to open anew in the other layout. Without `checkDone` it also runs in another state
 * than SELSLOT_SELECT and after a slot was taken; the one caller that does so leaves out the pad as well, so that the marks go
 * on following the cards. */
bool beNDMWLoadIntf2SelSlot::updateSelection(bool usePad, bool checkDone) {
    beNDMWLoadCtrl2CommonIntf *common;
    int trigger;
    bool up;
    int entry;
    if (checkDone == 1) {
        if (_st0 != SELSLOT_SELECT) {
            return 0;
        }
        if (_isSelect == 1) {
            return 1;
        }
    }
    common = _commonIntf;
    trigger = 0;
    up = false;
    bool down;
    down = false;
    bool left = false;
    bool right = false;
    if (usePad == 1) {
        bePadData *pad = _padManager->getPadForPlayer(_ramNo);
        trigger = pad->_trigger;
        int repeat = pad->_repeat;
        int stick = pad->_lTrg | pad->_lRpt;
        /* matching construct: up as the other three directions is 8 bytes short (7 words as if/else) */
        bool upPressed = true;
        if ((stick & STICK_UP) == 0 && ((trigger | repeat) & PAD_UP) == 0)
            upPressed = false;
        up = upPressed;
        down = (stick & STICK_DOWN) != 0 || ((trigger | repeat) & PAD_DOWN) != 0;
        left = (stick & STICK_LEFT) != 0 || ((trigger | repeat) & PAD_LEFT) != 0;
        right = (stick & STICK_RIGHT) != 0 || ((trigger | repeat) & PAD_RIGHT) != 0;
    }
    SlotCursorEntry *entries;
    SlotCursorEntry *cursor;
    switch (_kindHard) {
    default: {
        if (_mode == SLOT_LAYOUT_TWO_SLOTS) {
            entries = g_slotModeSelectSeqs;
            for (entry = 0, cursor = entries; entry < TWO_SLOT_ENTRIES; entry++, cursor++) {
                if (McSlotAt(McSlots(common), cursor->mcSlot)->_isConnect == 1) {
                    SHOW_TWO_SLOT_MARK(entry)
                } else {
                    HIDE_TWO_SLOT_MARK(entry)
                }
            }
            RefreshNoCardText(this, common, entries);
            /* a multitap was plugged in: reopen the screen in the multitap layout */
            if (McUtil(common)->_isMtap == 1) {
                _isReOpenReq = 1;
                _isSelect = 1;
                nextState(this);
                break;
            }
        } else {
            entries = g_slotMarkSelectSeqs;
            for (entry = 0, cursor = entries; entry < MULTITAP_ENTRIES; entry++, cursor++) {
                if (McSlotAt(McSlots(common), cursor->mcSlot)->_isConnect == 1) {
                    SHOW_MULTITAP_MARK(entry)
                } else {
                    HIDE_MULTITAP_MARK(entry)
                }
            }
            /* the multitap was pulled out: reopen the screen in the two-slot layout */
            if (!McUtil(common)->_isMtap) {
                _isReOpenReq = 1;
                _isSelect = 1;
                nextState(this);
                break;
            }
            RefreshNoCardText(this, common, entries);
        }
        switch (_st1) {
        case SELECT_INPUT:
            if (_mode == SLOT_LAYOUT_TWO_SLOTS) {
                if (up) {
                    MoveCursorTo(this, ENTRY_SLOT_1);
                } else if (down) {
                    MoveCursorTo(this, ENTRY_SLOT_2);
                } else if (trigger & PAD_CROSS) {
                    ConfirmSlot(this, common, entries);
                } else if (trigger & PAD_CIRCLE) {
                    CancelSelection(this);
                }
            } else if (trigger & PAD_CROSS) {
                ConfirmSlot(this, common, entries);
            } else if (trigger & PAD_CIRCLE) {
                CancelSelection(this);
            } else if (up) {
                MoveCursorTo(this, 0);
            } else if (down) {
                /* down jumps to slot 2, the last entry */
                MoveCursorTo(this, _selMax - 1);
            } else if (_selPoint != _selMax - 1) {
                /* left/right move along the multitap ports, never onto slot 2 */
                if (right) {
                    _selPoint++;
                    if (_selPoint >= _selMax - 1) {
                        _selPoint = _selMax - 2;
                    } else {
                        PlayCursor(this, "SQ_MOVE", 1);
                        nextStep(this);
                    }
                } else if (left) {
                    _selPoint--;
                    if (_selPoint < 0) {
                        _selPoint = 0;
                    } else {
                        PlayCursor(this, "SQ_MOVE", 1);
                        nextStep(this);
                    }
                }
            }
            break;
        case SELECT_MOVING:
            if (ModelCtrl(this)->isOpenQueueEmpty() == 1) {
                PlayCursor(this, entries[_selPoint].sequence, 0);
                beNDMWLoadIntf2TextOrder *textOrder = _textOrder;
                if (_mode == SLOT_LAYOUT_TWO_SLOTS) {
                    ShowTwoSlotName(this, textOrder);
                } else {
                    ShowMultitapName(this, textOrder);
                }
                RefreshNoCardText(this, common, entries);
                setStep(this, SELECT_INPUT);
            }
            break;
        case SELECT_CHOSEN:
            if (ModelCtrl(this)->isOpenQueueEmpty() == 1) {
                PlayCursor(this, entries[_selPoint].sequence, 0);
                _isSelect = 1;
                nextState(this);
            }
            break;
        }
        break;
    }
    case HARDWARE_GAMECUBE:
    case HARDWARE_XBOX:
        break;
    }
    return _isSelect;
}

void beNDMWLoadIntf2SelSlot::publishCursor() {
    SlotCursorEntry *entries;
    setState(this, SELSLOT_SELECT);
    _isSelect = 0;
    switch (_kindHard) {
    default: {
        if (_mode == SLOT_LAYOUT_TWO_SLOTS) entries = g_slotModeSelectSeqs;
        else entries = g_slotMarkSelectSeqs;
        break;
    }
    case HARDWARE_GAMECUBE:
    case HARDWARE_XBOX:
        break;  /* A bug of the original: entries stays unset for the other consoles' slots. */
    }
    PlayCursor(this, entries[_selPoint].sequence, 0);
}
}
}

static inline void CloseSlotWindows(beNDMWLoadIntf2SelSlot *self) {
    ModelCtrl(self)->close(self->_ramNo, "j_slotbase", "SQ_CLOSE", 1);
    ModelCtrl(self)->close(self->_ramNo, "j_slotcursor", "SQ_CLOSE", 1);
    ModelCtrl(self)->close(self->_ramNo, "j_memoryiconwin", "SQ_CLOSE", 1);
    beNDMWLoadIntf2TextOrder *textOrder = self->_textOrder;
    textOrder->clearIdLines(SlotTextId(self, CARD_MSG_PS2 | CARD_MSG_SLOT_NAMES));
    textOrder->clearIdLines(SlotTextId(self, CARD_MSG_PS2 | CARD_MSG_SLOT_1));
    textOrder->clearIdLines(SlotTextId(self, CARD_MSG_PS2 | CARD_MSG_SLOT_EMPTY));
}

namespace Gap {
namespace Bec {

/* Closes the windows, the cursor and all marks; returns whether all of it is gone. */
bool beNDMWLoadIntf2SelSlot::close() {
    if (_st0 != SELSLOT_CLOSE) return 0;
    if (_isEnd == 1) return 1;
    switch (_kindHard) {
    case HARDWARE_PS2:
    default:
        switch (_st1) {
        case CLOSE_WINDOWS:
            if (_mode == SLOT_LAYOUT_TWO_SLOTS) {
                CloseSlotWindows(this);
                for (int entry = 0; entry < TWO_SLOT_ENTRIES; entry++) {
                    HIDE_TWO_SLOT_MARK(entry)
                }
            } else {
                CloseSlotWindows(this);
                for (int entry = 0; entry < MULTITAP_ENTRIES; entry++) {
                    HIDE_MULTITAP_MARK(entry)
                }
            }
            nextStep(this);
            break;
        case CLOSE_WAIT:
            if (ModelCtrl(this)->isCloseQueueEmpty() == 1) {
                _isEnd = 1;
                nextStep(this);
            }
            break;
        }
        break;
    case HARDWARE_GAMECUBE:
    case HARDWARE_XBOX:
        break;
    }
    return _isEnd;
}

/* Shows the mark of every slot with a card, except of the entry `lostEntry` (-1 for none). A bug of the original: the callers
 * pass the card's number, _mcSelPoint, and with a multitap that is not the entry's: another slot's mark goes out. */
void beNDMWLoadIntf2SelSlot::refreshSlotMarks(int lostEntry) {
    beNDMWLoadCtrl2CommonIntf *common = _commonIntf;
    SlotCursorEntry *entries;
    switch (_kindHard) {
    default: {
        if (_mode == SLOT_LAYOUT_TWO_SLOTS) {
            entries = g_slotModeSelectSeqs;
            for (int entry = 0; entry < TWO_SLOT_ENTRIES; entry++) {
                bool connected = McSlotAt(McSlots(common), entries[entry].mcSlot)->_isConnect;
                if (lostEntry == entry) connected = 0;
                if (connected == 1) {
                    SHOW_TWO_SLOT_MARK(entry)
                } else {
                    HIDE_TWO_SLOT_MARK(entry)
                }
            }
            RefreshNoCardText(this, common, entries);
        } else {
            entries = g_slotMarkSelectSeqs;
            for (int entry = 0; entry < MULTITAP_ENTRIES; entry++) {
                bool connected = McSlotAt(McSlots(common), entries[entry].mcSlot)->_isConnect;
                if (lostEntry == entry) connected = 0;
                if (connected == 1) {
                    SHOW_MULTITAP_MARK(entry)
                } else {
                    HIDE_MULTITAP_MARK(entry)
                }
            }
            RefreshNoCardText(this, common, entries);
        }
        break;
    }
    case HARDWARE_GAMECUBE:
    case HARDWARE_XBOX:
        break;
    }
}
}
}



namespace Gap {
namespace Bec {

/* Asks the MODELCTRL receivers named (infoName, ramNo) to "GENERATE", then sends them `openSQ`. When
 * `recordOpen` is 1 the request (ram number and the pooled names) is also queued on the open list,
 * which poll empties once the model has left that sequence. */
void beNDMWLoadIntf2ComMdlCtrl::start(int ramNo, const char *infoName, const char *openSQ, bool recordOpen) {

    _messenger->sendNamed("MODELCTRL", infoName, ramNo, "GENERATE");
    _messenger->sendNamed("MODELCTRL", infoName, ramNo, openSQ);
    if (recordOpen == 1) {
        igSmartPointer<beLoadIntf2ComMdlData> created = beLoadIntf2ComMdlData::_instantiateRefFromPool(userPool(this));
        created->_ramNo = ramNo;
        created->setInfoName(infoName);
        created->setOpenSQ(openSQ);
        _openDataList->append(created);
    }
}

/* Start, with the model generated at `position`. */
void beNDMWLoadIntf2ComMdlCtrl::startAt(int ramNo, const char *infoName, const char *openSQ, igVec3f position, bool recordOpen) {

    _messenger->selectReceivers("MODELCTRL", infoName, ramNo);
    _messenger->appendVec3(igVec3f(position));
    _messenger->dispatchSelected("GENERATE");
    _messenger->sendNamed("MODELCTRL", infoName, ramNo, openSQ);
    if (recordOpen == 1) {
        igSmartPointer<beLoadIntf2ComMdlData> created = beLoadIntf2ComMdlData::_instantiateRefFromPool(userPool(this));
        created->_ramNo = ramNo;
        created->setInfoName(infoName);
        created->setOpenSQ(openSQ);
        _openDataList->append(created);
    }
}

/* Sends `openSQ` to the model (infoName, ramNo); with `recordOpen` the request is queued on
 * the open list like an opening sequence. */
void beNDMWLoadIntf2ComMdlCtrl::play(int ramNo, const char *infoName, const char *openSQ, bool recordOpen) {

    _messenger->sendNamed("MODELCTRL", infoName, ramNo, openSQ);
    if (recordOpen == 1) {
        igSmartPointer<beLoadIntf2ComMdlData> created = beLoadIntf2ComMdlData::_instantiateRefFromPool(userPool(this));
        created->_ramNo = ramNo;
        created->setInfoName(infoName);
        created->setOpenSQ(openSQ);
        _openDataList->append(created);
    }
}

/* Whether the model (infoName, ramNo) is playing the sequence `sqName` (the ISSEQNAME query). */
bool beNDMWLoadIntf2ComMdlCtrl::isSequence(int ramNo, const char *infoName, const char *sqName) {
    _messenger->selectReceivers("MODELCTRL", infoName, ramNo);
    _messenger->appendString(sqName);
    _messenger->dispatchSelected("ISSEQNAME");
    return _messenger->getBool(0);
}

/* True once no queued opening sequence is left: every model has left its own. */
bool beNDMWLoadIntf2ComMdlCtrl::isOpenQueueEmpty() {
    return _openDataList.p->_count <= 0;
}

/* Sends `openSequence` (the closing sequence) to the model (infoName, ramNo); with `trackClose` 1
 * the request is queued on the close list, which Poll empties once the model stops running. */
void beNDMWLoadIntf2ComMdlCtrl::close(int ramNo, const char *infoName, const char *openSequence, bool trackClose) {

    _messenger->sendNamed("MODELCTRL", infoName, ramNo, openSequence);
    if (trackClose == 1) {
        igSmartPointer<beLoadIntf2ComMdlData> created = beLoadIntf2ComMdlData::_instantiateRefFromPool(userPool(this));
        created->_ramNo = ramNo;
        created->setInfoName(infoName);
        created->setOpenSQ(openSequence);
        _closeDataList->append(created);
    }
}

/* Whether the model (name, slot) is still running (the ISRUN query). */
bool beNDMWLoadIntf2ComMdlCtrl::isRunning(int slot, const char *name) {
    _messenger->sendNamed("MODELCTRL", name, slot, "ISRUN");
    return _messenger->getBool(0);
}

/* True once every queued closing model has stopped. */
bool beNDMWLoadIntf2ComMdlCtrl::isCloseQueueEmpty() {
    return _closeDataList.p->_count <= 0;
}

/* Retires queued requests from the newest back: open requests whose model has left its
 * opening sequence, then close requests whose model has stopped; each pass stops at the first request
 * still pending. */
void beNDMWLoadIntf2ComMdlCtrl::poll() {

    int openCount = _openDataList.p->_count;
    if (openCount > 0) {
        for (int openIndex = openCount - 1; openIndex >= 0; openIndex--) {
            beLoadIntf2ComMdlData *opening = _openDataList->get(openIndex);
            if (isSequence(opening->_ramNo, opening->_infoName, opening->_openSQ) == 1) break;
            _openDataList->remove(openIndex);
        }
    }
    int closeCount = _closeDataList.p->_count;
    if (closeCount > 0) {
        for (int closeIndex = closeCount - 1; closeIndex >= 0; closeIndex--) {
            beLoadIntf2ComMdlData *closing = _closeDataList->get(closeIndex);
            if (isRunning(closing->_ramNo, closing->_infoName) == 1) break;
            _closeDataList->remove(closeIndex);
        }
    }
}

/* Looks the pad manager up through the insight on first use and keeps a reference to it. */
void beNDMWLoadIntf2::prepare() {
    if (_padManager == 0) {
        _padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
    }
}
}
}

namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadIntf2::getInfoMeta()
{
    return beNDMWLoadIntf2Info::getClassMeta();
}

/* Registers the info record as a receiver of LOADINTF2_ALL and of LOADINTF2 for its ram number. */
void beNDMWLoadIntf2::onAddRam(beBaseInfoRam *ram) {
    _messenger->registerReceiverFromInfo(ram, "LOADINTF2_ALL");
    _messenger->registerReceiver(ram, "LOADINTF2", 0, ram->_ramNo);
}

/* Answers the messages sent to one player's load interface (`ram`, whose _ramNo is the player):
 * GENERATE builds its controller family under the info record's child list (control data, the
 * shared common interface fetched from LOADCTRL2, character maker, model control, text order,
 * slot, name, message, status, data and difficulty selectors). ISENTRY, ISRDY, ONCTRL and OFFCTRL
 * read or set the control data, SETDIFFICULTMAX keeps the highest difficulty in this object, and
 * SETSELECT_DATA removes a player whose save data is not ready from the game. */
bool beNDMWLoadIntf2::onMessage(beBaseInfoRam *ram, beMessengerWork *message) {

    unsigned int command = _messenger->resolveEnumValue(getMessageMetaEnum(), message->_message);
    if (command == GENERATE) {
        if (ram->_dataList == 0) {
            igSmartPointer<beBaseInfoDataList> list = beBaseInfoDataList::_instantiateRefFromPool(userPool(this));
            ram->_dataList = list;
            _system_ = (beSystem *)_insight->getManagerByType(beSystem::getClassMeta());
            {
                igSmartPointer<beNDMWLoadIntf2CtrlData> ctrl = beNDMWLoadIntf2CtrlData::_instantiateRefFromPool(userPool(this));
                ram->_dataList->append(ctrl);
                ctrl->_isRun = 1;
                /* Player 1 starts entered. matching construct: `_isEntry = ram->_ramNo == 0` alone is 32 bytes short. */
                if (ram->_ramNo == 0) {
                    ctrl->_isRdy = 0;
                    ctrl->_isEntry = 1;
                    ctrl->_isCtrl = 1;
                } else {
                    ctrl->_isRdy = 0;
                    ctrl->_isEntry = 0;
                    ctrl->_isCtrl = 1;
                }
            }
            _messenger->sendNamed("LOADCTRL2", 0, 0, "GETCOMMON");
            ram->_dataList->append((beBaseInfoData *)_messenger->getObject(0));
            {
                igSmartPointer<beNDMWLoadIntf2MakeChr> maker = beNDMWLoadIntf2MakeChr::_instantiateRefFromPool(userPool(this));
                ram->_dataList->append(maker);
            }
            {
                igSmartPointer<beNDMWLoadIntf2ComMdlCtrl> models = beNDMWLoadIntf2ComMdlCtrl::_instantiateRefFromPool(userPool(this));
                ram->_dataList->append(models);
                models->_messenger = _messenger;
                beNDMWLoadIntf2ComMdlCtrl *modelCtrl = models;
                modelCtrl->_pos.set(g_interfaceKindPositions[ram->_ramNo][0], g_interfaceKindPositions[ram->_ramNo][1], g_interfaceKindPositions[ram->_ramNo][2]);
            }
            {
                igSmartPointer<beNDMWLoadIntf2TextOrder> text = beNDMWLoadIntf2TextOrder::_instantiateRefFromPool(userPool(this));
                text->_messenger = _messenger;
                text->_lua = (beLua *)_insight->getManagerByType(beLua::getClassMeta());
                ram->_dataList->append(text);
            }
            {
                igSmartPointer<beNDMWLoadIntf2SelSlot> slots = beNDMWLoadIntf2SelSlot::_instantiateRefFromPool(userPool(this));
                slots->_ramNo = ram->_ramNo;
                slots->_messenger = _messenger;
                bePadManager *padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
                slots->_padManager = padManager;
                beNDMWLoadIntf2ComMdlCtrl *comMdlCtrl = (beNDMWLoadIntf2ComMdlCtrl *)ram->getData("COMMDLCTRL");
                slots->_comMdlCtrl = comMdlCtrl;
                beNDMWLoadIntf2TextOrder *textOrder = (beNDMWLoadIntf2TextOrder *)ram->getData("TEXTORDER");
                slots->_textOrder = textOrder;
                beNDMWLoadCtrl2CommonIntf *commonIntf = (beNDMWLoadCtrl2CommonIntf *)ram->getData("COMMONINTF");
                slots->_commonIntf = commonIntf;
                ram->_dataList->append(slots);
            }
            {
                igSmartPointer<beNDMWLoadIntf2NameSel> names = beNDMWLoadIntf2NameSel::_instantiateRefFromPool(userPool(this));
                names->_ramNo = ram->_ramNo;
                names->_messenger = _messenger;
                bePadManager *padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
                names->_padManager = padManager;
                beNDMWLoadIntf2ComMdlCtrl *comMdlCtrl = (beNDMWLoadIntf2ComMdlCtrl *)ram->getData("COMMDLCTRL");
                beNDMWLoadIntf2TextOrder *textOrder = (beNDMWLoadIntf2TextOrder *)ram->getData("TEXTORDER");
                names->_comMdlCtrl = comMdlCtrl;
                names->_textOrder = textOrder;
                ram->_dataList->append(names);
            }
            {
                igSmartPointer<beNDMWLoadIntf2MesWin> window = beNDMWLoadIntf2MesWin::_instantiateRefFromPool(userPool(this));
                window->_ramNo = ram->_ramNo;
                window->_messenger = _messenger;
                bePadManager *padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
                window->_padManager = padManager;
                ram->_dataList->append(window);
                beNDMWLoadIntf2TextOrder *textOrder = (beNDMWLoadIntf2TextOrder *)ram->getData("TEXTORDER");
                window->_textOrder = textOrder;
            }
            {
                igSmartPointer<beNDMWLoadIntf2DegiStateCtrl> status = beNDMWLoadIntf2DegiStateCtrl::_instantiateRefFromPool(userPool(this));
                {
                    igSmartPointer<beNDMWLoadIntf2DegiState> upper = beNDMWLoadIntf2DegiState::_instantiateRefFromPool(userPool(this));
                    beNDMWLoadCtrl2CommonIntf *commonIntf = (beNDMWLoadCtrl2CommonIntf *)ram->getData("COMMONINTF");
                    beNDMWLoadIntf2TextOrder *textOrder = (beNDMWLoadIntf2TextOrder *)ram->getData("TEXTORDER");
                    upper.p->init(ram->_ramNo, commonIntf, textOrder, (beNDMWLoadIntf2ComMdlCtrl *)ram->getData("COMMDLCTRL"), _messenger, 0);
                    status->_statDataList->append(upper);
                }
                {
                    igSmartPointer<beNDMWLoadIntf2DegiState> lower = beNDMWLoadIntf2DegiState::_instantiateRefFromPool(userPool(this));
                    beNDMWLoadCtrl2CommonIntf *commonIntf = (beNDMWLoadCtrl2CommonIntf *)ram->getData("COMMONINTF");
                    beNDMWLoadIntf2TextOrder *textOrder = (beNDMWLoadIntf2TextOrder *)ram->getData("TEXTORDER");
                    lower.p->init(ram->_ramNo, commonIntf, textOrder, (beNDMWLoadIntf2ComMdlCtrl *)ram->getData("COMMDLCTRL"), _messenger, 1);
                    status->_statDataList->append(lower);
                }
                ram->_dataList->append(status);
            }
            {
                igSmartPointer<beNDMWLoadIntf2DataSelIntf> dataSel = beNDMWLoadIntf2DataSelIntf::_instantiateRefFromPool(userPool(this));
                bePadManager *padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
                dataSel->_padManager = padManager;
                beNDMWLoadIntf2ComMdlCtrl *comMdlCtrl = (beNDMWLoadIntf2ComMdlCtrl *)ram->getData("COMMDLCTRL");
                dataSel->_comMdlCtrl = comMdlCtrl;
                beNDMWLoadIntf2TextOrder *textOrder = (beNDMWLoadIntf2TextOrder *)ram->getData("TEXTORDER");
                dataSel->_textOrder = textOrder;
                beNDMWLoadCtrl2CommonIntf *commonIntf = (beNDMWLoadCtrl2CommonIntf *)ram->getData("COMMONINTF");
                dataSel->_commonIntf = commonIntf;
                beNDMWLoadIntf2MesWin *mesWin = (beNDMWLoadIntf2MesWin *)ram->getData("MESWIN");
                dataSel->_mesWin = mesWin;
                beNDMWLoadIntf2DegiStateCtrl *statDisp = (beNDMWLoadIntf2DegiStateCtrl *)ram->getData("DEGISTATECTRL");
                dataSel->_statDisp = statDisp;
                ram->_dataList->append(dataSel);
            }
            {
                igSmartPointer<beNDMWLoadIntf2Diffselect> difficulty = beNDMWLoadIntf2Diffselect::_instantiateRefFromPool(userPool(this));
                bePadManager *padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
                difficulty->_padManager = padManager;
                beNDMWLoadIntf2ComMdlCtrl *comMdlCtrl = (beNDMWLoadIntf2ComMdlCtrl *)ram->getData("COMMDLCTRL");
                difficulty->_comMdlCtrl = comMdlCtrl;
                beNDMWLoadIntf2TextOrder *textOrder = (beNDMWLoadIntf2TextOrder *)ram->getData("TEXTORDER");
                difficulty->_textOrder = textOrder;
                beNDMWLoadCtrl2CommonIntf *commonIntf = (beNDMWLoadCtrl2CommonIntf *)ram->getData("COMMONINTF");
                difficulty->_commonIntf = commonIntf;
                beNDMWLoadIntf2MesWin *mesWin = (beNDMWLoadIntf2MesWin *)ram->getData("MESWIN");
                difficulty->_mesWin = mesWin;
                ram->_dataList->append(difficulty);
            }
        }
        return 1;
    }
    if (ram->_dataList == 0) return 1;
    beNDMWLoadIntf2CtrlData *control = (beNDMWLoadIntf2CtrlData *)ram->getData("CTRL");
    ram->getData("MAKECHR"); /* looked up, not used */
    switch (command) {
    case ISENTRY:
        if (_messenger->getIntCount() == 0) {
            _messenger->appendInt(0);
        }
        if (control->_isEntry == 1) {
            _messenger->setInt(0, _messenger->getInt(0) + 1);
        }
        return 1;
    case ISRDY:
        if (_messenger->getIntCount() == 0) {
            _messenger->appendInt(0);
        }
        if (control->_isRdy == 1) {
            _messenger->setInt(0, _messenger->getInt(0) + 1);
        }
        return 1;
    case ONCTRL:
        control->_isCtrl = 1;
        return 1;
    case OFFCTRL:
        control->_isCtrl = 0;
        return 1;
    case SETSELECT_DATA: {
        beNDMWLoadCtrl2CommonIntf *common = (beNDMWLoadCtrl2CommonIntf *)ram->getData("COMMONINTF");
        if (common->_flagWork->get(ram->_ramNo)->_isRdy != 1) {
            _messenger->selectGroup("GAMERAM");
            _messenger->appendInt(ram->_ramNo);
            _messenger->dispatchSelected("GAMEREMOVE");
        }
        return 1;
    }
    case SETDIFFICULTMAX:
        if (_messenger->getIntCount() == 0) {
            _messenger->appendInt(0);
        }
        _difficultMax = _messenger->getInt(0);
        return 1;
    default:
        return 0;
    }
}
}
}

