#include "dw4/support/reflected.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2.h"
#include "dw4/game/ndmw/beNDMWLoadSavePlWork.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/game/be.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/beDataBase.h"
#include "dw4/game/beFont.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include <stdio.h>
#include <string.h>








/* One row of the name-entry letter grid (row = tate, column = yoko): letterCount full-width UTF-16
 * letters. Rows 0-3 are lower case, upper case, digits and symbols, 4-23 hiragana and katakana,
 * 24-27 the Latin rows again and 28-29 accented letters. */
struct NameEntryLetterRow { int letterCount; unsigned short letters[32]; };

/* One entry of the slot screen: the slot-cursor sequence that points at it (SQ_SELECT..) and its
 * index in beNDMWMcUtilCtrl::_slot. g_slotMarkSelectSeqs lists the multitap layout (ports 1A-1D,
 * then slot 2), g_slotModeSelectSeqs the two-slot layout. */
struct SlotCursorEntry { const char *sequence; int mcSlot; };

extern "C" {
const char *g_saveAreaWindowNames[4] = { "j_saveareawin01", "j_saveareawin02", "j_saveareawin03", "j_saveareawin04" };
const char *g_saveAreaLineSelectSeqs[4] = { "SQ_LINESL00", "SQ_LINESL01", "SQ_LINESL02", "SQ_LINESL03" };
const char *g_saveAreaLineOnSeqs[4] = { "SQ_LINEON00", "SQ_LINEON01", "SQ_LINEON02", "SQ_LINEON03" };
NameEntryLetterRow g_nameEntryLetterRows[30] = {
    {26, {0xFF41, 0xFF42, 0xFF43, 0xFF44, 0xFF45, 0xFF46, 0xFF47, 0xFF48, 0xFF49, 0xFF4A, 0xFF4B, 0xFF4C, 0xFF4D, 0xFF4E, 0xFF4F, 0xFF50, 0xFF51, 0xFF52, 0xFF53, 0xFF54, 0xFF55, 0xFF56, 0xFF57, 0xFF58, 0xFF59, 0xFF5A}},
    {26, {0xFF21, 0xFF22, 0xFF23, 0xFF24, 0xFF25, 0xFF26, 0xFF27, 0xFF28, 0xFF29, 0xFF2A, 0xFF2B, 0xFF2C, 0xFF2D, 0xFF2E, 0xFF2F, 0xFF30, 0xFF31, 0xFF32, 0xFF33, 0xFF34, 0xFF35, 0xFF36, 0xFF37, 0xFF38, 0xFF39, 0xFF3A}},
    {10, {0xFF10, 0xFF11, 0xFF12, 0xFF13, 0xFF14, 0xFF15, 0xFF16, 0xFF17, 0xFF18, 0xFF19}},
    {7, {0xFF06, 0xFF01, 0xFF1F, 0xFF5E, 0x30FC, 0x30FB, 0xFF1A}},
    {10, {0x3042, 0x3044, 0x3046, 0x3048, 0x304A, 0x3041, 0x3043, 0x3045, 0x3047, 0x3049}},
    {10, {0x304B, 0x304D, 0x304F, 0x3051, 0x3053, 0x304C, 0x304E, 0x3050, 0x3052, 0x3054}},
    {10, {0x3055, 0x3057, 0x3059, 0x305B, 0x305D, 0x3056, 0x3058, 0x305A, 0x305C, 0x305E}},
    {12, {0x305F, 0x3061, 0x3064, 0x3066, 0x3068, 0x3063, 0x3060, 0x3062, 0x3065, 0x3067, 0x3069, 0x3063}},
    {5, {0x306A, 0x306B, 0x306C, 0x306D, 0x306E}},
    {15, {0x306F, 0x3072, 0x3075, 0x3078, 0x307B, 0x3070, 0x3073, 0x3076, 0x3079, 0x307C, 0x3071, 0x3074, 0x3077, 0x307A, 0x307D}},
    {5, {0x307E, 0x307F, 0x3080, 0x3081, 0x3082}},
    {6, {0x3084, 0x3086, 0x3088, 0x3083, 0x3085, 0x3087}},
    {5, {0x3089, 0x308A, 0x308B, 0x308C, 0x308D}},
    {5, {0x308F, 0x3092, 0x3093, 0x3000, 0x3000}},
    {10, {0x30A2, 0x30A4, 0x30A6, 0x30A8, 0x30AA, 0x30A1, 0x30A3, 0x30A5, 0x30A7, 0x30A9}},
    {10, {0x30AB, 0x30AD, 0x30AF, 0x30B1, 0x30B3, 0x30AC, 0x30AE, 0x30B0, 0x30B2, 0x30B4}},
    {10, {0x30B5, 0x30B7, 0x30B9, 0x30BB, 0x30BD, 0x30B6, 0x30B8, 0x30BA, 0x30BC, 0x30BE}},
    {12, {0x30BF, 0x30C1, 0x30C4, 0x30C6, 0x30C8, 0x30C3, 0x30C0, 0x30C2, 0x30C5, 0x30C7, 0x30C9, 0x30C3}},
    {5, {0x30CA, 0x30CB, 0x30CC, 0x30CD, 0x30CE}},
    {15, {0x30CF, 0x30D2, 0x30D5, 0x30D8, 0x30DB, 0x30D0, 0x30D3, 0x30D6, 0x30D9, 0x30DC, 0x30D1, 0x30D4, 0x30D7, 0x30DA, 0x30DD}},
    {5, {0x30DE, 0x30DF, 0x30E0, 0x30E1, 0x30E2}},
    {6, {0x30E4, 0x30E6, 0x30E8, 0x30E3, 0x30E5, 0x30E7}},
    {5, {0x30E9, 0x30EA, 0x30EB, 0x30EC, 0x30ED}},
    {5, {0x30EF, 0x30F2, 0x30F3, 0x3000, 0x3000}},
    {26, {0xFF41, 0xFF42, 0xFF43, 0xFF44, 0xFF45, 0xFF46, 0xFF47, 0xFF48, 0xFF49, 0xFF4A, 0xFF4B, 0xFF4C, 0xFF4D, 0xFF4E, 0xFF4F, 0xFF50, 0xFF51, 0xFF52, 0xFF53, 0xFF54, 0xFF55, 0xFF56, 0xFF57, 0xFF58, 0xFF59, 0xFF5A}},
    {26, {0xFF21, 0xFF22, 0xFF23, 0xFF24, 0xFF25, 0xFF26, 0xFF27, 0xFF28, 0xFF29, 0xFF2A, 0xFF2B, 0xFF2C, 0xFF2D, 0xFF2E, 0xFF2F, 0xFF30, 0xFF31, 0xFF32, 0xFF33, 0xFF34, 0xFF35, 0xFF36, 0xFF37, 0xFF38, 0xFF39, 0xFF3A}},
    {10, {0xFF10, 0xFF11, 0xFF12, 0xFF13, 0xFF14, 0xFF15, 0xFF16, 0xFF17, 0xFF18, 0xFF19}},
    {7, {0xFF06, 0xFF01, 0xFF1F, 0xFF5E, 0x30FC, 0x30FB, 0xFF1A}},
    {28, {0x00A1, 0x00A3, 0x00A7, 0x00B5, 0x00BF, 0x00C3, 0x00C4, 0x00C5, 0x00C6, 0x00C7, 0x00D1, 0x00D5, 0x00D6, 0x00D8, 0x00DC, 0x00DF, 0x00E0, 0x00E2, 0x00E3, 0x00E4, 0x00E7, 0x00E8, 0x00E9, 0x00EA, 0x00EB, 0x00EC, 0x00EE, 0x00EF}},
    {28, {0x00F1, 0x00F2, 0x00F4, 0x00F5, 0x00F6, 0x00F9, 0x00FB, 0x00FC, 0x00E1, 0x00ED, 0x00F3, 0x00FA, 0x00C2, 0x00CA, 0x00D4, 0x00CD, 0x00CF, 0x00C1, 0x00C9, 0x00CD, 0x00D3, 0x00DA, 0x00C0, 0x00C8, 0x00CC, 0x00D2, 0x00D9, 0x00B0}}
};
SlotCursorEntry g_slotMarkSelectSeqs[5] = { {"SQ_SELECT1A", 0}, {"SQ_SELECT1B", 2}, {"SQ_SELECT1C", 3}, {"SQ_SELECT1D", 4}, {"SQ_SELECT02", 1} };
SlotCursorEntry g_slotModeSelectSeqs[2] = { {"SQ_SELECT01", 0}, {"SQ_SELECT02", 1} };
float g_interfaceKindPositions[4][3] = {
    {-315.0f, 240.0f, 0.0f},
    {-5.0f, 240.0f, 0.0f},
    {-315.0f, 20.0f, 0.0f},
    {-5.0f, 20.0f, 0.0f}
};
const char *g_starterSelectModelNames[4] = { "h_agumon", "h_vmon", "h_girumon", "h_dorumon" };
const char *g_starterPlayerModelNames[4] = { "p_agumon", "p_vmon", "p_girumon", "p_dorumon" };
}
typedef struct ObjectRefTarget { int word0; int references; } ObjectRefTarget;

/* The request a beNDMWLoadIntf2DegiState is carrying out (_st0). */
enum DegiStateRequest {
    DEGI_STATE_IDLE = 0,
    DEGI_STATE_OPEN = 1,
    DEGI_STATE_CLOSE = 2,
    DEGI_STATE_CHANGE = 3
};

static inline void EnterDegiState(beNDMWLoadIntf2DegiState *self, int request) {
    self->_st0 = request;
    self->_st3 = 0;
    self->_st2 = 0;
    self->_st1 = 0;
}

static inline void NextDegiStep(beNDMWLoadIntf2DegiState *self) {
    self->_st1 = self->_st1 + 1;
    self->_st3 = 0;
    self->_st2 = 0;
}

/* The Digimon record the state shows: kind 0 is save area _dataNo of the player's memory-card
 * slot, any other kind the player's in-game record. */
static inline beNDMWDegiData *ShownDegiData(beNDMWLoadIntf2DegiState *self, beNDMWLoadCtrl2CommonIntf *common) {
    if (self->_kind == 0) {
        beNDMWLoadSavePlWork *work = ((beNDMWLoadSavePlWork **)common->_flagWork.p->_data)[self->_plNo];
        beNDMWLoadSlotPlayer *slot = work->_haveSaveData;
        return ((beNDMWDegiData **)slot->_saveDataList->_data)[self->_dataNo];
    }
    return ((beNDMWDegiData **)common->_gameUseData.p->_data)[self->_plNo];
}

/* Stores in *index the row of g_playerModelRow whose model is the record's kind; leaves *index
 * alone when no row is. */
static inline void FindPlayerModel(beNDMWDegiData *data, int *index) {
    int row = 0;
    PlayerModelRow *entry = g_playerModelRow;
    do {
        if (strcmp(entry->model, data->_dmkind) == 0) {
            *index = row;
            break;
        }
        row += 1;
        entry += 1;
    } while (row < 16);
}

/* Records whether the shown record is in use (_isUseData). */
static inline void NoteUseData(beNDMWLoadIntf2DegiState *self, beNDMWDegiData *data) {
    if (data->_isUse == 1) {
        self->_isUseData = 1;
    } else {
        self->_isUseData = 0;
    }
}

/* Writes the record's name (the text after the leading marker unit of _dmNameUni, at most eight
 * characters) into status text slot nameSlot. */
static inline void DrawName(beNDMWLoadIntf2DegiState *self, beNDMWDegiData *data, int nameSlot) {
    int allocator = (int)self->getMemoryPool();
    igSmartPointer<beUnicodeObj> text = beUnicodeObj::_instantiateRefFromPool((igMemoryPool *)(g_useOwnerAllocator != 0 ? allocator : (int)igGetMemoryPool(kIGMemoryPoolHandleUser1)));
    text->allocateBuffer(8);
    unsigned short *dst = (unsigned short *)text.p->_buffer;
    const unsigned short *name = data->_dmNameUni;
    int i = 0;
    do {
        dst[i] = name[i + 1];
        if (dst[i] == 0) break;
        i += 1;
    } while (i < 8);
    for (; i < 8; i++) {
        dst[i] = 0;
    }
    self->_textOrder->configureUnicode("CHRSELFONT03", self->_plNo, nameSlot, text.p, 0, 0);
}

/* Writes the database name of the record's Digimon kind into status text slot kindSlot. */
static inline void DrawKindName(beNDMWLoadIntf2DegiState *self, beNDMWDegiData *data, int kindSlot) {
    int modelIndex;
    int database;
    self->_messenger->sendNamed("DATABASE", "shinka", 0, "GETDATABASE");
    database = (int)self->_messenger->getObject(0);
    FindPlayerModel(data, &modelIndex);  /* the original leaves modelIndex unset when no row matches */
    self->_textOrder->configureFont("CHRSELFONT04", self->_plNo, kindSlot, ((beDataBase *)database)->getRecordString(modelIndex, "NAME"), 0, 0);
}

/* Writes the record's level, HP/max HP and MP/max MP as numbers into their status text slots. */
static inline void DrawStats(beNDMWLoadIntf2DegiState *self, beNDMWDegiData *data, int levelSlot, int hpSlot, int maxHpSlot, int mpSlot, int maxMpSlot) {
    char number[32];
    sprintf(number, "%d", data->_lv);
    self->_textOrder->configureFont("CHRSELFONT04", self->_plNo, levelSlot, number, 1, 0);
    sprintf(number, "%d", data->_hp);
    self->_textOrder->configureFont("CHRSELFONT05", self->_plNo, hpSlot, number, 2, 0);
    sprintf(number, "%d", data->_maxHp);
    self->_textOrder->configureFont("CHRSELFONT05", self->_plNo, maxHpSlot, number, 2, 0);
    sprintf(number, "%d", data->_mp);
    self->_textOrder->configureFont("CHRSELFONT05", self->_plNo, mpSlot, number, 2, 0);
    sprintf(number, "%d", data->_maxMp);
    self->_textOrder->configureFont("CHRSELFONT05", self->_plNo, maxMpSlot, number, 2, 0);
}

/* Opens a window of the player's face/status model at the model controller's position. */
static inline void OpenWindow(beNDMWLoadIntf2DegiState *self, const void *window, const void *openSequence) {
    beNDMWLoadIntf2ComMdlCtrl *ctrl = self->_comMdlCtrl;
    self->_comMdlCtrl->startAt(self->_plNo, (const char *)window, (const char *)openSequence, ctrl->_pos, 1);
}

static inline void PlayWindow(beNDMWLoadIntf2DegiState *self, const void *window, const void *sequence) {
    self->_comMdlCtrl->play(self->_plNo, window, sequence, 0);
}

static inline void CloseWindow(beNDMWLoadIntf2DegiState *self, const void *window, const void *closeSequence) {
    self->_comMdlCtrl->close(self->_plNo, (const char *)window, (const char *)closeSequence, 1);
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
    EnterDegiState(this, DEGI_STATE_IDLE);
}
}
}

#include "dw4/maths/igVec3f.h"
/* Pad bits as read from bePadData::_trigger/_repeat (the PS2 libpad button layout). Cross confirms
 * and Circle cancels in the slot/portrait/difficulty screens. The stick bits of _lTrg/_lRpt are
 * paired with the D-pad bit of the same direction in every test below, so they are named by
 * direction. */
enum LoadPadMask {
  kPadStart = 0x0008,
  kPadUp = 0x0010,
  kPadRight = 0x0020,
  kPadDown = 0x0040,
  kPadLeft = 0x0080,
  kPadCircle = 0x2000,
  kPadCross = 0x4000
};
enum LoadStickMask {
  kStickUp = 0x1,
  kStickRight = 0x2,
  kStickDown = 0x4,
  kStickLeft = 0x8
};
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
/* beNDMWLoadSavePlWork::_sysStat0: what a player's work record is doing. */
enum LoadPlayerStage {
  LOAD_STAGE_SCREENS = 0,
  LOAD_STAGE_SYSTEM_MESSAGE = 1,
  LOAD_STAGE_CLOSE = 2,
  LOAD_STAGE_CARD_UTIL = 5,
  LOAD_STAGE_UTIL_ERROR = 6,
  LOAD_STAGE_UTIL_DONE = 7,
  LOAD_STAGE_RESUME = 8
};
/* beNDMWLoadSavePlWork::_sysStat1 in LOAD_STAGE_CARD_UTIL: the memory-card step being run. */
enum LoadCardStep {
  CARD_STEP_CHECK = 0,
  CARD_STEP_ASK_CREATE = 1,
  CARD_STEP_CREATE = 2,
  CARD_STEP_ASK_FORMAT = 3,
  CARD_STEP_FORMAT = 4,
  CARD_STEP_ATTACH = 5,
  CARD_STEP_READ = 6
};
/* The step of the save-data screen that leaves it after the memory card was pulled out (_isCutConnect):
 * the player's Digimon record is replaced by a fresh one and the slot screen reopens. */
enum { SAVE_DATA_STEP_CARD_PULLED = 100 };
/* Step bookkeeping for the CtrlData record: _st0 is the screen state, _st1 the step inside it,
 * _st2 and _st3 finer sub-steps. Moving to a new level always clears the levels below it, in the
 * order _st3, _st2, _st1. */
static inline void EnterState(beNDMWLoadIntf2CtrlData *c, int n) { c->_st0 = n; c->_st3 = 0; c->_st2 = 0; c->_st1 = 0; }
static inline void NextStep(beNDMWLoadIntf2CtrlData *c) { c->_st1 = c->_st1 + 1; c->_st3 = 0; c->_st2 = 0; }
static inline void SetStep(beNDMWLoadIntf2CtrlData *c, int n) { c->_st1 = n; c->_st3 = 0; c->_st2 = 0; }
static inline void NextSubstep(beNDMWLoadIntf2CtrlData *c) { c->_st2 = c->_st2 + 1; c->_st3 = 0; }
static inline void NextTick(beNDMWLoadIntf2CtrlData *c) { c->_st3 = c->_st3 + 1; }
static inline void RestartSubstep(beNDMWLoadIntf2CtrlData *c) { c->_st2 = 0; c->_st3 = 0; }
/* The same bookkeeping on the SelSlot record. */
static inline void EnterSlotState(beNDMWLoadIntf2SelSlot *c, int n) { c->_st0 = n; c->_st3 = 0; c->_st2 = 0; c->_st1 = 0; }
/* The same bookkeeping on the per-player beNDMWLoadSavePlWork (_sysStat0.._sysStat3). */
static inline void SetPlayerStep(beNDMWLoadSavePlWork *w, int n) { w->_sysStat1 = n; w->_sysStat3 = 0; w->_sysStat2 = 0; }
static inline void NextPlayerStep(beNDMWLoadSavePlWork *w) { w->_sysStat1 = w->_sysStat1 + 1; w->_sysStat3 = 0; w->_sysStat2 = 0; }
static inline void EnterPlayerStage(beNDMWLoadSavePlWork *w, int n) { w->_sysStat0 = n; w->_sysStat3 = 0; w->_sysStat2 = 0; w->_sysStat1 = 0; }
/* Message/text-order ids: the player number (_ramNo) in the high half and the message token in the
 * low bits (a control id is (high << 16) | token). */
static inline int TextId(beBaseInfoRam *h, int token) { return (h->_ramNo << 0x10) | token; }
/* The message for the console's save hardware: _kindHard 0, 1 or 2 selects the 0x1000, 0x2000 or
 * 0x3000 text bank (the player number in the high half as in TextId); -1 for any other kind. */
static inline int HardwareTextId(beNDMWLoadCtrl2CommonIntf *common, beBaseInfoRam *host, int bank0Token, int bank1Token, int bank2Token) {
  int textId = -1;
  switch (common->_kindHard) {
  case 0:
    textId = (host->_ramNo << 0x10) | bank0Token;
    break;
  case 1:
    textId = (host->_ramNo << 0x10) | bank1Token;
    break;
  case 2:
    textId = (host->_ramNo << 0x10) | bank2Token;
    break;
  }
  return textId;
}
/* Shows the starter's name: its row in the "shinka" database is the row of g_playerModelRow whose
 * model is the starter's player model. */
static inline void ShowStarterName(beNDMWLoadIntf2 *self, beNDMWLoadIntf2TextOrder *textOrder,
    beBaseInfoRam *host, beNDMWLoadIntf2MakeChr *creation) {
  int database;
  int row;
  int index;
  const PlayerModelRow *entry;
  self->_messenger->sendNamed("DATABASE", "shinka", 0, "GETDATABASE");
  database = (int)self->_messenger->getObject(0);
  for (index = 0, entry = g_playerModelRow; index < 16; index++, entry++) {
    if (strcmp(entry->model, g_starterPlayerModelNames[creation->_chaSelDegi]) == 0) {
      row = index;
      break;
    }
  }
  textOrder->configureFont("CHRSELFONT14", host->_ramNo, 0, ((beDataBase *)database)->getRecordString(row, "NAME"), 1, 0);
}
/* Plays the exit of the starter's select-screen model if it is shown and running. */
static inline void ExitStarterModel(beNDMWLoadIntf2 *self, beBaseInfoRam *host,
    beNDMWLoadIntf2CtrlData *control, beNDMWLoadIntf2MakeChr *creation) {
  if (control->_isNoSelMdl == 0) {
    self->_messenger->sendNamed("MODELCTRL", g_starterSelectModelNames[creation->_chaSelDegi], host->_ramNo, "ISRUN");
    if (self->_messenger->getBool(0) == 1) {
      self->_messenger->sendNamed("MODELCTRL", g_starterSelectModelNames[creation->_chaSelDegi], host->_ramNo, "SQ_EXIT");
    }
  }
}
/* The first entry of the Digimon status list. */
/* Sends a GAMERAM request about this player (the player number is its only argument). */
static inline void RequestGameRam(beNDMWLoadIntf2 *self, beBaseInfoRam *host, const void *request) {
  self->_messenger->selectGroup("GAMERAM");
  self->_messenger->appendInt(host->_ramNo);
  self->_messenger->dispatchSelected((const char *)request);
}
/* The save data the player picked: entry saveIndex of the save-data list of the slot player held by
 * the player's work record. */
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
/* The name-entry object past its reflected fields (+100): the per-row cursor save area, then the
 * name typed so far (UTF-16, up to 8 characters and a terminator) at +236. */
struct NameSelTypedName {
  char reflectedAndCursors[236];
  unsigned short name[9];
};
/* Copies the typed name into the new name object's 8-character buffer, zero-padding the rest. */
static inline void CopyTypedName(unsigned short *destination, beNDMWLoadIntf2NameSel *nameEntry) {
  NameSelTypedName *typed = (NameSelTypedName *)nameEntry;
  int count;
  for (count = 0; count < 8; count++) {
    destination[count] = typed->name[count];
    if (typed->name[count] == 0)
      break;
  }
  for (; count < 8; ++count)
    destination[count] = 0;
}
/* The host player's pad. */
static inline bePadData *HostPad(bePadManager *manager, beBaseInfoRam *host) {
  return manager->getPadForPlayer(host->_ramNo);
}
/* Allows or blocks the console reset around a memory-card operation (the soft reset only when not
 * reached from the title). */
static inline void SetResetEnable(beNDMWLoadIntf2 *self, beNDMWLoadCtrl2CommonIntf *common, bool enable) {
  if (common->_isTitle == 0) {
    self->_system_->_isSResetEnable = enable;
  }
  self->_system_->_isResetEnable = enable;
}
namespace Gap {
namespace Bec {

/* Per-frame master update of the Game Start interface for one player (`host`): looks up the named
 * working set under host->_dataList ("COMMONINTF", "CTRL", "MAKECHR", ...), samples that player's pad,
 * and advances the player's stage (_sysStat0: screens, system message, close, card utility, utility
 * error, utility done, resume) and, while the screens run, the CtrlData screen state machine (open,
 * wait for a pad, join, new or load, Digimon choice, name, slot, save data, start). */

void beNDMWLoadIntf2::updateRam(beBaseInfoRam *host) {
  /* These locals keep the original declaration order, which decides their register and stack
   * assignment; moving most of them to their first use or into the scope that uses them changes
   * the allocation. */
  beNDMWLoadIntf2TextOrder *textOrder;
  beNDMWLoadIntf2DegiStateCtrl *status;
  beNDMWLoadIntf2DataSelIntf *dataSelection;
  beNDMWLoadIntf2Diffselect *difficulty;
  int padTrigger;
  bool moveUp;
  bool moveDown;
  bool moveLeft;
  bool moveRight;
  bool countdownExpired;
  int padRepeat;
  beNDMWLoadSavePlWork *resultWork;
  int accessCount;
  int accessPlayer;
  int listIndex;
  beNDMWLoadCtrl2CommonIntf *common;
  beNDMWLoadIntf2CtrlData *control;
  beNDMWLoadIntf2ComMdlCtrl *models;
  igIntList *accessList;
  beNDMWLoadIntf2MesWin *messages;
  beNDMWLoadIntf2SelSlot *slots;
  beNDMWLoadIntf2MakeChr *creation;
  beNDMWLoadIntf2NameSel *nameEntry;

  if (host->_dataList.p == 0)
    return;
  common = (beNDMWLoadCtrl2CommonIntf *)host->getData("COMMONINTF");
  control = (beNDMWLoadIntf2CtrlData *)host->getData("CTRL");
  creation = (beNDMWLoadIntf2MakeChr *)host->getData("MAKECHR");
  models = (beNDMWLoadIntf2ComMdlCtrl *)host->getData("COMMDLCTRL");
  messages = (beNDMWLoadIntf2MesWin *)host->getData("MESWIN");
  slots = (beNDMWLoadIntf2SelSlot *)host->getData("SELSLOT");
  nameEntry = (beNDMWLoadIntf2NameSel *)host->getData("NAMESEL");
  textOrder = (beNDMWLoadIntf2TextOrder *)host->getData("TEXTORDER");
  status = (beNDMWLoadIntf2DegiStateCtrl *)host->getData("DEGISTATECTRL");
  dataSelection = (beNDMWLoadIntf2DataSelIntf *)host->getData("DATASELINTF");
  difficulty = (beNDMWLoadIntf2Diffselect *)host->getData("DIFFSELECT");
  models->poll();
  messages->update();
  /* This frame's input for the player: pad trigger/repeat bits plus the
   * four direction flags (D-pad or left stick); only read while the
   * player's work has _isCtrl. */
  padTrigger = 0;
  moveUp = 0;
  moveDown = 0;
  moveLeft = 0;
  moveRight = 0;
  if (common->getFlagWork()->get(host->getRamNo())->getIsCtrl() == 1) {
    bePadData *pad = _padManager->getPadForPlayer(host->getRamNo());
    padTrigger = pad->_trigger;
    padRepeat = pad->_repeat;
    int stickEdge = pad->_lTrg | pad->_lRpt;
    /* matching construct: up starts held and only the final else clears it; the direct ||
     * spelling used for the other directions emits a different branch shape here. */
    bool upHeld = 1;
    if (stickEdge & kStickUp) {
    } else if ((padTrigger | padRepeat) & kPadUp) {
    } else {
      upHeld = 0;
    }
    moveUp = upHeld;
    moveDown = ((stickEdge & kStickDown) != 0) || (((padTrigger | padRepeat) & kPadDown) != 0);
    moveLeft = ((stickEdge & kStickLeft) != 0) || (((padTrigger | padRepeat) & kPadLeft) != 0);
    moveRight = ((stickEdge & kStickRight) != 0) || (((padTrigger | padRepeat) & kPadRight) != 0);
  }
  if (control->_isSystem != 0)
    return;
  switch (common->getFlagWork()->get(host->getRamNo())->getSysStat0()) {
  /* Stage 1: the normal flow. sysStat1 step 0 shows text 0x51C and moves to
   * step 1 (or drops the work back to stage 0 while screen 2 is showing);
   * step 1 counts _sysCount0 down and skips the screens for that frame once
   * it expires; otherwise the CtrlData screen state machine below runs. */
  case LOAD_STAGE_SYSTEM_MESSAGE:
    countdownExpired = 0;
    switch (common->getFlagWork()->get(host->getRamNo())->getSysStat1()) {
    case 0:
      if (control->_st0 == LOAD_SCREEN_JOIN) {
        EnterPlayerStage(common->getFlagWork()->get(host->getRamNo()), LOAD_STAGE_SCREENS);
      } else {
        messages->requestSystemMessage(TextId(host, 0x51C));
        SetPlayerStep(common->getFlagWork()->get(host->getRamNo()), 1);
      }
      break;
    case 1:
      beNDMWLoadSavePlWork *countdownWork = common->getFlagWork()->get(host->getRamNo());
      int countdown = countdownWork->_sysCount0 - 1;
      countdownWork->_sysCount0 = countdown;
      if (countdown <= 0) {
        common->getFlagWork()->get(host->getRamNo())->_sysCount0 = 0;
        countdownExpired = 1;
      }
      break;
    }
    if (countdownExpired == 1)
      break;
    /* The screens keep running under the system message. */
  case LOAD_STAGE_SCREENS:
    switch (control->_st0) {
    /* Screen 0: open the character-select base window and fetch the
     * player's GAMERAM record ("GETPLAYER", ISUSE). A used slot opens the
     * message window and goes straight to screen 8; otherwise the host
     * (player 0) starts at screen 3 and the others at screen 2 (pad
     * connected) or 1. */
    case LOAD_SCREEN_OPEN:
      switch (control->_st1) {
      case 0: {
        models->startAt(host->getRamNo(), (const char *)"j_chrselbase", (const char *)"SQ_OPEN", models->_pos, 1);
        NextStep(control);
        break;
      }
      case 1:
        if (models->isOpenQueueEmpty() == 1) {
          NextStep(control);
        }
        break;
      case 2: {
        RequestGameRam(this, host, "GETPLAYER");
        int gamePlayer = (int)_messenger->getObject(0);
        /* ISUSE: the GAMERAM record already holds a character. */
        if (((beDataObjList *)gamePlayer)->searchBool("ISUSE")->_data == 1) {
          (common->getGameUseData()->get(host->getRamNo()))->loadFromProperties(gamePlayer);
          NextStep(control);
        } else {
          if (host->getRamNo() == 0) {
            EnterState(control, LOAD_SCREEN_NEW_OR_LOAD);
          } else if (HostPad((bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta()), host)->getIsConnect() != 0) {
            EnterState(control, LOAD_SCREEN_JOIN);
          } else {
            EnterState(control, LOAD_SCREEN_WAIT_PAD);
          }
          control->_isRdyCancel = 1;
        }
        break;
      }
      case 3: {
        models->startAt(host->getRamNo(), (const char *)"j_chrselmesswin", (const char *)"SQ_OPEN", models->_pos, 1);
        messages->requestOpen();
        common->getFlagWork()->get(host->getRamNo())->setIsEntry(true);
        NextStep(control);
        break;
      }
      case 4:
        if (models->isOpenQueueEmpty() == 1) {
          control->_isRdyCancel = 0;
          EnterState(control, LOAD_SCREEN_START);
        }
        break;
      }
      break;
    /* Screen 1: wait until this player's pad is connected, then join
     * (screen 2). */
    case LOAD_SCREEN_WAIT_PAD:
      if ((common->getFlagWork()->get(host->getRamNo())->getIsCtrl() == 1) && (HostPad((bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta()), host)->getIsConnect() != 0)) {
        EnterState(control, LOAD_SCREEN_JOIN);
      }
      break;
    /* Screen 2: join window (linewin01, text 0x400) for players 2-4.
     * Cross enters ("SQ_LINEON00") and continues at screen 3; a missing pad
     * closes it ("SQ_CLOSE") and returns to screen 1. */
    case LOAD_SCREEN_JOIN:
      switch (control->_st1) {
      case 0: {
        models->startAt(host->getRamNo(), (const char *)"j_linewin01", (const char *)"SQ_OPEN", models->_pos, 1);
        NextStep(control);
        break;
      }
      case 1:
        if (models->isOpenQueueEmpty() == 1) {
          textOrder->publishIdLines(TextId(host, 0x400), 0);
          NextStep(control);
        }
        break;
      case 2: {
        bool decided = 0;
        if (common->getFlagWork()->get(host->getRamNo())->getIsCtrl() == 1) {
          if (HostPad((bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta()), host)->getIsConnect() != 0) {
            if (padTrigger & kPadCross) {
              common->getFlagWork()->get(host->getRamNo())->setIsEntry(true);
              decided = 1;
              control->_isEntry = 1;
            }
          } else {
            decided = 1;
          }
        } else {
          decided = 1;
        }
        if (decided == 1) {
          if (control->_isEntry == 1) {
            models->close(host->getRamNo(), (const char *)"j_linewin01", (const char *)"SQ_LINEON00", 1);
          } else {
            models->close(host->getRamNo(), (const char *)"j_linewin01", (const char *)"SQ_CLOSE", 1);
          }
          textOrder->publishLineListOnly(TextId(host, 0x400));
          NextStep(control);
        }
        break;
      }
      case 3:
        if (models->isCloseQueueEmpty() == 1) {
          if (control->_isEntry == 1) {
            EnterState(control, LOAD_SCREEN_NEW_OR_LOAD);
          } else {
            EnterState(control, LOAD_SCREEN_WAIT_PAD);
          }
        }
        break;
      }
      break;
    /* Screen 3: new-or-load question (linewin02, texts 0x401, 0x523,
     * 0x524). Up/down move _newLoadSel and Cross picks it: 0 creates a
     * character (screen 4), 1 loads a slot (screen 6). */
    case LOAD_SCREEN_NEW_OR_LOAD:
      switch (control->_st1) {
      case 0: {
        if (control->_isMesWin == 0) {
          models->startAt(host->getRamNo(), (const char *)"j_chrselmesswin", (const char *)"SQ_OPEN", models->_pos, 1);
          messages->requestOpen();
          control->_isMesWin = 1;
        }
        common->getFlagWork()->get(host->getRamNo())->setIsEntry(true);
        models->startAt(host->getRamNo(), (const char *)"j_linewin02", (const char *)"SQ_OPEN", models->_pos, 1);
        control->_newLoadSel = 0;
        NextStep(control);
        break;
      }
      case 1:
        if ((control->_st2 == 0) &&
            models->isSequence(host->getRamNo(), (const char *)"j_linewin02", (const char *)"SQ_OPEN") == 0) {
          textOrder->publishIdLines(TextId(host, 0x401), 0);
          NextSubstep(control);
          int player = host->getRamNo();
          if (player == 0) {
            messages->requestMessage((player << 0x10) | 0x523);
          } else {
            messages->requestMessage((player << 0x10) | 0x524);
          }
        }
        if (models->isOpenQueueEmpty() == 1) {
          NextStep(control);
        }
        break;
      case 2:
        switch (control->_st2) {
        case 0:
          if (moveUp) {
            int selection = control->_newLoadSel - 1;
            if (selection < 0) {
              selection = 0;
            } else {
              models->play(host->getRamNo(), "j_linewin02", "SQ_LINEUP00", 1);
            }
            control->_newLoadSel = selection;
            NextSubstep(control);
          } else if (moveDown) {
            int selection = control->_newLoadSel + 1;
            if (1 < selection) {
              selection = 1;
            } else {
              models->play(host->getRamNo(), "j_linewin02", "SQ_LINEDW01", 1);
            }
            control->_newLoadSel = selection;
            NextSubstep(control);
          } else if (padTrigger & kPadCross) {
            if (control->_newLoadSel == 0) {
              models->play(host->getRamNo(), "j_linewin02", "SQ_LINEON00", 1);
            } else {
              models->play(host->getRamNo(), "j_linewin02", "SQ_LINEON01", 1);
            }
            NextStep(control);
          } else if (padTrigger & kPadCircle) {
            int player = host->getRamNo();
            if (player != 0) {
              models->close(player, (const char *)"j_linewin02",
                  (const char *)"SQ_CANCEL", 1);
              models->close(host->getRamNo(), (const char *)"j_chrselmesswin", (const char *)"SQ_CLOSE", 1);
              textOrder->publishLineListOnly(TextId(host, 0x401));
              messages->requestClose();
              SetStep(control, control->_st1 + 2);
            }
          }
          break;
        case 1:
          if (models->isOpenQueueEmpty() == 1) {
            RestartSubstep(control);
          }
          break;
        }
        break;
      case 3:
        if (models->isOpenQueueEmpty() == 1) {
          textOrder->publishLineListOnly(TextId(host, 0x401));
          if (control->_newLoadSel == 0) {
            EnterState(control, LOAD_SCREEN_CHOOSE_DIGIMON);
          } else {
            EnterState(control, LOAD_SCREEN_SLOT);
          }
        }
        break;
      case 4:
        if (models->isCloseQueueEmpty() == 1) {
          common->getFlagWork()->get(host->getRamNo())->setIsEntry(false);
          control->_isEntry = 0;
          EnterState(control, LOAD_SCREEN_JOIN);
          control->_isMesWin = 0;
        }
        break;
      }
      break;
    /* Screen 4: starter Digimon choice. Left/right cycle through
     * g_starterPlayerModelName, the preview model is generated through
     * MODELCTRL and the name is read from the "shinka" database row.
     * Cross goes on to the name entry (screen 5), Circle back to the
     * question (screen 3). */
    case LOAD_SCREEN_CHOOSE_DIGIMON:
      switch (control->_st1) {
      case 0: {
        models->startAt(host->getRamNo(), (const char *)"j_digiselcursorleft", (const char *)"SQ_OPEN", models->_pos, 1);
        models->startAt(host->getRamNo(), (const char *)"j_digiselcursorright", (const char *)"SQ_OPEN", models->_pos, 1);
        models->startAt(host->getRamNo(), (const char *)"j_namewin02", (const char *)"SQ_OPEN", models->_pos, 1);
        creation->_chaSelDegi = 3;
        messages->requestMessage(TextId(host, 0x511));
        ShowStarterName(this, textOrder, host, creation);
        models->startAt(host->getRamNo(), (const char *)"j_digifacewin", g_playerModelRow[creation->_chaSelDegi].openSequence, models->_pos, 1);
        _messenger->sendNamed("MODELCTRL", g_starterSelectModelNames[creation->_chaSelDegi],
            host->getRamNo(), "GENERATE");
        _messenger->sendNamed("MODELCTRL", g_starterSelectModelNames[creation->_chaSelDegi],
            host->getRamNo(), "ISRUN");
        bool modelRunning = FirstBoolReply(this);
        if (modelRunning == 1) {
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
        NextStep(control);
        control->_isCansel = 0;
        break;
      }
      case 1:
        if (models->isOpenQueueEmpty() == 1) {
          _messenger->sendNamed("MODELCTRL", "j_namewin02", host->getRamNo(), "SQ_LINESL00");
          NextStep(control);
        }
        break;
      case 2:
        switch (control->_st2) {
        case 0:
          if (moveRight) {
            ExitStarterModel(this, host, control, creation);
            int starter = creation->_chaSelDegi + 1;
            if (starter >= 4) {
              starter = 0;
            }
            creation->_chaSelDegi = starter;
            ShowStarterName(this, textOrder, host, creation);
            models->play(host->getRamNo(), "j_digiselcursorright", (int *)"SQ_ON00", 1);
            models->play(host->getRamNo(), "j_namewin02", "SQ_LINECG00", 0);
            models->play(host->getRamNo(), "j_digifacewin", g_playerModelRow[creation->_chaSelDegi].faceSequence, 0);
            NextSubstep(control);
          } else if (moveLeft) {
            ExitStarterModel(this, host, control, creation);
            int starter = creation->_chaSelDegi - 1;
            if (starter < 0) {
              starter = 3;
            }
            creation->_chaSelDegi = starter;
            ShowStarterName(this, textOrder, host, creation);
            models->play(host->getRamNo(), "j_digiselcursorleft", (int *)"SQ_ON00", 1);
            models->play(host->getRamNo(), "j_namewin02", "SQ_LINECG00", 0);
            models->play(host->getRamNo(), "j_digifacewin", g_playerModelRow[creation->_chaSelDegi].faceSequence, 0);
            NextSubstep(control);
          } else {
            bool modelReady = 0;
            _messenger->sendNamed("MODELCTRL",
                g_starterSelectModelNames[creation->_chaSelDegi], host->getRamNo(), "ISRUN");
            if (_messenger->getBoolCount() > 0) {
              modelReady = _messenger->getBool(0);
            } else if (control->_isNoSelMdl == 1) {
              modelReady = 1;
            }
            if (modelReady == 1) {
              if (padTrigger & kPadCross) {
                NextStep(control);
              } else if (padTrigger & kPadCircle) {
                control->_isCansel = 1;
                NextStep(control);
              }
            } else {
              _messenger->sendNamed("MODELCTRL",
                  g_starterSelectModelNames[creation ->_chaSelDegi], host->getRamNo(), "GENERATE");
              _messenger->sendNamed("MODELCTRL",
                  g_starterSelectModelNames[creation ->_chaSelDegi], host->getRamNo(), "ISRUN");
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
            RestartSubstep(control);
          }
          break;
        }
        break;
      case 3:
        if (control->_isCansel != 0) {
          models->close(host->getRamNo(), (const char *)"j_namewin02", (const char *)"SQ_CANCEL", 1);
        } else {
          models->close(host->getRamNo(), (const char *)"j_namewin02", (const char *)"SQ_LINEON00", 1);
        }
        if (control->_isNoSelMdl == 0) {
          models->close(host->getRamNo(), (g_starterSelectModelNames[creation->_chaSelDegi]), (const char *)"SQ_EXIT", 1);
        }
        textOrder->clearFont("CHRSELFONT14", host->getRamNo(), 0);
        NextStep(control);
        break;
      case 4:
        if (models->isCloseQueueEmpty() == 1) {
          NextStep(control);
        }
        break;
      case 5:
        models->close(host->getRamNo(), (const char *)"j_digifacewin", (const char *)"SQ_CLOSE", 1);
        models->close(host->getRamNo(), (const char *)"j_digiselcursorleft", (const char *)"SQ_CLOSE", 1);
        models->close(host->getRamNo(), (const char *)"j_digiselcursorright", (const char *)"SQ_CLOSE", 1);
        NextStep(control);
        break;
      case 6:
        if (models->isCloseQueueEmpty() == 1) {
          if (control->_isCansel == 1) {
            EnterState(control, LOAD_SCREEN_NEW_OR_LOAD);
          } else {
            EnterState(control, LOAD_SCREEN_NAME);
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
        NextStep(control);
        messages->requestMessage(TextId(host, 0x517));
        break;
      case 1:
        if (nameEntry->update(common->getFlagWork()->get(host->getRamNo())->getIsCtrl())) {
          if (nameEntry->_isMakeName == 1) {
            control->_isNewMake = 1;
            EnterState(control, LOAD_SCREEN_START);
          } else {
            EnterState(control, LOAD_SCREEN_CHOOSE_DIGIMON);
          }
        } else if (nameEntry->_isQuestion == 1) {
          NextStep(control);
        }
        break;
      case 2:
        messages->requestPrompt(TextId(host, 0x519));
        NextStep(control);
        break;
      case 3:
        if (messages->getIsCtrl() == 0) {
          NextStep(control);
        }
        break;
      case 4:
        messages->requestQuestion(TextId(host, 0x51B), 0);
        NextStep(control);
        break;
      case 5:
        if (messages->getIsCtrl() == 0) {
          switch (messages->getCurPoint()) {
          case 0:
            nameEntry->setAnswer(1);
            break;
          case 1:
            messages->requestMessage(TextId(host, 0x517));
            nameEntry->setAnswer(0);
            break;
          }
          SetStep(control, 1);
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
          EnterSlotState(slots, 0);
          messages->requestMessage(HardwareTextId(common, host, 0x1009, 0x2009, 0x3009));
          NextSubstep(control);
          break;
        case 1:
          if (slots->open(-1) == 1) {
            EnterSlotState(slots, 1);
            NextStep(control);
          }
          break;
        }
        break;
      case 1:
        switch (control->_st2) {
        case 0:
          if (slots->updateSelection(common->getFlagWork()->get(host->getRamNo())->getIsCtrl(), 1) == 1) {
            if (slots->_isReOpenReq == 1) {
              NextStep(control);
            } else if (slots->_isCansel == 1) {
              NextStep(control);
            } else {
              NextSubstep(control);
            }
          }
          break;
        case 1:
          switch (control->_st3) {
          case 0:
            messages->requestMessage(HardwareTextId(common, host, 0x1004, 0x2004, 0x3004));
            common->startUtilFor(host->getRamNo(), LOAD_STAGE_CARD_UTIL);
            NextTick(control);
            break;
          case 1:
            switch (common->getFlagWork()->get(host->getRamNo())->getUtilReturn()) {
            case 0:
              NextStep(control);
              break;
            case 1:
            case 2:
              messages->requestMessage(HardwareTextId(common, host, 0x1009, 0x2009, 0x3009));
              slots->publishCursor();
              SetStep(control, 1);
              break;
            case 4:
              messages->requestMessage(HardwareTextId(common, host, 0x1009, 0x2009, 0x3009));
              slots->publishCursor();
              SetStep(control, 1);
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
          EnterSlotState(slots, 2);
          NextSubstep(control);
          break;
        case 1:
          if (slots->close() == 1) {
            if (slots->_isReOpenReq == 1) {
              EnterState(control, LOAD_SCREEN_SLOT);
            } else if (slots->_isCansel == 1) {
              EnterState(control, LOAD_SCREEN_NEW_OR_LOAD);
            } else {
              EnterState(control, LOAD_SCREEN_SAVE_DATA);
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
        NextStep(control);
        break;
      case 1:
        switch (control->_st2) {
        case 0:
          dataSelection->clearStatesFrom(0);
          NextSubstep(control);
          break;
        case 1:
          if (dataSelection->openSaveArea(0) == 1) {
            NextSubstep(control);
          }
          break;
        case 2:
          dataSelection->clearStatesFrom(0);
          NextSubstep(control);
          break;
        case 3:
          if (common->getFlagWork()->get(host->getRamNo())->getIsCutConnect() == 1) {
            dataSelection->clearStatesFrom(0);
            NextSubstep(control);
            control->_st3 = 1;
          } else if (dataSelection->updateSelection(0) == 1) {
            dataSelection->clearStatesFrom(0);
            NextSubstep(control);
            control->_st3 = 0;
          }
          break;
        case 4:
          if (dataSelection->closeAll(0) == 1) {
            switch (control->_st3) {
            case 0:
              NextStep(control);
              break;
            case 1:
              SetStep(control, SAVE_DATA_STEP_CARD_PULLED);
              break;
            }
          }
          break;
        }
        break;
      case 2:
        if (dataSelection->_isCancel == 1) {
          EnterState(control, LOAD_SCREEN_SLOT);
        } else {
          control->_isNewMake = 0;
          EnterState(control, LOAD_SCREEN_START);
        }
        break;
      case SAVE_DATA_STEP_CARD_PULLED:
        switch (control->_st2) {
        case 0:
          dataSelection->clearStatesFrom(0);
          NextSubstep(control);
          break;
        case 1:
          if (dataSelection->closeAll(0) == 1) {
            {
              igMemoryPool *pool = choosePool(kIGMemoryPoolHandleUser1, getMemoryPool());
              igSmartPointer<beNDMWDegiData> freshData = beNDMWDegiData::_instantiateRefFromPool(pool);
              common->getGameUseData()->set(host->getRamNo(), freshData);
            }
            EnterState(control, LOAD_SCREEN_SLOT);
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
     * ends the interface (common->_intfStat = 3). */
    case LOAD_SCREEN_START:
      switch (control->_st1) {
      case 0:
        switch (control->_st2) {
        case 0:
          switch (control->_st3) {
          case 0: {
            if (control->_isRdyCancel == 1) {
              if (control->_isNewMake == 1) {
                RequestGameRam(this, host, "GAMEDATAINIT");
                {
                  igSmartPointer<beUnicodeObj> nameRef(beUnicodeObj::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser0, getMemoryPool())));
                  nameRef->allocateBuffer(8);
                  CopyTypedName((unsigned short *)nameRef->_buffer, nameEntry);
                  _messenger->selectGroup("GAMERAM");
                  _messenger->appendInt(host->getRamNo());
                  _messenger->appendString(g_playerModelRow[creation->_chaSelDegi].model);
                  _messenger->appendObject(nameRef);
                  _messenger->dispatchSelected("GAMESTART");
                }
                RequestGameRam(this, host, "GETPLAYER");
                int newPlayer = (int)_messenger->getObject(0);
                /* Stamp the new character with the low word of the world
                 * clock as its UNIQUE property. */
                long long worldTime = _insight->_worldTime;
                beDataObjInt *unique = ((beDataObjList *)newPlayer)->searchInt("UNIQUE");
                unique->_data = (int)worldTime;
                (common->getGameUseData()->get(host->getRamNo()))->loadFromProperties(newPlayer);
              } else {
                RequestGameRam(this, host, "GAMEDATAINIT");
                {
                  igSmartPointer<beNDMWDegiData> savedData(common->getFlagWork()->get(host->getRamNo())->_haveSaveData->_saveDataList->get(dataSelection->getSvDataSelPoint()), kRetainReference);
                  common->getGameUseData()->set(host->getRamNo(), savedData);
                  common->removeAccessPlayer(host->getRamNo());
                }
                RequestGameRam(this, host, "GETPLAYER");
                int loadedPlayer = (int)_messenger->getObject(0);
                igObject *font = _insight->getManagerByType(beFont::getClassMeta());
                (common->getGameUseData()->get(host->getRamNo()))->storeToProperties((void *)loadedPlayer, (int)font);
                const char *kindName = common->getGameUseData()->get(host->getRamNo())->_dmkind;
                _messenger->selectGroup("GAMERAM");
                _messenger->appendInt(host->getRamNo());
                _messenger->appendString(kindName);
                _messenger->dispatchSelected("BASE2CURRENT");
                RequestGameRam(this, host, "RECALCPLAYER");
              }
            }
            bool needsDifficulty = 0;
            int difficultyMenu = 0;
            if ((host->getRamNo() == 0) && (control->_isRdyCancel == 1)) {
              common->_difficultMode = 0;
              _difficultMax = 0;
              g_mdlEntity = 0;
              ((beLua *)_insight->getManagerByType(beLua::getClassMeta()))->runNamedChunk("hostLoad.lua", 0);
              switch (_difficultMax) {
              case 0:
                break;
              case 1:
                needsDifficulty = 1;
                difficultyMenu = 1;
                break;
              case 2:
                difficultyMenu = 2;
                needsDifficulty = 1;
                break;
              }
            }
            if (needsDifficulty == 0) {
              (status->_statDataList->get(0))->requestOpen(1, host->getRamNo());
              NextSubstep(control);
            } else {
              switch (difficultyMenu) {
              case 1:
                difficulty->init(0, host->getRamNo());
                break;
              case 2:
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
                EnterState(control, LOAD_SCREEN_SLOT);
              } else {
                common->_difficultMode = difficulty->_selectPoint;
                (status->_statDataList->get(0))->requestOpen(1, host->getRamNo());
                NextSubstep(control);
              }
            }
            break;
          }
          break;
        case 1:
          if ((status->_statDataList->get(0))->update() == 1) {
            common->getFlagWork()->get(host->getRamNo())->setIsRdy(true);
            if (host->getRamNo() == 0) {
              if (AllEntriesReady(common->getFlagWork()) == 1) {
                SetStep(control, 3);
              } else {
                SetStep(control, 1);
              }
            } else {
              SetStep(control, 1);
            }
          }
          break;
        }
        break;
      case 1:
        switch (control->_st2) {
        case 0:
          if (control->_isRdyCancel == 1) {
            messages->requestMessage(TextId(host, 0x530));
          } else {
            messages->requestMessage(TextId(host, 0x52F));
          }
          NextSubstep(control);
          break;
        case 1:
          switch (control->_st3) {
          case 0:
            if (host->getRamNo() == 0) {
              if (AllEntriesReady(common->getFlagWork()) == 1) {
                SetStep(control, 3);
              } else if ((padTrigger & kPadCircle) && (control->_isRdyCancel == 1)) {
                common->getFlagWork()->get(host->getRamNo())->setIsRdy(false);
                NextStep(control);
              }
            } else {
              if (AllEntriesReady(common->getFlagWork()) == 1) {
                if (control->_isRdyCancel == 1) {
                  messages->requestMessage(TextId(host, 0x51F));
                } else {
                  messages->requestMessage(TextId(host, 0x522));
                }
                NextTick(control);
              } else if ((padTrigger & kPadCircle) && (control->_isRdyCancel == 1)) {
                common->getFlagWork()->get(host->getRamNo())->setIsRdy(false);
                NextStep(control);
              }
            }
            break;
          case 1:
            if (AllEntriesReady(common->getFlagWork()) == 0) {
              if (control->_isRdyCancel == 1) {
                messages->requestMessage(TextId(host, 0x530));
              } else {
                messages->requestMessage(TextId(host, 0x52F));
              }
              control->_st3 = 0;
            } else if ((padTrigger & kPadCircle) && (control->_isRdyCancel == 1)) {
              common->getFlagWork()->get(host->getRamNo())->setIsRdy(false);
              NextStep(control);
            }
            break;
          }
          break;
        }
        break;
      case 2:
        switch (control->_st2) {
        case 0:
          models->play(host->getRamNo(), "j_mainstatuswin", "SQ_CANCEL", 1);
          NextSubstep(control);
          break;
        case 1:
          if (models->isOpenQueueEmpty() == 1) {
            NextSubstep(control);
          }
          break;
        case 2:
          (status->_statDataList->get(0))->requestClose(0);
          NextSubstep(control);
          break;
        case 3:
          if ((status->_statDataList->get(0))->update() == 1) {
            if (control->_isNewMake == 1) {
              EnterState(control, LOAD_SCREEN_NAME);
              nameEntry->init(0);
            } else {
              {
                igMemoryPool *pool = choosePool(kIGMemoryPoolHandleUser1, getMemoryPool());
                igSmartPointer<beNDMWDegiData> freshData = beNDMWDegiData::_instantiateRefFromPool(pool);
                common->getGameUseData()->set(host->getRamNo(), freshData);
              }
              EnterState(control, LOAD_SCREEN_SLOT);
            }
          }
          break;
        }
        break;
      case 3:
        switch (control->_st2) {
        case 0:
          if (control->_isRdyCancel == 1) {
            messages->requestMessage(TextId(host, 0x51D));
          } else {
            messages->requestMessage(TextId(host, 0x521));
          }
          NextSubstep(control);
          break;
        case 1:
          if ((padTrigger & kPadCircle) && (control->_isRdyCancel == 1)) {
            common->getFlagWork()->get(host->getRamNo())->setIsRdy(false);
            SetStep(control, 2);
          } else {
            if (AllEntriesReady(common->getFlagWork()) == 1) {
              if (padTrigger & kPadStart) {
                common->_intfStat = 3;
                BlockPads(common->_flagWork);
                common->_system->_isSResetEnable = 0;
                NextSubstep(control);
              }
            } else {
              SetStep(control, 1);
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
   * (leaveState); once they are closed _isClose is set and the work moves
   * on to step 3. */
  case LOAD_STAGE_CLOSE:
    switch (common->getFlagWork()->get(host->getRamNo())->getSysStat1()) {
    case 0:
      switch (control->_st0) {
      default:
        SetPlayerStep(common->getFlagWork()->get(host->getRamNo()), 1);
        break;
      case LOAD_SCREEN_JOIN:
        SetPlayerStep(common->getFlagWork()->get(host->getRamNo()), 1);
        break;
      case LOAD_SCREEN_START:
        models->close(host->getRamNo(), (const char *)"j_chrselmesswin", (const char *)"SQ_CLOSE", 1);
        messages->requestClose();
        (status->_statDataList->get(0))->requestConfirmClose();
        SetPlayerStep(common->getFlagWork()->get(host->getRamNo()), 2);
        break;
      }
      models->close(host->getRamNo(), (const char *)"j_chrselbase", (const char *)"SQ_CLOSE", 1);
      break;
    case 1:
      if (models->isCloseQueueEmpty() == 1) {
        common->getFlagWork()->get(host->getRamNo())->setIsClose(true);
        SetPlayerStep(common->getFlagWork()->get(host->getRamNo()), 3);
      }
      break;
    case 2:
      if (((status->_statDataList->get(0))->update() == 1) &&
          (models->isCloseQueueEmpty() == 1)) {
        common->getFlagWork()->get(host->getRamNo())->setIsClose(true);
        SetPlayerStep(common->getFlagWork()->get(host->getRamNo()), 3);
      }
      break;

    case 3:
      break;
    }
    break;
  /* Stage 5: memory-card utility steps (common->getMcUtilCtrl()). Each step
   * calls one shared card helper per frame until it reports 1 (done) or 2
   * (failed). */
  case LOAD_STAGE_CARD_UTIL:
    if (common->getMcUtilCtrl()->getIsUseUtil() == 1) {
      beNDMWLoadSavePlWork *cardWork = common->getFlagWork()->get(host->getRamNo());
      switch (cardWork->getSysStat1()) {
      case CARD_STEP_CHECK: {
        int stepResult = common->stepCheckMemoryCard(host->getRamNo(), messages, slots->_mcSelPoint, 3);
        switch (stepResult) {
        case 0:
          break;
        case 1:
          SetPlayerStep(cardWork, CARD_STEP_ATTACH);
          break;
        case 2:
          switch (common->getMcUtilCtrl()->getResult()) {
          case 2:
            SetPlayerStep(cardWork, CARD_STEP_ATTACH);
            break;
          case 7:
            if (common->_kindHard == 1) {
              SetPlayerStep(cardWork, CARD_STEP_ASK_FORMAT);
            } else {
              EnterPlayerStage(cardWork, LOAD_STAGE_UTIL_ERROR);
            }
            break;
          case 12:
            EnterPlayerStage(cardWork, LOAD_STAGE_UTIL_ERROR);
            break;
          default:
          case 4:
          case 3:
            EnterPlayerStage(cardWork, LOAD_STAGE_UTIL_ERROR);
            break;
          }
          break;
        }
        break;
      }
      case CARD_STEP_ASK_CREATE:
        if ((common->getMcUtilCtrl()->_slot)->get(slots->_mcSelPoint)->_isConnect != 1) {
          messages->cancel();
          EnterPlayerStage(cardWork, LOAD_STAGE_UTIL_DONE);
          cardWork->_utilReturn = 2;
        } else {
          int noticeText = -1;
          int questionText = -1;
          switch (common->_kindHard) {
          case 0:
            noticeText = TextId(host, 0x1000);
            questionText = TextId(host, 0x1002);
            break;
          case 1:
            noticeText = TextId(host, 0x2000);
            questionText = TextId(host, 0x2002);
            break;
          case 2:
            noticeText = TextId(host, 0x3000);
            questionText = TextId(host, 0x3002);
            break;
          }
          int stepResult = common->stepNoticeQuestion(host->getRamNo(), messages, noticeText, questionText, 0, 3);
          switch (stepResult) {
          case 0:
            break;
          case 1:
            SetPlayerStep(cardWork, CARD_STEP_CREATE);
            break;
          case 2:
            EnterPlayerStage(cardWork, LOAD_STAGE_UTIL_DONE);
            cardWork->_utilReturn = 1;
            break;
          }
        }
        break;
      case CARD_STEP_CREATE:
        switch (cardWork->_sysStat2) {
        case 0:
          SetResetEnable(this, common, 0);
          cardWork->_sysStat2 = cardWork->getSysStat2() + 1;
          cardWork->_sysStat3 = 0;
          break;
        case 1:
          int stepResult = common->stepCreateSaveFile(host->getRamNo(), messages, slots->_mcSelPoint, 3);
          switch (stepResult) {
          case 0:
            break;
          case 1:
            SetPlayerStep(cardWork, CARD_STEP_ATTACH);
            break;
          case 2:
            switch (common->getMcUtilCtrl()->getResult()) {
            case 7:
              SetPlayerStep(cardWork, CARD_STEP_ASK_FORMAT);
              break;
            case 9:
            case 10:
              EnterPlayerStage(cardWork, LOAD_STAGE_UTIL_ERROR);
              cardWork->_utilReturn = 1;
              break;
            default:
            case 3:
            case 4:
            case 5:
            case 6:
            case 8:
            case 11:
            case 12:
              EnterPlayerStage(cardWork, LOAD_STAGE_UTIL_ERROR);
              cardWork->_utilReturn = 1;
              break;
            }
            break;
          }
          if (stepResult != 0) {
            SetResetEnable(this, common, 1);
          }
          break;
        }
        break;
      case CARD_STEP_ASK_FORMAT:
        if ((common->getMcUtilCtrl()->_slot)->get(slots->_mcSelPoint)->_isConnect != 1) {
          messages->cancel();
          EnterPlayerStage(cardWork, LOAD_STAGE_UTIL_DONE);
          cardWork->_utilReturn = 2;
        } else {
          int noticeText = -1;
          int questionText = -1;
          switch (common->_kindHard) {
          case 0:
            noticeText = TextId(host, 0x1005);
            questionText = TextId(host, 0x1007);
            break;
          case 1:
            noticeText = TextId(host, 0x2005);
            questionText = TextId(host, 0x2007);
            break;
          case 2:
            noticeText = TextId(host, 0x3005);
            questionText = TextId(host, 0x3007);
            break;
          }
          int stepResult = common->stepNoticeQuestion(host->getRamNo(), messages, noticeText, questionText, 1, 3);
          switch (stepResult) {
          case 0:
            break;
          case 1:
            SetPlayerStep(cardWork, CARD_STEP_FORMAT);
            break;
          case 2:
            EnterPlayerStage(cardWork, LOAD_STAGE_UTIL_DONE);
            cardWork->_utilReturn = 1;
            break;
          }
        }
        break;
      case CARD_STEP_FORMAT:
        switch (cardWork->_sysStat2) {
        case 0:
          messages->requestMessage(HardwareTextId(common, host, 0x1008, 0x2008, 0x3008));
          SetResetEnable(this, common, 0);
          cardWork->_sysStat2 = cardWork->getSysStat2() + 1;
          cardWork->_sysStat3 = 0;
          break;
        case 1:
          int stepResult = common->stepFormatMemoryCard(host->getRamNo(), messages, slots->_mcSelPoint, 3);
          switch (stepResult) {
          case 0:
            break;
          case 1:
            cardWork->_utilReturn = 4;
            EnterPlayerStage(cardWork, LOAD_STAGE_UTIL_DONE);
            break;
          case 2:
            switch (common->getMcUtilCtrl()->getResult()) {
            case 4:
              EnterPlayerStage(cardWork, LOAD_STAGE_UTIL_ERROR);
              cardWork->_utilReturn = 2;
              break;
            default:
            case 3:
            case 5:
            case 7:
            case 6:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
              cardWork->_utilReturn = 2;
              EnterPlayerStage(cardWork, LOAD_STAGE_UTIL_ERROR);
              break;
            }
            break;
          }
          if (stepResult != 0) {
            SetResetEnable(this, common, 1);
          }
          break;
        }
        break;
      case CARD_STEP_ATTACH: {
        beNDMWLoadSlotPlayer *slotPlayer = 0;
        for (listIndex = 0; listIndex < common->getSlotSaveData()->getCount(); listIndex++) {
          int connection = common->getSlotSaveData()->get(listIndex)->_connectNO;
          if (connection == slots->_mcSelPoint) {
            slotPlayer = common->getSlotSaveData()->get(listIndex);
            break;
          }
        }
        if (slotPlayer == 0) {
          if (common->getMcUtilCtrl()->getIsUseUtil() != 0) {
            NextPlayerStep(cardWork);
          }
        } else {
          slotPlayer->_accessPlList->append(host->getRamNo());
          cardWork->_haveSaveData = slotPlayer;
          EnterPlayerStage(cardWork, LOAD_STAGE_UTIL_DONE);
          cardWork->_utilReturn = 0;
        }
        break;
      }
      case CARD_STEP_READ:
        switch (cardWork->_sysStat2) {
        case 0:
          cardWork->_sysStat2 = cardWork->getSysStat2() + 1;
          cardWork->_sysStat3 = 0;
          break;
        case 1:
          int stepResult = common->stepReadMedia(host->getRamNo(), messages, slots->_mcSelPoint, 3);
          switch (stepResult) {
          case 0:
            break;
          case 1:
            EnterPlayerStage(cardWork, LOAD_STAGE_UTIL_DONE);
            cardWork->_utilReturn = 0;
            break;
          case 2:
            switch (common->getMcUtilCtrl()->getResult()) {
            case 7:
              SetPlayerStep(cardWork, CARD_STEP_ASK_FORMAT);
              break;
            case 9:
            case 10:
              EnterPlayerStage(cardWork, LOAD_STAGE_UTIL_ERROR);
              cardWork->_utilReturn = 1;
              break;
            default:
            case 3:
            case 4:
            case 5:
            case 6:
            case 8:
            case 11:
            case 12:
              EnterPlayerStage(cardWork, LOAD_STAGE_UTIL_ERROR);
              cardWork->_utilReturn = 1;
              break;
            }
            break;
          }
          break;
        }
        break;
      }
    }
    break;
  /* Stage 6: after a card utility ends, choose the message-window text from
   * the utility result (mcUtil->_result) and the hardware kind. */
  case LOAD_STAGE_UTIL_ERROR:
    /* matching construct: the redundant cast (a fresh temporary) keeps resultWork in its original
     * register. */
    resultWork = (beNDMWLoadSavePlWork *)common->getFlagWork()->get(host->getRamNo());
    if (common->_kindHard == 2) {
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
          if (mcUtil->_result == 0xC) {
            slots->refreshSlotMarks(slots->_mcSelPoint);
          } else {
            slots->refreshSlotMarks(-1);
          }
          messages->requestPrompt(HardwareTextId(common, host, 0x100E, 0x200E, 0x300E));
        } else if ((common->getMcUtilCtrl()->_slot)->get(slots->_mcSelPoint)->_isConnect == 1) {
          int cardResult = common->getMcUtilCtrl()->getResult();
          if (common->_kindHard != 2) {
            if (cardResult == 0xC) {
              slots->refreshSlotMarks(slots->_mcSelPoint);
            } else {
              slots->refreshSlotMarks(-1);
            }
          }
          switch (cardResult) {
          case 7:
            messages->requestPrompt(HardwareTextId(common, host, 0x1028, 0x2012, 0x3012));
            break;
          case 9:
            messages->requestPrompt(HardwareTextId(common, host, 0x1014, 0x2014, 0x3014));
            break;
          case 10:
            messages->requestPrompt(HardwareTextId(common, host, 0x1015, 0x2015, 0x3015));
            break;
          case 5:
            messages->requestPrompt(HardwareTextId(common, host, 0x1010, 0x2010, 0x3010));
            break;
          case 6:
            messages->requestPrompt(HardwareTextId(common, host, 0x1011, 0x2011, 0x3011));
            break;
          case 8:
            messages->requestPrompt(HardwareTextId(common, host, 0x1013, 0x2013, 0x3013));
            break;
          case 12:
            messages->requestPrompt(HardwareTextId(common, host, 0x1016, 0x2016, 0x3016));
            break;
          case 4:
            messages->requestPrompt(HardwareTextId(common, host, 0x1028, 0x2028, 0x3028));
            break;
          case 3:
          default:
            messages->requestPrompt(HardwareTextId(common, host, 0x100D, 0x200D, 0x300D));
            break;
          }
        } else {
          if (common->_kindHard != 2) {
            slots->refreshSlotMarks(slots->_mcSelPoint);
          }
          messages->requestPrompt(HardwareTextId(common, host, 0x1016, 0x2016, 0x3016));
        }
        resultWork->_sysStat2 = resultWork->getSysStat2() + 1;
        resultWork->_sysStat3 = 0;
        break;
      }
      case 1:
        if (messages->getIsCtrl() == 0) {
          resultWork->_utilReturn = 1;
          EnterPlayerStage(resultWork, LOAD_STAGE_UTIL_DONE);
        }
        break;
      }
      break;
    }
    break;
  /* Stage 7: put the work records of all four players into stage 8. */
  case LOAD_STAGE_UTIL_DONE:
    int player;
    for (player = 0; player < 4; player++) {
      EnterPlayerStage(common->getFlagWork()->get(player), LOAD_STAGE_RESUME);
    }
    break;
  /* Stage 8: clear the message window, reset this player's stages and hand
   * the pad back to the screens (_isCtrl = 1). */
  case LOAD_STAGE_RESUME:
    messages->endSystemMessage();
    EnterPlayerStage(common->getFlagWork()->get(host->getRamNo()), LOAD_STAGE_SCREENS);
    common->getFlagWork()->get(host->getRamNo())->setIsCtrl(true);
    break;
  }
}


void beNDMWLoadIntf2DegiState::requestOpen(int kind, int dataNo) {
    _kind = kind;
    _dataNo = dataNo;
    _isEnd = 0;
    EnterDegiState(this, DEGI_STATE_OPEN);
}

void beNDMWLoadIntf2DegiState::requestChange(int kind, int dataNo) {
    _kind = kind;
    _dataNo = dataNo;
    _isEnd = 0;
    EnterDegiState(this, DEGI_STATE_CHANGE);
}

void beNDMWLoadIntf2DegiState::requestClose(int closeKind) {
    _isEnd = 0;
    _closeKind = closeKind;
    EnterDegiState(this, DEGI_STATE_CLOSE);
}

void beNDMWLoadIntf2DegiState::requestConfirmClose() {
    _isEnd = 0;
    _closeKind = 1;
    EnterDegiState(this, DEGI_STATE_CLOSE);
}

/* Fills the status window with the shown record, or shows its empty-window lines when the record
 * is unused; the two display positions use different text slots. */
void beNDMWLoadIntf2DegiState::drawStatusText() {
    beNDMWLoadCtrl2CommonIntf *common = _commonIntf;
    if (_dispPos == 0) {
        beNDMWDegiData *data = ShownDegiData(this, common);
        if (data->_isUse == 1) {
            DrawName(this, data, 0);
            DrawKindName(this, data, 10);
            DrawStats(this, data, 0, 0, 10, 1, 11);
        } else {
            _textOrder->publishIdLines((_plNo << 16) | 0x10, 0);
        }
    } else {
        beNDMWDegiData *data = ShownDegiData(this, common);
        if (data->_isUse == 1) {
            DrawName(this, data, 10);
            DrawKindName(this, data, 11);
            DrawStats(this, data, 1, 2, 12, 3, 13);
        } else {
            _textOrder->publishIdLines((_plNo << 16) | 0x110, 0);
        }
    }
}

void beNDMWLoadIntf2DegiState::clearStatusText() {
    if (_dispPos == 0) {
        _textOrder->clearFont("CHRSELFONT03", _plNo, 0);
        _textOrder->clearFont("CHRSELFONT04", _plNo, 0);
        _textOrder->clearFont("CHRSELFONT04", _plNo, 10);
        _textOrder->clearFont("CHRSELFONT05", _plNo, 0);
        _textOrder->clearFont("CHRSELFONT05", _plNo, 10);
        _textOrder->clearFont("CHRSELFONT05", _plNo, 1);
        _textOrder->clearFont("CHRSELFONT05", _plNo, 11);
        _textOrder->publishLineListOnly((_plNo << 16) | 0x10);
        return;
    }
    if (_isUseData == 1) {
        _textOrder->clearFont("CHRSELFONT03", _plNo, 10);
        _textOrder->clearFont("CHRSELFONT04", _plNo, 11);
        _textOrder->clearFont("CHRSELFONT04", _plNo, 1);
        _textOrder->clearFont("CHRSELFONT05", _plNo, 2);
        _textOrder->clearFont("CHRSELFONT05", _plNo, 12);
        _textOrder->clearFont("CHRSELFONT05", _plNo, 3);
        _textOrder->clearFont("CHRSELFONT05", _plNo, 13);
        return;
    }
    _textOrder->publishLineListOnly((_plNo << 16) | 0x110);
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
            NextDegiStep(this);
            break;
        }
        case 1:
            if (_comMdlCtrl->isOpenQueueEmpty() == 1) {
                drawStatusText();
                _isEnd = 1;
                EnterDegiState(this, DEGI_STATE_IDLE);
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
        EnterDegiState(this, DEGI_STATE_IDLE);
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
                    case 0:
                        CloseWindow(this, "j_mainstatuswin", "SQ_CLOSE");
                        break;
                    case 1:
                        CloseWindow(this, "j_mainstatuswin", "SQ_LINEON00");
                        break;
                    case 2:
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
            NextDegiStep(this);
            break;
        case 1:
            if (_comMdlCtrl->isCloseQueueEmpty() == 1) {
                _isEnd = 1;
                EnterDegiState(this, DEGI_STATE_IDLE);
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
/* Message-window texts (the player number goes in the high half-word). */
enum DataSelMessage {
    kMesSaveSelectArea = 0x503,
    kMesLoadSelectArea = 0x513,
    kMesLoadAreaInUse = 0x515
};
/* Text lines shown in place of the name of an unused area: one id per area. */
enum { kTextUnusedAreaName = 0x300 };
/* The save areas sit in a 2x2 grid: 0 1 over 2 3 (windows A B over C D). */
enum { kSaveAreaCount = 4, kPlayerCount = 4, kAreaNameLength = 8, kPlayerModelRowCount = 16 };
/* The two beNDMWLoadIntf2DegiState windows of _statDisp, and what beNDMWLoadIntf2DegiState::_kind
 * shows in them. */
enum StatusWindow { kUpperStatus = 0, kLowerStatus = 1 };
enum StatusSource { kStatusSaveArea = 0, kStatusGameUse = 1 };
/* beNDMWLoadIntf2DataSelIntf__UpdateSelection steps. */
enum SelectionStep {
    kSelectChoose = 0,
    kSelectWaitMove = 1,
    kSelectConfirm = 2,
    kSelectWaitConfirm = 3,
    kSelectCancel = 4,
    kSelectWaitCancel = 5,
    kSelectDone = 6
};

static inline int PlayerTextId(int player, int token) { return (player << 16) | token; }
static inline int UnusedAreaTextId(int player, int area) { return (player << 16) | kTextUnusedAreaName | area; }

/* _st0.._st3 hold the step of each nesting level of the selector's routines; a routine runs at one
 * level, and storing its step resets every deeper level. */
/* matching construct: stack-slot order — the step comes back through a reference: returned by
 * value it takes the last stack slot instead of the first in ShowAccessPlayers. */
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
    default: self->_st0 = step; self->_st3 = 0; self->_st2 = 0; self->_st1 = 0; break;
    case 1: self->_st1 = step; self->_st3 = 0; self->_st2 = 0; break;
    case 2: self->_st2 = step; self->_st3 = 0; break;
    case 3: self->_st3 = step; break;
    }
}

static inline beNDMWLoadSavePlWork *PlayerWork(beNDMWLoadCtrl2CommonIntf *common, int player) {
    return ((beNDMWLoadSavePlWork **)common->_flagWork.p->_data)[player];
}
static inline beNDMWLoadSlotPlayer *PlayerSlot(beNDMWLoadCtrl2CommonIntf *common, int player) {
    return PlayerWork(common, player)->_haveSaveData;
}
static inline beNDMWDegiData *SaveAreaData(beNDMWLoadCtrl2CommonIntf *common, int player, int area) {
    return ((beNDMWDegiData **)(PlayerSlot(common, player)->_saveDataList)->_data)[area];
}
static inline beNDMWDegiData *GameUseData(beNDMWLoadCtrl2CommonIntf *common, int player) {
    return ((beNDMWDegiData **)common->_gameUseData.p->_data)[player];
}
static inline beNDMWLoadIntf2DegiState *StatusWindowOf(beNDMWLoadIntf2DegiStateCtrl *statusCtrl, int which) {
    return ((beNDMWLoadIntf2DegiState **)statusCtrl->_statDataList->_data)[which];
}

/* Index of the player-model row whose model is the record's _dmkind (row 0 when none is). */
static inline int FindPlayerModelRow(beNDMWDegiData *data) {
    int row = 0;
    int index;
    for (index = 0; index < kPlayerModelRowCount; index++) {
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
    int other;
    for (other = 0; other < kPlayerCount; other++) {
        beNDMWDegiData *inGame;
        const char *inGameName;
        const char *areaName;
        if (other == self->_plNo) continue;
        inGame = GameUseData(common, other);
        if (inGame->_isUse != 1) continue;
        if (inGame->_id != area->_id) continue;
        inGameName = inGame->_dmName;
        areaName = area->_dmName;
        if (inGameName == 0 || areaName == 0) continue;
        if (strcmp(inGameName, areaName) == 0) { isFree = 0; break; }
    }
}

/* Whether no other player already has the area's Digimon in play. */
static inline bool IsDigimonFree(beNDMWLoadIntf2DataSelIntf *self, beNDMWLoadCtrl2CommonIntf *common, beNDMWDegiData *area) {
    bool isFree = 1;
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
    unsigned short *name = (unsigned short *)text.p->_buffer;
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
        OpenWindowAtModels(self, models, g_saveAreaWindowNames[area], (const char *)"SQ_NOOPEN");
    }
}

/* Closes the four save-area windows and clears their name lines, if they are open. */
static inline void CloseSaveAreaWindows(beNDMWLoadIntf2DataSelIntf *self, beNDMWLoadIntf2ComMdlCtrl *models, beNDMWLoadIntf2TextOrder *textOrder) {
    if (self->_isSaveArea == 1) {
        models->close(self->_plNo, (const char *)"j_saveareawin01", (const char *)"SQ_CLOSE", 1);
        models->close(self->_plNo, (const char *)"j_saveareawin02", (const char *)"SQ_CLOSE", 1);
        models->close(self->_plNo, (const char *)"j_saveareawin03", (const char *)"SQ_CLOSE", 1);
        models->close(self->_plNo, (const char *)"j_saveareawin04", (const char *)"SQ_CLOSE", 1);
        textOrder->clearFont("CHRSELFONT08", self->_plNo, 0);
        textOrder->clearFont("CHRSELFONT08", self->_plNo, 1);
        textOrder->clearFont("CHRSELFONT08", self->_plNo, 2);
        textOrder->clearFont("CHRSELFONT08", self->_plNo, 3);
        self->_isSaveArea = 0;
    }
}

/* The pooled copy of `text` (as the word a string field stores), holding one reference. */
static inline int InternString(const char *text) {
    return (int)Gap::Core::igInternalStringPool::getDefault()->setString(text);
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

void beNDMWLoadIntf2DataSelIntf::clearStatesFrom(int level) {
    StoreStep(this, level, 0);
}

bool beNDMWLoadIntf2DataSelIntf::openSaveArea(int level) {
    /* matching construct: stack-slot order — the stack locals are declared in the order mesWin,
     * statusCtrl, done, and assigned in field order. */
    beNDMWLoadCtrl2CommonIntf *common = _commonIntf;
    beNDMWLoadIntf2MesWin *mesWin;
    beNDMWLoadIntf2DegiStateCtrl *statusCtrl;
    bool done;
    beNDMWLoadIntf2ComMdlCtrl *models = _comMdlCtrl;
    beNDMWLoadIntf2TextOrder *textOrder;
    int step;
    done = 0;
    textOrder = _textOrder;
    mesWin = _mesWin;
    statusCtrl = _statDisp;
    LoadStep(this, level, step);
    switch (step) {
    case 0: {
        /* matching construct: register order — the model-row search is written out here so its
         * counters are declared before the area record. */
        int row;
        int index;
        beNDMWDegiData *data;
        int area;
        for (area = 0; area < kSaveAreaCount; area++) {
            data = SaveAreaData(common, _plNo, area);
            if (data->_isUse == 1) {
                if (*data->_dmkind != 0) {
                    row = 0;
                    for (index = 0; index < kPlayerModelRowCount; index++) {
                        if (strcmp(g_playerModelRow[index].model, data->_dmkind) == 0) { row = index; break; }
                    }
                    OpenWindowAtModels(this, models, g_saveAreaWindowNames[area], g_playerModelRow[row].openSequence);
                } else {
                    data->_isUse = 0;
                    OpenWindowAtModels(this, models, g_saveAreaWindowNames[area], (const char *)"SQ_NOOPEN");
                }
            } else {
                data->_isUse = 0;
                OpenWindowAtModels(this, models, g_saveAreaWindowNames[area], (const char *)"SQ_NOOPEN");
            }
        }
        _isSaveArea = 1;
        OpenWindowAtModels(this, models, (const char *)"j_saveareacursorr", (const char *)"SQ_OPEN");
        _isSelCur = 1;
        if (_kind == kDataSelLoad) {
            beNDMWDegiData *selected = SaveAreaData(common, _plNo, _svDataSelPoint);
            bool isFree = 1;
            if (selected->_isUse == 1) CheckDigimonFree(this, common, selected, isFree);
            if (isFree == 1) {
                RequestPrompt(this, mesWin, kMesKindPrompt, kMesLoadSelectArea);
            } else {
                RequestPrompt(this, mesWin, kMesKindInUse, kMesLoadAreaInUse);
            }
            ((StatusWindowOf(statusCtrl, kUpperStatus)))->requestOpen(kStatusSaveArea, _svDataSelPoint);
        } else {
            RequestPrompt(this, mesWin, kMesKindPrompt, kMesSaveSelectArea);
            ((StatusWindowOf(statusCtrl, kUpperStatus)))->requestOpen(kStatusGameUse, _plNo);
        }
        _isUpStatWin = 1;
        step++;
        break;
    }
    case 1:
        if (((StatusWindowOf(statusCtrl, kUpperStatus)))->update() == 1 && models->isOpenQueueEmpty() == 1) {
            int area;
            for (area = 0; area < kSaveAreaCount; area++) {
                beNDMWDegiData *data = SaveAreaData(common, _plNo, area);
                if (data->_isUse == 1) {
                    igSmartPointer<beUnicodeObj> name(beUnicodeObj::_instantiateRefFromPool(userPool(this)));
                    SetAreaName(name, data);
                    textOrder->configureUnicode("CHRSELFONT08", _plNo, area, name.p, 1, 0);
                } else {
                    data->_isUse = 0;
                    textOrder->publishIdLines(UnusedAreaTextId(_plNo, area), 0);
                }
            }
            done = 1;
            step++;
        }
        break;
    case 2:
        done = 1;
        break;
    }
    StoreStep(this, level, step);
    return done;
}

bool beNDMWLoadIntf2DataSelIntf::updateSelection(int level) {
    beNDMWLoadCtrl2CommonIntf *common = _commonIntf;
    int trigger;
    int moveUp;
    beNDMWLoadIntf2ComMdlCtrl *models = _comMdlCtrl;
    bool moveDown;
    int step;
    bool moveLeft;
    beNDMWLoadIntf2MesWin *mesWin = _mesWin;
    bool moveRight;
    bool done = 0;
    beNDMWLoadIntf2DegiStateCtrl *statusCtrl = _statDisp;
    LoadStep(this, level, step);
    trigger = 0;
    moveUp = 0;
    moveDown = 0;
    moveLeft = 0;
    moveRight = 0;
    if (PlayerWork(common, _plNo)->_isCtrl == 1) {
        bePadData *pad = _padManager->getPadForPlayer(_plNo);
        bool pressedUp;
        int repeat;
        int stick;
        trigger = pad->_trigger;
        repeat = pad->_repeat;
        stick = pad->_lTrg | pad->_lRpt;
        /* matching construct: branch shape — up is set and then cleared, where the other directions
         * are a single test. */
        pressedUp = 1;
        if ((stick & kStickUp) == 0 && ((trigger | repeat) & kPadUp) == 0) pressedUp = 0;
        moveUp = pressedUp;
        moveDown = (stick & kStickDown) || ((trigger | repeat) & kPadDown);
        moveLeft = (stick & kStickLeft) || ((trigger | repeat) & kPadLeft);
        moveRight = (stick & kStickRight) || ((trigger | repeat) & kPadRight);
    }
    switch (step) {
    case kSelectChoose: {
        int next;
        int current;
        current = _svDataSelPoint;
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
            if (_kind == kDataSelLoad) ((StatusWindowOf(statusCtrl, kUpperStatus)))->requestChange(kStatusSaveArea, _svDataSelPoint);
            PlaySequence(models, _plNo, (const char *)"j_saveareacursorr", (const char *)"SQ_MOVE");
            step = kSelectWaitMove;
        } else if (trigger & kPadCross) {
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
        } else if (trigger & kPadCircle) {
            step = kSelectCancel;
            _isCancel = 1;
        }
        if (_kind == kDataSelLoad) {
            beNDMWDegiData *selected;
            ((StatusWindowOf(statusCtrl, kUpperStatus)))->requestChange(kStatusSaveArea, _svDataSelPoint);
            selected = SaveAreaData(common, _plNo, _svDataSelPoint);
            if (selected->_isUse == 1) {
                if (IsDigimonFree(this, common, selected) == 1) {
                    if (_mesKind != kMesKindPrompt) RequestPrompt(this, mesWin, kMesKindPrompt, kMesLoadSelectArea);
                } else if (_mesKind != kMesKindInUse) {
                    RequestPrompt(this, mesWin, kMesKindInUse, kMesLoadAreaInUse);
                }
            } else if (_mesKind != kMesKindPrompt) {
                RequestPrompt(this, mesWin, kMesKindPrompt, kMesLoadSelectArea);
            }
        }
        break;
    }
    case kSelectWaitMove:
        if (_kind == kDataSelLoad) {
            if (((StatusWindowOf(statusCtrl, kUpperStatus)))->update() != 1) break;
        }
        if (models->isOpenQueueEmpty() == 1) {
            PlaySequence(models, _plNo, (const char *)"j_saveareacursorr", g_saveAreaLineSelectSeqs[_svDataSelPoint]);
            step = kSelectChoose;
        }
        break;
    case kSelectConfirm:
        models->close(_plNo, (const char *)"j_saveareacursorr", g_saveAreaLineOnSeqs[_svDataSelPoint], 1);
        _isSelCur = 0;
        step = kSelectWaitConfirm;
        break;
    case kSelectWaitConfirm:
        if (models->isCloseQueueEmpty() == 1) step = kSelectDone;
        break;
    case kSelectCancel:
        models->close(_plNo, (const char *)"j_saveareacursorr", (const char *)"SQ_CANCEL", 1);
        _isSelCur = 0;
        step = kSelectWaitCancel;
        break;
    case kSelectWaitCancel:
        if (models->isCloseQueueEmpty() == 1) step = kSelectDone;
        break;
    case kSelectDone:
        done = 1;
        break;
    }
    StoreStep(this, level, step);
    return done;
}

bool beNDMWLoadIntf2DataSelIntf::closeAll(int level) {
    beNDMWLoadIntf2ComMdlCtrl *models = _comMdlCtrl;
    beNDMWLoadIntf2TextOrder *textOrder = _textOrder;
    beNDMWLoadIntf2DegiStateCtrl *statusCtrl = _statDisp;
    bool done = 0;
    int step;
    LoadStep(this, level, step);
    switch (step) {
    case 0:
        CloseSaveAreaWindows(this, models, textOrder);
        if (_isUpStatWin == 1) {
            ((StatusWindowOf(statusCtrl, kUpperStatus)))->requestClose(0);
        }
        if (_isDownStatWin == 1) {
            ((StatusWindowOf(statusCtrl, kLowerStatus)))->requestClose(0);
        }
        if (_isSelCur == 1) {
            models->close(_plNo, (const char *)"j_saveareacursorr", (const char *)"SQ_CLOSE", 1);
        }
        step++;
        break;
    case 1:
        if (_isUpStatWin == 1) {
            if (((StatusWindowOf(statusCtrl, kUpperStatus)))->update() != 1) break;
            _isUpStatWin = 0;
        }
        if (_isDownStatWin == 1) {
            if (((StatusWindowOf(statusCtrl, kLowerStatus)))->update() != 1) break;
            _isDownStatWin = 0;
        }
        if (models->isCloseQueueEmpty() == 1) {
            done = 1;
            step++;
        }
        break;
    case 2:
        done = 1;
        break;
    }
    StoreStep(this, level, step);
    return done;
}

bool beNDMWLoadIntf2DataSelIntf::showSelectedStatus(int level) {
    beNDMWLoadIntf2ComMdlCtrl *models = _comMdlCtrl;
    beNDMWLoadIntf2TextOrder *textOrder = _textOrder;
    beNDMWLoadIntf2DegiStateCtrl *statusCtrl = _statDisp;
    bool done = 0;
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
            ((StatusWindowOf(statusCtrl, kLowerStatus)))->requestOpen(kStatusSaveArea, _svDataSelPoint);
            _isDownStatWin = 1;
        }
        break;
    case 2:
        if (((StatusWindowOf(statusCtrl, kLowerStatus)))->update() == 1) {
            done = 1;
            step++;
        }
        break;
    case 3: break;
    }
    StoreStep(this, level, step);
    return done;
}

bool beNDMWLoadIntf2DataSelIntf::restoreSaveArea(int level) {
    beNDMWLoadCtrl2CommonIntf *common = _commonIntf;
    beNDMWLoadIntf2ComMdlCtrl *models = _comMdlCtrl;
    beNDMWLoadIntf2TextOrder *textOrder = _textOrder;
    beNDMWLoadIntf2DegiStateCtrl *statusCtrl = _statDisp;
    bool done = 0;
    int step;
    LoadStep(this, level, step);
    switch (step) {
    case 0:
        ((StatusWindowOf(statusCtrl, kLowerStatus)))->requestClose(0);
        _isDownStatWin = 0;
        step++;
        break;
    case 1:
        if (((StatusWindowOf(statusCtrl, kLowerStatus)))->update() == 1) step++;
        break;
    case 2: {
        int area;
        for (area = 0; area < kSaveAreaCount; area++) {
            OpenSaveAreaWindow(this, models, area, SaveAreaData(common, _plNo, area));
        }
        _isSaveArea = 1;
        step++;
        break;
    }
    case 3:
        if (models->isOpenQueueEmpty() == 1) {
            int area;
            for (area = 0; area < kSaveAreaCount; area++) {
                beNDMWDegiData *data = SaveAreaData(common, _plNo, area);
                if (data->_isUse == 1) {
                    igSmartPointer<beUnicodeObj> name(beUnicodeObj::_instantiateRefFromPool(userPool(this)));
                    SetAreaName(name, data);
                    textOrder->configureUnicode("CHRSELFONT08", _plNo, area, name.p, 1, 0);
                } else {
                    textOrder->publishIdLines(UnusedAreaTextId(_plNo, area), 0);
                }
            }
            step++;
        }
        break;
    case 4:
        done = 1;
        break;
    }
    StoreStep(this, level, step);
    return done;
}

bool beNDMWLoadIntf2DataSelIntf::closeStatusWindows(int level) {
    beNDMWLoadIntf2DegiStateCtrl *statusCtrl = _statDisp;
    bool done = 0;
    int step;
    LoadStep(this, level, step);
    switch (step) {
    case 0:
        ((StatusWindowOf(statusCtrl, kUpperStatus)))->requestClose(0);
        ((StatusWindowOf(statusCtrl, kLowerStatus)))->requestClose(0);
        _isDownStatWin = 0;
        step++;
        _isUpStatWin = 0;
        break;
    case 1:
        if (((StatusWindowOf(statusCtrl, kUpperStatus)))->update() == 1 && ((StatusWindowOf(statusCtrl, kLowerStatus)))->update() == 1) {
            step++;
        }
        break;
    case 2:
        done = 1;
        break;
    }
    StoreStep(this, level, step);
    return done;
}

bool beNDMWLoadIntf2DataSelIntf::openSlotSaveArea(int level) {
    /* matching construct: stack-slot order — statusCtrl is declared before done, and both are
     * assigned in field order. */
    beNDMWLoadCtrl2CommonIntf *common = _commonIntf;
    beNDMWLoadIntf2DegiStateCtrl *statusCtrl;
    bool done;
    beNDMWLoadIntf2ComMdlCtrl *models = _comMdlCtrl;
    beNDMWLoadIntf2TextOrder *textOrder;
    int step;
    done = 0;
    textOrder = _textOrder;
    statusCtrl = _statDisp;
    LoadStep(this, level, step);
    switch (step) {
    case 0: {
        int area;
        for (area = 0; area < kSaveAreaCount; area++) {
            OpenSaveAreaWindow(this, models, area, SaveAreaData(common, _plNo, area));
        }
        _isSaveArea = 1;
        ((StatusWindowOf(statusCtrl, kUpperStatus)))->requestOpen(kStatusGameUse, _plNo);
        _isUpStatWin = 1;
        step++;
        break;
    }
    case 1:
        if (models->isOpenQueueEmpty() == 1 && ((StatusWindowOf(statusCtrl, kUpperStatus)))->update() == 1) {
            int area;
            step++;
            for (area = 0; area < kSaveAreaCount; area++) {
                beNDMWDegiData *data = SaveAreaData(common, _plNo, area);
                if (data->_isUse == 1) {
                    igSmartPointer<beUnicodeObj> name(beUnicodeObj::_instantiateRefFromPool(userPool(this)));
                    SetAreaName(name, data);
                    textOrder->configureUnicode("CHRSELFONT08", _plNo, area, name.p, 1, 0);
                } else {
                    textOrder->publishIdLines(UnusedAreaTextId(_plNo, area), 0);
                }
            }
        }
        break;
    case 2:
        done = 1;
        break;
    }
    StoreStep(this, level, step);
    return done;
}

bool beNDMWLoadIntf2DataSelIntf::openAreaCursor(int level) {
    beNDMWLoadIntf2ComMdlCtrl *models = _comMdlCtrl;
    beNDMWLoadIntf2MesWin *mesWin = _mesWin;
    bool done = 0;
    int step;
    LoadStep(this, level, step);
    switch (step) {
    case 0:
        if (_isSelCur == 0) {
            switch (_svDataSelPoint) {
            case 0: OpenWindowAtModels(this, models, (const char *)"j_saveareacursorr", (const char *)"SQ_AAREAOPEN"); break;
            case 1: OpenWindowAtModels(this, models, (const char *)"j_saveareacursorr", (const char *)"SQ_BAREAOPEN"); break;
            case 2: OpenWindowAtModels(this, models, (const char *)"j_saveareacursorr", (const char *)"SQ_CAREAOPEN"); break;
            case 3: OpenWindowAtModels(this, models, (const char *)"j_saveareacursorr", (const char *)"SQ_DAREAOPEN"); break;
            }
            _isSelCur = 1;
        }
        step++;
        break;
    case 1:
        if (models->isOpenQueueEmpty() == 1) {
            step++;
            if (_kind == kDataSelLoad) mesWin->requestMessage(PlayerTextId(_plNo, kMesLoadSelectArea));
            else mesWin->requestMessage(PlayerTextId(_plNo, kMesSaveSelectArea));
        }
        break;
    case 2:
        done = 1;
        break;
    }
    StoreStep(this, level, step);
    return done;
}

bool beNDMWLoadIntf2DataSelIntf::closeSaveArea(int level) {
    beNDMWLoadIntf2ComMdlCtrl *models = _comMdlCtrl;
    beNDMWLoadIntf2TextOrder *textOrder = _textOrder;
    bool done = 0;
    int step;
    LoadStep(this, level, step);
    switch (step) {
    case 0:
        CloseSaveAreaWindows(this, models, textOrder);
        if (_isSelCur == 1) {
            models->close(_plNo, (const char *)"j_saveareacursorr", (const char *)"SQ_CLOSE", 1);
        }
        step++;
        break;
    case 1:
        if (models->isCloseQueueEmpty() == 1) {
            done = 1;
            step++;
        }
        break;
    case 2:
        done = 1;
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
        int player = ((int *)accessPlayers->_data)[index];
        int area;
        for (area = 0; area < kSaveAreaCount; area++) {
            beNDMWDegiData *data = SaveAreaData(common, player, area);
            if (data->_isUse == 1) {
                int row = FindPlayerModelRow(data);
                PlaySequence(models, player, g_saveAreaWindowNames[area], g_playerModelRow[row].faceSequence);
                igSmartPointer<beUnicodeObj> name(beUnicodeObj::_instantiateRefFromPool(userPool(this)));
                SetAreaName(name, data);
                textOrder->configureUnicode("CHRSELFONT08", player, area, name.p, 1, 0);
            } else {
                PlaySequence(models, player, g_saveAreaWindowNames[area], (const char *)"SQ_NOOPEN");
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
/* Diffselect::_st0: open the window, let the player choose a line, close the window. */
enum DiffselectPhase {
    kDiffselectOpen = 0,
    kDiffselectChoose = 1,
    kDiffselectClose = 2
};
/* Text ids of the Diffselect windows; the player number goes in the high half. */
enum DiffselectText {
    kDiffselectTwoLineText = 0x402,
    kDiffselectThreeLineText = 0x403,
    kDiffselectPromptMessage = 0x404
};
/* beNDMWLoadIntf2NameSel::_langID: the letter rows, the name length and the language cursor window
 * (j_namecursorjp for Japanese, j_namecursorus otherwise). */
enum NameSelLanguage {
    kNameLangJapanese = 0,
    kNameLangEnglish = 1,
    kNameLangEuropean = 2
};
/* Rows of g_nameEntryLetterRows: Japanese uses rows 0-23, English 0-3, European 24-29. */
enum NameEntryRow {
    kRowLowerCase = 0,
    kRowHiragana = 4,
    kRowEuropeanFirst = 24,
    kRowAccented = 28,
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
    self->_st1 = self->_st1 + 1;
    self->_st3 = 0;
    self->_st2 = 0;
}

static inline void DiffselectNextPhase(beNDMWLoadIntf2Diffselect *self) {
    self->_st0 = self->_st0 + 1;
    self->_st3 = 0;
    self->_st2 = 0;
    self->_st1 = 0;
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
    _st0 = 0;
    _st3 = 0;
    _st2 = 0;
    _st1 = 0;
    switch (_kind) {
    case kDiffselectTwoLines: _maxSel = 2; break;
    case kDiffselectThreeLines: _maxSel = 3; break;
    }
}

/* One step of the line choice: open the window and its text, move the cursor with up/down, Cross
 * takes the line into _result, Circle sets _isCancel; then close with the chosen line's sequence.
 * Returns _isEnd. */
bool beNDMWLoadIntf2Diffselect::update(bool usePad) {
    float twoLinePos[3], threeLinePos[3];
    int up, down; /* matching construct: declaration-order search — up/down declared first keep the pad repeat word in a2 */
    int trigger, stickEdge, repeat;
    bool upHeld, downHeld;
    beNDMWLoadIntf2ComMdlCtrl *comMdl;
    void *textOrder;
    void *mesWin;
    if (_isEnd == 1) return 1;
    comMdl = _comMdlCtrl;
    textOrder = _textOrder;
    mesWin = _mesWin;
    trigger = 0;
    up = 0;
    down = 0;
    if ((usePad & 0xff) == 1) {
        bePadData *pad = _padManager->getPadForPlayer(_plNo);
        trigger = pad->_trigger;
        repeat = pad->_repeat;
        stickEdge = pad->_lTrg | pad->_lRpt;
        upHeld = 1;
        if ((stickEdge & kStickUp) == 0 && ((trigger | repeat) & kPadUp) == 0) upHeld = 0;
        up = upHeld & 0xff;
        downHeld = (stickEdge & kStickDown) || ((trigger | repeat) & kPadDown);
        down = downHeld;
    }
    switch (_st0) {
    case kDiffselectOpen:
        switch (_st1) {
        case 0:
            switch (_kind) {
            case kDiffselectTwoLines:
                comMdl->startAt(_plNo, (const char *)"j_linewin02", (const char *)"SQ_OPEN", comMdl->_pos, 1);
                break;
            case kDiffselectThreeLines:
                comMdl->startAt(_plNo, (const char *)"j_linewin03", (const char *)"SQ_OPEN", comMdl->_pos, 1);
                break;
            }
            DiffselectNextStep(this);
            break;
        case 1:
            if (comMdl->isOpenQueueEmpty() == 1) {
                switch (_kind) {
                case kDiffselectTwoLines: ((beNDMWLoadIntf2TextOrder *)textOrder)->publishIdLines((_plNo << 16) | kDiffselectTwoLineText, 0); break;
                case kDiffselectThreeLines: ((beNDMWLoadIntf2TextOrder *)textOrder)->publishIdLines((_plNo << 16) | kDiffselectThreeLineText, 0); break;
                }
                ((beNDMWLoadIntf2MesWin *)mesWin)->requestMessage((_plNo << 16) | kDiffselectPromptMessage);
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
                _selectPoint = _selectPoint + 1;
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
            } else if (trigger & kPadCross) {
                _result = _selectPoint;
                DiffselectNextPhase(this);
            } else if (trigger & kPadCircle) {
                _isCancel = 1;
                DiffselectNextPhase(this);
            }
            break;
        case 1:
            if (comMdl->isOpenQueueEmpty() == 1) { _st1 = 0; _st3 = 0; _st2 = 0; }
            break;
        }
        break;
    case kDiffselectClose:
        switch (_st1) {
        case 0:
            switch (_kind) {
            case kDiffselectTwoLines:
                ((beNDMWLoadIntf2TextOrder *)textOrder)->publishLineListOnly((_plNo << 16) | kDiffselectTwoLineText);
                if (_isCancel == 0) {
                    if (_selectPoint == 0) comMdl->close(_plNo, (const char *)"j_linewin02", (const char *)"SQ_LINEON00", 1);
                    else comMdl->close(_plNo, (const char *)"j_linewin02", (const char *)"SQ_LINEON01", 1);
                } else comMdl->close(_plNo, (const char *)"j_linewin02", (const char *)"SQ_CANCEL", 1);
                break;
            case kDiffselectThreeLines:
                ((beNDMWLoadIntf2TextOrder *)textOrder)->publishLineListOnly((_plNo << 16) | kDiffselectThreeLineText);
                if (_isCancel == 0) {
                    switch (_selectPoint) {
                    case 0: comMdl->close(_plNo, (const char *)"j_linewin03", (const char *)"SQ_LINEON00", 1); break;
                    case 1: comMdl->close(_plNo, (const char *)"j_linewin03", (const char *)"SQ_LINEON01", 1); break;
                    case 2: comMdl->close(_plNo, (const char *)"j_linewin03", (const char *)"SQ_LINEON02", 1); break;
                    }
                } else comMdl->close(_plNo, (const char *)"j_linewin03", (const char *)"SQ_CANCEL", 1);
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

/* Starts a fresh name: the first character's cursor goes to the language's first letter row. */
static inline void NameSelBeginName(beNDMWLoadIntf2NameSel *nameSel, int firstRow) {
    if (nameSel->_nameCurPos == -1) {
        nameSel->_enteredAt[0].tatePoint = firstRow;
        nameSel->_enteredAt[0].yokoPoint = 0;
        nameSel->_enteredAt[0].yokoCurPos = 0;
        nameSel->_nameCurPos = 0;
    }
}

namespace Gap {
namespace Bec {

void beNDMWLoadIntf2NameSel::init(bool resetName) {
    int i;
    int j;
    _langID = kNameLangEnglish;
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
        for (j = 0; j < 9; j++) _name[j] = 0;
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
    _st0 = 0; _st3 = 0; _st2 = 0; _st1 = 0;
}
}
}

/* A new text object for one letter of the name-entry fonts, from the owner's allocator when
 * g_useOwnerAllocator is set. */
static inline igTypeWrapperWithMemoryPool<beUnicodeObj> NameSelNewLetterText(beNDMWLoadIntf2NameSel *nameSel) {
    int allocator = (int)nameSel->getMemoryPool();
    allocator = g_useOwnerAllocator ? allocator : (int)igGetMemoryPool(kIGMemoryPoolHandleUser1);
    return beUnicodeObj::_instantiateRefFromPool((igMemoryPool *)allocator);
}

/* Shows one letter in text slot `slot` of the font line `font` of the player's text order; color 1
 * marks the character being chosen. */
static inline void NameSelShowLetter(beNDMWLoadIntf2NameSel *nameSel, const void *font, int slot, const unsigned short *letters, int index, int color) {
    igSmartPointer<beUnicodeObj> text(NameSelNewLetterText(nameSel));
    text->allocateBuffer(1);
    *(unsigned short *)text.p->_buffer = letters[index];
    nameSel->_textOrder->configureUnicode((const char *)font, nameSel->_ramNo, slot, text.p, 1, color);
}

namespace Gap {
namespace Bec {

/* The row column: the first letter of the previous, current and next row (wrapping inside the
 * language's rows). */
void beNDMWLoadIntf2NameSel::drawRowLetters(int clear) {
    int row;
    switch (clear) {
    case 1:
        _textOrder->clearFont("CHRSELFONT10", _ramNo, 0);
        _textOrder->clearFont("CHRSELFONT10", _ramNo, 1);
        _textOrder->clearFont("CHRSELFONT10", _ramNo, 2);
        return;
    case 0: {
        row = _tatePoint - 1;
        if (row < _tateMin) row = _tateMax - 1;
        NameSelShowLetter(this, "CHRSELFONT10", 0, g_nameEntryLetterRows[row].letters, 0, 0);
        row = _tatePoint;
        NameSelShowLetter(this, "CHRSELFONT10", 1, g_nameEntryLetterRows[row].letters, 0, 0);
        int nextRow = _tatePoint + 1;
        /* matching construct: if/else on the unwrapped row — the if-without-else spelling pads the join label with a nop */
        if (nextRow >= _tateMax) row = _tateMin; else row = nextRow;
        NameSelShowLetter(this, "CHRSELFONT10", 2, g_nameEntryLetterRows[row].letters, 0, 0);
    }
    }
}

/* The letter window: five letters of the current row starting at column _yokoPoint (wrapping
 * around the row). */
void beNDMWLoadIntf2NameSel::drawColumnLetters(int clear) {
    int firstColumn;
    int column;
    int slot;
    switch (clear) {
    case 1:
        _textOrder->clearFont("CHRSELFONT11", _ramNo, 0);
        _textOrder->clearFont("CHRSELFONT11", _ramNo, 1);
        _textOrder->clearFont("CHRSELFONT11", _ramNo, 2);
        _textOrder->clearFont("CHRSELFONT11", _ramNo, 3);
        _textOrder->clearFont("CHRSELFONT11", _ramNo, 4);
        return;
    case 0:
        firstColumn = _yokoPoint;
        for (slot = 0; slot < kVisibleColumns; slot++) {
            column = (firstColumn + slot) % g_nameEntryLetterRows[_tatePoint].letterCount;
            igSmartPointer<beUnicodeObj> text(NameSelNewLetterText(this));
            text->allocateBuffer(1);
            *(unsigned short *)text.p->_buffer = g_nameEntryLetterRows[_tatePoint].letters[column];
            _textOrder->configureUnicode("CHRSELFONT11", _ramNo, slot, text.p, 1, 0);
        }
    }
}

/* Shows the characters typed so far (the one being chosen highlighted) and clears the slots past
 * the end of the name; Japanese names have six slots, the others eight. */
void beNDMWLoadIntf2NameSel::drawEnteredName(int clear) {
    int japaneseSlot;
    int slot;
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
        case 0:
            japaneseSlot = 0;
            do {
                if (_name[japaneseSlot] == 0) break;
                switch (_letterState[japaneseSlot]) {
                case kLetterEmpty: break;
                default: break;
                case kLetterChoosing: NameSelShowLetter(this, "CHRSELFONT12", japaneseSlot, _name, japaneseSlot, 1); break;
                case kLetterEntered: NameSelShowLetter(this, "CHRSELFONT12", japaneseSlot, _name, japaneseSlot, 0); break;
                }
                japaneseSlot++;
            } while (japaneseSlot < 6);
            for (; japaneseSlot < 6; japaneseSlot++) _textOrder->clearFont("CHRSELFONT12", _ramNo, japaneseSlot);
            return;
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
        case 0:
            slot = 0;
            do {
                if (_name[slot] == 0) break;
                switch (_letterState[slot]) {
                case kLetterEmpty: break;
                default: break;
                case kLetterChoosing: NameSelShowLetter(this, "CHRSELFONT13", slot, _name, slot, 1); break;
                case kLetterEntered: NameSelShowLetter(this, "CHRSELFONT13", slot, _name, slot, 0); break;
                }
                slot++;
            } while (slot < 8);
            for (; slot < 8; slot++) _textOrder->clearFont("CHRSELFONT13", _ramNo, slot);
            break;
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
static inline void NameSelOpen(beNDMWLoadIntf2NameSel *sel, const char *window, const char *sequence, int track) {
    (NameSelComMdl(sel))->startAt(sel->_ramNo, window, sequence, NameSelComMdl(sel)->_pos, track);
}

/* Opens the Digimon face window with the selected model's open sequence. */
static inline void NameSelOpenFace(beNDMWLoadIntf2NameSel *sel) {
    (NameSelComMdl(sel))->startAt(sel->_ramNo, (const char *)"j_digifacewin", g_playerModelRow[sel->_selDataNo].openSequence, NameSelComMdl(sel)->_pos, 1);
}

static inline void NameSelPlay(beNDMWLoadIntf2NameSel *sel, char *window, char *sequence, int track) {
    ((NameSelComMdl(sel)))->play(sel->_ramNo, window, sequence, track);
}

static inline void NameSelClose(beNDMWLoadIntf2NameSel *sel, const char *window, const char *sequence) {
    ((NameSelComMdl(sel)))->close(sel->_ramNo, window, sequence, 1);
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
static inline void NameSelPlayCursor(beNDMWLoadIntf2NameSel *sel, char *sequence, int track) {
    switch (sel->_langID) {
    case kNameLangJapanese: NameSelPlay(sel, "j_namecursorjp", sequence, track); break;
    default: case kNameLangEnglish: NameSelPlay(sel, "j_namecursorus", sequence, track); break;
    }
}

/* Plays the numbered cursor sequence (format + name position) on the language's cursor window. */
static inline void NameSelPlayCursorAt(beNDMWLoadIntf2NameSel *sel, char *format, int track) {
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
    sel->_st1++;
    sel->_st3 = 0;
    sel->_st2 = 0;
}

static inline void NameSelGoToStep(beNDMWLoadIntf2NameSel *sel, int step) {
    sel->_st1 = step;
    sel->_st3 = 0;
    sel->_st2 = 0;
}

static inline void NameSelGoToPhase(beNDMWLoadIntf2NameSel *sel, int phase) {
    sel->_st0 = phase;
    sel->_st3 = 0;
    sel->_st2 = 0;
    sel->_st1 = 0;
}

namespace Gap {
namespace Bec {

/* One step of the name-entry state machine (_st0 the phase, _st1 the step inside it): open the
 * windows; type (up/down change the row, left/right the column, Cross enters the letter, Circle
 * erases, START finishes); ask whether the name is right (_isQuestion until SetAnswer); close
 * everything and set _isEnd (also when Circle erases past the first character). Returns _isEnd. */
bool beNDMWLoadIntf2NameSel::update(bool usePad) {
    /* matching construct: declaration-order search — the order of the pad locals sets their registers */
    int trigger;
    bePadData *pad;
    bool up;
    bool down;
    bool left;
    bool upHeld;
    int repeat;
    bool right;
    int stickEdge;
    beNDMWLoadIntf2NameSel *sel = this;
    if (sel->_isEnd == 1) return 1;
    trigger = 0; up = 0; down = 0; left = 0; right = 0;
    if ((usePad & 0xFF) == 1) {
        pad = sel->_padManager->getPadForPlayer(sel->_ramNo);
        trigger = pad->_trigger;
        repeat = pad->_repeat;
        stickEdge = pad->_lTrg | pad->_lRpt;
        upHeld = 1;
        if ((stickEdge & kStickUp) == 0 && ((trigger | repeat) & kPadUp) == 0) upHeld = 0;
        up = upHeld;
        down = (stickEdge & kStickDown) || ((trigger | repeat) & kPadDown);
        left = (stickEdge & kStickLeft) || ((trigger | repeat) & kPadLeft);
        right = (stickEdge & kStickRight) || ((trigger | repeat) & kPadRight);
    }
    switch (sel->_st0) {
    case kNameSelOpen:
        switch (sel->_st1) {
        case 0:
            NameSelOpenFace(sel);
            NameSelOpen(sel, "j_namecursor01", (const char *)"SQ_OPEN", 1);
            NameSelOpen(sel, "j_namecursor02", (const char *)"SQ_OPEN", 1);
            NameSelOpen(sel, "j_namewin01", (const char *)"SQ_OPEN", 1);
            NameSelOpen(sel, "j_namecursordown", (const char *)"SQ_OPEN", 1);
            NameSelOpen(sel, "j_namecursorup", (const char *)"SQ_OPEN", 1);
            NameSelOpen(sel, "j_namecursorleft", (const char *)"SQ_OPEN", 1);
            NameSelOpen(sel, "j_namecursorright", (const char *)"SQ_OPEN", 1);
            sel->_isSideCur = 1;
            NameSelTakeLetter(this);
            NameSelOpenCursor(sel);
            sel->drawRowLetters(0);
            sel->drawColumnLetters(0);
            drawEnteredName(0);
            NameSelNextStep(sel);
            break;
        case 1:
            if (((NameSelComMdl(sel)))->isOpenQueueEmpty() == 1) NameSelNextStep(sel);
            break;
        case 2:
            if (sel->_nameCurPos >= sel->_nameMojiMax) sel->_nameCurPos = sel->_nameMojiMax - 1;
            NameSelMoveLetterCursor(sel);
            NameSelNextStep(sel);
            break;
        case 3:
            if (((NameSelComMdl(sel)))->isOpenQueueEmpty() == 1) NameSelGoToPhase(sel, kNameSelTyping);
            break;
        }
        break;
    case kNameSelTyping:
        switch (sel->_st1) {
        case kTypingInput:
            if (right) {
                sel->_yokoCurPos++;
                if (sel->_yokoCurPos >= kVisibleColumns) {
                    sel->_yokoCurPos = kVisibleColumns - 1;
                    if (g_nameEntryLetterRows[sel->_tatePoint].letterCount > kVisibleColumns) {
                        sel->_yokoPoint++;
                        if (sel->_yokoPoint >= g_nameEntryLetterRows[sel->_tatePoint].letterCount) sel->_yokoPoint = 0;
                        if (sel->_isSideCur == 1) {
                            NameSelPlay(sel, "j_namecursorright", "SQ_ON00", 1);
                            NameSelPlayCursorAt(sel, "SQ_NAMECG0%d", 1);
                        }
                        sel->drawColumnLetters(0);
                    }
                } else {
                    NameSelMoveLetterCursor(sel);
                    NameSelPlayCursorAt(sel, "SQ_NAMECG0%d", 1);
                }
                NameSelTakeLetter(this);
                drawEnteredName(0);
                NameSelNextStep(sel);
            } else if (left) {
                sel->_yokoCurPos--;
                if (sel->_yokoCurPos < 0) {
                    sel->_yokoCurPos = 0;
                    if (g_nameEntryLetterRows[sel->_tatePoint].letterCount > kVisibleColumns) {
                        sel->_yokoPoint--;
                        if (0 > sel->_yokoPoint) sel->_yokoPoint = g_nameEntryLetterRows[sel->_tatePoint].letterCount - 1;
                        sel->drawColumnLetters(0);
                        if (sel->_isSideCur == 1) {
                            NameSelPlay(sel, "j_namecursorleft", "SQ_ON00", 1);
                            NameSelPlayCursorAt(sel, "SQ_NAMECG0%d", 1);
                        }
                    }
                } else {
                    NameSelMoveLetterCursor(sel);
                    NameSelPlayCursorAt(sel, "SQ_NAMECG0%d", 1);
                }
                NameSelTakeLetter(this);
                drawEnteredName(0);
                NameSelNextStep(sel);
            } else if (up) {
                NameSelPlay(sel, "j_namecursorup", "SQ_ON00", 1);
                NameSelPlayCursorAt(sel, "SQ_NAMECG0%d", 1);
                sel->_tatePoint--;
                if (sel->_tatePoint < sel->_tateMin) sel->_tatePoint = sel->_tateMax - 1;
                NameSelShowSideArrows(sel);
                sel->_yokoPoint = 0;
                NameSelTakeLetter(this);
                NameSelNextStep(sel);
                drawEnteredName(0);
                sel->drawRowLetters(0);
                sel->drawColumnLetters(0);
            } else if (down) {
                NameSelPlay(sel, "j_namecursordown", "SQ_ON00", 1);
                NameSelPlayCursorAt(sel, "SQ_NAMECG0%d", 1);
                sel->_tatePoint++;
                if (sel->_tatePoint >= sel->_tateMax) sel->_tatePoint = sel->_tateMin;
                NameSelShowSideArrows(sel);
                sel->_yokoPoint = 0;
                NameSelTakeLetter(this);
                NameSelNextStep(sel);
                drawEnteredName(0);
                sel->drawColumnLetters(0);
                sel->drawRowLetters(0);
            } else if (trigger & kPadCross) {
                if (sel->_nameCurPos < sel->_nameMojiMax) {
                    _enteredAt[sel->_nameCurPos].tatePoint = sel->_tatePoint;
                    _enteredAt[sel->_nameCurPos].yokoPoint = sel->_yokoPoint;
                    _enteredAt[sel->_nameCurPos].yokoCurPos = sel->_yokoCurPos;
                    _letterState[sel->_nameCurPos] = kLetterEntered;
                    NameSelTakeLetter(this);
                    NameSelPlayCursorAt(sel, "SQ_NAMEON0%d", 1);
                    sel->_nameCurPos++;
                    _name[sel->_nameCurPos + 1] = 0;
                    _letterState[sel->_nameCurPos] = kLetterChoosing;
                    NameSelGoToStep(sel, kTypingAfterEnter);
                }
                drawEnteredName(0);
            } else if (trigger & kPadCircle) {
                _name[sel->_nameCurPos] = 0;
                sel->_nameCurPos--;
                NameSelPlayCursor(sel, "SQ_NAMECANCEL", 1);
                if (sel->_nameCurPos < 0) {
                    sel->_nameCurPos = -1;
                    NameSelGoToPhase(sel, kNameSelGiveUp);
                } else {
                    NameSelRestoreCursor(this);
                    NameSelTakeLetter(this);
                    NameSelMoveLetterCursor(sel);
                    sel->drawColumnLetters(0);
                    sel->drawRowLetters(0);
                    NameSelGoToStep(sel, kTypingAfterErase);
                }
                drawEnteredName(0);
            } else if (trigger & kPadStart) {
                if (sel->_nameCurPos > 0) {
                    NameSelPlayCursorAt(sel, "SQ_NAMEON0%d", 1);
                    _name[sel->_nameCurPos] = 0;
                    sel->_nameCurPos--;
                    drawEnteredName(0);
                    NameSelGoToStep(sel, kTypingAfterStart);
                }
            }
            break;
        case kTypingAfterMove:
            if (((NameSelComMdl(sel)))->isOpenQueueEmpty() != 0) NameSelGoToStep(sel, kTypingInput);
            break;
        case kTypingAfterErase:
            if (((NameSelComMdl(sel)))->isOpenQueueEmpty() != 0) {
                NameSelPlayCursorAt(sel, "SQ_NAMESL0%d", 0);
                _letterState[sel->_nameCurPos] = kLetterChoosing;
                drawEnteredName(0);
                NameSelGoToStep(sel, kTypingInput);
            }
            break;
        case kTypingAfterEnter:
            if (((NameSelComMdl(sel)))->isOpenQueueEmpty() != 0) {
                if (sel->_nameCurPos >= sel->_nameMojiMax) {
                    sel->_nameCurPos = sel->_nameMojiMax - 1;
                    NameSelGoToPhase(sel, kNameSelFinishTyping);
                } else {
                    NameSelPlayCursorAt(sel, "SQ_NAMESL0%d", 0);
                    NameSelTakeLetter(this);
                    drawEnteredName(0);
                }
                {
                    int i;
                    for (i = sel->_nameCurPos + 1; i < sel->_nameMojiMax; i++) _name[i] = 0;
                }
                NameSelGoToStep(sel, kTypingInput);
            }
            break;
        case kTypingAfterStart:
            if (((NameSelComMdl(sel)))->isOpenQueueEmpty() != 0) NameSelGoToPhase(sel, kNameSelFinishTyping);
            break;
        }
        break;
    case kNameSelFinishTyping:
        switch (sel->_st1) {
        case 0:
            NameSelPlayCursor(sel, "SQ_LINESL00", 1);
            NameSelNextStep(sel);
            break;
        case 1:
            if (((NameSelComMdl(sel)))->isCloseQueueEmpty() == 1) NameSelGoToPhase(sel, kNameSelQuestion);
            break;
        }
        break;
    case kNameSelQuestion:
        switch (sel->_st1) {
        case kQuestionAsk:
            sel->_isQuestion = 1;
            sel->_isAnswer = 0;
            NameSelNextStep(sel);
            break;
        case kQuestionWaitAnswer:
            if (sel->_isAnswer == 1) {
                sel->_isQuestion = 0;
                if (sel->_isNameOK == 1) { NameSelNextStep(sel); sel->_isMakeName = 1; }
                else { sel->_isMakeName = 0; NameSelGoToStep(sel, kQuestionReject); }
            }
            break;
        case kQuestionAccept:
            NameSelCloseCursor(sel, (const char *)"SQ_LINEON00");
            NameSelNextStep(sel);
            break;
        case kQuestionAcceptWait:
            if (((NameSelComMdl(sel)))->isCloseQueueEmpty() == 1) NameSelGoToPhase(sel, kNameSelShut);
            break;
        case kQuestionReject:
            NameSelRestoreCursor(this);
            _letterState[sel->_nameCurPos] = kLetterChoosing;
            NameSelShowCursorsAgain(sel);
            sel->drawColumnLetters(0);
            sel->drawRowLetters(0);
            drawEnteredName(0);
            NameSelNextStep(sel);
            break;
        case kQuestionRejectWait:
            if (((NameSelComMdl(sel)))->isCloseQueueEmpty() == 1) NameSelGoToPhase(sel, kNameSelTyping);
            break;
        }
        break;
    case kNameSelGiveUp:
        switch (sel->_st1) {
        case 0:
            NameSelCloseCursor(sel, (const char *)"SQ_CLOSE");
            NameSelNextStep(sel);
            break;
        case 1:
            if (((NameSelComMdl(sel)))->isCloseQueueEmpty() == 1) NameSelGoToPhase(sel, kNameSelShut);
            break;
        }
        break;
    case kNameSelShut:
        switch (sel->_st1) {
        case 0:
            sel->drawRowLetters(1);
            sel->drawColumnLetters(1);
            drawEnteredName(1);
            NameSelClose(sel, (const char *)"j_digifacewin", (const char *)"SQ_CLOSE");
            NameSelClose(sel, "j_namewin01", (const char *)"SQ_CLOSE");
            NameSelClose(sel, "j_namecursor01", (const char *)"SQ_CLOSE");
            NameSelClose(sel, "j_namecursor02", (const char *)"SQ_CLOSE");
            NameSelClose(sel, "j_namecursordown", (const char *)"SQ_CLOSE");
            NameSelClose(sel, "j_namecursorup", (const char *)"SQ_CLOSE");
            NameSelClose(sel, "j_namecursorleft", (const char *)"SQ_CLOSE");
            NameSelClose(sel, "j_namecursorright", (const char *)"SQ_CLOSE");
            NameSelNextStep(sel);
            break;
        case 1:
            if (((NameSelComMdl(sel)))->isCloseQueueEmpty() == 1) sel->_isEnd = 1;
            break;
        }
        break;
    }
    return sel->_isEnd;
}
}
}

/* beNDMWLoadIntf2SelSlot::_kindHard: which console's memory-card screen this is. Only the PS2
 * screen is built into this executable; the GameCube and Xbox cases do nothing. */
enum SelSlotHardware {
    SELSLOT_PS2 = 0,
    SELSLOT_GAMECUBE = 1,
    SELSLOT_XBOX = 2
};
/* beNDMWLoadIntf2SelSlot::_mode: the two plain card slots, or a multitap in slot 1 (four
 * multitap ports and slot 2). */
enum SelSlotLayout {
    SLOT_LAYOUT_TWO_SLOTS = 0,
    SLOT_LAYOUT_MULTITAP = 1
};
/* beNDMWLoadIntf2SelSlot::_st0: which of Open, UpdateSelection and Close is running. */
enum SelSlotState {
    SELSLOT_OPEN = 0,
    SELSLOT_SELECT = 1,
    SELSLOT_CLOSE = 2
};
/* Text-order line tokens of the slot screen. */
enum SelSlotText {
    SELSLOT_TEXT_TITLE = 0x100C,
    SELSLOT_TEXT_NO_CARD = 0x102E,
    SELSLOT_TEXT_SLOT1 = 0x1100,
    SELSLOT_TEXT_SLOT2 = 0x1101,
    SELSLOT_TEXT_SLOT1A = 0x1102,
    SELSLOT_TEXT_SLOT1B = 0x1103,
    SELSLOT_TEXT_SLOT1C = 0x1104,
    SELSLOT_TEXT_SLOT1D = 0x1105
};

static inline void EnterState(beNDMWLoadIntf2SelSlot *self, int n) { self->_st0 = n; self->_st3 = 0; self->_st2 = 0; self->_st1 = 0; }
static inline void NextState(beNDMWLoadIntf2SelSlot *self) { self->_st0 = self->_st0 + 1; self->_st3 = 0; self->_st2 = 0; self->_st1 = 0; }
static inline void NextStep(beNDMWLoadIntf2SelSlot *self) { self->_st1 = self->_st1 + 1; self->_st3 = 0; self->_st2 = 0; }
static inline void SetStep(beNDMWLoadIntf2SelSlot *self, int n) { self->_st1 = n; self->_st3 = 0; self->_st2 = 0; }
static inline int SlotTextId(beNDMWLoadIntf2SelSlot *self, int token) { return (self->_ramNo << 16) | token; }
static inline beNDMWLoadIntf2ComMdlCtrl *ModelCtrl(beNDMWLoadIntf2SelSlot *self) { return self->_comMdlCtrl; }
static inline beNDMWMcSlotList *McSlots(beNDMWLoadCtrl2CommonIntf *common) { return McUtil(common)->_slot.p; }
static inline beNDMWMcSlot *McSlotAt(beNDMWMcSlotList *slots, int index) { return ((beNDMWMcSlot **)slots->_data)[index]; }

/* Model-controller slot of a window: each player owns perPlayer consecutive slots. */
static inline int ModelSlot(beNDMWLoadIntf2SelSlot *self, int perPlayer, int index) { return self->_ramNo * perPlayer + index; }

/* Opens a window at the model controller's position. */
static inline void OpenWindow(beNDMWLoadIntf2SelSlot *self, int perPlayer, int index, const void *model, const void *sequence, int recordOpen) {
    (ModelCtrl(self))->startAt(ModelSlot(self, perPlayer, index), (const char *)model, (const char *)sequence, ModelCtrl(self)->_pos, recordOpen);
}

/* Shows a card-present mark: opens its window, or replays the open sequence if it is already up. */
static inline void ShowMark(beNDMWLoadIntf2SelSlot *self, int perPlayer, int index, const void *model, const void *sequence) {
    if ((ModelCtrl(self))->isRunning(ModelSlot(self, perPlayer, index), (const char *)model) == 0) {
        (ModelCtrl(self))->startAt(ModelSlot(self, perPlayer, index), (const char *)model, (const char *)sequence, ModelCtrl(self)->_pos, 0);
    } else {
        ((ModelCtrl(self)))->play(ModelSlot(self, perPlayer, index), model, sequence, 0);
    }
}

static inline void HideMark(beNDMWLoadIntf2SelSlot *self, int perPlayer, int index, const void *model) {
    if ((ModelCtrl(self))->isRunning(ModelSlot(self, perPlayer, index), (const char *)model) == 1) {
        (ModelCtrl(self))->close(ModelSlot(self, perPlayer, index), (const char *)model, (const char *)"SQ_CLOSE", 0);
    }
}

/* Opens the slot cursor on the selected entry. */
static inline void OpenCursor(beNDMWLoadIntf2SelSlot *self, SlotCursorEntry *entries) {
    (ModelCtrl(self))->startAt(self->_ramNo, (const char *)"j_slotcursor", entries[self->_selPoint].sequence, ModelCtrl(self)->_pos, 1);
}

/* Sets the "no memory card" line for the card under the cursor. */
static inline void ShowNoCardText(beNDMWLoadIntf2SelSlot *self, beNDMWLoadCtrl2CommonIntf *common, SlotCursorEntry *entries, beNDMWLoadIntf2TextOrder *textOrder) {
    beNDMWMcSlotList *slots = McSlots(common);
    if (McSlotAt(slots, entries[self->_selPoint].mcSlot)->_isConnect != 1) {
        self->_mcStat = 0;
        textOrder->publishIdLines(SlotTextId(self, SELSLOT_TEXT_NO_CARD), 0);
    } else {
        self->_mcStat = 1;
        textOrder->publishLineListOnly(SlotTextId(self, SELSLOT_TEXT_NO_CARD));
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
            textOrder->publishLineListOnly(SlotTextId(self, SELSLOT_TEXT_NO_CARD));
        }
    } else {
        slots = McSlots(common);
        if (McSlotAt(slots, entries[self->_selPoint].mcSlot)->_isConnect != 1) {
            self->_mcStat = 0;
            textOrder->publishIdLines(SlotTextId(self, SELSLOT_TEXT_NO_CARD), 0);
        }
    }
}

/* Publishes the name line of the entry under the cursor. */
static inline void ShowTwoSlotName(beNDMWLoadIntf2SelSlot *self, beNDMWLoadIntf2TextOrder *textOrder) {
    switch (self->_selPoint) {
    case 0:
        textOrder->publishIdLines(SlotTextId(self, SELSLOT_TEXT_SLOT1), 0);
        break;
    case 1:
        textOrder->publishIdLines(SlotTextId(self, SELSLOT_TEXT_SLOT2), 0);
        break;
    }
}

static inline void ShowMultitapName(beNDMWLoadIntf2SelSlot *self, beNDMWLoadIntf2TextOrder *textOrder) {
    switch (self->_selPoint) {
    case 0:
        textOrder->publishIdLines(SlotTextId(self, SELSLOT_TEXT_SLOT1A), 0);
        break;
    case 1:
        textOrder->publishIdLines(SlotTextId(self, SELSLOT_TEXT_SLOT1B), 0);
        break;
    case 2:
        textOrder->publishIdLines(SlotTextId(self, SELSLOT_TEXT_SLOT1C), 0);
        break;
    case 3:
        textOrder->publishIdLines(SlotTextId(self, SELSLOT_TEXT_SLOT1D), 0);
        break;
    case 4:
        textOrder->publishIdLines(SlotTextId(self, SELSLOT_TEXT_SLOT2), 0);
        break;
    }
}

static inline void PlayCursor(beNDMWLoadIntf2SelSlot *self, const void *sequence, int wait) {
    ((ModelCtrl(self)))->play(self->_ramNo, "j_slotcursor", sequence, wait);
}

namespace Gap {
namespace Bec {

void beNDMWLoadIntf2SelSlot::reset() {
    _isOpen = 0;
    _isCansel = 0;
    _isEnd = 0;
    _isSelect = 0;
    _isEnd = 0;
    _st0 = 0;
    _st3 = 0;
    _st2 = 0;
    _st1 = 0;
}

void beNDMWLoadIntf2SelSlot::init() {
    beNDMWLoadCtrl2CommonIntf *common = _commonIntf;
    reset();
    _selPoint = 0;
    switch (common->_kindHard) {
    case SELSLOT_PS2:
        _selMax = 5;
        _kindHard = SELSLOT_PS2;
        break;
    case SELSLOT_GAMECUBE:
        _selMax = 2;
        _kindHard = SELSLOT_GAMECUBE;
        break;
    case SELSLOT_XBOX:
        _selMax = 9;
        _kindHard = SELSLOT_XBOX;
        break;
    }
}

bool beNDMWLoadIntf2SelSlot::open(int selPoint) {
    beNDMWLoadCtrl2CommonIntf *common;
    if (_st0 != SELSLOT_OPEN) {
        return 0;
    }
    common = _commonIntf;
    /* matching construct: variant search — the 'case SELSLOT_PS2:' label (its compare folds away) gives the default block a
       second edge, so the phase switch materialises its own compare constants */
    switch (_kindHard) {
    case SELSLOT_PS2:
    default:
        switch (_st1) {
        case 0:
            if (selPoint != -1) {
                _selPoint = selPoint;
            }
            if (McUtil(common)->_isMtap == 0) {
                OpenWindow(this, 1, 0, "j_slotbase", "SQ_OPENPS01", 1);
                _mode = SLOT_LAYOUT_TWO_SLOTS;
            } else {
                OpenWindow(this, 1, 0, "j_slotbase", "SQ_OPENPS02", 1);
                _mode = SLOT_LAYOUT_MULTITAP;
            }
            OpenWindow(this, 1, 0, "j_memoryiconwin", "SQ_OPEN", 1);
            _isReOpenReq = 0;
            NextStep(this);
            break;
        case 1:
            if (((ModelCtrl(this)))->isOpenQueueEmpty() == 1) {
                if (_mode == SLOT_LAYOUT_TWO_SLOTS) {
                    SlotCursorEntry *entries = g_slotModeSelectSeqs;
                    int entry;
                    beNDMWLoadIntf2TextOrder *textOrder;
                    OpenCursor(this, entries);
                    for (entry = 0; entry < 2; entry++) {
                        if (McSlotAt(McSlots(common), entries[entry].mcSlot)->_isConnect == 1) {
                            switch (entry) {
                            case 0:
                                ShowMark(this, 2, 0, "j_slotmark02", "SQ_OPEN01");
                                break;
                            case 1:
                                ShowMark(this, 2, 1, "j_slotmark02", "SQ_OPEN02");
                                break;
                            }
                        }
                    }
                    textOrder = _textOrder;
                    textOrder->publishIdLines(SlotTextId(this, SELSLOT_TEXT_TITLE), 0);
                    ShowTwoSlotName(this, textOrder);
                    ShowNoCardText(this, common, entries, textOrder);
                    NextStep(this);
                } else {
                    SlotCursorEntry *entries = g_slotMarkSelectSeqs;
                    int entry;
                    beNDMWLoadIntf2TextOrder *textOrder;
                    OpenCursor(this, entries);
                    for (entry = 0; entry < 5; entry++) {
                        if (McSlotAt(McSlots(common), entries[entry].mcSlot)->_isConnect == 1) {
                            switch (entry) {
                            case 0:
                                ShowMark(this, 5, 0, "j_slotmark01", "SQ_OPEN1A");
                                break;
                            case 1:
                                ShowMark(this, 5, 1, "j_slotmark01", "SQ_OPEN1B");
                                break;
                            case 2:
                                ShowMark(this, 5, 2, "j_slotmark01", "SQ_OPEN1C");
                                break;
                            case 3:
                                ShowMark(this, 5, 3, "j_slotmark01", "SQ_OPEN1D");
                                break;
                            case 4:
                                ShowMark(this, 2, 0, "j_slotmark02", "SQ_OPEN02");
                                break;
                            }
                        }
                    }
                    textOrder = _textOrder;
                    textOrder->publishIdLines(SlotTextId(this, SELSLOT_TEXT_TITLE), 0);
                    ShowMultitapName(this, textOrder);
                    ShowNoCardText(this, common, entries, textOrder);
                    NextStep(this);
                }
            }
            break;
        case 2:
            if (((ModelCtrl(this)))->isOpenQueueEmpty() == 1) {
                _isOpen = 1;
                NextState(this);
            }
            break;
        }
        break;
    case SELSLOT_GAMECUBE:
    case SELSLOT_XBOX:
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
        SetStep(self, 2);
    }
}

static inline void CancelSelection(beNDMWLoadIntf2SelSlot *self) {
    self->_isCansel = 1;
    PlayCursor(self, "SQ_CANCEL", 1);
    SetStep(self, 2);
}

static inline void MoveCursorTo(beNDMWLoadIntf2SelSlot *self, int selPoint) {
    if (self->_selPoint != selPoint) {
        self->_selPoint = selPoint;
        PlayCursor(self, "SQ_MOVE", 1);
        NextStep(self);
    }
}

namespace Gap {
namespace Bec {

bool beNDMWLoadIntf2SelSlot::updateSelection(bool usePad, bool checkDone) {
    beNDMWLoadCtrl2CommonIntf *common;
    bePadData *pad;
    int trigger;
    int repeat;
    int stick;
    bool upPressed;
    bool up;
    bool down;
    bool left;
    bool right;
    SlotCursorEntry *entries;
    int entry;
    SlotCursorEntry *cursor;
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
    up = 0;
    down = 0;
    left = 0;
    right = 0;
    if (usePad == 1) {
        pad = _padManager->getPadForPlayer(_ramNo);
        trigger = pad->_trigger;
        repeat = pad->_repeat;
        stick = pad->_lTrg | pad->_lRpt;
        /* matching construct: manual variant — up is preset and cleared; the || spelling used for the other
           directions drops an instruction here */
        upPressed = 1;
        if ((stick & kStickUp) == 0 && ((trigger | repeat) & kPadUp) == 0)
            upPressed = 0;
        up = upPressed;
        down = ((stick & kStickDown) != 0) || (((trigger | repeat) & kPadDown) != 0);
        left = ((stick & kStickLeft) != 0) || (((trigger | repeat) & kPadLeft) != 0);
        right = ((stick & kStickRight) != 0) || (((trigger | repeat) & kPadRight) != 0);
    }
    switch (_kindHard) {
    default: {
        if (_mode == SLOT_LAYOUT_TWO_SLOTS) {
            entries = g_slotModeSelectSeqs;
            for (entry = 0, cursor = entries; entry < 2; entry++, cursor++) {
                if (McSlotAt(McSlots(common), cursor->mcSlot)->_isConnect == 1) {
                    switch (entry) {
                    case 0:
                        ShowMark(this, 2, 0, "j_slotmark02", "SQ_OPEN01");
                        break;
                    case 1:
                        ShowMark(this, 2, 1, "j_slotmark02", "SQ_OPEN02");
                        break;
                    }
                } else {
                    switch (entry) {
                    case 0:
                        HideMark(this, 2, 0, "j_slotmark02");
                        break;
                    case 1:
                        HideMark(this, 2, 1, "j_slotmark02");
                        break;
                    }
                }
            }
            RefreshNoCardText(this, common, entries);
            /* a multitap was plugged in: reopen the screen in the multitap layout */
            if (McUtil(common)->_isMtap == 1) {
                _isReOpenReq = 1;
                _isSelect = 1;
                NextState(this);
                break;
            }
        } else {
            entries = g_slotMarkSelectSeqs;
            for (entry = 0, cursor = entries; entry < 5; entry++, cursor++) {
                if (McSlotAt(McSlots(common), cursor->mcSlot)->_isConnect == 1) {
                    switch (entry) {
                    case 0:
                        ShowMark(this, 5, 0, "j_slotmark01", "SQ_OPEN1A");
                        break;
                    case 1:
                        ShowMark(this, 5, 1, "j_slotmark01", "SQ_OPEN1B");
                        break;
                    case 2:
                        ShowMark(this, 5, 2, "j_slotmark01", "SQ_OPEN1C");
                        break;
                    case 3:
                        ShowMark(this, 5, 3, "j_slotmark01", "SQ_OPEN1D");
                        break;
                    case 4:
                        ShowMark(this, 2, 0, "j_slotmark02", "SQ_OPEN02");
                        break;
                    }
                } else {
                    switch (entry) {
                    case 0:
                        HideMark(this, 5, 0, "j_slotmark01");
                        break;
                    case 1:
                        HideMark(this, 5, 1, "j_slotmark01");
                        break;
                    case 2:
                        HideMark(this, 5, 2, "j_slotmark01");
                        break;
                    case 3:
                        HideMark(this, 5, 3, "j_slotmark01");
                        break;
                    case 4:
                        HideMark(this, 2, 0, "j_slotmark02");
                        break;
                    }
                }
            }
            /* the multitap was pulled out: reopen the screen in the two-slot layout */
            if (McUtil(common)->_isMtap == 0) {
                _isReOpenReq = 1;
                _isSelect = 1;
                NextState(this);
                break;
            }
            RefreshNoCardText(this, common, entries);
        }
        switch (_st1) {
        case 0:
            if (_mode == SLOT_LAYOUT_TWO_SLOTS) {
                if (up) {
                    MoveCursorTo(this, 0);
                } else if (down) {
                    MoveCursorTo(this, 1);
                } else if (trigger & kPadCross) {
                    ConfirmSlot(this, common, entries);
                } else if (trigger & kPadCircle) {
                    CancelSelection(this);
                }
            } else if (trigger & kPadCross) {
                ConfirmSlot(this, common, entries);
            } else if (trigger & kPadCircle) {
                CancelSelection(this);
            } else if (up) {
                MoveCursorTo(this, 0);
            } else if (down) {
                /* down jumps to slot 2, the last entry */
                MoveCursorTo(this, _selMax - 1);
            } else if (_selPoint != _selMax - 1) {
                /* left/right move along the multitap ports, never onto slot 2 */
                if (right) {
                    _selPoint = _selPoint + 1;
                    if (_selPoint >= _selMax - 1) {
                        _selPoint = _selMax - 2;
                    } else {
                        PlayCursor(this, "SQ_MOVE", 1);
                        NextStep(this);
                    }
                } else if (left) {
                    _selPoint = _selPoint - 1;
                    if (_selPoint < 0) {
                        _selPoint = 0;
                    } else {
                        PlayCursor(this, "SQ_MOVE", 1);
                        NextStep(this);
                    }
                }
            }
            break;
        case 1:
            if (((ModelCtrl(this)))->isOpenQueueEmpty() == 1) {
                beNDMWLoadIntf2TextOrder *textOrder;
                PlayCursor(this, entries[_selPoint].sequence, 0);
                textOrder = _textOrder;
                if (_mode == SLOT_LAYOUT_TWO_SLOTS) {
                    ShowTwoSlotName(this, textOrder);
                } else {
                    ShowMultitapName(this, textOrder);
                }
                RefreshNoCardText(this, common, entries);
                SetStep(this, 0);
            }
            break;
        case 2:
            if (((ModelCtrl(this)))->isOpenQueueEmpty() == 1) {
                PlayCursor(this, entries[_selPoint].sequence, 0);
                _isSelect = 1;
                NextState(this);
            }
            break;
        }
        break;
    }
    case SELSLOT_GAMECUBE:
    case SELSLOT_XBOX:
        break;
    }
    return _isSelect;
}

void beNDMWLoadIntf2SelSlot::publishCursor() {
    SlotCursorEntry *entries;
    EnterState(this, SELSLOT_SELECT);
    _isSelect = 0;
    switch (_kindHard) {
    default:
        if (_mode == SLOT_LAYOUT_TWO_SLOTS) entries = g_slotModeSelectSeqs;
        else entries = g_slotMarkSelectSeqs;
        break;
    case SELSLOT_GAMECUBE:
    case SELSLOT_XBOX:
        break;  /* the original leaves entries unset for the other consoles' slots */
    }
    PlayCursor(this, entries[_selPoint].sequence, 0);
}
}
}

static inline void CloseSlotWindows(beNDMWLoadIntf2SelSlot *self) {
    beNDMWLoadIntf2TextOrder *textOrder;
    ((ModelCtrl(self)))->close(self->_ramNo, (const char *)"j_slotbase", (const char *)"SQ_CLOSE", 1);
    ((ModelCtrl(self)))->close(self->_ramNo, (const char *)"j_slotcursor", (const char *)"SQ_CLOSE", 1);
    ((ModelCtrl(self)))->close(self->_ramNo, (const char *)"j_memoryiconwin", (const char *)"SQ_CLOSE", 1);
    textOrder = self->_textOrder;
    textOrder->publishLineListOnly(SlotTextId(self, SELSLOT_TEXT_TITLE));
    textOrder->publishLineListOnly(SlotTextId(self, SELSLOT_TEXT_SLOT1));
    textOrder->publishLineListOnly(SlotTextId(self, SELSLOT_TEXT_NO_CARD));
}

namespace Gap {
namespace Bec {

bool beNDMWLoadIntf2SelSlot::close() {
    if (_st0 != SELSLOT_CLOSE) return 0;
    if (_isEnd == 1) return 1;
    switch (_kindHard) {
    case SELSLOT_PS2:
    default:
        switch (_st1) {
        case 0:
            if (_mode == SLOT_LAYOUT_TWO_SLOTS) {
                int entry;
                CloseSlotWindows(this);
                for (entry = 0; entry < 2; entry++) {
                    switch (entry) {
                    case 0:
                        HideMark(this, 2, 0, "j_slotmark02");
                        break;
                    case 1:
                        HideMark(this, 2, 1, "j_slotmark02");
                        break;
                    }
                }
            } else {
                int entry;
                CloseSlotWindows(this);
                for (entry = 0; entry < 5; entry++) {
                    switch (entry) {
                    case 0:
                        HideMark(this, 5, 0, "j_slotmark01");
                        break;
                    case 1:
                        HideMark(this, 5, 1, "j_slotmark01");
                        break;
                    case 2:
                        HideMark(this, 5, 2, "j_slotmark01");
                        break;
                    case 3:
                        HideMark(this, 5, 3, "j_slotmark01");
                        break;
                    case 4:
                        HideMark(this, 2, 0, "j_slotmark02");
                        break;
                    }
                }
            }
            NextStep(this);
            break;
        case 1:
            if (((ModelCtrl(this)))->isCloseQueueEmpty() == 1) {
                _isEnd = 1;
                NextStep(this);
            }
            break;
        }
        break;
    case SELSLOT_GAMECUBE:
    case SELSLOT_XBOX:
        break;
    }
    return _isEnd;
}

void beNDMWLoadIntf2SelSlot::refreshSlotMarks(int lostEntry) {
    beNDMWLoadCtrl2CommonIntf *common = _commonIntf;
    SlotCursorEntry *entries;
    switch (_kindHard) {
    default: {
        if (_mode == SLOT_LAYOUT_TWO_SLOTS) {
            int entry;
            SlotCursorEntry *cursor;
            entries = g_slotModeSelectSeqs;
            for (entry = 0, cursor = entries; entry < 2; entry++, cursor++) {
                bool connected = McSlotAt(McSlots(common), cursor->mcSlot)->_isConnect;
                if (lostEntry == entry) connected = 0;
                if (connected == 1) {
                    switch (entry) {
                    case 0:
                        ShowMark(this, 2, 0, "j_slotmark02", "SQ_OPEN01");
                        break;
                    case 1:
                        ShowMark(this, 2, 1, "j_slotmark02", "SQ_OPEN02");
                        break;
                    }
                } else {
                    switch (entry) {
                    case 0:
                        HideMark(this, 2, 0, "j_slotmark02");
                        break;
                    case 1:
                        HideMark(this, 2, 1, "j_slotmark02");
                        break;
                    }
                }
            }
            RefreshNoCardText(this, common, entries);
        } else {
            int entry;
            SlotCursorEntry *cursor;
            entries = g_slotMarkSelectSeqs;
            for (entry = 0, cursor = entries; entry < 5; entry++, cursor++) {
                bool connected = McSlotAt(McSlots(common), cursor->mcSlot)->_isConnect;
                if (lostEntry == entry) connected = 0;
                if (connected == 1) {
                    switch (entry) {
                    case 0:
                        ShowMark(this, 5, 0, "j_slotmark01", "SQ_OPEN1A");
                        break;
                    case 1:
                        ShowMark(this, 5, 1, "j_slotmark01", "SQ_OPEN1B");
                        break;
                    case 2:
                        ShowMark(this, 5, 2, "j_slotmark01", "SQ_OPEN1C");
                        break;
                    case 3:
                        ShowMark(this, 5, 3, "j_slotmark01", "SQ_OPEN1D");
                        break;
                    case 4:
                        ShowMark(this, 2, 0, "j_slotmark02", "SQ_OPEN02");
                        break;
                    }
                } else {
                    switch (entry) {
                    case 0:
                        HideMark(this, 5, 0, "j_slotmark01");
                        break;
                    case 1:
                        HideMark(this, 5, 1, "j_slotmark01");
                        break;
                    case 2:
                        HideMark(this, 5, 2, "j_slotmark01");
                        break;
                    case 3:
                        HideMark(this, 5, 3, "j_slotmark01");
                        break;
                    case 4:
                        HideMark(this, 2, 0, "j_slotmark02");
                        break;
                    }
                }
            }
            RefreshNoCardText(this, common, entries);
        }
        break;
    }
    case SELSLOT_GAMECUBE:
    case SELSLOT_XBOX:
        break;
    }
}
}
}

#include "dw4/core/igobject_release.h"

extern "C" {
/* The model position of each interface kind (one per player). */

}

/* The allocator for objects an owner creates: its own, or the default selector's. */
static inline int OwnerAllocator(void *owner) {
    int ownAllocator = (int)((igObject *)owner)->getMemoryPool();
    if (g_useOwnerAllocator != 0) {
        return ownAllocator;
    }
    return (int)igGetMemoryPool(kIGMemoryPoolHandleUser1);
}

/* The model request at `index` of one of the controller's queues. */
static inline beLoadIntf2ComMdlData *QueuedRequest(const beLoadIntf2ComMdlDataList *queue, int index) {
    return ((beLoadIntf2ComMdlData **)queue->_data)[index];
}

/* Releases the request at `index` and removes it from the queue, clearing the vacated last slot. */
static inline void DropQueuedRequest(beLoadIntf2ComMdlDataList *queue, int index) {
    igObject::release(((igObject **)queue->_data)[index]);
    List_RemoveWordAt((igDataList *)queue, index);
    ((beLoadIntf2ComMdlData **)queue->_data)[queue->_count] = 0;
}

/* Drops one reference on an object, destroying it when the count (low 23 bits) reaches zero. */
static inline void ReleaseReference(ObjectRefTarget *object)
{
    if (object) {
        --object->references;
        if ((object->references & 0x7fffff) == 0)
            igObject_Destroy((igObject *)object);
    }
}


namespace Gap {
namespace Bec {

/* Asks the MODELCTRL receivers named (infoName, ramNo) to "GENERATE", then sends them `openSQ`. When
 * `recordOpen` is 1 the request (ram number and the pooled names) is also queued on the open list,
 * which Poll empties once the model is in that sequence. */
void beNDMWLoadIntf2ComMdlCtrl::start(int ramNo, const char *infoName, const char *openSQ, int recordOpen) {
    /* matching construct: declaration-order sweep — the pooled names as function-scope pointers,
     * declared before the request, set the s-register colouring of the reused parameter registers */
    const char *infoToken;
    const char *sequenceToken;
    beLoadIntf2ComMdlData *request;

    _messenger->sendNamed("MODELCTRL", infoName, ramNo, "GENERATE");
    _messenger->sendNamed("MODELCTRL", infoName, ramNo, openSQ);
    if ((recordOpen & 0xFF) == 1) {
        igSmartPointer<beLoadIntf2ComMdlData> created(beLoadIntf2ComMdlData::_instantiateRefFromPool((igMemoryPool *)OwnerAllocator(this)));
        created.p->_ramNo = ramNo;
        request = created.p;
        infoToken = (const char *)InternString(infoName);
        releaseString((const char *)request->_infoName.p);
        request->_infoName.p = (char *)infoToken;
        request = created.p;
        sequenceToken = (const char *)InternString(openSQ);
        releaseString((const char *)request->_openSQ.p);
        request->_openSQ.p = (char *)sequenceToken;
        ((igObjectList *)_openDataList)->append((igObject *)created.p);
    }
}

/* Start, with the model generated at `position`. */
void beNDMWLoadIntf2ComMdlCtrl::startAt(int ramNo, const char *infoName, const char *openSQ, igVec3f position, int recordOpen) {
    /* matching construct: declaration-order sweep — as in Start */
    const char *infoToken;
    const char *sequenceToken;
    beLoadIntf2ComMdlData *request;
    igVec3f at;

    _messenger->selectReceivers("MODELCTRL", infoName, ramNo);
    at[0] = position[0];
    at[1] = position[1];
    at[2] = position[2];
    _messenger->appendVec3(at);
    _messenger->dispatchSelected("GENERATE");
    _messenger->sendNamed("MODELCTRL", infoName, ramNo, openSQ);
    if ((recordOpen & 0xFF) == 1) {
        igSmartPointer<beLoadIntf2ComMdlData> created(beLoadIntf2ComMdlData::_instantiateRefFromPool((igMemoryPool *)OwnerAllocator(this)));
        created.p->_ramNo = ramNo;
        request = created.p;
        infoToken = (const char *)InternString(infoName);
        releaseString((const char *)request->_infoName.p);
        request->_infoName.p = (char *)infoToken;
        request = created.p;
        sequenceToken = (const char *)InternString(openSQ);
        releaseString((const char *)request->_openSQ.p);
        request->_openSQ.p = (char *)sequenceToken;
        ((igObjectList *)_openDataList)->append(created.p);
    }
}

/* Sends `sequenceName` to the model `modelName` of `slot`; with `wait` 1 the request is queued on
 * the open list like an opening sequence. */
void beNDMWLoadIntf2ComMdlCtrl::play(int slot, const void *modelName, const void *sequenceName, int wait) {
    /* matching construct: declaration-order sweep — as in Start */
    const char *infoToken;
    const char *sequenceToken;
    beLoadIntf2ComMdlData *request;

    _messenger->sendNamed("MODELCTRL", (const char *)modelName, slot, (const char *)sequenceName);
    if ((wait & 0xFF) == 1) {
        igSmartPointer<beLoadIntf2ComMdlData> created(beLoadIntf2ComMdlData::_instantiateRefFromPool((igMemoryPool *)OwnerAllocator(this)));
        created.p->_ramNo = slot;
        request = created.p;
        infoToken = (const char *)InternString((const char *)modelName);
        releaseString((const char *)request->_infoName.p);
        request->_infoName.p = (char *)infoToken;
        request = created.p;
        sequenceToken = (const char *)InternString((const char *)sequenceName);
        releaseString((const char *)request->_openSQ.p);
        request->_openSQ.p = (char *)sequenceToken;
        ((igObjectList *)_openDataList)->append(created.p);
    }
}

/* Whether the model (infoName, ramNo) is playing the sequence `sqName` (the ISSEQNAME query). */
bool beNDMWLoadIntf2ComMdlCtrl::isSequence(int ramNo, const char *infoName, const char *sqName) {
    _messenger->selectReceivers("MODELCTRL", infoName, ramNo);
    _messenger->appendString(sqName);
    _messenger->dispatchSelected("ISSEQNAME");
    return _messenger->getBool(0);
}

/* True once every queued opening sequence has started. */
bool beNDMWLoadIntf2ComMdlCtrl::isOpenQueueEmpty() {
    return _openDataList.p->_count <= 0;
}

/* Sends `openSequence` (the closing sequence) to the model (infoName, ramNo); with `trackClose` 1
 * the request is queued on the close list, which Poll empties once the model stops running. */
void beNDMWLoadIntf2ComMdlCtrl::close(int ramNo, const char *infoName, const char *openSequence, bool trackClose) {
    /* matching construct: declaration-order sweep — as in Start */
    const char *infoToken;
    const char *sequenceToken;
    beLoadIntf2ComMdlData *request;

    _messenger->sendNamed("MODELCTRL", infoName, ramNo, openSequence);
    if (trackClose == 1) {
        igSmartPointer<beLoadIntf2ComMdlData> created(beLoadIntf2ComMdlData::_instantiateRefFromPool((igMemoryPool *)OwnerAllocator(this)));
        created.p->_ramNo = ramNo;
        request = created.p;
        infoToken = (const char *)InternString(infoName);
        releaseString((const char *)request->_infoName.p);
        request->_infoName.p = (char *)infoToken;
        request = created.p;
        sequenceToken = (const char *)InternString(openSequence);
        releaseString((const char *)request->_openSQ.p);
        request->_openSQ.p = (char *)sequenceToken;
        ((igObjectList *)_closeDataList)->append(created.p);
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

/* Retires queued requests from the newest back: open requests whose model has reached its
 * sequence, then close requests whose model has stopped; each pass stops at the first request
 * still pending. */
void beNDMWLoadIntf2ComMdlCtrl::poll() {
    int openIndex;
    int openCount;
    beLoadIntf2ComMdlData *opening;
    int closeIndex;
    int closeCount;
    beLoadIntf2ComMdlData *closing;

    openCount = _openDataList.p->_count;
    if (openCount > 0) {
        for (openIndex = openCount - 1; openIndex >= 0; openIndex--) {
            opening = QueuedRequest(_openDataList.p, openIndex);
            if (isSequence(opening->_ramNo, opening->_infoName, opening->_openSQ) == 1) break;
            DropQueuedRequest(_openDataList.p, openIndex);
        }
    }
    closeCount = _closeDataList.p->_count;
    if (closeCount > 0) {
        for (closeIndex = closeCount - 1; closeIndex >= 0; closeIndex--) {
            closing = QueuedRequest(_closeDataList.p, closeIndex);
            if (isRunning(closing->_ramNo, closing->_infoName) == 1) break;
            DropQueuedRequest(_closeDataList.p, closeIndex);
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
 * slot, name, message, status, data and difficulty selectors); the rest read or set the control
 * data, and SETSELECT_DATA removes a player whose save data is not ready from the game. */
bool beNDMWLoadIntf2::onMessage(beBaseInfoRam *ram, beMessengerWork *message) {
    unsigned int command;
    beNDMWLoadIntf2CtrlData *control;
    beNDMWLoadCtrl2CommonIntf *common;

    command = _messenger->resolveEnumValue(getMessageMetaEnum(), (const char *)message->_message);
    if (command == GENERATE) {
        if (ram->_dataList == 0) {
            igSmartPointer<beBaseInfoDataList> list = beBaseInfoDataList::_instantiateRefFromPool(userPool(this));
            ram->_dataList = list;
            beSystem *system = (beSystem *)_insight->getManagerByType(beSystem::getClassMeta());
            _system_ = system;
            {
                igSmartPointer<beNDMWLoadIntf2CtrlData> ctrl = beNDMWLoadIntf2CtrlData::_instantiateRefFromPool(userPool(this));
                ram->_dataList->append(ctrl);
                ctrl->_isRun = 1;
                /* matching construct: hand search — each branch stores all three flags (player 1
                 * starts entered) */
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
                {
                    /* matching construct: hand search — the controller read once into a local, and the
                     * table's declared bound keeps the three loads ahead of the stores */
                    beNDMWLoadIntf2ComMdlCtrl *modelCtrl = models;
                    float x, y, z;
                    z = g_interfaceKindPositions[ram->_ramNo][2];
                    y = g_interfaceKindPositions[ram->_ramNo][1];
                    x = g_interfaceKindPositions[ram->_ramNo][0];
                    modelCtrl->_pos[0] = x;
                    modelCtrl->_pos[1] = y;
                    modelCtrl->_pos[2] = z;
                }
            }
            {
                igSmartPointer<beNDMWLoadIntf2TextOrder> text = beNDMWLoadIntf2TextOrder::_instantiateRefFromPool(userPool(this));
                text->_messenger = _messenger;
                beNDMWLoadIntf2TextOrder *order = text;
                order->_lua = (beLua *)_insight->getManagerByType(beLua::getClassMeta());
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
                void *comMdlCtrl;
                void *textOrder;
                names->_ramNo = ram->_ramNo;
                names->_messenger = _messenger;
                bePadManager *padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
                names->_padManager = padManager;
                comMdlCtrl = ram->getData("COMMDLCTRL");
                textOrder = ram->getData("TEXTORDER");
                names->_comMdlCtrl = (beNDMWLoadIntf2ComMdlCtrl *)comMdlCtrl;
                names->_textOrder = (beNDMWLoadIntf2TextOrder *)textOrder;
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
                    upper.p->init(ram->_ramNo, commonIntf, textOrder, (beNDMWLoadIntf2ComMdlCtrl *)ram->getData("COMMDLCTRL"), (beMessenger *)*(int *)&_messenger, 0);
                    status->_statDataList->append(upper);
                }
                {
                    igSmartPointer<beNDMWLoadIntf2DegiState> lower = beNDMWLoadIntf2DegiState::_instantiateRefFromPool(userPool(this));
                    beNDMWLoadCtrl2CommonIntf *commonIntf = (beNDMWLoadCtrl2CommonIntf *)ram->getData("COMMONINTF");
                    beNDMWLoadIntf2TextOrder *textOrder = (beNDMWLoadIntf2TextOrder *)ram->getData("TEXTORDER");
                    lower.p->init(ram->_ramNo, commonIntf, textOrder, (beNDMWLoadIntf2ComMdlCtrl *)ram->getData("COMMDLCTRL"), (beMessenger *)*(int *)&_messenger, 1);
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
    control = (beNDMWLoadIntf2CtrlData *)ram->getData("CTRL");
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
    case SETSELECT_DATA:
        common = (beNDMWLoadCtrl2CommonIntf *)ram->getData("COMMONINTF");
        if (common->_flagWork->get(ram->_ramNo)->_isRdy != 1) {
            _messenger->selectGroup("GAMERAM");
            _messenger->appendInt(ram->_ramNo);
            _messenger->dispatchSelected("GAMEREMOVE");
        }
        return 1;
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

