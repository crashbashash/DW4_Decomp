#include "dw4/game/beDataObjBool.h"
#include "dw4/game/beDataObjBoolList.h"
#include "dw4/game/beDataObjInt.h"
#include "dw4/game/beDataObjIntList.h"
#include "dw4/game/beDataObjList.h"
#include "dw4/game/beDataObjObjectList.h"
#include "dw4/game/beDataObjString.h"
#include "dw4/game/beFont.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beSvDeliver.h"
#include "dw4/game/beUnicodeObj.h"
#include "dw4/game/ndmw/beNDMWItemAbilityChip.h"
#include "dw4/game/ndmw/beNDMWItemBlueArmor.h"
#include "dw4/game/ndmw/beNDMWItemDisk.h"
#include "dw4/game/ndmw/beNDMWItemWeapon.h"
#include "dw4/game/ndmw/beNDMWItemYellowArmor.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2CommonIntf.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2CtrlData.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2Info.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2MesWin.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2TextOrder.h"
#include "dw4/game/ndmw/beNDMWMcSlotGC.h"
#include "dw4/game/ndmw/beNDMWMcSlotPS2.h"
#include "dw4/game/ndmw/beNDMWMcSlotXbox.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/game/ndmw/windowMessages.h"
#include "dw4/game/saveResult.h"
#include "dw4/game/gameLimits.h"
#include "dw4/game/padBits.h"
#include "dw4/game/ndmw/loadMessages.h"
#include "dw4/game/ndmw/itemKind.h"
#include "dw4/game/ndmw/playerLists.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2.h"
#include "dw4/game/be.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/ndmw/beNDMWLoadSavePlWork.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igObject.h"
#include <string.h>
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/stateSteps.h"

/* One text line of a load-screen message: the text-control line it fills and the font it uses. */
struct LoadMessageLine { const char *line; int player; int fontIndex; };
/* A load-screen message: its id (group in bits 12-15), the text call number the txt_ script plays,
 * and its lines. A message with a follow-up also plays the next entry's call number. The table
 * ends with an id of -1. */
enum { kMessageIdMask = 0xFFFFF, kFollowUp = 0x100000 };
struct LoadMessage { int id; int txtCallNo; LoadMessageLine *lines; };

using namespace Gap::Bec;

extern "C" {
/* The lines of each window, a list for every player: the message window has four of text and two of answers. */
LoadMessageLine g_messageWindowLines1P[] = { {"CHRSELFONT06", 0, 0}, {"CHRSELFONT06", 0, 1}, {"CHRSELFONT06", 0, 2}, {"CHRSELFONT06", 0, 3}, {"CHRSELFONT16", 0, 0}, {"CHRSELFONT16", 0, 1}, {0, 0, 0} };
LoadMessageLine g_messageWindowLines2P[] = { {"CHRSELFONT06", 1, 0}, {"CHRSELFONT06", 1, 1}, {"CHRSELFONT06", 1, 2}, {"CHRSELFONT06", 1, 3}, {"CHRSELFONT16", 1, 0}, {"CHRSELFONT16", 1, 1}, {0, 0, 0} };
LoadMessageLine g_messageWindowLines3P[] = { {"CHRSELFONT06", 2, 0}, {"CHRSELFONT06", 2, 1}, {"CHRSELFONT06", 2, 2}, {"CHRSELFONT06", 2, 3}, {"CHRSELFONT16", 2, 0}, {"CHRSELFONT16", 2, 1}, {0, 0, 0} };
LoadMessageLine g_messageWindowLines4P[] = { {"CHRSELFONT06", 3, 0}, {"CHRSELFONT06", 3, 1}, {"CHRSELFONT06", 3, 2}, {"CHRSELFONT06", 3, 3}, {"CHRSELFONT16", 3, 0}, {"CHRSELFONT16", 3, 1}, {0, 0, 0} };
LoadMessageLine g_messageAnswerLines1P[] = { {"CHRSELFONT16", 0, 0}, {"CHRSELFONT16", 0, 1}, {0, 0, 0} };
LoadMessageLine g_messageAnswerLines2P[] = { {"CHRSELFONT16", 1, 0}, {"CHRSELFONT16", 1, 1}, {0, 0, 0} };
LoadMessageLine g_messageAnswerLines3P[] = { {"CHRSELFONT16", 2, 0}, {"CHRSELFONT16", 2, 1}, {0, 0, 0} };
LoadMessageLine g_messageAnswerLines4P[] = { {"CHRSELFONT16", 3, 0}, {"CHRSELFONT16", 3, 1}, {0, 0, 0} };
LoadMessageLine g_lineWindow1Lines1P[] = { {"CHRSELFONT01", 0, 0}, {0, 0, 0} };
LoadMessageLine g_lineWindow1Lines2P[] = { {"CHRSELFONT01", 1, 0}, {0, 0, 0} };
LoadMessageLine g_lineWindow1Lines3P[] = { {"CHRSELFONT01", 2, 0}, {0, 0, 0} };
LoadMessageLine g_lineWindow1Lines4P[] = { {"CHRSELFONT01", 3, 0}, {0, 0, 0} };
LoadMessageLine g_lineWindow2Lines1P[] = { {"CHRSELFONT02", 0, 0}, {"CHRSELFONT02", 0, 1}, {0, 0, 0} };
LoadMessageLine g_lineWindow2Lines2P[] = { {"CHRSELFONT02", 1, 0}, {"CHRSELFONT02", 1, 1}, {0, 0, 0} };
LoadMessageLine g_lineWindow2Lines3P[] = { {"CHRSELFONT02", 2, 0}, {"CHRSELFONT02", 2, 1}, {0, 0, 0} };
LoadMessageLine g_lineWindow2Lines4P[] = { {"CHRSELFONT02", 3, 0}, {"CHRSELFONT02", 3, 1}, {0, 0, 0} };
LoadMessageLine g_difficultyLines1P[] = { {"CHRSELFONT15", 0, 0}, {"CHRSELFONT15", 0, 1}, {"CHRSELFONT15", 0, 2}, {0, 0, 0} };
LoadMessageLine g_slotTitleLines1P[] = { {"CHRSELFONT07", 0, 0}, {"CHRSELFONT07", 0, 1}, {0, 0, 0} };
LoadMessageLine g_slotTitleLines2P[] = { {"CHRSELFONT07", 1, 0}, {"CHRSELFONT07", 1, 1}, {0, 0, 0} };
LoadMessageLine g_slotTitleLines3P[] = { {"CHRSELFONT07", 2, 0}, {"CHRSELFONT07", 2, 1}, {0, 0, 0} };
LoadMessageLine g_slotTitleLines4P[] = { {"CHRSELFONT07", 3, 0}, {"CHRSELFONT07", 3, 1}, {0, 0, 0} };
LoadMessageLine g_lowerStatusLines1P[] = { {"CHRSELFONT09", 0, 0}, {0, 0, 0} };
LoadMessageLine g_lowerStatusLines2P[] = { {"CHRSELFONT09", 1, 0}, {0, 0, 0} };
LoadMessageLine g_lowerStatusLines3P[] = { {"CHRSELFONT09", 2, 0}, {0, 0, 0} };
LoadMessageLine g_lowerStatusLines4P[] = { {"CHRSELFONT09", 3, 0}, {0, 0, 0} };
LoadMessageLine g_upperStatusLines1P[] = { {"CHRSELFONT09", 0, 1}, {0, 0, 0} };
LoadMessageLine g_upperStatusLines2P[] = { {"CHRSELFONT09", 1, 1}, {0, 0, 0} };
LoadMessageLine g_upperStatusLines3P[] = { {"CHRSELFONT09", 2, 1}, {0, 0, 0} };
LoadMessageLine g_upperStatusLines4P[] = { {"CHRSELFONT09", 3, 1}, {0, 0, 0} };
LoadMessageLine g_saveArea1Lines1P[] = { {"CHRSELFONT08", 0, 0}, {0, 0, 0} };
LoadMessageLine g_saveArea1Lines2P[] = { {"CHRSELFONT08", 1, 0}, {0, 0, 0} };
LoadMessageLine g_saveArea1Lines3P[] = { {"CHRSELFONT08", 2, 0}, {0, 0, 0} };
LoadMessageLine g_saveArea1Lines4P[] = { {"CHRSELFONT08", 3, 0}, {0, 0, 0} };
LoadMessageLine g_saveArea2Lines1P[] = { {"CHRSELFONT08", 0, 1}, {0, 0, 0} };
LoadMessageLine g_saveArea2Lines2P[] = { {"CHRSELFONT08", 1, 1}, {0, 0, 0} };
LoadMessageLine g_saveArea2Lines3P[] = { {"CHRSELFONT08", 2, 1}, {0, 0, 0} };
LoadMessageLine g_saveArea2Lines4P[] = { {"CHRSELFONT08", 3, 1}, {0, 0, 0} };
LoadMessageLine g_saveArea3Lines1P[] = { {"CHRSELFONT08", 0, 2}, {0, 0, 0} };
LoadMessageLine g_saveArea3Lines2P[] = { {"CHRSELFONT08", 1, 2}, {0, 0, 0} };
LoadMessageLine g_saveArea3Lines3P[] = { {"CHRSELFONT08", 2, 2}, {0, 0, 0} };
LoadMessageLine g_saveArea3Lines4P[] = { {"CHRSELFONT08", 3, 2}, {0, 0, 0} };
LoadMessageLine g_saveArea4Lines1P[] = { {"CHRSELFONT08", 0, 3}, {0, 0, 0} };
LoadMessageLine g_saveArea4Lines2P[] = { {"CHRSELFONT08", 1, 3}, {0, 0, 0} };
LoadMessageLine g_saveArea4Lines3P[] = { {"CHRSELFONT08", 2, 3}, {0, 0, 0} };
LoadMessageLine g_saveArea4Lines4P[] = { {"CHRSELFONT08", 3, 3}, {0, 0, 0} };
LoadMessageLine g_slotNameLines1P[] = { {"CHRSELFONT07", 0, 10}, {0, 0, 0} };
LoadMessageLine g_slotNameLines2P[] = { {"CHRSELFONT07", 1, 10}, {0, 0, 0} };
LoadMessageLine g_slotNameLines3P[] = { {"CHRSELFONT07", 2, 10}, {0, 0, 0} };
LoadMessageLine g_slotNameLines4P[] = { {"CHRSELFONT07", 3, 10}, {0, 0, 0} };
LoadMessageLine g_noCardLines1P[] = { {"CHRSELFONT07", 0, 11}, {0, 0, 0} };
LoadMessageLine g_noCardLines2P[] = { {"CHRSELFONT07", 1, 11}, {0, 0, 0} };
LoadMessageLine g_noCardLines3P[] = { {"CHRSELFONT07", 2, 11}, {0, 0, 0} };
LoadMessageLine g_noCardLines4P[] = { {"CHRSELFONT07", 3, 11}, {0, 0, 0} };
/* the title screen's options window */
LoadMessageLine g_optionHeaderLines[] = { {"TITLEFONT01", 1, 0}, {"TITLEFONT01", 1, 1}, {"TITLEFONT01", 1, 6}, {"TITLEFONT01", 1, 7}, {"TITLEFONT01", 1, 8}, {"TITLEFONT01", 1, 9}, {0, 0, 0} };
LoadMessageLine g_optionCameraLines[] = { {"TITLEFONT01", 1, 3}, {0, 0, 0} };
LoadMessageLine g_optionLightLines[] = { {"TITLEFONT01", 1, 4}, {0, 0, 0} };
LoadMessageLine g_optionCountryLines[] = { {"TITLEFONT01", 1, 5}, {0, 0, 0} };
LoadMessageLine g_optionCountryHeaderLines[] = { {"TITLEFONT01", 1, 2}, {0, 0, 0} };
/* A message of player 1 to 4: the player is in the id's bits 16 and 17 and counts 10000 in the call number. */
#define PLAYER_MESSAGE(player, id, txtCallNo, lines) \
    { ((player) - 1) << 16 | (id), ((player) - 1) * 10000 + (txtCallNo), lines##player##P }
/* The messages every player has, up to those only player 1 gets and behind them. */
#define PLAYER_MESSAGES_BEFORE(player) \
    PLAYER_MESSAGE(player, LOAD_MSG_STATUS_NO_DATA, 116, g_upperStatusLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_CHECK_NO_DATA, 136, g_lowerStatusLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_AREA_1_NO_DATA, 150, g_saveArea1Lines), \
    PLAYER_MESSAGE(player, LOAD_MSG_AREA_2_NO_DATA, 151, g_saveArea2Lines), \
    PLAYER_MESSAGE(player, LOAD_MSG_AREA_3_NO_DATA, 152, g_saveArea3Lines), \
    PLAYER_MESSAGE(player, LOAD_MSG_AREA_4_NO_DATA, 153, g_saveArea4Lines), \
    PLAYER_MESSAGE(player, LOAD_MSG_JOIN, 160, g_lineWindow1Lines), \
    PLAYER_MESSAGE(player, LOAD_MSG_NEW_OR_CALL, 161, g_lineWindow2Lines)
#define PLAYER_MESSAGES_BEHIND(player) \
    PLAYER_MESSAGE(player, LOAD_MSG_ASK_SAVE, 200, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_SAVE_CHOICE, 201, g_messageWindowLines), \
    PLAYER_MESSAGE(player, kFollowUp | LOAD_MSG_SELECT_SAVE_AREA, 204, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_SELECT_KEYS, 300, g_messageAnswerLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_ASK_OVERWRITE, 205, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_OVERWRITE_CHOICE, 208, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_ASK_SAVE_HERE, 211, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_SAVE_HERE_CHOICE, 213, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_SAVED, 216, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_SAVED_CHOICE, 218, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_ASK_LOBBY, 221, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_LOBBY_CHOICE, 222, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_SELECT_DIGIMON, 225, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_SELECT_DIGIMON_TO_CALL, 227, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_DIGIMON_IN_USE, 230, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_ENTER_NAME, 232, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_ASK_NAME, 235, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_NAME_CHOICE, 236, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_PLEASE_WAIT, 239, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_PRESS_START, 240, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_WAIT_FOR_START, 243, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_PRESS_START_NO_CANCEL, 246, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_WAIT_FOR_START_NO_CANCEL, 248, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_KEYS, 250, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_KEYS_WITH_CANCEL, 251, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_SELECT_WHERE_TO_SAVE, 252, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_ASK_DELETE_DATA, 255, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_DELETE_DATA_CHOICE, 257, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_SAVING, 260, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_CALLING, 262, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_DIGIMON_NOT_FOUND, 264, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_CALL_CHOICE, 265, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_WAIT_FOR_PLAYERS_NO_CANCEL, 268, g_messageWindowLines), \
    PLAYER_MESSAGE(player, LOAD_MSG_WAIT_FOR_PLAYERS, 270, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_ASK_CREATE, 1000, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_CREATE_CHOICE, 1002, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_CREATING, 1005, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_ACCESSING, 1007, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_ASK_FORMAT, 1009, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_FORMAT_CHOICE, 1012, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_FORMATTING, 1015, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_SELECT_TO_CALL, 1017, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_CALLING, 1019, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_SAVING, 1021, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_SLOT_NAMES, 1050, g_slotTitleLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_READ_FAILED, 1100, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_WRITE_FAILED, 1102, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_NO_GAME_DATA, 1104, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_DAMAGED, 1106, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_NOT_READY, 1108, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_NOT_INITIALIZED, 1110, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_DATA_DAMAGED, 1112, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_TOO_FULL, 1114, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_TOO_MANY_FILES, 1117, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_NOT_INSERTED, 1119, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_ASK_INSERT, 1120, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_INSERT_CHOICE, 1122, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_ASK_GO_ON_WITHOUT, 1125, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_GO_ON_CHOICE, 1127, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_CHECKING, 1130, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_FORMAT_RUNNING, 1132, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_FORMATTED, 1134, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_SELECT_TO_SAVE, 1144, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_CREATE_TOO_FULL, 1147, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_CANNOT_SAVE, 1150, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_NO_GAME_FILE, 1152, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_CANNOT_CALL, 1154, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_NOT_FORMATTED, 1156, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_FILE_CORRUPTED, 1300, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_ASK_REPLACE_FILE, 1301, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_REPLACE_CHOICE, 1302, g_messageWindowLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_SLOT_EMPTY, 1304, g_noCardLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_SLOT_1, 1200, g_slotNameLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_SLOT_2, 1201, g_slotNameLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_SLOT_1A, 1202, g_slotNameLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_SLOT_1B, 1203, g_slotNameLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_SLOT_1C, 1204, g_slotNameLines), \
    PLAYER_MESSAGE(player, CARD_MSG_PS2 | CARD_MSG_SLOT_1D, 1205, g_slotNameLines)

LoadMessage g_loadMessageTable[] = {
    /* the options window */
    {LOAD_MSG_OPTION_LABELS, 30, g_optionHeaderLines},
    {LOAD_MSG_OPTION_CAMERA_NEAR, 40, g_optionCameraLines},
    {LOAD_MSG_OPTION_CAMERA_FAR, 41, g_optionCameraLines},
    {LOAD_MSG_OPTION_LIGHT_SOFT, 42, g_optionLightLines},
    {LOAD_MSG_OPTION_LIGHT_HARD, 43, g_optionLightLines},
    {LOAD_MSG_OPTION_LANGUAGE_LABEL, 44, g_optionCountryHeaderLines},
    {LOAD_MSG_OPTION_JAPAN, 45, g_optionCountryLines},
    {LOAD_MSG_OPTION_USA, 46, g_optionCountryLines},
    {LOAD_MSG_OPTION_ENGLISH, 47, g_optionCountryLines},
    {LOAD_MSG_OPTION_FRENCH, 48, g_optionCountryLines},
    {LOAD_MSG_OPTION_GERMAN, 49, g_optionCountryLines},
    {LOAD_MSG_OPTION_ITALIAN, 50, g_optionCountryLines},
    {LOAD_MSG_OPTION_SPANISH, 51, g_optionCountryLines},
    PLAYER_MESSAGES_BEFORE(1),
    /* the choice of the difficulty */
    {LOAD_MSG_TWO_DIFFICULTIES, 163, g_lineWindow2Lines1P},
    {LOAD_MSG_THREE_DIFFICULTIES, 165, g_difficultyLines1P},
    {LOAD_MSG_SELECT_DIFFICULTY, 168, g_messageWindowLines1P},
    PLAYER_MESSAGES_BEHIND(1),
    PLAYER_MESSAGES_BEFORE(2),
    PLAYER_MESSAGES_BEHIND(2),
    PLAYER_MESSAGES_BEFORE(3),
    PLAYER_MESSAGES_BEHIND(3),
    PLAYER_MESSAGES_BEFORE(4),
    PLAYER_MESSAGES_BEHIND(4),
    {-1, 0, 0}
};
/* Font names by player (row) and font (column). */
const char *g_loadFontNames[4][20] = {
    {"font000", "font001", "font002", "font003", "font004", "font005", "font006", "font007", "font008", "font009", "font010", "font011", "font012", "font013", "font014", "font015", "font016", "font017", "font018", "font019"},
    {"font100", "font101", "font102", "font103", "font104", "font105", "font106", "font107", "font108", "font109", "font110", "font111", "font112", "font113", "font114", "font115", "font116", "font117", "font118", "font119"},
    {"font200", "font201", "font202", "font203", "font204", "font205", "font206", "font207", "font208", "font209", "font210", "font211", "font212", "font213", "font214", "font215", "font216", "font217", "font218", "font219"},
    {"font300", "font301", "font302", "font303", "font304", "font305", "font306", "font307", "font308", "font309", "font310", "font311", "font312", "font313", "font314", "font315", "font316", "font317", "font318", "font319"}
};
}

/* The first word of a name whose letters behind it are unicode; an older save has the name in Shift-JIS instead. */
enum { NAME_IS_UNICODE = 0xFFFF };

/* A Digimon's save block: the data block of a beNDMWDegiData, one record per property of the
 * save. Items are packed into one word each, and the places of the equipment
 * (powerSocket to subSlot) are indices into deviceFolder; -1 is an empty place. */
struct DegiSaveRecord {
    bool isUse; char pad1[3];
    int unique;
    char digimonName[32];
    unsigned short playerName[16];
    int level, hp, maxHp, mp, maxMp, xdata, bit;
    int deviceFolder[MAX_DEVICES];
    int diskFolder[DISK_COUNT];
    bool cardList[CARD_COUNT]; char pad294[2];
    int bankDevice[BANK_DEVICE_CAPACITY];
    int bankBit;
    int powerSocket[POWER_SOCKET_COUNT];
    int powerPocket[POCKET_COUNT];
    int mainSlot;
    int mainPocket[POCKET_COUNT];
    int subSlot;
    bool baseFlag[STORY_FLAG_COUNT];
    bool baseFlagFolder[KEY_ITEM_COUNT];
    int baseCounter[STORY_COUNTER_COUNT];
    bool baseIsUse[SPECIES_COUNT];
    int baseLevel[SPECIES_COUNT];
    int baseExp[SPECIES_COUNT];
    int baseSkill[SPECIES_COUNT * SKILL_COUNT];
    int baseUpcnt[SPECIES_COUNT * UPCNT_COUNT];
};


namespace Gap {
namespace Bec {

void beNDMWLoadIntf2TextOrder::configure(const char *line, const char *font, const char *text, int align, int color) {
    switch (align) {
    case TEXT_LEFT:
        sendCell(this, line, font, "LEFT", "ALIGN");
        break;
    case TEXT_CENTER:
        sendCell(this, line, font, "CENTER", "ALIGN");
        break;
    case TEXT_RIGHT:
        sendCell(this, line, font, "RIGHT", "ALIGN");
        break;
    }
    switch (color) {
    case TEXT_COLOR_DEFAULT:
        sendCell(this, line, font, "DEFAULTCOLOR");
        break;
    case TEXT_COLOR_CANCEL:
        sendCell(this, line, font, "CANCELCOLOR");
        break;
    case TEXT_COLOR_KEEP:
        break;
    }
    sendCell(this, line, font, text, "TEXTSET");
    sendCell(this, line, font, "SET", "SWITCH");
}

/* Takes a line off the screen. */
void beNDMWLoadIntf2TextOrder::clearLine(const char *line, const char *font) {
    sendCell(this, line, font, "CLR", "SWITCH");
}

void beNDMWLoadIntf2TextOrder::configureFont(const char *line, int player, int fontIndex, const char *text, int align, int color) {
    configure(line, g_loadFontNames[player][fontIndex], text, align, color);
}

void beNDMWLoadIntf2TextOrder::clearFont(const char *line, int player, int fontIndex) {
    clearLine(line, g_loadFontNames[player][fontIndex]);
}

/* Shows the message at `index` of the table: its call number and the text script of its group. */
inline void beNDMWLoadIntf2TextOrder::callText(int index, int group) {
    g_txtCallNo = g_loadMessageTable[index].txtCallNo;
    g_mdlEntity = 0;
    switch (group) {
    case 0:
        _lua->runNamedChunk("txt_mem.lua", 0);
        break;
    case CARD_MSG_PS2:
    case CARD_MSG_GAMECUBE:
    case CARD_MSG_XBOX:
        _lua->runNamedChunk("txt_Tar.lua", 0);
        break;
    }
}

/* Shows a message: clears its lines and runs the script that writes its text; `withFollowUp` also shows the one after it when
 * the table says that it belongs to it. */
void beNDMWLoadIntf2TextOrder::publishIdLines(int messageId, int withFollowUp) {
    int index = -1;
    int entry = 0;
    LoadMessage *message = g_loadMessageTable;
    for (;;) {
        if (message->id == -1) break;
        if ((message->id & kMessageIdMask) == messageId) { index = entry; break; }
        message++;
        entry++;
    }
    if (index != -1) {
        LoadMessageLine *line = g_loadMessageTable[index].lines;
        for (;;) {
            if (line->line == 0) break;
            clearLine(line->line, g_loadFontNames[line->player][line->fontIndex]);
            line++;
        }
        callText(index, messageId & CARD_MSG_SET_MASK);
        if (withFollowUp == 1 && (g_loadMessageTable[index].id & kFollowUp)) {
            callText(++index, messageId & CARD_MSG_SET_MASK);
        }
    }
}

/* Clears the lines of a message. */
void beNDMWLoadIntf2TextOrder::clearIdLines(int messageId) {
    int index = 0;
    LoadMessage *message = g_loadMessageTable;
    for (;;) {
        if ((message->id & kMessageIdMask) == messageId) break;
        message++;
        index++;
    }
    if (index != -1) {
        LoadMessageLine *line = g_loadMessageTable[index].lines;
        for (;;) {
            if (line->line == 0) break;
            clearLine(line->line, g_loadFontNames[line->player][line->fontIndex]);
            line++;
        }
    }
}

/* Writes a text of unicode letters into a cell; a letter the font does not have becomes a question mark. */
void beNDMWLoadIntf2TextOrder::configureUnicode(const char *line, int player, int fontIndex, beUnicodeObj *unicodeText, int align, int color) {

    _messenger->selectGroup("TEXTCTL");
    _messenger->appendObject(unicodeText);
    _messenger->appendInt('?');
    _messenger->dispatchSelected("REPLACEUNKNOWN");
    const char *font = g_loadFontNames[player][fontIndex];
    switch (align) {
    case TEXT_LEFT:
        sendCell(this, line, font, "LEFT", "ALIGN");
        break;
    case TEXT_CENTER:
        sendCell(this, line, font, "CENTER", "ALIGN");
        break;
    case TEXT_RIGHT:
        sendCell(this, line, font, "RIGHT", "ALIGN");
        break;
    }
    _messenger->selectGroup("TEXTCTL");
    _messenger->appendString(line);
    _messenger->appendString(font);
    _messenger->appendObject(unicodeText);
    _messenger->dispatchSelected("TEXTSET");
    sendCell(this, line, font, "SET", "SWITCH");
    switch (color) {
    case TEXT_COLOR_DEFAULT:
        sendCell(this, line, font, "DEFAULTCOLOR");
        return;
    case TEXT_COLOR_CANCEL:
        sendCell(this, line, font, "CANCELCOLOR");
    case TEXT_COLOR_KEEP:
        ;
    }
}

/* What the message window waits for: one of two answers, or the button to read on. The mark on the answer moves and is
 * confirmed by sequences of the window's model; the window takes no input before each has played. */
enum MesKind { MES_QUESTION, MES_READ_ON };
enum QuestionStep { QUESTION_OPEN, QUESTION_INPUT, QUESTION_MOVE_UP, QUESTION_MOVE_DOWN, QUESTION_DECIDE };
enum ReadOnStep { READ_ON_OPEN, READ_ON_INPUT, READ_ON_DECIDE };

/* Plays a sequence of the message window. */
static inline void playWindow(beNDMWLoadIntf2MesWin *window, const char *sequence) {
    window->_messenger->sendNamed("MODELCTRL", "j_chrselmesswin", window->_ramNo, sequence);
}

/* A frame of the message window: the answer or the button, unless a system message ("Please wait") is up, and then the text
 * that was asked for since the last frame. An answer empties the window, sets _isSelect and leaves its number in _curPoint. */
void beNDMWLoadIntf2MesWin::update() {
    if (_isWinOpen == 1) {
        if (_isSystemMes != 1) {
            if (_isCtrl == 1) {
                switch (_kindCtrl) {
                case MES_QUESTION:
                    switch (_statCtrl) {
                    case QUESTION_OPEN:
                        if (_curPoint == 0) {
                            playWindow(this, "SQ_LINESL00");
                        } else {
                            playWindow(this, "SQ_LINESL01");
                        }
                        _statCtrl++;
                        break;
                    case QUESTION_INPUT: {
                        bePadData *pad = _padManager->getPadForPlayer(_ramNo);
                        int trigger = pad->_trigger;
                        int repeat = pad->_repeat;
                        int stick = pad->_lTrg | pad->_lRpt;
                        bool up = true;
                        if (!(stick & STICK_UP) && !((trigger | repeat) & PAD_UP)) up = false;
                        bool down = true;
                        if (!(stick & STICK_DOWN) && !((trigger | repeat) & PAD_DOWN)) down = false;
                        if (up) {
                            if (_curPoint == 1) {
                                _curPoint = 0;
                                playWindow(this, "SQ_LINEUP00");
                                _statCtrl = QUESTION_MOVE_UP;
                            }
                        } else if (down) {
                            if (_curPoint == 0) {
                                _curPoint = 1;
                                playWindow(this, "SQ_LINEDW01");
                                _statCtrl = QUESTION_MOVE_DOWN;
                            }
                        } else if (trigger & PAD_CROSS) {
                            if (_curPoint == 0) {
                                playWindow(this, "SQ_LINEON00");
                            } else {
                                playWindow(this, "SQ_LINEON01");
                            }
                            _statCtrl = QUESTION_DECIDE;
                        }
                        break;
                    }
                    case QUESTION_MOVE_UP:
                        if (isSequencePlaying(_ramNo, "j_chrselmesswin", "SQ_LINEUP00") == 0) _statCtrl = QUESTION_INPUT;
                        break;
                    case QUESTION_MOVE_DOWN:
                        if (isSequencePlaying(_ramNo, "j_chrselmesswin", "SQ_LINEDW01") == 0) _statCtrl = QUESTION_INPUT;
                        break;
                    case QUESTION_DECIDE:
                        if (_curPoint == 0) {
                            if (isSequencePlaying(_ramNo, "j_chrselmesswin", "SQ_LINEON00") == 0) {
                                requestMesErase();
                                _isSelect = 1;
                                _isCtrl = 0;
                            }
                        } else if (isSequencePlaying(_ramNo, "j_chrselmesswin", "SQ_LINEON01") == 0) {
                            requestMesErase();
                            _isSelect = 1;
                            _isCtrl = 0;
                        }
                        break;
                    }
                    break;
                case MES_READ_ON:
                    switch (_statCtrl) {
                    case READ_ON_OPEN:
                        playWindow(this, "SQ_NEXTSL00");
                        _statCtrl++;
                        break;
                    case READ_ON_INPUT:
                        if (_padManager->getPadForPlayer(_ramNo)->_trigger & PAD_CROSS) {
                            playWindow(this, "SQ_NEXTON00");
                            _statCtrl++;
                        }
                        break;
                    case READ_ON_DECIDE:
                        if (isSequencePlaying(_ramNo, "j_chrselmesswin", "SQ_NEXTON00") == 0) {
                            requestMesErase();
                            _isSelect = 1;
                            _isCtrl = 0;
                        }
                        break;
                    }
                    break;
                }
            }
        } else {
            switch (_sysStat) {
            case 0:
                playWindow(this, "SQ_WAIT");
                _sysStat++;
                break;
            case 1:
                break;
            }
        }
        if (_isMesCom == 1) {
            if (_isSystemMes == 1) {
                _textOrder->publishIdLines(_sysMesNo, 1);
            } else if (!_isMesErase) {
                _isDisp = 1;
                _textOrder->publishIdLines(_mesNo, 1);
            } else {
                /* the four lines of the text and the two of the answers */
                int line;
                for (line = 0; line < 4; line++) {
                    _textOrder->clearFont("CHRSELFONT06", _ramNo, line);
                }
                for (line = 4; line < 6; line++) {
                    _textOrder->clearFont("CHRSELFONT16", _ramNo, line - 4);
                }
                _isMesErase = 0;
                _isDisp = 0;
                if (_isWinClose == 1) {
                    _isWinOpen = 0;
                }
            }
            _isMesCom = 0;
        }
    }
}

bool beNDMWLoadIntf2MesWin::isSequencePlaying(int player, const char *target, const char *sequence) {
    _messenger->selectReceivers("MODELCTRL", target, player);
    _messenger->appendString(sequence);
    _messenger->dispatchSelected("ISSEQNAME");
    return _messenger->getBool(0);
}

void beNDMWLoadIntf2MesWin::requestOpen() {
    _isWinOpen = 1;
    _isWinClose = 0;
    _isSelect = 0;
    _isCtrl = 0;
    _isSystemMes = 0;
    _isMesErase = 0;
    _isMesCom = 0;
}

void beNDMWLoadIntf2MesWin::requestClose() {
    requestMesErase();
    _isWinClose = 1;
}

void beNDMWLoadIntf2MesWin::requestMessage(int messageNo) {
    _isMesCom = 1;
    _mesNo = messageNo;
}

void beNDMWLoadIntf2MesWin::requestQuestion(int messageNo, int cursor) {
    _isMesCom = 1;
    _isCtrl = 1;
    _mesNo = messageNo;
    _curPoint = cursor;
    _statCtrl = 0;
    _kindCtrl = MES_QUESTION;
}

void beNDMWLoadIntf2MesWin::requestPrompt(int messageNo) {
    _isMesCom = 1;
    _isCtrl = 1;
    _mesNo = messageNo;
    _statCtrl = 0;
    _kindCtrl = MES_READ_ON;
}

void beNDMWLoadIntf2MesWin::cancel() {
    _isCtrl = 0;
    _messenger->sendNamed("MODELCTRL", "j_chrselmesswin", _ramNo, "SQ_WAIT");
    requestMesErase();
}

/* Whether a question or prompt is still waiting for the player. */
bool beNDMWLoadIntf2MesWin::getIsCtrl()
{
    return _isCtrl;
}

int beNDMWLoadIntf2MesWin::getCurPoint()
{
    return _curPoint;
}

void beNDMWLoadIntf2MesWin::requestMesErase() {
    _isMesErase = 1;
    _isMesCom = 1;
}

void beNDMWLoadIntf2MesWin::requestSystemMessage(int messageNo) {
    _isMesCom = 1;
    _isSystemMes = 1;
    _sysMesNo = messageNo;
    _sysStat = 0;
}

void beNDMWLoadIntf2MesWin::endSystemMessage() {
    _isSystemMes = 0;
    if (_isDisp == 1) {
        if (_isCtrl == 1) {
            switch (_kindCtrl) {
            case MES_QUESTION:
                requestQuestion(_mesNo, _curPoint);
                return;
            case MES_READ_ON:
                requestPrompt(_mesNo);
                return;
            }
        } else {
            requestMessage(_mesNo);
        }
    } else {
        requestMesErase();
    }
}
}
}

/* The interface's const accessor for its memory-card utility; it takes the interface by reference, as
 * a member function takes `this`. The compiler does not reuse a loop guard's read of a const object
 * in the loop's body, so the loop below loads the utility again for each use. */
static inline beNDMWMcUtilCtrl *mcUtilCtrl(const beNDMWLoadCtrl2CommonIntf &intf) { return intf._mcUtilCtrl.p; }

namespace Gap {
namespace Bec {

void beNDMWLoadCtrl2CommonIntf::updateCutConnect() {
    mcUtilCtrl(*this)->update();
    _flagWork->get(0)->_isCutConnect = 0;
    _flagWork->get(1)->_isCutConnect = 0;
    _flagWork->get(2)->_isCutConnect = 0;
    _flagWork->get(3)->_isCutConnect = 0;
    for (int slot = 0; slot < mcUtilCtrl(*this)->_slot->getCount(); slot++) {
        if (!mcUtilCtrl(*this)->_slot->get(slot)->_isConnect) {
            for (int slotPlayer = 0; slotPlayer < _slotSaveData->getCount(); slotPlayer++) {
                if (slot == _slotSaveData->get(slotPlayer)->_connectNO) {
                    igIntList *accessList = _slotSaveData->get(slotPlayer)->_accessPlList.p;
                    for (int k = 0; k < accessList->_count; k++) {
                        _flagWork->get(accessList->get(k))->_isCutConnect = 1;
                    }
                }
            }
        }
    }
}

/* A message about the card stays for three seconds at least, however soon the card is done. */
#define MESSAGE_TIME 3000000000ULL

/* The step functions below count their steps in the stage level the caller names: _sysStat0 to _sysStat3 of the player's work.
 * Storing a level sets the deeper ones back to 0. */
static inline int stageLevel(beNDMWLoadCtrl2CommonIntf *common, int player, int level) {
    int state = 0;
    switch (level) {
    case 0: state = common->_flagWork->get(player)->_sysStat0; break;
    case 1: state = common->_flagWork->get(player)->_sysStat1; break;
    case 2: state = common->_flagWork->get(player)->_sysStat2; break;
    case 3: state = common->_flagWork->get(player)->_sysStat3; break;
    }
    return state;
}

static inline void setStageLevel(beNDMWLoadCtrl2CommonIntf *common, int player, int level, int state) {
    switch (level) {
    case 0: setStage(common->_flagWork->get(player), state); break;
    case 1: setStageStep(common->_flagWork->get(player), state); break;
    case 2: setStageSubStep(common->_flagWork->get(player), state); break;
    case 3: common->_flagWork->get(player)->_sysStat3 = state; break;
    }
}

int beNDMWLoadCtrl2CommonIntf::stepNoticeQuestion(int player, beNDMWLoadIntf2MesWin *mesWin, int promptNo, int questionNo, int cursor, int depth) {
    int result = STEP_RUNNING;
    int state = stageLevel(this, player, depth);
    switch (state) {
    case 0:
        mesWin->requestPrompt(promptNo);
        state++;
        break;
    case 1:
        if (mesWin->getIsCtrl() == 0) {
            state++;
        }
        break;
    case 2:
        mesWin->requestQuestion(questionNo, cursor);
        state++;
        break;
    case 3:
        if (mesWin->getIsCtrl() == 0) {
            int point = mesWin->getCurPoint();
            switch (point) {
            case 0:
                result = STEP_DONE;
                break;
            case 1:
                result = STEP_FAILED;
                break;
            }
        }
        break;
    }
    setStageLevel(this, player, depth, state);
    return result;
}

int beNDMWLoadCtrl2CommonIntf::stepCheckMemoryCard(int player, beNDMWLoadIntf2MesWin *mesWin, int slot, int depth) {
    beNDMWMcUtilCtrl *util;
    int result = STEP_RUNNING;
    int state = stageLevel(this, player, depth);
    switch (state) {
    case 0:
        _mcUtilCtrl->request(CARD_REQUEST_CHECK, slot);
        state++;
        break;
    case 1:
        util = _mcUtilCtrl;
        if (util->_isResult == 1) {
            switch (util->_result) {
            case MC_RESULT_OK: state++; break;
            default: result = STEP_FAILED; break;
            }
        }
        break;
    case 2:
        _mcUtilCtrl->request(CARD_REQUEST_FIND_FILE, slot);
        state++;
        break;
    case 3:
        util = _mcUtilCtrl;
        if (util->_isResult == 1) {
            switch (util->_result) {
            case MC_RESULT_OK: result = STEP_DONE; break;
            default: result = STEP_FAILED; break;
            }
        }
        break;
    }
    setStageLevel(this, player, depth, state);
    return result;
}
}
}

extern "C" {
PlayerModelRow g_playerModelRow[17] = {
    {"p_agumon", "SQ_agumonOPEN", "SQ_p_agumon"},
    {"p_vmon", "SQ_vmonOPEN", "SQ_p_vmon"},
    {"p_girumon", "SQ_girumonOPEN", "SQ_p_girumon"},
    {"p_dorumon", "SQ_dorumonOPEN", "SQ_p_dorumon"},
    {"p_weregaru", "SQ_weregaruOPEN", "SQ_p_weregaru"},
    {"p_hekabut", "SQ_hekabutOPEN", "SQ_p_hekabut"},
    {"p_wargrey", "SQ_wargreyOPEN", "SQ_p_wargrey"},
    {"p_angelr", "SQ_angelrOPEN", "SQ_p_angelr"},
    {"p_beelzeb", "SQ_beelzebOPEN", "SQ_p_beelzeb"},
    {"p_alpha", "SQ_alphaOPEN", "SQ_p_alpha"},
    {"p_bwargrey", "SQ_bwargreyOPEN", "SQ_p_bwargrey"},
    {"p_impdrafm", "SQ_impdrafmOPEN", "SQ_p_impdrafm"},
    {"p_impdrapm", "SQ_impdrapmOPEN", "SQ_p_impdrapm"},
    {"p_metalgaru", "SQ_metalgaruOPEN", "SQ_p_metalgaru"},
    {"p_dukecrim", "SQ_dukecrimOPEN", "SQ_p_dukecrim"},
    {"p_susanoo", "SQ_susanooOPEN", "SQ_p_susanoo"},
    {"", "SQ_nofaceOPEN", "SQ_p_noface"}
};
}

namespace Gap {
namespace Bec {

int beNDMWLoadCtrl2CommonIntf::stepCreateSaveFile(int player, beNDMWLoadIntf2MesWin *mesWin, int slot, int depth) {
    int result = STEP_RUNNING;
    int state = stageLevel(this, player, depth);
    beNDMWMcUtilCtrl *util;
    switch (state) {
    case 0: {
        int messageNo = -1;
        switch (_kindHard) {
        case HARDWARE_PS2: messageNo = playerMessage(player, CARD_MSG_PS2 + CARD_MSG_CREATING); break;
        case HARDWARE_GAMECUBE: messageNo = playerMessage(player, CARD_MSG_GAMECUBE + CARD_MSG_CREATING); break;
        case HARDWARE_XBOX: messageNo = playerMessage(player, CARD_MSG_XBOX + CARD_MSG_CREATING); break;
        }
        mesWin->requestMessage(messageNo);
        _mcUtilCtrl->request(CARD_REQUEST_FREE_SIZE, slot);
        state++;
        break;
    }
    case 1:
        util = _mcUtilCtrl;
        if (util->_isResult == 1) {
            switch (util->_result) {
            case MC_RESULT_OK: state++; break;
            default: result = STEP_FAILED; break;
            }
        }
        break;
    case 2:
        _mcUtilCtrl->request(CARD_REQUEST_MAKE_FILE, slot);
        _inforam->startTimer("MakeDataTime", MESSAGE_TIME);
        state++;
        break;
    case 3:
        if (_mcUtilCtrl->_slot->get(slot)->_isConnect == 1) {
            if (_inforam->isTimerExpired("MakeDataTime") != 1) break;
            state++;
        } else {
            state++;
        }
    case 4:
        util = _mcUtilCtrl;
        if (util->_isResult == 1) {
            switch (util->_result) {
            case MC_RESULT_OK: result = STEP_DONE; break;
            default: result = STEP_FAILED; break;
            }
        }
        break;
    }
    setStageLevel(this, player, depth, state);
    return result;
}

/* Reads the card's four save areas into a record of their own, shared by all players who use the card; `player` is its first
 * user. Names of older saves are turned into unicode. Like all step functions it keeps its step in the player's work record,
 * at the level `depth`, and says each frame whether it is still running, done or has failed. */
enum { READ_REQUEST, READ_WAIT };
int beNDMWLoadCtrl2CommonIntf::stepReadMedia(int player, beNDMWLoadIntf2MesWin *mesWin, int slot, int depth) {
    unsigned short *unicodeText;

    int result = STEP_RUNNING;
    int state = stageLevel(this, player, depth);
    int charIndex;
    switch (state) {
    case READ_REQUEST:
        _mcUtilCtrl->request(CARD_REQUEST_READ, slot);
        state++;
        break;
    case READ_WAIT:
        if (_mcUtilCtrl->_isResult == 1) {
            switch (_mcUtilCtrl->_result) {
            case MC_RESULT_OK: {
                result = STEP_DONE;
                igSmartPointer<beNDMWLoadSlotPlayer> slotPlayer = beNDMWLoadSlotPlayer::_instantiateRefFromPool(userPool(this));
                for (int i = 0; i < SAVE_AREAS; i++) {
                    igSmartPointer<beNDMWDegiData> degi = beNDMWDegiData::_instantiateRefFromPool(userPool(this));
                    slotPlayer->_saveDataList->append(degi);
                }
                slotPlayer->readFromBuffer(_mcUtilCtrl->_svData->_data);
                slotPlayer->_connectNO = slot;
                slotPlayer->_accessPlList->append(player);
                _slotSaveData->append(slotPlayer);
                for (int j = 0; j < SAVE_AREAS; j++) {
                    igSmartPointer<beNDMWDegiData> degi(slotPlayer->_saveDataList->get(j));
                    if (degi->_isUse == 1 && degi->_dmNameUni[0] != NAME_IS_UNICODE) {
                        const char *playerName = degi->_dmName;
                        beFont *font = (beFont *)_insight->getManagerByType(beFont::getClassMeta());
                        igSmartPointer<beUnicodeObj> str(font->convertToUnicode(playerName));
                        unicodeText = str->_buffer;
                        for (charIndex = 0; ; ) {
                            degi->_dmNameUni[charIndex + 1] = unicodeText[charIndex];
                            if (unicodeText[charIndex] == 0) break;
                            charIndex++;
                            if (charIndex >= NAME_LENGTH) break;
                        }
                        for (; charIndex < NAME_LENGTH; charIndex++) {
                            degi->_dmNameUni[charIndex + 1] = 0;
                        }
                        degi->_dmNameUni[0] = NAME_IS_UNICODE;
                    }
                }
                _flagWork->get(player)->_haveSaveData = slotPlayer.p;
                break;
            }
            default:
                result = STEP_FAILED;
                break;
            }
        }
        break;
    }
    setStageLevel(this, player, depth, state);
    return result;
}

int beNDMWLoadCtrl2CommonIntf::stepWriteSaveData(int player, beNDMWLoadIntf2MesWin *mesWin, int slot, int saveIndex, int depth) {
    int result = STEP_RUNNING;
    int state = stageLevel(this, player, depth);
    switch (state) {
    case 0:
        _flagWork->get(player)->_haveSaveData->writeToBuffer(_mcUtilCtrl->_svData->_data, saveIndex, _gameUseData->get(player));
        _mcUtilCtrl->request(CARD_REQUEST_WRITE, slot);
        _inforam->startTimer("SaveDataTime", MESSAGE_TIME);
        state++;
        break;
    case 1:
        if (_mcUtilCtrl->_slot->get(slot)->_isConnect == 1) {
            if (_inforam->isTimerExpired("SaveDataTime") != 1) break;
            state++;
        } else {
            state++;
        }
    case 2: {
        beNDMWMcUtilCtrl *util = _mcUtilCtrl;
        if (util->_isResult == 1) {
            switch (util->_result) {
            case MC_RESULT_OK: result = STEP_DONE; _flagWork->get(player)->_haveSaveData->_saveDataList->get(saveIndex)->copyFrom(_gameUseData->get(player)); break;
            default: result = STEP_FAILED; break;
            }
        }
        break;
    }
    }
    setStageLevel(this, player, depth, state);
    return result;
}

int beNDMWLoadCtrl2CommonIntf::stepFormatMemoryCard(int player, beNDMWLoadIntf2MesWin *mesWin, int slot, int depth) {
    int result = STEP_RUNNING;
    int state = stageLevel(this, player, depth);
    switch (state) {
    case 0:
        _mcUtilCtrl->request(CARD_REQUEST_FORMAT, slot);
        state++;
        _mcUtilCtrl->_isFormatRun = 1;
        break;
    case 1: {
        beNDMWMcUtilCtrl *util = _mcUtilCtrl;
        if (util->_isResult == 1) {
            switch (util->_result) { case MC_RESULT_OK: result = STEP_DONE; break; default: result = STEP_FAILED; break; }
        }
        break;
    }
    }
    setStageLevel(this, player, depth, state);
    return result;
}

/* The frames in which a waiting player's screens still run under "Please wait", so that what moves comes to rest; then they
 * stand still. More when a player gets the turn, fewer, unless a count is running, for an access to the card. */
enum { TURN_WAIT_FRAMES = 60, ACCESS_WAIT_FRAMES = 10 };

/* Gives the turn to one player: he goes on with his screens, the others wait. */
void beNDMWLoadCtrl2CommonIntf::giveCtrlTo(int player) {
    beNDMWLoadSavePlWork *work;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        work = _flagWork->get(i);
        setStage(work, STAGE_WAIT);
        _flagWork->get(i)->_isCtrl = 0;
        _flagWork->get(i)->_sysCount0 = TURN_WAIT_FRAMES;
    }
    work = _flagWork->get(player);
    setStage(work, STAGE_SCREENS);
    _flagWork->get(player)->_isCtrl = 1;
    _flagWork->get(player)->_sysCount0 = 0;
}

/* Has the memory card work of `state` done for one player; the others wait, since there is one card service for all. */
void beNDMWLoadCtrl2CommonIntf::startUtilFor(int player, int state) {
    beNDMWLoadSavePlWork *work;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        work = _flagWork->get(i);
        setStage(work, STAGE_WAIT);
        _flagWork->get(i)->_isCtrl = 0;
        if (_flagWork->get(i)->_sysCount0 <= 0) _flagWork->get(i)->_sysCount0 = ACCESS_WAIT_FRAMES;
    }
    work = _flagWork->get(player);
    setStage(work, state);
    _flagWork->get(player)->_isCtrl = 1;
    _flagWork->get(player)->_sysCount0 = 0;
    _utilUsePlNo = player;
}

void beNDMWLoadCtrl2CommonIntf::removeAccessPlayer(int player) {
    bool found = false;
    beNDMWLoadSlotPlayerList *slotPlayers = _slotSaveData;
    for (int i = slotPlayers->getCount() - 1; i >= 0; i--) {
        beNDMWLoadSlotPlayer *slotPlayer = slotPlayers->get(i);
        for (int j = 0; j < slotPlayer->_accessPlList->getCount(); j++) {
            if (player == slotPlayer->_accessPlList->get(j)) {
                slotPlayer->_accessPlList->remove(j);
                found = true;
                break;
            }
        }
        if (found == true) break;
    }
    if (found == true) {
        for (int i = slotPlayers->getCount() - 1; i >= 0; i--) {
            if (slotPlayers->get(i)->_accessPlList->getCount() == 0) {
                slotPlayers->remove(i);
            }
        }
    }
}
}
}

/* Empties a property list before it is filled again. */
static inline void ClearList(igObjectList *list) {
    if (list->getCount() > 0) {
        list->removeAll();
    }
}

/* A property list's values, copied into the save record. */
static inline void ReadBools(bool *values, const igBoolList *list) {
    for (int i = 0; i < list->getCount(); i++) {
        values[i] = list->get(i);
    }
}

static inline void ReadInts(int *values, const igIntList *list) {
    for (int i = 0; i < list->getCount(); i++) {
        values[i] = list->get(i);
    }
}

/* Where each of the list's first `count` items stands in `folder`, -1 for an empty place. */
static inline void FindIndices(int *indices, igObjectList *folder, const igObjectList *list, int count) {
    for (int i = 0; i < count; i++) {
        igObject *item = list->get(i);
        if (item == 0) {
            indices[i] = -1;
        } else {
            indices[i] = folder->find(item, 0);
        }
    }
}

/* The same for the whole list. */
static inline void FindIndices(int *indices, igObjectList *folder, const igObjectList *list) {
    for (int i = 0; i < list->getCount(); i++) {
        igObject *item = list->get(i);
        if (item == 0) {
            indices[i] = -1;
        } else {
            indices[i] = folder->find(item, 0);
        }
    }
}

/* The same for the list's first place alone. */
static inline void FindFirstIndex(int &index, igObjectList *folder, const igObjectList *list) {
    igObject *item = list->get(0);
    if (item == 0) {
        index = -1;
    } else {
        index = folder->find(item, 0);
    }
}

/* The list's item ids, the rest of `ids` set to -1; `isCut` first cuts the list to `capacity`. */
static inline void ReadIds(int *ids, igObjectList *list, int capacity, bool isCut) {
    if (isCut && list->getCount() > capacity) {
        list->setCount(capacity);
    }
    int i;
    for (i = 0; i < list->getCount(); i++) {
        ids[i] = ((beNDMWItemBase *)list->get(i))->pack();
    }
    for (; i < capacity; i++) {
        ids[i] = -1;
    }
}

/* The lists a Digimon's properties hold. */
static inline igObjectList *FolderList(beDataObjList *player, const char *name) {
    return player->searchObjectList(name)->_data;
}

static inline igBoolList *BoolList(beDataObjList *player, const char *name) {
    return player->searchBoolList(name)->_data;
}

static inline igIntList *IntList(beDataObjList *player, const char *name) {
    return player->searchIntList(name)->_data;
}

namespace Gap {
namespace Bec {

void beNDMWDegiData::copyFrom(beNDMWDegiData *src) {
    memcpy(_data, src->_data, _dataSize);
    updateFieldsFromData();
}

/* Copies out of the block what the load screens show. */
void beNDMWDegiData::updateFieldsFromData() {
    DegiSaveRecord *record = (DegiSaveRecord *)_data;
    _isUse = record->isUse;
    _lv = record->level;
    _hp = record->hp;
    _maxHp = record->maxHp;
    _mp = record->mp;
    _maxMp = record->maxMp;
    _dmkind = record->digimonName;
    _dmName = (const char *)record->playerName;
    /* matching construct: the copy walks its place in the object by hand; written as _dmNameUni[i], two pointer
     * steps change places. */
    int i;
    unsigned short *name = record->playerName;
    i = 0;
    char *place = (char *)this;
    _id = record->unique;
    do {
        unsigned short letter = *name;
        if (letter == 0) break;
        ((beNDMWDegiData *)place)->_dmNameUni[0] = letter;
        i++;
        name++;
        place += sizeof(unsigned short);
    } while (i < NAME_LENGTH + 1);
    for (; i < NAME_LENGTH + 1; i++) {
        _dmNameUni[i] = 0;
    }
}


void beNDMWDegiData::loadFromBuffer(const char *buffer) {
    memcpy(_data, buffer, _dataSize);
    updateFieldsFromData();
}

/* Writes a player of the running game into the save block. */
void beNDMWDegiData::loadFromProperties(beDataObjList *player) {
    DegiSaveRecord *record = (DegiSaveRecord *)_data;
    record->isUse = player->searchBool("ISUSE")->_data;
    record->unique = player->searchInt("UNIQUE")->_data;
    record->level = player->searchInt("LEVEL")->_data;
    record->hp = player->searchInt("HP")->_data;
    record->maxHp = player->searchInt("MHP")->_data;
    record->mp = player->searchInt("MP")->_data;
    record->maxMp = player->searchInt("MMP")->_data;
    igObjectList *names = FolderList(player, "PLAYERNAME");
    if (names->getCount() != 0) {
        igSmartPointer<beUnicodeObj> playerName((beUnicodeObj *)names->get(0));
        const unsigned short *text = playerName->_buffer;
        unsigned short *savedName = record->playerName;
        int i;
        for (i = 0;; i++) {
            savedName[i + 1] = text[i];
            if (text[i] == 0) break;
        }
        for (; i < NAME_LENGTH; i++) {
            savedName[i + 1] = 0;
        }
        savedName[0] = NAME_IS_UNICODE;
    }
    const char *digimonName = player->searchString("DIGIMONNAME")->_data;
    if (digimonName != 0) strcpy(record->digimonName, digimonName);
    record->xdata = player->searchInt("XDATA")->_data;
    record->bit = player->searchInt("BIT")->_data;
    ReadIds(record->deviceFolder, FolderList(player, "DEVICEFOLDER"), MAX_DEVICES, true);
    ReadIds(record->diskFolder, FolderList(player, "DISKFOLDER"), DISK_COUNT, true);
    ReadBools(record->cardList, BoolList(player, "CARDLIST"));
    ReadIds(record->bankDevice, FolderList(player, "BANKDEVICE"), BANK_DEVICE_CAPACITY, false);
    record->bankBit = player->searchInt("BANKBIT")->_data;
    FindIndices(record->powerSocket, FolderList(player, "DEVICEFOLDER"), FolderList(player, "POWERSOCKET"), POWER_SOCKET_COUNT);
    FindIndices(record->powerPocket, FolderList(player, "DEVICEFOLDER"), FolderList(player, "POWERPOCKET"), POCKET_COUNT);
    FindFirstIndex(record->mainSlot, FolderList(player, "DEVICEFOLDER"), FolderList(player, "MAINSLOT"));
    FindIndices(record->mainPocket, FolderList(player, "DEVICEFOLDER"), FolderList(player, "MAINPOCKET"));
    FindFirstIndex(record->subSlot, FolderList(player, "DEVICEFOLDER"), FolderList(player, "SUBSLOT"));
    ReadBools(record->baseFlag, BoolList(player, "BASE_FLAG"));
    ReadBools(record->baseFlagFolder, BoolList(player, "BASE_FLAGFOLDER"));
    ReadInts(record->baseCounter, IntList(player, "BASE_COUNTER"));
    ReadBools(record->baseIsUse, BoolList(player, "BASE_ISUSE"));
    ReadInts(record->baseLevel, IntList(player, "BASE_LEVEL"));
    ReadInts(record->baseExp, IntList(player, "BASE_EXP"));
    ReadInts(record->baseSkill, IntList(player, "BASE_SKILL"));
    ReadInts(record->baseUpcnt, IntList(player, "BASE_UPCNT"));
    updateFieldsFromData();
}
}
}

/* The pool `owner` creates its objects in: its own, or the default selector's. */
static inline igMemoryPool *itemPool(igObject *owner) {
    igMemoryPool *pool = owner->getMemoryPool();
    return g_useOwnerAllocator ? pool : igGetMemoryPool(kIGMemoryPoolHandleUser0);
}

namespace Gap {
namespace Bec {

/* Makes the item of a packed word; its kind says of which class. */
igSmartPointer<igObject> beNDMWDegiData::createItem(int id) {
    int kind = (id >> ITEM_KIND_SHIFT) & ITEM_KIND_MASK;
    if (kind == ITEM_KIND_WEAPON) {
        igSmartPointer<beNDMWItemWeapon> item = beNDMWItemWeapon::_instantiateRefFromPool(itemPool(this));
        item->unpack(id);
        return igSmartPointer<igObject>(item);
    } else if (kind == ITEM_KIND_BLUE_ARMOR) {
        igSmartPointer<beNDMWItemBlueArmor> item = beNDMWItemBlueArmor::_instantiateRefFromPool(itemPool(this));
        item->unpack(id);
        return igSmartPointer<igObject>(item);
    } else if (kind == ITEM_KIND_YELLOW_ARMOR) {
        igSmartPointer<beNDMWItemYellowArmor> item = beNDMWItemYellowArmor::_instantiateRefFromPool(itemPool(this));
        item->unpack(id);
        return igSmartPointer<igObject>(item);
    } else if (kind == ITEM_KIND_ABILITY_CHIP) {
        igSmartPointer<beNDMWItemAbilityChip> item = beNDMWItemAbilityChip::_instantiateRefFromPool(itemPool(this));
        item->unpack(id);
        return igSmartPointer<igObject>(item);
    } else if (kind == ITEM_KIND_DISK) {
        igSmartPointer<beNDMWItemDisk> item = beNDMWItemDisk::_instantiateRefFromPool(itemPool(this));
        item->unpack(id);
        return igSmartPointer<igObject>(item);
    } else {
        return 0;
    }
}

/* The other way: fills a player's record from the save block. Items are made anew from their words, and the equipment is
 * looked up among them. */
void beNDMWDegiData::storeToProperties(beDataObjList *player, beFont *font) {
    DegiSaveRecord *record = (DegiSaveRecord *)_data;
    player->searchBool("ISUSE")->_data = record->isUse;
    player->searchInt("UNIQUE")->_data = record->unique;
    player->searchInt("LEVEL")->_data = record->level;
    player->searchInt("HP")->_data = record->hp;
    player->searchInt("MHP")->_data = record->maxHp;
    player->searchInt("MP")->_data = record->mp;
    player->searchInt("MMP")->_data = record->maxMp;
    char *digimonName = record->digimonName;
    beDataObjString *nameRecord = player->searchString("DIGIMONNAME");
    nameRecord->_data = digimonName;
    igObjectList *playerNameList = player->searchObjectList("PLAYERNAME")->_data;
    ClearList(playerNameList);
    {
    igSmartPointer<beUnicodeObj> nameText = beUnicodeObj::_instantiateRefFromPool(itemPool(this));
    nameText->allocateBuffer(NAME_LENGTH);
    unsigned short *text = nameText->_buffer;
    unsigned short *savedName = record->playerName;
    if (savedName[0] != NAME_IS_UNICODE) {
        igSmartPointer<beUnicodeObj> converted(font->convertToUnicode(_dmName));
        unsigned short *convertedText = converted->_buffer;
        int i = 0;
        for (; i < NAME_LENGTH; i++) {
            text[i] = convertedText[i];
            if (convertedText[i] == 0)
                break;
        }
        for (; i < NAME_LENGTH; i++)
            text[i] = 0;
    } else {
        int i = 0;
        for (; i < NAME_LENGTH; i++) {
            text[i] = (savedName + 1)[i];
            if (text[i] == 0)
                break;
        }
        for (; i < NAME_LENGTH; i++)
            text[i] = 0;
    }
    playerNameList->append(nameText);
    }
    player->searchInt("XDATA")->_data = record->xdata;
    player->searchInt("BIT")->_data = record->bit;
    igObjectList *deviceFolderList = player->searchObjectList("DEVICEFOLDER")->_data;
    ClearList(deviceFolderList);
    for (int i = 0; i < MAX_DEVICES; i++) {
        int id = record->deviceFolder[i];
        if (id == -1)
            break;
        igSmartPointer<igObject> item(createItem(id));
        deviceFolderList->append(item);
    }
    igObjectList *diskFolderList = player->searchObjectList("DISKFOLDER")->_data;
    ClearList(diskFolderList);
    for (int i = 0; i < DISK_COUNT; i++) {
        int id = record->diskFolder[i];
        if (id == -1)
            break;
        igSmartPointer<igObject> item(createItem(id));
        diskFolderList->append(item);
    }
    igBoolList *cardList = player->searchBoolList("CARDLIST")->_data;
    for (int i = 0; i < CARD_COUNT; i++) {
        bool value = record->cardList[i];
        cardList->set(i, value);
    }
    igObjectList *bankDeviceList = player->searchObjectList("BANKDEVICE")->_data;
    ClearList(bankDeviceList);
    for (int i = 0; i < BANK_DEVICE_CAPACITY; i++) {
        int id = record->bankDevice[i];
        if (id == -1)
            break;
        igSmartPointer<igObject> item(createItem(id));
        bankDeviceList->append(item);
    }
    player->searchInt("BANKBIT")->_data = record->bankBit;
    igObjectList *powerSocketList = player->searchObjectList("POWERSOCKET")->_data;
    ClearList(powerSocketList);
    for (int i = 0; i < POWER_SOCKET_COUNT; i++) {
        int index = record->powerSocket[i];
        if (index != -1) {
            igSmartPointer<igObject> item(player->searchObjectList("DEVICEFOLDER")->_data->get(index));
            powerSocketList->append(item);
        } else {
            powerSocketList->append(0);
        }
    }
    igObjectList *powerPocketList = player->searchObjectList("POWERPOCKET")->_data;
    ClearList(powerPocketList);
    for (int i = 0; i < POCKET_COUNT; i++) {
        int index = record->powerPocket[i];
        if (index != -1) {
            igSmartPointer<igObject> item(player->searchObjectList("DEVICEFOLDER")->_data->get(index));
            powerPocketList->append(item);
        } else {
            powerPocketList->append(0);
        }
    }
    igObjectList *mainSlotList = player->searchObjectList("MAINSLOT")->_data;
    ClearList(mainSlotList);
    {
        int index = record->mainSlot;
        if (index != -1) {
            igSmartPointer<igObject> item(player->searchObjectList("DEVICEFOLDER")->_data->get(index));
            mainSlotList->append(item);
        } else {
            mainSlotList->append(0);
        }
    }
    igObjectList *mainPocketList = player->searchObjectList("MAINPOCKET")->_data;
    ClearList(mainPocketList);
    for (int i = 0; i < POCKET_COUNT; i++) {
        int index = record->mainPocket[i];
        if (index != -1) {
            igSmartPointer<igObject> item(player->searchObjectList("DEVICEFOLDER")->_data->get(index));
            mainPocketList->append(item);
        } else {
            mainPocketList->append(0);
        }
    }
    igObjectList *subSlotList = player->searchObjectList("SUBSLOT")->_data;
    int subSlotIndex = record->subSlot;
    ClearList(subSlotList);
    if (subSlotIndex != -1) {
        igSmartPointer<igObject> item(player->searchObjectList("DEVICEFOLDER")->_data->get(subSlotIndex));
        subSlotList->append(item);
    } else {
        subSlotList->append(0);
    }
    igBoolList *baseFlagList = player->searchBoolList("BASE_FLAG")->_data;
    for (int i = 0; i < STORY_FLAG_COUNT; i++) {
        bool value = record->baseFlag[i];
        baseFlagList->set(i, value);
    }
    igBoolList *baseFlagFolderList = player->searchBoolList("BASE_FLAGFOLDER")->_data;
    for (int i = 0; i < KEY_ITEM_COUNT; i++) {
        bool value = record->baseFlagFolder[i];
        baseFlagFolderList->set(i, value);
    }
    igIntList *baseCounterList = player->searchIntList("BASE_COUNTER")->_data;
    for (int i = 0; i < STORY_COUNTER_COUNT; i++) {
        int value = record->baseCounter[i];
        baseCounterList->set(i, value);
    }
    igBoolList *baseIsUseList = player->searchBoolList("BASE_ISUSE")->_data;
    for (int i = 0; i < SPECIES_COUNT; i++) {
        bool value = record->baseIsUse[i];
        baseIsUseList->set(i, value);
    }
    igIntList *baseLevelList = player->searchIntList("BASE_LEVEL")->_data;
    for (int i = 0; i < SPECIES_COUNT; i++) {
        int value = record->baseLevel[i];
        baseLevelList->set(i, value);
    }
    igIntList *baseExpList = player->searchIntList("BASE_EXP")->_data;
    for (int i = 0; i < SPECIES_COUNT; i++) {
        int value = record->baseExp[i];
        baseExpList->set(i, value);
    }
    igIntList *baseSkillList = player->searchIntList("BASE_SKILL")->_data;
    for (int i = 0; i < SPECIES_COUNT * SKILL_COUNT; i++) {
        int value = record->baseSkill[i];
        baseSkillList->set(i, value);
    }
    igIntList *baseUpcntList = player->searchIntList("BASE_UPCNT")->_data;
    for (int i = 0; i < SPECIES_COUNT * UPCNT_COUNT; i++) {
        baseUpcntList->set(i, record->baseUpcnt[i]);
    }
}

void beNDMWLoadSlotPlayer::writeToBuffer(char *buffer, int replaceIndex, beNDMWDegiData *replacement) {
    char *position = buffer;
    int size;
    const char *data;
    for (int i = 0; i < _saveDataList->getCount(); i++) {
        if (i == replaceIndex) {
            data = replacement->_data;
            size = replacement->_dataSize;
        } else {
            data = _saveDataList->get(i)->_data;
            size = _saveDataList->get(i)->_dataSize;
        }
        memcpy(position, data, size);
        position += size;
    }
}

void beNDMWLoadSlotPlayer::readFromBuffer(const char *buffer) {
    for (int i = 0; i < _saveDataList->getCount(); i++) {
        _saveDataList->get(i)->loadFromBuffer(buffer);
        buffer += _saveDataList->get(i)->_dataSize;
    }
}

/* Makes a record for each memory card slot of the console. On the PS2 that is slot 1, or 1-A of a multitap, then slot 2, 1-B,
 * 1-C and 1-D. */
void beNDMWMcUtilCtrl::init(beMessenger *messenger, int kindHard) {
    int i;

    _messenger = messenger;
    _isRun = 0;
    _isResult = 0;
    _isRdy = 0;
    switch (kindHard) {
    case HARDWARE_PS2:
        for (i = 0; i < PS2_CARD_SLOTS; i++) {
            igSmartPointer<beNDMWMcSlotPS2> slot = beNDMWMcSlotPS2::_instantiateRefFromPool(userPool(this));
            _slot->append(slot);
        }
        return;
    case HARDWARE_GAMECUBE:
        for (i = 0; i < GAMECUBE_CARD_SLOTS; i++) {
            igSmartPointer<beNDMWMcSlotGC> slot = beNDMWMcSlotGC::_instantiateRefFromPool(userPool(this));
            _slot->append(slot);
        }
        return;
    case HARDWARE_XBOX:
        for (i = 0; i < XBOX_CARD_SLOTS; i++) {
            igSmartPointer<beNDMWMcSlotXbox> slot = beNDMWMcSlotXbox::_instantiateRefFromPool(userPool(this));
            _slot->append(slot);
        }
        break;
    }
}

/* The version the save files are written with. */
enum { SAVE_VERSION = 4 };

/* Starts the memory card service. Without one (_isUseUtil 0) every request succeeds at once. */
void beNDMWMcUtilCtrl::generate() {
    _messenger->selectReceivers("SAVEUTILITY", 0, -1);
    _messenger->appendInt(SAVE_VERSION);
    _messenger->dispatchSelected("GENERATE");
    if (_messenger->getBoolCount() > 0) {
        _isUseUtil = 1;
    } else {
        _isUseUtil = 0;
    }
}

bool beNDMWMcUtilCtrl::checkReady() {
    bool ready = false;
    if (_isUseUtil == 1) {
        _messenger->sendNamed("SAVEUTILITY", 0, -1, "ISRDY");
        if (_messenger->getBool(0) == 1) {
            _isRdy = 1;
            ready = true;
        }
    } else {
        _isRdy = 1;
        ready = true;
    }
    return ready;
}

void beNDMWMcUtilCtrl::remove() {
    if (_isUseUtil == 1) {
        _messenger->sendNamed("SAVEUTILITY", 0, -1, "REMOVE");
    }
}

bool beNDMWMcUtilCtrl::isRemoved() {
    bool removed = false;
    if (_isUseUtil == 1) {
        _messenger->sendNamed("SAVEUTILITY", 0, -1, "ISRDY");
        if (_messenger->getBool(0) == 0) {
            removed = true;
        }
    } else {
        removed = true;
    }
    return removed;
}

void beNDMWMcUtilCtrl::request(int kind, int slot) {
    _tgCon = slot;
    _kind = kind;
    _result = 0;
    _isResult = 0;
    _isRun = 1;
    _isFormatRun = 0;
    setState(this, 0);
}
void beNDMWMcUtilCtrl::update() {
    if (_isRdy == 1) {
        if (_isUseUtil == 1) {
            _messenger->sendNamed("SAVEUTILITY", 0, -1, "GETDELIVER");
            beSvDeliver *deliver = (beSvDeliver *)_messenger->getObject(0);
            for (int i = 0; i < _slot->getCount(); i++) {
                if (deliver->_actConnect->get(i) == 1) {
                    _slot->get(i)->_isConnect = true;
                    _slot->get(i)->_totalSize = deliver->_totalSizeList->get(i);
                    _slot->get(i)->_freeSize = deliver->_freeSizeList->get(i);
                    if (deliver->_formatList->get(i) == 1) {
                        _slot->get(i)->_isFormat = true;
                    } else {
                        _slot->get(i)->_isFormat = false;
                    }
                } else {
                    _slot->get(i)->_isConnect = false;
                }
            }
            if (deliver->_useMtap == 1) {
                _isMtap = 1;
            } else {
                _isMtap = 0;
            }
        } else {
            _isMtap = 1;
            for (int i = 0; i < _slot->getCount(); i++) {
                _slot->get(i)->_isConnect = true;
            }
        }
    }
    if (_isRun == 1) {
        if (_isUseUtil == 1) {
            switch (_st0) {
            default:
                break;
            case 0:
                switch (_kind) {
                case CARD_REQUEST_MAKE_FILE:
                    memset(_svData->_data, 0, _svData->_size);
                    _messenger->selectReceivers("SAVEUTILITY", 0, -1);
                    _messenger->appendInt(_tgCon);
                    _messenger->appendObject(_svData);
                    _messenger->dispatchSelected("REQUEST_FILEMAKE");
                    break;
                case CARD_REQUEST_FIND_FILE:
                    _messenger->selectReceivers("SAVEUTILITY", 0, -1);
                    _messenger->appendInt(_tgCon);
                    _messenger->dispatchSelected("REQUEST_FILEFIND");
                    break;
                case CARD_REQUEST_FORMAT:
                    _messenger->selectReceivers("SAVEUTILITY", 0, -1);
                    _messenger->appendInt(_tgCon);
                    _messenger->dispatchSelected("REQUEST_FORMAT");
                    break;
                case CARD_REQUEST_CHECK:
                    _messenger->selectReceivers("SAVEUTILITY", 0, -1);
                    _messenger->appendInt(_tgCon);
                    _messenger->dispatchSelected("REQUEST_USE_CHECK");
                    break;
                case CARD_REQUEST_READ:
                    _messenger->selectReceivers("SAVEUTILITY", 0, -1);
                    _messenger->appendInt(_tgCon);
                    _messenger->appendObject(_svData);
                    _messenger->dispatchSelected("REQUEST_READ_MEDIA");
                    break;
                case CARD_REQUEST_WRITE:
                    _messenger->selectReceivers("SAVEUTILITY", 0, -1);
                    _messenger->appendInt(_tgCon);
                    _messenger->appendObject(_svData);
                    _messenger->dispatchSelected("REQUEST_WRITE_MEDIA");
                    break;
                case CARD_REQUEST_FREE_SIZE:
                    _messenger->selectReceivers("SAVEUTILITY", 0, -1);
                    _messenger->appendInt(_tgCon);
                    _messenger->dispatchSelected("REQUEST_GETFREESIZE");
                    break;
                case CARD_REQUEST_REPORT:
                    _messenger->selectReceivers("SAVEUTILITY", 0, -1);
                    _messenger->appendInt(_tgCon);
                    _messenger->dispatchSelected("REPORT_GAMEDATA");
                    break;
                }
                nextState(this);
                break;
            case 1:
                _messenger->sendNamed("SAVEUTILITY", 0, -1, "ISBUSY");
                if (_messenger->getBool(0) == 0) {
                    nextState(this);
                }
                break;
            case 2:
                _messenger->sendNamed("SAVEUTILITY", 0, -1, "GETRESULT");
                _result = _messenger->getInt(0);
                _isRun = 0;
                _isResult = 1;
                nextState(this);
                break;
            case 3:
                break;
            }
        } else {
            _result = MC_RESULT_OK;
            _isRun = 0;
            _isResult = 1;
        }
    }
}

void beNDMWLoadCtrl2::prepare() {
    if (_padManager == 0) {
        _padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
    }
}
/* The states of the title's and the lobby's character screens for up to four players, and the steps of each. */
enum LoadCtrlState { CTRL_IDLE, CTRL_START_CARDS, CTRL_SCREENS, CTRL_LEAVE };
enum StartCardsStep { CARDS_START, CARDS_WAIT_READY };
enum ScreensStep { SCREENS_BACKGROUND, SCREENS_FADE_IN, SCREENS_GENERATE, SCREENS_RUN, SCREENS_CLOSE };
enum FadeInPhase { FADE_IN_BACKGROUND, FADE_IN_START, FADE_IN_WAIT };
enum ClosePhase { CLOSE_ASK_PLAYERS, CLOSE_WAIT_PLAYERS, CLOSE_FADE_OUT, CLOSE_WAIT_BACKGROUND, CLOSE_HAND_OVER };
enum LeaveStep { LEAVE_STOP_CARDS, LEAVE_NEXT_STAGE };
/* The entrances of stagML11: a new game starts at the first, who comes back from the lobby's screen at the fifth. */
enum { ENTRANCE_NEW_GAME = 0, ENTRANCE_FROM_SCREEN = 4 };

/* Runs the screens as a whole: starts the card service, opens the background and a screen for every player
 * (beNDMWLoadIntf2 does the work of each), waits until the first player ends them, has them all closed, hands the chosen data
 * over to the game and goes on to the lobby. */
void beNDMWLoadCtrl2::updateRam(beBaseInfoRam *ram) {

    if (ram->_dataList == 0) return;
    beNDMWLoadCtrl2CtrlData *ctrl = (beNDMWLoadCtrl2CtrlData *)ram->getData("CTRL");
    beNDMWLoadCtrl2CommonIntf *intf = (beNDMWLoadCtrl2CommonIntf *)ram->getData("COMMONINTF");
    int readyCount;
    switch (ctrl->_st0) {
    case CTRL_IDLE:
        break;
    case CTRL_START_CARDS:
        switch (ctrl->_st1) {
        case CARDS_START:
            intf->_mcUtilCtrl->generate();
            nextStep(ctrl);
            break;
        case CARDS_WAIT_READY:
            if (intf->_mcUtilCtrl->checkReady() == 1) {
                setState(ctrl, CTRL_SCREENS);
            }
            break;
        }
        break;
    case CTRL_SCREENS:
        switch (ctrl->getSt1()) {
        case SCREENS_BACKGROUND:
            _messenger->sendNamed("MODELCTRL", "j_chrselback", 0, "GENERATE");
            _messenger->sendNamed("MODELCTRL", "j_chrselback", 0, "SQ_OPEN");
            nextStep(ctrl);
            break;
        case SCREENS_FADE_IN:
            switch (ctrl->_st2) {
            case FADE_IN_BACKGROUND:
                _messenger->selectReceivers("MODELCTRL", "j_chrselback", 0);
                _messenger->appendString("SQ_OPEN");
                _messenger->dispatchSelected("ISSEQNAME");
                if (_messenger->getBool(0) == 0) {
                    if (ctrl->_isTitle == 1) {
                        nextSubStep(ctrl);
                    } else {
                        nextStep(ctrl);
                    }
                }
                break;
            case FADE_IN_START:
                _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0, "ISRUN");
                if (_messenger->getBool(0) == 1) {
                    _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0, "SQ_WTIN60");
                }
                nextSubStep(ctrl);
                break;
            case FADE_IN_WAIT:
                _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0, "ISRUN");
                if (_messenger->getBool(0) == 0) {
                    nextStep(ctrl);
                }
                break;
            }
            break;
        case SCREENS_GENERATE:
            _messenger->sendNamed("LOADINTF2_ALL", 0, -1, "GENERATE");
            nextStep(ctrl);
            break;
        case SCREENS_RUN:
            switch (intf->_intfStat) {
            case INTF_RUNNING:
                intf->updateCutConnect();
                break;
            case INTF_UNUSED:
                break;
            case INTF_ENDED:
                nextStep(ctrl);
                break;
            }
            break;
        case SCREENS_CLOSE:
            switch (ctrl->_st2) {
            case CLOSE_ASK_PLAYERS: {
                int i = 0;
                do {
                    intf->_flagWork->get(i)->_isClose = 0;
                    beNDMWLoadSavePlWork *work = intf->_flagWork->get(i);
                    i++;
                    setStage(work, STAGE_CLOSE);
                } while (i < MAX_PLAYERS);
                nextSubStep(ctrl);
                break;
            }
            case CLOSE_WAIT_PLAYERS: {
                bool allClosed = true;
                for (int j = 0; j < MAX_PLAYERS; j++) {
                    if (intf->_flagWork->get(j)->_isClose != 1) {
                        allClosed = false;
                        break;
                    }
                }
                if (allClosed == 1) {
                    nextSubStep(ctrl);
                }
                break;
            }
            case CLOSE_FADE_OUT:
                _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0, "GENERATE");
                _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0, "SQ_BLOUT30");
                _messenger->sendNamed("MODELCTRL", "j_chrselback", 0, "SQ_CLOSE");
                nextSubStep(ctrl);
                break;
            case CLOSE_WAIT_BACKGROUND:
                _messenger->sendNamed("MODELCTRL", "j_chrselback", 0, "ISRUN");
                if (_messenger->getBool(0) == 0) {
                    nextSubStep(ctrl);
                }
                break;
            case CLOSE_HAND_OVER: {
                _messenger->sendNamed("LOADINTF2_ALL", 0, -1, "SETSELECT_DATA");
                readyCount = 0;
                for (int k = 0; k < MAX_PLAYERS; k++) {
                    if (intf->_flagWork->get(k)->_isRdy == 1) readyCount++;
                }
                _messenger->sendGroup("GAMERAM", "GETCOMMON");
                beDataObjList *common = (beDataObjList *)_messenger->getObject(0);
                common->searchInt("NINZU")->_data = readyCount;
                if (ctrl->_isTitle == 1) {
                    common->searchInt("DIFFICULTY")->_data = intf->_difficultMode;
                    common->searchInt("CAMERAMODE")->_data = _cameraMode;
                    common->searchInt("LIGHTMODE")->_data = _lightMode;
                    _messenger->sendGroup("TITLE2", "GAMESTART");
                }
                setState(ctrl, CTRL_LEAVE);
                break;
            }
            }
            break;
        }
        break;
    case CTRL_LEAVE:
        switch (ctrl->_st1) {
        case LEAVE_STOP_CARDS:
            intf->_mcUtilCtrl->remove();
            nextStep(ctrl);
            break;
        case LEAVE_NEXT_STAGE:
            if (intf->_mcUtilCtrl->isRemoved() == 1) {
                if (!ctrl->_isTitle) {
                    _messenger->selectReceivers("PLAYERPOINT", 0, -1);
                    _messenger->appendInt(ENTRANCE_FROM_SCREEN);
                    _messenger->dispatchSelected("SETGENERATEPOS");
                } else {
                    g_mdlEntity = 0;
                    ((beLua *)_insight->getManagerByType(beLua::getClassMeta()))->runNamedChunk("gameStart.lua", 0);
                    _messenger->selectReceivers("PLAYERPOINT", 0, -1);
                    _messenger->appendInt(ENTRANCE_NEW_GAME);
                    _messenger->dispatchSelected("SETGENERATEPOS");
                }
                _messenger->selectGroup("STAGECTL");
                _messenger->appendString("stagML11");
                _messenger->dispatchSelected("NEXTSTAGE");
                nextState(ctrl);
            }
            break;
        }
        break;
    }
}

igMetaObject *beNDMWLoadCtrl2::getInfoMeta()
{
    return beNDMWLoadCtrl2Info::getClassMeta();
}

/* Registers the load controller with its messenger as the LOADCTRL2 receiver. */
void beNDMWLoadCtrl2::onAddRam(beBaseInfoRam *info)
{
    _messenger->registerReceiverFromInfo(info, "LOADCTRL2");
}

/* GENERATE_TITLE opens the screens from the title, with the camera and light of the options, and resets the data of all four
 * players; GENERATE opens them in the lobby and resets only the data of those who do not play yet. Both make the control
 * record and the record the four screens share, once. GETCOMMON answers with the shared record. */
bool beNDMWLoadCtrl2::onMessage(beBaseInfoRam *ram, beMessengerWork *info) {
    int message;
    int j;
    message = _messenger->resolveEnumValue(getMessageMetaEnum(), info->_message);
    int i;
    if (message == GENERATE || message == GENERATE_TITLE) {
        if (message == GENERATE_TITLE) {
            if (_messenger->getIntCount() > 0) {
                _cameraMode = _messenger->getInt(0);
                _lightMode = _messenger->getInt(1);
            } else {
                _cameraMode = 0;
                _lightMode = 0;
            }
        }
        if (ram->_dataList == 0) {
            igSmartPointer<beBaseInfoDataList> list = beBaseInfoDataList::_instantiateRefFromPool(userPool(this));
            ram->_dataList = list;
            {
            igSmartPointer<beNDMWLoadCtrl2CtrlData> ctrl = beNDMWLoadCtrl2CtrlData::_instantiateRefFromPool(userPool(this));
            ram->_dataList->append(ctrl);
            /* matching construct: the first state through a plain pointer; through ctrl, 8 words. */
            beNDMWLoadCtrl2CtrlData *newCtrl = ctrl;
            i = 1; /* also the first player after the one who is in the lobby */
            setState(newCtrl, i);
            if (message == GENERATE_TITLE) {
                ctrl->_isTitle = i;
                for (j = 0; j < MAX_PLAYERS; j++) {
                    _messenger->selectGroup("GAMERAM");
                    _messenger->appendInt(j);
                    _messenger->dispatchSelected("GAMEDATAINIT");
                }
            } else {
                do {
                    _messenger->selectGroup("GAMERAM");
                    _messenger->appendInt(i);
                    _messenger->dispatchSelected("GETPLAYER");
                    if (((beDataObjList *)_messenger->getObject(0))->searchBool("ISUSE")->_data != 1) {
                        _messenger->selectGroup("GAMERAM");
                        _messenger->appendInt(i);
                        _messenger->dispatchSelected("GAMEDATAINIT");
                    }
                    i++;
                } while (i < MAX_PLAYERS);
                ctrl->_isTitle = 0;
            }
            }
            {
            igSmartPointer<beNDMWLoadCtrl2CommonIntf> common = beNDMWLoadCtrl2CommonIntf::_instantiateRefFromPool(userPool(this));
            beSystem *system = (beSystem *)_insight->getManagerByType(beSystem::getClassMeta());
            common->_system = system;
            common->_inforam = ram;
            common->_insight = _insight;
            if (message == GENERATE_TITLE) {
                common->_isTitle = 1;
            }
            for (int i = 0; i < MAX_PLAYERS; i++) {
                {
                igSmartPointer<beNDMWDegiData> degi = beNDMWDegiData::_instantiateRefFromPool(userPool(this));
                common->_gameUseData->append(degi);
                }
                {
                igSmartPointer<beNDMWLoadSavePlWork> flag = beNDMWLoadSavePlWork::_instantiateRefFromPool(userPool(this));
                common->_flagWork->append(flag);
                }
            }
            common->_kindHard = HARDWARE_PS2;
            common->_mcUtilCtrl->init(_messenger, HARDWARE_PS2);
            ram->_dataList->append(common);
            }
        }
        return 1;
    }
    if (ram->_dataList == 0) return 1;
    ram->getData("CTRL");
    switch (message) {
    case CLOSE_WIN:
        return 1;
    case GETCOMMON:
        if (_messenger->getObjectCount() == 0) {
            _messenger->appendObject(ram->getData("COMMONINTF"));
        }
        return 1;
    default:
        return 0;
    }
}
}
}
