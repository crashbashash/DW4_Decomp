#include "dw4/game/beDataObjBool.h"
#include "dw4/game/beDataObjBoolList.h"
#include "dw4/game/beDataObjInt.h"
#include "dw4/game/beDataObjIntList.h"
#include "dw4/game/beDataObjObjectList.h"
#include "dw4/game/beDataObjStringList.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/bePadManager.h"
#include "dw4/game/ndmw/beNDMWItemAbilityChip.h"
#include "dw4/game/ndmw/beNDMWItemDisk.h"
#include "dw4/game/ndmw/beNDMWItemRevisionPocketBase.h"
#include "dw4/game/ndmw/beNDMWShopCtrl00.h"
#include "dw4/game/ndmw/beNDMWShopCtrl10.h"
#include "dw4/game/ndmw/beNDMWShopCtrl30.h"
#include "dw4/game/ndmw/beNDMWShopCtrl40.h"
#include "dw4/game/ndmw/beNDMWShopCtrl50.h"
#include "dw4/game/ndmw/beNDMWShopCtrlA0.h"
#include "dw4/game/ndmw/beNDMWShopCtrlA1.h"
#include "dw4/game/ndmw/beNDMWShopCtrlA2.h"
#include "dw4/game/ndmw/beNDMWShopCtrlDeviceSell.h"
#include "dw4/game/ndmw/beNDMWShopCtrlDigilabo.h"
#include "dw4/game/ndmw/beNDMWShopCtrlDiskSell.h"
#include "dw4/game/ndmw/beNDMWShopCtrlEditBit.h"
#include "dw4/game/ndmw/beNDMWShopCtrlEvolve.h"
#include "dw4/game/ndmw/beNDMWShopCtrlSales.h"
#include "dw4/game/ndmw/beNDMWShopCtrlSell.h"
#include "dw4/game/ndmw/beNDMWShopCtrlXdataChip.h"
#include "dw4/game/ndmw/beNDMWShopDevice.h"
#include "dw4/game/ndmw/beNDMWShopJunk.h"
#include "dw4/game/ndmw/beNDMWShopSelect00.h"
#include "dw4/game/ndmw/beNDMWShopSelect01.h"
#include "dw4/game/ndmw/beNDMWShopSelect02.h"
#include "dw4/game/ndmw/beNDMWShopSelect03.h"
#include "dw4/game/ndmw/beNDMWShopSelect11.h"
#include "dw4/game/ndmw/beNDMWShopSelect34.h"
#include "dw4/game/ndmw/beNDMWShopSelect52.h"
#include "dw4/game/ndmw/beNDMWShopSelectA0.h"
#include "dw4/game/ndmw/beNDMWShopSelectB0.h"
#include "dw4/game/ndmw/beNDMWShopTitle00.h"
#include "dw4/game/ndmw/beNDMWShopTitle01.h"
#include "dw4/game/ndmw/beNDMWShopTitle03.h"
#include "dw4/game/ndmw/beNDMWStatus.h"
#include "dw4/game/ndmw/beNDMWStatusCtrlD0.h"
#include "dw4/game/ndmw/beNDMWStatusCtrlEquip.h"
#include "dw4/game/ndmw/beNDMWStatusSelectE1.h"
#include "dw4/game/ndmw/beNDMWStatusTitle01.h"
#include "dw4/game/ndmw/beNDMWStatusTitle02.h"
#include "dw4/game/ndmw/itemKind.h"
#include "dw4/game/ndmw/playerLists.h"
#include "dw4/game/gameLimits.h"
#include "dw4/game/padBits.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec3f.h"

#include "dw4/core/igInternalStringPool.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/listAppend.h"
#include "dw4/game/ndmw/beNDMWWindow.h"
#include "dw4/game/ndmw/shopMessages.h"
#include "dw4/game/ndmw/shopRules.h"
#include "dw4/game/ndmw/textFields.h"
#include "dw4/game/ndmw/statusMessages.h"
#include "dw4/game/ndmw/windowMessages.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igStringObj.h"
#include "dw4/game/stateSteps.h"
#include <stdio.h>
#include <string.h>

static const char *g_fontNames[12] = {
    "font000", "font001", "font002", "font003", "font004", "font005",
    "font006", "font007", "font008", "font009", "font010", "font011",
};
/* The two text-element names of one stat row: its label and its value. */
struct StatRowNames {
    const char *label;
    const char *value;
};
enum { EVOLVE_STAT_ROWS = 16 };
static StatRowNames g_evolveStatRowTexts[EVOLVE_STAT_ROWS] = {
    {"font000", "font030"}, {"font001", "font031"}, {"font010", "font040"}, {"font011", "font041"},
    {"font012", "font042"}, {"font013", "font043"}, {"font014", "font044"}, {"font020", "font050"},
    {"font021", "font051"}, {"font022", "font052"}, {"font023", "font053"}, {"font024", "font054"},
    {"font025", "font055"}, {"font026", "font056"}, {"font027", "font057"}, {"font028", "font058"},
};
/* The explanation of the stat a chip's next level raises, by its place in the window's list of stats; the last one is for
 * every stat from the eighth on. */
static int g_xdataChipStatPromptCodes[8] = {
    Gap::Bec::SHOP_MSG_CHIP_PRICE_STRENGTH,
    Gap::Bec::SHOP_MSG_CHIP_PRICE_WISDOM,
    Gap::Bec::SHOP_MSG_CHIP_PRICE_SPIRIT,
    Gap::Bec::SHOP_MSG_CHIP_PRICE_SPEED,
    Gap::Bec::SHOP_MSG_CHIP_PRICE_RESIST_1,
    Gap::Bec::SHOP_MSG_CHIP_PRICE_RESIST_2,
    Gap::Bec::SHOP_MSG_CHIP_PRICE_RESIST_3,
    Gap::Bec::SHOP_MSG_CHIP_PRICE_RESIST_4,
};

namespace Gap {
namespace Bec {

/* The seven stat rows of the X-data quote: their text fonts and their message prompt numbers. */
struct XdataStatFonts { const char *font[7]; };
struct XdataStatPrompts { int prompt[7]; };
static XdataStatFonts g_xdataStatFontNames = {{
    "font000", "font001", "font002", "font003", "font004", "font005", "font006",
}};
static XdataStatPrompts g_xdataStatPromptIds = {{
    SHOP_MSG_XDATA_PRICE_STRENGTH,
    SHOP_MSG_XDATA_PRICE_DEFENSE,
    SHOP_MSG_XDATA_PRICE_WISDOM,
    SHOP_MSG_XDATA_PRICE_SPIRIT,
    SHOP_MSG_XDATA_PRICE_SPEED,
    SHOP_MSG_XDATA_PRICE_MAX_HP,
    SHOP_MSG_XDATA_PRICE_MAX_MP,
}};

/* Places on the screen, from its middle: a list with its first row, and the arrows that turn its pages. */
static const float LIST_X = -121.0f;
static const float LIST_Y = 128.0f;
static const float PAGE_ARROW_LEFT_X = -146.0f;
static const float PAGE_ARROW_RIGHT_X = 236.0f;
static const float PAGE_ARROW_Y = 25.0f;
/* The same in the lab, whose list of forms stands at the left, and the number of disks to buy and to sell. */
static const float FORM_LIST_X = -283.0f;
static const float FORM_LIST_Y = 92.0f;
static const float FORM_ARROW_LEFT_X = -308.0f;
static const float FORM_ARROW_RIGHT_X = -51.0f;
static const float QUANTITY_X = 52.0f;
static const float QUANTITY_Y = -69.0f;
static const float SELL_QUANTITY_Y = -104.0f;

/* The model sequence that places a list's row cursor on each of its rows. */
struct RowCursorSequences { const char *row[12]; } __attribute__((aligned(16)));
static RowCursorSequences g_diskListCursorSequences = {{
    "SQ_OPEN00", "SQ_OPEN01", "SQ_OPEN02", "SQ_OPEN03", "SQ_OPEN04", "SQ_OPEN05",
    "SQ_OPEN06", "SQ_OPEN07", "SQ_OPEN08", "SQ_OPEN09", "SQ_OPEN10", "SQ_OPEN11",
}};
/* One text (font or model sequence name) per card of a booster pack. */
struct BoosterCardTexts { const char *text[3]; };
static BoosterCardTexts g_boosterCardNameTexts = {{
    "font02", "font03", "font04",
}};
static BoosterCardTexts g_boosterCardOpenSequences = {{
    "SQ_CARD06OPEN", "SQ_CARD07OPEN", "SQ_CARD08OPEN",
}};
static BoosterCardTexts g_boosterCardNameTextsReset = {{
    "font02", "font03", "font04",
}};

static RowCursorSequences g_sellCursorOpenSequences = {{
    "SQ_OPEN00", "SQ_OPEN01", "SQ_OPEN02", "SQ_OPEN03", "SQ_OPEN04", "SQ_OPEN05",
    "SQ_OPEN06", "SQ_OPEN07", "SQ_OPEN08", "SQ_OPEN09", "SQ_OPEN10", "SQ_OPEN11",
}};

static RowCursorSequences g_salesRowCursorSequences = {{
    "SQ_OPEN00", "SQ_OPEN01", "SQ_OPEN02", "SQ_OPEN03", "SQ_OPEN04", "SQ_OPEN05",
    "SQ_OPEN06", "SQ_OPEN07", "SQ_OPEN08", "SQ_OPEN09", "SQ_OPEN10", "SQ_OPEN11",
}};

/* The phases (_st2) of a question: its text, then the answers, then the wait for one; and of a list whose rows are described. */
enum AskPhase { ASK_QUESTION, ASK_ANSWER, ASK_WAIT };
enum RowsPhase { ROWS_OPEN, ROWS_SHOW, ROWS_CHOOSE };

/* Answers of a yes/no window. */
enum ShopAnswer { ANSWER_YES, ANSWER_NO };

/* The window's state read afresh: `_st0 = CurrentState(self) + 1` reloads the value the switch tested. */
template <class Window> static inline int CurrentState(const Window *window)
{
    return window->_st0;
}

/* Sets `found` to the first child window of a class, or null, as findChild does. A macro: with the function the loop reads the
 * count again before the first pass. */
#define FIND_CHILD(found, Class) { \
    int childIndex; \
    (found) = 0; \
    for (childIndex = 0; childIndex < _subWindow.p->_count; childIndex++) { \
        (found) = Class::dynamicCast(subWindows(*this)->get(childIndex)); \
        if ((found) != 0) break; \
    } }

static inline void FillHpMp(beDataObjList *player)
{
    int value = player->searchInt("MHP")->_data;
    player->searchInt("HP")->_data = value;
    value = player->searchInt("MMP")->_data;
    player->searchInt("MP")->_data = value;
}

/* Puts the second cursor on a row of a list, or takes it away for row -1. Each window has a table of its own with the
 * sequences for the rows. */
template <class Window> static inline void moveRowMark(Window *window, const RowCursorSequences &table, int row)
{
    if (row > -1) {
        RowCursorSequences rowSequences = table;
        window->_messenger->sendNamed("MODELCTRL", "i_stcursor04", 0, "ISRUN");
        if (window->_messenger->getBool(0)) {
            window->_messenger->sendNamed("MODELCTRL", "i_stcursor04", 0, rowSequences.row[row]);
            return;
        }
        window->_messenger->selectReceivers("MODELCTRL", "i_stcursor04", 0);
        window->_messenger->appendString(rowSequences.row[row]);
        window->_messenger->appendVec3(igVec3f(LIST_X, LIST_Y, 0.0f));
        window->_messenger->dispatchSelected("GENERATE");
        return;
    }
    window->_messenger->sendNamed("MODELCTRL", "i_stcursor04", 0, "ISRUN");
    if (window->_messenger->getBool(0)) {
        window->_messenger->sendNamed("MODELCTRL", "i_stcursor04", 0, "SQ_CLOSE");
    }
}

/* Steps (_st1) of the root's run state. */
enum ShopRootStep {
    SHOP_ROOT_OPEN_SERVICE,
    SHOP_ROOT_WAIT_SERVICE
};

/* A shop: its titles, then the window of the service _entCode names (beNDMWStatus::SubWnd). CNOS is the appraisal. */
void beNDMWShopCtrl00::update() {
    switch (_st0) {
    case WINDOW_OPEN:
        OPEN_CHILD(beNDMWShopTitle00, 0);
        OPEN_CHILD(beNDMWStatusTitle01, 0);
        OPEN_CHILD(beNDMWStatusTitle02, 0);
        OPEN_CHILD(beNDMWStatusTitle03, 0);
        OPEN_CHILD(beNDMWShopTitle01, _entCode);
        nextState(this);
        return;
    case WINDOW_RUN:
        switch (_st1) {
        case SHOP_ROOT_OPEN_SERVICE:
            if (isPlaying(this, "i_messwn", "SQ_STOPEN") == true) {
                /* the message window is still playing its open sequence */
                return;
            }
            {
                igSmartPointer<beNDMWWindowCtrl> service;
                switch (_entCode) {
                case beNDMWStatus::XDATA:
                    service = beNDMWShopCtrl10::_instantiateRefFromPool(userPool(this));
                    break;
                case beNDMWStatus::BANK:
                    service = beNDMWShopCtrl30::_instantiateRefFromPool(userPool(this));
                    break;
                case beNDMWStatus::CNOS:
                    service = beNDMWShopCtrl40::_instantiateRefFromPool(userPool(this));
                    break;
                case beNDMWStatus::DISK:
                    service = beNDMWShopCtrl50::_instantiateRefFromPool(userPool(this));
                    break;
                case beNDMWStatus::WPU:
                case beNDMWStatus::APU:
                case beNDMWStatus::CHIP:
                    service = beNDMWShopDevice::_instantiateRefFromPool(userPool(this));
                    break;
                case beNDMWStatus::JUNK:
                    service = beNDMWShopJunk::_instantiateRefFromPool(userPool(this));
                    break;
                default:
                    service = beNDMWShopCtrl10::_instantiateRefFromPool(userPool(this));
                    break;
                }
                addChild(this, service, _entCode);
            }
            countChildren(this);
            nextStep(this);
        case SHOP_ROOT_WAIT_SERVICE:
            if (childClosed(this)) {
                nextState(this);
                return;
            }
            break;
        }
        break;
    case WINDOW_CLOSE:
        _messenger->sendNamed("MODELCTRL", "i_bgclear", 0, "OFFREEZE");
        beginClose(this);
        return;
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* Steps (_st1) of the XDATA service. */
enum XdataStep {
    XDATA_STEP_MAIN_MENU,
    XDATA_STEP_STATS,
    XDATA_STEP_CHIPS
};

/* Results of the XDATA main menu. */
enum XdataMenu {
    XDATA_MENU_STATS,
    XDATA_MENU_CHIPS,
    XDATA_MENU_LEAVE
};

/* Substeps (_st2) of the stat upgrade step. */
enum XdataStatsSubstep {
    XDATA_STATS_OPEN_LIST,
    XDATA_STATS_CHOOSE,
    XDATA_STATS_QUOTE,
    XDATA_STATS_CONFIRM,
    XDATA_STATS_UPGRADED,
    XDATA_STATS_CONTINUE
};

/* One more upgrade of a stat. */
static inline void countUpgrade(igIntList *counts, int stat) { counts->set(stat, counts->get(stat) + 1); }

void beNDMWShopCtrl10::update() {
    XdataStatFonts statFonts;
    char remainingText[128];

    switch (_st0) {
    default:
        return;
    case WINDOW_OPEN:
        setState(this, CurrentState(this) + 1);
        setStep(this, XDATA_STEP_MAIN_MENU);
    case WINDOW_RUN:
        switch (_st1) {
        case XDATA_STEP_MAIN_MENU:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect01> menu = beNDMWShopSelect01::_instantiateRefFromPool(userPool(this));
                    addChild(this, menu, SHOP_MSG_XDATA_MENU);
                    menu->_startPoint = _xdataMenu;
                }
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    _parameter = XDATA_STAT_STRENGTH;
                    switch (_retCode) {
                    case XDATA_MENU_STATS:
                        _xdataMenu = XDATA_MENU_STATS;
                        setStep(this, XDATA_STEP_STATS);
                        return;
                    case XDATA_MENU_CHIPS:
                        _xdataMenu = XDATA_MENU_CHIPS;
                        setStep(this, XDATA_STEP_CHIPS);
                        return;
                    case XDATA_MENU_LEAVE:
                    default:
                        nextState(this);
                        return;
                    }
                }
                break;
            }
            break;
        case XDATA_STEP_STATS:
            switch (_st2) {
            case XDATA_STATS_OPEN_LIST:
                _messenger->selectGroup("GAMERAM");
                _messenger->appendInt(_playerNo);
                _messenger->appendBool(0);
                _messenger->dispatchSelected("RECALCPLAYER");
                OPEN_CHILD(beNDMWShopSelect11, _parameter);
                countChildren(this);
                nextSubStep(this);
                /* _st3: the stat whose help text is shown */
                _st3 = _parameter;
                return;
            case XDATA_STATS_CHOOSE:
                if (!childClosed(this)) {
                    int highlighted = _retCode;
                    if (highlighted != SELECT_NONE && highlighted != _st3) {
                        runMessageScript("txt_shop.lua", SHOP_MSG_XDATA_ABOUT_STAT + highlighted);
                        _st3 = _retCode;
                    }
                    break;
                }
                {
                    beDataObjList *player;
                    int statCap;
                    int cost;
                    const char *statKey;
                    statFonts = g_xdataStatFontNames;
                    for (int i = 0; i < XDATA_STAT_COUNT; i++) {
                        resetCellColor(this, FIELD_LIST_NAMES, statFonts.font[i]);
                    }
                    selectPlayer(this);
                    player = (beDataObjList *)_messenger->getObject(0);
                    statCap = XDATA_STAT_CAP;
                    switch (_retCode) {
                    default:
                        setStep(this, XDATA_STEP_MAIN_MENU);
                        return;
                    case XDATA_STAT_STRENGTH: statKey = "TSUYOSA"; break;
                    case XDATA_STAT_DEFENSE: statKey = "MAMORI"; break;
                    case XDATA_STAT_WISDOM: statKey = "KASHIKOSA"; break;
                    case XDATA_STAT_SPIRIT: statKey = "SEISHIN"; break;
                    case XDATA_STAT_SPEED: statKey = "SUBAYASA"; break;
                    case XDATA_STAT_MAX_HP: statKey = "MHP"; statCap = XDATA_HP_MP_CAP; break;
                    case XDATA_STAT_MAX_MP: statKey = "MMP"; statCap = XDATA_HP_MP_CAP; break;
                    }
                    int statValue = player->searchInt(statKey)->_data;
                    ComputeXdataCost(cost, statValue);
                    _parameter = _retCode;
                    {
                        igSmartPointer<beNDMWShopSelect00> quote = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                        addChild(this, quote, 0);
                        nextSubStep(this);
                        int xdata = player->searchInt("XDATA")->_data;
                        /* _st3: whether the quote offers the upgrade */
                        if (statValue >= statCap) {
                            quote->_entCode = SHOP_MSG_XDATA_STAT_AT_LIMIT;
                            _st3 = 0;
                        } else if (xdata < cost) {
                            quote->_entCode = SHOP_MSG_XDATA_TOO_LITTLE;
                            _st3 = 0;
                        } else {
                            quote->queueText(FIELD_UPGRADE, "font011", "+1", "RIGHT");
                            sprintf(remainingText, "%d", xdata - cost);
                            quote->queueText(FIELD_UPGRADE, "font012", remainingText, "RIGHT");
                            for (int j = 0; j < QUOTE_PROMPT_ROWS; j++) {
                                CLOSE_TEXT_LATER(quote, FIELD_UPGRADE, statFonts.font[j]);
                            }
                            CLOSE_TEXT_LATER(quote, FIELD_UPGRADE, "font011");
                            CLOSE_TEXT_LATER(quote, FIELD_UPGRADE, "font012");
                            CLOSE_TEXT_LATER(quote, FIELD_MESSAGE, statFonts.font[2]);
                            XdataStatPrompts quotePrompts = g_xdataStatPromptIds;
                            quote->_entCode = quotePrompts.prompt[_retCode];
                            _st3 = 1;
                        }
                    }
                    countChildren(this);
                    return;
                }
                break;
            case XDATA_STATS_QUOTE:
                if (childClosed(this)) {
                    switch (_st3) {
                    case 0:
                    default:
                        setStep(this, XDATA_STEP_STATS);
                        return;
                    case 1:
                        break;
                    }
                    OPEN_CHILD(beNDMWShopSelect01, SHOP_MSG_XDATA_RAISE_STAT);
                    countChildren(this);
                    nextSubStep(this);
                    return;
                }
                break;
            case XDATA_STATS_CONFIRM:
                if (childClosed(this)) {
                    switch (_retCode) {
                    case ANSWER_YES: {
                        beDataObjList *player;
                        const char *statKey;
                        int cost;
                        selectPlayer(this);
                        player = (beDataObjList *)_messenger->getObject(0);
                        switch (_parameter) {
                        case XDATA_STAT_STRENGTH: statKey = "TSUYOSA"; break;
                        case XDATA_STAT_DEFENSE: statKey = "MAMORI"; break;
                        case XDATA_STAT_WISDOM: statKey = "KASHIKOSA"; break;
                        case XDATA_STAT_SPIRIT: statKey = "SEISHIN"; break;
                        case XDATA_STAT_SPEED: statKey = "SUBAYASA"; break;
                        case XDATA_STAT_MAX_HP: statKey = "MHP"; break;
                        case XDATA_STAT_MAX_MP: statKey = "MMP"; break;
                        }
                        ComputeXdataCost(cost, player->searchInt(statKey)->_data);
                        int xdata = player->searchInt("XDATA")->_data;
                        beDataObjInt *left = player->searchInt("XDATA");
                        left->_data = xdata - cost;
                        igIntList *upgradeCounts = player->searchIntList("UPCNT")->_data;
                        switch (_parameter) {
                        case XDATA_STAT_STRENGTH: countUpgrade(upgradeCounts, UPCNT_ATTRIBUTES + ATTRIBUTE_TSUYOSA); break;
                        case XDATA_STAT_DEFENSE: countUpgrade(upgradeCounts, UPCNT_ATTRIBUTES + ATTRIBUTE_MAMORI); break;
                        case XDATA_STAT_WISDOM: countUpgrade(upgradeCounts, UPCNT_ATTRIBUTES + ATTRIBUTE_KASHIKOSA); break;
                        case XDATA_STAT_SPIRIT: countUpgrade(upgradeCounts, UPCNT_ATTRIBUTES + ATTRIBUTE_SEISHIN); break;
                        case XDATA_STAT_SPEED: countUpgrade(upgradeCounts, UPCNT_ATTRIBUTES + ATTRIBUTE_SUBAYASA); break;
                        case XDATA_STAT_MAX_HP: countUpgrade(upgradeCounts, UPCNT_HP); break;
                        case XDATA_STAT_MAX_MP: countUpgrade(upgradeCounts, UPCNT_MP); break;
                        }
                        sendGameRam(this, "RECALCPLAYER");
                        player = getPlayer(this);
                        FillHpMp(player);
                        sendSubWindow(this, "UPDATE");
                        OPEN_CHILD(beNDMWShopSelect00, SHOP_MSG_XDATA_RAISE_ANOTHER);
                        countChildren(this);
                        nextSubStep(this);
                        return;
                    }
                    case ANSWER_NO:
                    default:
                        setStep(this, XDATA_STEP_STATS);
                        return;
                    }
                }
                break;
            case XDATA_STATS_UPGRADED:
                if (childClosed(this)) {
                    OPEN_CHILD(beNDMWShopSelect01, SHOP_MSG_XDATA_GO_ON);
                    countChildren(this);
                    nextSubStep(this);
                    return;
                }
                break;
            case XDATA_STATS_CONTINUE:
                if (childClosed(this)) {
                    switch (_retCode) {
                    case ANSWER_YES:
                        setStep(this, XDATA_STEP_STATS);
                        return;
                    case ANSWER_NO:
                    default:
                        setStep(this, XDATA_STEP_MAIN_MENU);
                        return;
                    }
                }
                break;
            }
            break;
        case XDATA_STEP_CHIPS:
            switch (_st2) {
            case CHILD_OPEN:
                sendGameRam(this, "RECALCPLAYER");
                OPEN_CHILD(beNDMWShopCtrlXdataChip, 0);
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    setStep(this, XDATA_STEP_MAIN_MENU);
                    _st3 = 1;
                    return;
                }
                break;
            }
            break;
        }
        break;
    case WINDOW_CLOSE: {
        beDataObjList *player;
        sendGameRam(this, "RECALCPLAYER");
        selectPlayer(this);
        player = (beDataObjList *)_messenger->getObject(0);
        FillHpMp(player);
        beginClose(this);
        return;
    }
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* Steps (_st1) of the BANK service. */
enum BankStep {
    BANK_STEP_MAIN_MENU,
    BANK_STEP_KIND_MENU,
    BANK_STEP_DEPOSIT_DEVICES,
    BANK_STEP_WITHDRAW_DEVICES,
    BANK_STEP_DEPOSIT_BITS,
    BANK_STEP_WITHDRAW_BITS,
    BANK_STEP_NOTICE
};

/* Results of the BANK main menu (kept in _bankMenu). */
enum BankMenu {
    BANK_MENU_DEPOSIT,
    BANK_MENU_WITHDRAW,
    BANK_MENU_LEAVE
};

/* Results of the BANK "what to move" menu. */
enum BankKind {
    BANK_KIND_DEVICES,
    BANK_KIND_BITS
};

/* Substeps (_st2) of the device deposit/withdraw steps. */
enum BankDevicesSubstep {
    BANK_DEVICES_OPEN_LIST,
    BANK_DEVICES_CHOOSE,
    BANK_DEVICES_OPEN_NOTICE,
    BANK_DEVICES_WAIT_NOTICE,
    BANK_DEVICES_WAIT_LIST_CLOSED = 5
};

/* Hides the device step's prompt (the STWINFONT29 font100 text of messages 1357/1364). */
template <class Window> static inline void HideDevicePrompt(Window *window)
{
    window->_messenger->selectGroup("TEXTCTL");
    window->_messenger->appendString(FIELD_MESSAGE);
    window->_messenger->appendString("font100");
    window->_messenger->appendString("DISPOFF");
    window->_messenger->dispatchSelected("SWITCH");
}

/* The bank: put in or take out, then items or bits, then the list of devices or the entry of an amount. The list stays open
 * from one device to the next until it is cancelled or the bank is empty or full; _st3 is then the message that says so. */
void beNDMWShopCtrl30::update() {
    switch (_st0) {
    case WINDOW_OPEN:
        setState(this, CurrentState(this) + 1);
    case WINDOW_RUN:
        switch (_st1) {
        case BANK_STEP_MAIN_MENU:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect01> menu = beNDMWShopSelect01::_instantiateRefFromPool(userPool(this));
                    addChild(this, menu, SHOP_MSG_BANK_MENU);
                    menu->_startPoint = _bankMenu;
                }
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    switch (_retCode) {
                    case BANK_MENU_DEPOSIT:
                    case BANK_MENU_WITHDRAW:
                        _bankMenu = _retCode;
                        setStep(this, BANK_STEP_KIND_MENU);
                        return;
                    case BANK_MENU_LEAVE:
                    default:
                        nextState(this);
                        return;
                    }
                }
                break;
            }
            break;
        case BANK_STEP_KIND_MENU:
            switch (_st2) {
            case CHILD_OPEN:
                OPEN_CHILD(beNDMWShopSelect01, SHOP_MSG_BANK_ITEM_OR_BIT);
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    switch (_retCode) {
                    case BANK_KIND_DEVICES: {
                        beDataObjList *player;
                        player = getPlayer(this);
                        player->searchObjectList("DEVICEFOLDER");
                        igObjectList *bank = player->searchObjectList("BANKDEVICE")->_data;
                        if (_bankMenu == BANK_MENU_DEPOSIT) {
                            setStep(this, BANK_STEP_DEPOSIT_DEVICES);
                            return;
                        }
                        if (bank->getCount() <= 0) {
                            setStep(this, BANK_STEP_NOTICE);
                            /* _st3: the notice's message */
                            _st3 = SHOP_MSG_BANK_EMPTY;
                            return;
                        }
                        setStep(this, BANK_STEP_WITHDRAW_DEVICES);
                        return;
                    }
                    case BANK_KIND_BITS:
                        if (_bankMenu == BANK_MENU_DEPOSIT) {
                            setStep(this, BANK_STEP_DEPOSIT_BITS);
                            return;
                        }
                        setStep(this, BANK_STEP_WITHDRAW_BITS);
                        return;
                    default:
                        setStep(this, BANK_STEP_MAIN_MENU);
                        return;
                    }
                }
                break;
            }
            break;
        case BANK_STEP_DEPOSIT_DEVICES:
        case BANK_STEP_WITHDRAW_DEVICES:
            switch (_st2) {
            case BANK_DEVICES_OPEN_LIST:
                {
                    igSmartPointer<beNDMWStatusCtrlD0> list = beNDMWStatusCtrlD0::_instantiateRefFromPool(userPool(this));
                    addChild(this, list, 0);
                    list->_isAutoClose = 0;
                    list->_isEquipDisable = 1;
                    if (_st1 == BANK_STEP_WITHDRAW_DEVICES) list->_isBankFolder = 1;
                }
                switch (_st1) {
                case BANK_STEP_DEPOSIT_DEVICES:
                    runMessageScript("txt_shop.lua", SHOP_MSG_BANK_SELECT_STORE);
                    break;
                case BANK_STEP_WITHDRAW_DEVICES:
                    runMessageScript("txt_shop.lua", SHOP_MSG_BANK_SELECT_RETRIEVE);
                    break;
                }
                countChildren(this);
                nextSubStep(this);
                return;
            case BANK_DEVICES_CHOOSE: {
                beNDMWStatusCtrlD0 *list = findChild<beNDMWStatusCtrlD0>(*this);
                if (list != 0) {
                    if (_retCode == SELECT_NONE) {
                        nextState(list);
                        setSubStep(this, BANK_DEVICES_WAIT_LIST_CLOSED);
                        HideDevicePrompt(this);
                        return;
                    }
                    if (list->_st0 == WINDOW_RUN && list->_st1 == DEVICE_LIST_PICKED) {
                        beDataObjList *player;
                        beNDMWItemBase *device;
                        player = getPlayer(this);
                        igObjectList *folder = player->searchObjectList("DEVICEFOLDER")->_data;
                        igObjectList *bank = player->searchObjectList("BANKDEVICE")->_data;
                        int picked = _retCode;
                        switch (_st1) {
                        case BANK_STEP_DEPOSIT_DEVICES:
                            device = (beNDMWItemBase *)folder->get(picked);
                            if (bank->getCount() >= BANK_DEVICE_CAPACITY) {
                                setSubStep(this, BANK_DEVICES_OPEN_NOTICE);
                                _st3 = SHOP_MSG_BANK_FULL;
                                return;
                            }
                            /* A bug of the original: the row is not tested, and an empty device folder has no device here. */
                            if (!device->_isEquip) {
                                bank->append(device);
                                folder->removeByValue(device, 0);
                            }
                            setSubStep(list, DEVICE_LIST_REOPEN);
                            return;
                        case BANK_STEP_WITHDRAW_DEVICES:
                            device = (beNDMWItemBase *)bank->get(picked);
                            if (folder->getCount() >= MAX_DEVICES) {
                                setSubStep(this, BANK_DEVICES_OPEN_NOTICE);
                                _st3 = SHOP_MSG_BANK_FOLDER_FULL;
                                return;
                            }
                            folder->append(device);
                            bank->removeByValue(device, 0);
                            if (bank->getCount() <= 0) {
                                setSubStep(this, BANK_DEVICES_OPEN_NOTICE);
                                _st3 = SHOP_MSG_BANK_EMPTY;
                                list->refreshText(true, false);
                                return;
                            }
                            setSubStep(list, DEVICE_LIST_REOPEN);
                            return;
                        }
                    }
                }
                break;
            }
            case BANK_DEVICES_OPEN_NOTICE:
                HideDevicePrompt(this);
                OPEN_CHILD(beNDMWShopSelect00, _st3);
                countChildren(this);
                nextSubStep(this);
            case BANK_DEVICES_WAIT_NOTICE:
                if (_subWindow.p->_count != _nowProcKazu) {
                    beNDMWStatusCtrlD0 *list;
                    FIND_CHILD(list, beNDMWStatusCtrlD0)
                    if (list != 0) {
                        nextState(list);
                        setSubStep(this, BANK_DEVICES_WAIT_LIST_CLOSED);
                        return;
                    }
                }
                break;
            case BANK_DEVICES_WAIT_LIST_CLOSED: {
                beNDMWStatusCtrlD0 *list = findChild<beNDMWStatusCtrlD0>(*this);
                if (list == 0) {
                    setStep(this, BANK_STEP_MAIN_MENU);
                    return;
                }
                break;
            }
            }
            break;
        case BANK_STEP_DEPOSIT_BITS:
        case BANK_STEP_WITHDRAW_BITS:
            switch (_st2) {
            case CHILD_OPEN:
                OPEN_CHILD(beNDMWShopCtrlEditBit, _bankMenu);
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    if (_retCode != SELECT_NONE) {
                        int amount;
                        beDataObjList *player;
                        selectPlayer(this);
                        player = (beDataObjList *)_messenger->getObject(0);
                        amount = _retCode;
                        if (_bankMenu == BANK_MENU_DEPOSIT) {
                            int bits = player->searchInt("BIT")->_data;
                            int bankBits = player->searchInt("BANKBIT")->_data;
                            bits -= amount;
                            bankBits += amount;
                            player->searchInt("BIT")->_data = bits;
                            player->searchInt("BANKBIT")->_data = bankBits;
                        } else {
                            int bits = player->searchInt("BIT")->_data;
                            int bankBits = player->searchInt("BANKBIT")->_data;
                            bits += amount;
                            bankBits -= amount;
                            player->searchInt("BIT")->_data = bits;
                            player->searchInt("BANKBIT")->_data = bankBits;
                        }
                        sendSubWindow(this, "UPDATE");
                    }
                    setStep(this, BANK_STEP_MAIN_MENU);
                    return;
                }
                break;
            }
            break;
        case BANK_STEP_NOTICE:
            switch (_st2) {
            case CHILD_OPEN:
                OPEN_CHILD(beNDMWShopSelect00, _st3);
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    setStep(this, BANK_STEP_MAIN_MENU);
                    return;
                }
                break;
            }
            break;
        }
        break;
    case WINDOW_CLOSE:
        beginClose(this);
        return;
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* beNDMWShopCtrl40::_st1 */
enum AppraisalStep { APPRAISAL_SELECT_DEVICE, APPRAISAL_CONFIRM_ITEM, APPRAISAL_SHORT_OF_BITS, APPRAISAL_CLOSE_LIST };

/* beNDMWShopCtrl40::_st2 in APPRAISAL_SELECT_DEVICE. */
enum AppraisalSelectSubstep { SELECT_OPEN_LIST, SELECT_WAIT_DECISION };
/* and in APPRAISAL_CLOSE_LIST. */
enum AppraisalCloseSubstep { LIST_CLOSE, LIST_WAIT_CLOSED };

#define APPRAISAL_PRICE 300
#define RATE_TOTAL 10000U
/* The tables of the appraisal have a block of rows for each of six bands of player levels. */
#define ROWS_PER_BAND 100

/* The appraisal: the player picks a device from his folder, unknown ones too, and pays APPRAISAL_PRICE for it to become another of its kind. Which
 * one is drawn from a table of that kind, from the block for the player's level, by the rate of each entry. The folder stays open behind the
 * questions, and opens for the next pick afterwards. */
void beNDMWShopCtrl40::update() {
    switch (_st0) {
    case WINDOW_OPEN:
        queueText(FIELD_MESSAGE, "font100", " ", "LEFT");
        nextState(this);
    case WINDOW_RUN:
        switch (_st1) {
        case APPRAISAL_SELECT_DEVICE:
            switch (_st2) {
            case SELECT_OPEN_LIST:
                {
                    igSmartPointer<beNDMWStatusCtrlD0> list = beNDMWStatusCtrlD0::_instantiateRefFromPool(userPool(this));
                    addChild(this, list, 0);
                    list->_isAutoClose = 0;
                    list->_isUnknownEnable = 1;
                }
                runMessageScript("txt_shop.lua", SHOP_MSG_APPRAISAL_SELECT);
                countChildren(this);
                nextSubStep(this);
                return;
            case SELECT_WAIT_DECISION: {
                beNDMWStatusCtrlD0 *decidedList = findChild<beNDMWStatusCtrlD0>(*this);
                if (decidedList != 0) {
                    if (_retCode == SELECT_NONE) {
                        setStep(this, APPRAISAL_CLOSE_LIST);
                        return;
                    }
                    if (decidedList->_st0 == WINDOW_RUN && decidedList->_st1 == DEVICE_LIST_PICKED) {
                        _selectCursor = _retCode;
                        if (getPlayer(this)->searchInt("BIT")->_data < APPRAISAL_PRICE) {
                            setStep(this, APPRAISAL_SHORT_OF_BITS);
                        } else {
                            setStep(this, APPRAISAL_CONFIRM_ITEM);
                        }
                        switchCell(this, FIELD_MESSAGE, "font100", "DISPOFF");
                        return;
                    }
                }
                break;
            }
            }
            break;
        case APPRAISAL_CONFIRM_ITEM:
            switch (_st2) {
            case ASK_QUESTION:
                OPEN_CHILD(beNDMWShopSelect00, SHOP_MSG_APPRAISAL_PRICE);
                countChildren(this);
                nextSubStep(this);
            case ASK_ANSWER:
                if (!childClosed(this)) break;
                OPEN_CHILD(beNDMWShopSelect01, SHOP_MSG_APPRAISAL_CONFIRM);
                countChildren(this);
                nextSubStep(this);
            case ASK_WAIT: {
                if (!childClosed(this)) break;
                if (_retCode == ANSWER_YES) {
                    int bandRow;
                    beDataBase *table;
                    unsigned int roll;
                    int band;
                    int rateSum;
                    int entryCount;
                    beDataObjList *player;
                    selectPlayer(this);
                    player = (beDataObjList *)_messenger->getObject(0);
                    {
                        int bits = player->searchInt("BIT")->_data;
                        beDataObjInt *money = player->searchInt("BIT");
                        money->_data = bits - APPRAISAL_PRICE;
                    }
                    sendSubWindow(this, "UPDATE");
                    beNDMWItemBase *device = ((beNDMWItemBase **)player->searchObjectList("DEVICEFOLDER")->_data->_data)[_selectCursor];
                    int level = player->searchInt("LEVEL")->_data;
                    if (level <= 40) band = 1;
                    else if (level <= 100) band = 2;
                    else if (level <= 200) band = 3;
                    else if (level <= 300) band = 4;
                    else if (level <= 400) band = 5;
                    else band = 6;
                    igStringRef tableName;
                    if (device->_kindNo == ITEM_KIND_WEAPON) {
                        tableName = "coweapon";
                    } else if (device->_kindNo == ITEM_KIND_BLUE_ARMOR) {
                        tableName = "coarmor1";
                    } else if (device->_kindNo == ITEM_KIND_YELLOW_ARMOR) {
                        tableName = "coarmor2";
                    }
                    _messenger->sendNamed("DATABASE", tableName.p, 0, "GETDATABASE");
                    table = (beDataBase *)_messenger->getObject(0);
                    /* The first row of a band holds the number of its entries, which follow it. */
                    bandRow = band * ROWS_PER_BAND;
                    entryCount = table->getRecordInt(bandRow, "ID");
                    roll = statusOf(this)->_system->_random.p->getNumber() % RATE_TOTAL;
                    rateSum = 0;
                    for (int entry = 1; entry <= entryCount; entry++) {
                        int row = bandRow + entry;
                        rateSum += table->getRecordInt(row, "RATE");
                        if (rateSum >= (int)roll) {
                            int id = table->getRecordInt(row, "ID");
                            table->getRecordInt(row, "RANK");
                            device->_recNo = id;
                            break;
                        }
                    }
                }
                _retCode = _selectCursor;
                beNDMWStatusCtrlD0 *convertedList = findChild<beNDMWStatusCtrlD0>(*this);
                if (convertedList != 0) {
                    setStep(this, APPRAISAL_SELECT_DEVICE);
                    setSubStep(this, SELECT_WAIT_DECISION);
                    setSubStep(convertedList, DEVICE_LIST_REOPEN);
                    switchCell(this, FIELD_MESSAGE, "font100", "DISPOFF");
                    return;
                }
                break;
            }
            }
            break;
        case APPRAISAL_SHORT_OF_BITS:
            switch (_st2) {
            case CHILD_OPEN:
                OPEN_CHILD(beNDMWShopSelect00, SHOP_MSG_APPRAISAL_TOO_EXPENSIVE);
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    setStep(this, APPRAISAL_CLOSE_LIST);
                    return;
                }
                break;
            }
            break;
        case APPRAISAL_CLOSE_LIST: {
            beNDMWStatusCtrlD0 *closingList = findChild<beNDMWStatusCtrlD0>(*this);
            switch (_st2) {
            case LIST_CLOSE:
                if (closingList != 0) {
                    setState(closingList, WINDOW_CLOSE);
                }
                nextSubStep(this);
                return;
            case LIST_WAIT_CLOSED:
                if (closingList == 0) {
                    nextState(this);
                    return;
                }
                break;
            }
            break;
        }
        }
        break;
    case WINDOW_CLOSE:
        beginClose(this);
        return;
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* beNDMWShopCtrl50::_st1 */
enum DiskShopStep { DISK_MENU, DISK_LIST, DISK_QUANTITY, DISK_PURCHASE, DISK_SELL, DISK_NOTICE };

/* beNDMWShopCtrl50 menu choices (the menu's _retCode). */
enum DiskMenuChoice { DISK_MENU_BUY, DISK_MENU_SELL, DISK_MENU_EXIT };

/* beNDMWShopCtrl50::_st2 in DISK_LIST. */
enum DiskListSubstep { LIST_PRESENT, LIST_SELECT, LIST_DESCRIBE, LIST_WAIT };

/* beNDMWShopCtrl50::_st2 in DISK_PURCHASE. */
enum DiskPurchaseSubstep { PURCHASE_CHECK_BITS, PURCHASE_ANNOUNCE, PURCHASE_CONFIRM, PURCHASE_APPLY };

/* Appends field `key` of `database` record `record` to the selected message. */
static inline void AppendRecordString(beMessenger *messenger, beDataBase *database, int record, const char *key)
{
    messenger->appendString(database->getRecordString(record, key));
}

/* How many of a disk item the player holds. */
static inline int DiskCount(const beNDMWItemDisk *disk) { return disk->_kazu; }

/* The disk shop: the list of disks with their prices and explanations, the number to buy, the confirmation; or the sale of
 * disks by the window for that. The rows of the number count down from as many as the player still has room for, so the number
 * is MAX_DISKS less those he holds (_diskCnt) less the row. _st3 is the row last described, in the list and in the number;
 * for DISK_PURCHASE the number, and for DISK_NOTICE the message. */
void beNDMWShopCtrl50::update() {
    int totalPrice;
    beDataBase *conItems;
    beDataObjList *player;

    switch (_st0) {
    case WINDOW_OPEN:
        playQueuedModelClose();
        DROP_MODEL_CLOSES(this)
        clearQueuedText();
        nextState(this);
        setStep(this, DISK_MENU);
    case WINDOW_RUN:
        switch (_st1) {
        case DISK_MENU:
            switch (_st2) {
            case CHILD_OPEN:
                OPEN_CHILD(beNDMWShopSelect01, SHOP_MSG_DISK_MENU);
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    switch (_retCode) {
                    case DISK_MENU_BUY:
                        setStep(this, DISK_LIST);
                        _cursor = 0;
                        return;
                    case DISK_MENU_SELL:
                        setStep(this, DISK_SELL);
                        return;
                    case DISK_MENU_EXIT:
                    default:
                        nextState(this);
                        return;
                    }
                }
                break;
            }
            break;
        case DISK_LIST:
            switch (_st2) {
            case LIST_PRESENT: {
                presentModelAtOrigin("j_shwin", 0, "SQ_WAIT", "SQ_CLOSE");
                presentModel("i_stcursorleft", 0, "SQ_HIDE", "SQ_CLOSE", igVec3f(PAGE_ARROW_LEFT_X, PAGE_ARROW_Y, 0.0f));
                presentModel("i_stcursorright", 0, "SQ_HIDE", "SQ_CLOSE", igVec3f(PAGE_ARROW_RIGHT_X, PAGE_ARROW_Y, 0.0f));
                _messenger->sendNamed("DATABASE", "conItem", 0, "GETDATABASE");
                conItems = (beDataBase *)_messenger->getObject(0);
                CLOSE_TEXT_LATER(this, FIELD_LIST_TITLE, g_fontNames[0]);
                runMessageScript("txt_shop.lua", SHOP_MSG_TITLE_DISK_SHOP);
                for (int row = 0; row < DISK_ROWS; row++) {
                    queueText(FIELD_LIST_NAMES, g_fontNames[row], conItems->getRecordString(row, "NAME"), "LEFT");
                    queueNumberText(FIELD_LIST_PRICES, g_fontNames[row], conItems->getRecordInt(row, "HANBAI"), "RIGHT");
                }
                queueText(FIELD_MESSAGE, g_fontNames[0], " ", "LEFT");
                nextSubStep(this);
            }
            case LIST_SELECT:
                moveRowCursor(-1);
                _messenger->sendNamed("MODELCTRL", "j_shwin", 0, "SQ_CWINOPEN");
                {
                    igSmartPointer<beNDMWStatusSelectE1> select = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
                    addChild(this, select, 0);
                    select->_offsetPos.set(LIST_X, LIST_Y, 0.0f);
                    select->_startPoint = _cursor;
                    select->_selectMax = DISK_ROWS;
                    CLOSE_TEXT_LATER(select, FIELD_MESSAGE, "font100");
                    select->runMessageScript("txt_shop.lua", SHOP_MSG_DISK_SELECT);
                }
                countChildren(this);
                nextSubStep(this);
                _retCode = _cursor;
            case LIST_DESCRIBE:
                if (_retCode != SELECT_NONE) {
                    _messenger->sendNamed("DATABASE", "conItem", 0, "GETDATABASE");
                    conItems = (beDataBase *)_messenger->getObject(0);
                    _messenger->selectGroup("TEXTCTL");
                    _messenger->appendString(FIELD_MESSAGE);
                    _messenger->appendString(g_fontNames[0]);
                    AppendRecordString(_messenger, conItems, _retCode, "TXT");
                    _messenger->dispatchSelected("TEXTSET");
                    switchCell(this, FIELD_MESSAGE, g_fontNames[0], "DISPON");
                }
                nextSubStep(this);
                _st3 = _retCode;
            case LIST_WAIT:
                if (!childClosed(this)) {
                    if (_retCode != SELECT_NONE) {
                        if (_retCode != _st3) {
                            setSubStep(this, LIST_DESCRIBE);
                            return;
                        }
                    }
                } else {
                    if (_retCode != SELECT_NONE) {
                        _cursor = _retCode;
                        moveRowCursor(_cursor);
                        _conItemNo = _retCode;
                        const igObjectList *heldDisks = getPlayer(this)->searchObjectList("DISKFOLDER")->_data;
                        int heldCount = 0;
                        int slot = 0;
                        if (0 < heldDisks->getCount()) {
                            do {
                                beNDMWItemDisk *disk = (beNDMWItemDisk *)heldDisks->get(slot);
                                if (disk != 0 && _conItemNo == disk->_recNo) {
                                    heldCount = DiskCount(disk);
                                    break;
                                }
                                slot++;
                            } while (slot < heldDisks->getCount());
                        }
                        if (heldCount == MAX_DISKS) {
                            setStep(this, DISK_NOTICE);
                            _st3 = SHOP_MSG_DISK_FOLDER_FULL;
                            return;
                        }
                        setStep(this, DISK_QUANTITY);
                        _diskCnt = heldCount;
                        return;
                    }
                    setState(this, WINDOW_OPEN);
                    return;
                }
                break;
            }
            break;
        case DISK_QUANTITY:
            switch (_st2) {
            case CHILD_OPEN:
                _messenger->sendNamed("MODELCTRL", "j_shwin", 0, "SQ_DWINOPEN");
                {
                    igSmartPointer<beNDMWShopSelect52> quantity = beNDMWShopSelect52::_instantiateRefFromPool(userPool(this));
                    addChild(this, quantity, MAX_DISKS - _diskCnt);
                    quantity->_offsetPos.set(QUANTITY_X, QUANTITY_Y, 0.0f);
                    CLOSE_TEXT_LATER(quantity, FIELD_MESSAGE, "font100");
                    runMessageScript("txt_shop.lua", SHOP_MSG_SELECT_AMOUNT);
                    runMessageScript("txt_shop.lua", SHOP_MSG_DISK_HOW_MANY);
                    _retCode = MAX_DISKS - 1 - _diskCnt;
                    showQuantity();
                }
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (!childClosed(this)) {
                    if (_retCode != SELECT_NONE) {
                        if (_st3 != _retCode) {
                            showQuantity();
                        }
                        _st3 = _retCode;
                        return;
                    }
                } else {
                    switch (_retCode) {
                    default:
                        setStep(this, DISK_PURCHASE);
                        _st3 = MAX_DISKS - _diskCnt - _retCode;
                        return;
                    case SELECT_NONE:
                        hideQuantity();
                        setStep(this, DISK_LIST);
                        setSubStep(this, LIST_SELECT);
                    }
                    return;
                }
                break;
            }
            break;
        case DISK_PURCHASE:
            switch (_st2) {
            case PURCHASE_CHECK_BITS: {
                _messenger->sendNamed("DATABASE", "conItem", 0, "GETDATABASE");
                _tanka = ((beDataBase *)_messenger->getObject(0))->getRecordInt(_conItemNo, "HANBAI");
                _kazu = _st3;
                int cost = _tanka * _kazu;
                if (cost <= getPlayer(this)->searchInt("BIT")->_data) {
                    nextSubStep(this);
                    return;
                }
                setStep(this, DISK_NOTICE);
                _st3 = SHOP_MSG_TOO_EXPENSIVE;
                return;
            }
            case PURCHASE_ANNOUNCE:
                OPEN_CHILD(beNDMWShopSelect00, SHOP_MSG_DISK_ASK_BUY);
                countChildren(this);
                nextSubStep(this);
            case PURCHASE_CONFIRM:
                if (childClosed(this)) {
                    OPEN_CHILD(beNDMWShopSelect01, SHOP_MSG_DISK_BUY);
                    countChildren(this);
                    nextSubStep(this);
                    return;
                }
                break;
            case PURCHASE_APPLY:
                if (childClosed(this)) {
                    hideQuantity();
                    switch (_retCode) {
                    case ANSWER_YES: {
                        totalPrice = _tanka * _kazu;
                        selectPlayer(this);
                        player = (beDataObjList *)_messenger->getObject(0);
                        int bits = player->searchInt("BIT")->_data;
                        beDataObjInt *money = player->searchInt("BIT");
                        money->_data = bits - totalPrice;
                        sendSubWindow(this, "UPDATE");
                        const igObjectList *ownedDisks = player->searchObjectList("DISKFOLDER")->_data;
                        int ownedSlot = 0;
                        if (0 < ownedDisks->getCount()) {
                            do {
                                beNDMWItemDisk *ownedDisk = (beNDMWItemDisk *)ownedDisks->get(ownedSlot);
                                if (ownedDisk != 0 && _conItemNo == ownedDisk->_recNo) {
                                    ownedDisk->_kazu = DiskCount(ownedDisk) + _kazu;
                                    break;
                                }
                                ownedSlot++;
                            } while (ownedSlot < ownedDisks->getCount());
                        }
                        break;
                    }
                    case ANSWER_NO:
                    default:
                        break;
                    }
                    setStep(this, DISK_LIST);
                    setSubStep(this, LIST_SELECT);
                    return;
                }
                break;
            }
            break;
        case DISK_NOTICE:
            switch (_st2) {
            case CHILD_OPEN:
                OPEN_CHILD(beNDMWShopSelect00, _st3);
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    hideQuantity();
                    setStep(this, DISK_LIST);
                    return;
                }
                break;
            }
            break;
        case DISK_SELL:
            switch (_st2) {
            case CHILD_OPEN:
                OPEN_CHILD(beNDMWShopCtrlSell, 0);
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    setStep(this, DISK_MENU);
                    return;
                }
                break;
            }
            break;
        }
        break;
    case WINDOW_CLOSE:
        beginClose(this);
        return;
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* Shows the chosen quantity (font010) and its total price (font021) in the quantity window. */
void beNDMWShopCtrl50::showQuantity() {
    char text[16];

    beDataBase *conItems = openDatabase(this, "conItem");
    int quantity = MAX_DISKS - _diskCnt - _retCode;
    int unitPrice = conItems->getRecordInt(_conItemNo, "HANBAI");
    sprintf(text, "%d", quantity);
    setCellText(this, FIELD_BUY_AMOUNT, "font010", text);
    sprintf(text, "%d", quantity * unitPrice);
    setCellText(this, FIELD_BUY_AMOUNT, "font021", text);
}

/* Hides the quantity window's labels: the caption (font020), the quantity and the total price. */
void beNDMWShopCtrl50::hideQuantity() {
    switchCell(this, FIELD_BUY_AMOUNT, "font020", "DISPOFF");
    switchCell(this, FIELD_BUY_AMOUNT, "font010", "DISPOFF");
    switchCell(this, FIELD_BUY_AMOUNT, "font021", "DISPOFF");
}

/* Moves the disk list's row cursor model to `row` (generating it on first use), or closes it
 * for a negative row. */
void beNDMWShopCtrl50::moveRowCursor(int row) {
    moveRowMark(this, g_diskListCursorSequences, row);
}

enum JunkStep { JUNK_STEP_MENU, JUNK_STEP_DONATE, JUNK_STEP_BUY, JUNK_STEP_FAREWELL };
enum JunkMenuChoice { JUNK_CHOICE_DONATE, JUNK_CHOICE_BUY, JUNK_CHOICE_LEAVE, JUNK_MENU_CHOICES };

/* The junk shop: bits given away add up over the whole game. When they pass a threshold, the script junkexit.lua runs and
 * the shop says that a development starts. The goods for sale are another entry of the menu. */
void beNDMWShopJunk::update() {
    switch (_st0) {
    case WINDOW_OPEN:
        _messenger->selectGroup("SUBWND");
        _messenger->appendInt(beNDMWStatus::JUNK);
        _messenger->dispatchSelected("GETSHOPDATA");
        if (_messenger->getObjectCount() > 0) {
            _junkItemList = (beNDMWItemBaseList *)_messenger->getObject(0);
            _totalGift = _messenger->getInt(1);
        }
        nextState(this);
        setStep(this, JUNK_STEP_MENU);
    case WINDOW_RUN:
        switch (_st1) {
        case JUNK_STEP_MENU:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect01> menu = beNDMWShopSelect01::_instantiateRefFromPool(userPool(this));
                    addChild(this, menu, SHOP_MSG_JUNK_MENU);
                    menu->_startPoint = _junkMenu;
                    igSmartPointer<igBoolList> enabled = igBoolList::_instantiateRefFromPool(userPool(this));
                    if (_totalGift >= JUNK_GIFT_MAX) {
                        appendTo(enabled.get(), false);
                    } else {
                        appendTo(enabled.get(), true);
                    }
                    if (_junkItemList->getCount() <= 0) {
                        appendTo(enabled.get(), false);
                    } else {
                        appendTo(enabled.get(), true);
                    }
                    appendTo(enabled.get(), true);
                    for (int i = 0; i < enabled->getCount(); i++) {
                        _messenger->selectGroup("TEXTCTL");
                        _messenger->appendString(FIELD_MESSAGE);
                        _messenger->appendString(g_fontNames[i]);
                        if (enabled->get(i)) {
                            _messenger->dispatchSelected("DEFAULTCOLOR");
                        } else {
                            _messenger->dispatchSelected("CANCELCOLOR");
                        }
                    }
                    menu->setDecideList(enabled);
                }
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    {
                        for (int i = 0; i < JUNK_MENU_CHOICES; i++) {
                            resetCellColor(this, FIELD_MESSAGE, g_fontNames[i]);
                        }
                    }
                    switch (_retCode) {
                    case JUNK_CHOICE_DONATE:
                        _junkMenu = JUNK_CHOICE_DONATE;
                        setStep(this, JUNK_STEP_DONATE);
                        return;
                    case JUNK_CHOICE_BUY:
                        _junkMenu = JUNK_CHOICE_BUY;
                        setStep(this, JUNK_STEP_BUY);
                        return;
                    default:
                    case JUNK_CHOICE_LEAVE:
                        nextState(this);
                        return;
                    }
                }
                break;
            }
            break;
        case JUNK_STEP_DONATE:
            switch (_st2) {
            case CHILD_OPEN:
                OPEN_CHILD(beNDMWShopCtrlEditBit, EDITBIT_JUNK);
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    if (_retCode != SELECT_NONE) {
                        _messenger->sendGroup("GAMERAM", "GETCOMMON");
                        igIntList *counters = ((beDataObjList *)_messenger->getObject(0))->searchIntList("COUNTER")->_data;
                        {
                            int count = counters->getCount();
                            int *giftTotal = &counters->get(COUNTER_JUNK_GIFT);
                            int newTotal = *giftTotal + (int)_retCode;
                            if (count != 0 && count > COUNTER_JUNK_GIFT) *giftTotal = newTotal;
                        }
                        sendGameRam(this, "GETPLAYER");
                        {
                            beDataObjList *player = (beDataObjList *)_messenger->getObject(0);
                            int bitsLeft = player->searchInt("BIT")->_data - _retCode;
                            player->searchInt("BIT")->_data = bitsLeft;
                        }
                        sendSubWindow(this, "UPDATE");
                        setStep(this, JUNK_STEP_MENU);
                        {
                            int thresholds[] = { JUNK_GIFT_1, JUNK_GIFT_2, JUNK_GIFT_3, JUNK_GIFT_4, JUNK_GIFT_5, JUNK_GIFT_6, JUNK_GIFT_7, JUNK_GIFT_8, JUNK_GIFT_9, -1 };
                            for (int i = 0; thresholds[i] != -1; i++) {
                                if (_totalGift < thresholds[i] && counters->get(COUNTER_JUNK_GIFT) >= thresholds[i]) {
                                    ((beLua *)_insight->getManagerByType(beLua::getClassMeta()))->runNamedChunk("junkexit.lua", "stagML13/lua");
                                    setStep(this, JUNK_STEP_FAREWELL);
                                    return;
                                }
                            }
                        }
                    } else {
                        setStep(this, JUNK_STEP_MENU);
                        return;
                    }
                }
                break;
            }
            break;
        case JUNK_STEP_BUY:
            switch (_st2) {
            case CHILD_OPEN:
                OPEN_CHILD(beNDMWShopCtrlSales, beNDMWStatus::JUNK);
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    setStep(this, JUNK_STEP_MENU);
                    return;
                }
                break;
            }
            break;
        case JUNK_STEP_FAREWELL:
            switch (_st2) {
            case CHILD_OPEN:
                OPEN_CHILD(beNDMWShopSelect00, SHOP_MSG_JUNK_DEVELOPMENT_STARTS);
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    nextState(this);
                    return;
                }
                break;
            }
            break;
        }
        break;
    case WINDOW_CLOSE:
        beginClose(this);
        return;
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

enum CardSetupStep { CARD_SETUP_PRESENT, CARD_SETUP_TITLES };
enum CardStep { CARD_STEP_WAIT_OPEN, CARD_STEP_MENU, CARD_STEP_PICK_PLAYER, CARD_STEP_PLAYER_MENU };
enum CardMenuChoice { CARD_CHOICE_ENTER, CARD_CHOICE_LEAVE };

/* The card album's screen, opened from its own stage: the menu, then which player, whose window beNDMWShopCtrlA1 does the
 * rest with that player's pad. It first shows its background and, when that is open, the titles and the list of who plays. */
void beNDMWShopCtrlA0::update() {
    switch (_st0) {
    case WINDOW_OPEN:
        switch (_st1) {
        case CARD_SETUP_PRESENT:
            presentModelAtOrigin("j_shback", 0, "SQ_OPENCARD", "SQ_CLOSE");
            presentModelAtOrigin("i_bgclear", 0, "SQ_OPEN", "SQ_CLOSE");
            nextStep(this);
            return;
        case CARD_SETUP_TITLES:
            if (isPlaying(this, "j_shback", "SQ_OPENCARD") != true) {
                {
                    igSmartPointer<beNDMWShopTitle03> shopTitle(beNDMWShopTitle03::_instantiateRefFromPool(userPool(this)));
                    addChild(this, shopTitle, 0);
                }
                {
                    igSmartPointer<beNDMWStatusTitle03> account(beNDMWStatusTitle03::_instantiateRefFromPool(userPool(this)));
                    addChild(this, account, 0);
                    _account = account;
                    _account->setCancelPromptEnabled(0);
                }
                {
                    igSmartPointer<beNDMWShopTitle01> serviceTitle(beNDMWShopTitle01::_instantiateRefFromPool(userPool(this)));
                    addChild(this, serviceTitle, _entCode);
                }
                for (int i = 0; i < MAX_PLAYERS; i++) {
                    if (getPlayer(this, i)->searchBool("ISUSE")->_data) {
                        _playerNoList->append(i);
                    }
                }
                {
                    igSmartPointer<beNDMWStatusTitle01> playerTitle(beNDMWStatusTitle01::_instantiateRefFromPool(userPool(this)));
                    addChild(this, playerTitle, 1);
                }
                nextState(this);
                return;
            }
            break;
        }
        break;
    case WINDOW_RUN:
        switch (_st1) {
        case CARD_STEP_WAIT_OPEN:
            if (isPlaying(this, "i_messwn", "SQ_OPEN") != true && _entCode == beNDMWStatus::CARD) {
                setStep(this, CARD_STEP_MENU);
                return;
            }
            break;
        case CARD_STEP_MENU:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect02> menu(beNDMWShopSelect02::_instantiateRefFromPool(userPool(this)));
                    addChild(this, menu, SHOP_MSG_CARD_SELECT_DIGIMON);
                    _account->setCancelPromptEnabled(0);
                }
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    switch (_retCode) {
                    case CARD_CHOICE_ENTER:
                        setStep(this, CARD_STEP_PICK_PLAYER);
                        return;
                    default:
                    case CARD_CHOICE_LEAVE:
                        nextState(this);
                        ((beSystem *)_insight->getManagerByType(beSystem::getClassMeta()))->_isSResetEnable = 0;
                        return;
                    }
                }
                break;
            }
            break;
        case CARD_STEP_PICK_PLAYER:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect02> picker(beNDMWShopSelect02::_instantiateRefFromPool(userPool(this)));
                    addChild(this, picker, SELECT_NONE);
                    for (int j = 0; j < _playerNoList->getCount(); j++) {
                        picker->_playerNoList->append(_playerNoList->get(j));
                    }
                }
                _account->setCancelPromptEnabled(1);
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (_subWindow.p->_count != _nowProcKazu) {
                    switch (_retCode) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                        {
                            beNDMWStatusTitle01 *playerTitle;
                            FIND_CHILD(playerTitle, beNDMWStatusTitle01)
                            if (playerTitle != 0) {
                                playerTitle->_playerNo = _playerNoList->get(_retCode);
                                playerTitle->showShopLayout();
                                _playerNo = _playerNoList->get(_retCode);
                            }
                        }
                        {
                            igSmartPointer<beNDMWShopCtrlA1> playerMenu(beNDMWShopCtrlA1::_instantiateRefFromPool(userPool(this)));
                            playerMenu.p->bindContext(this, _insight, _playerNoList->get(_retCode), 0);
                            _subWindow->append(playerMenu.p);
                        }
                        countChildren(this);
                        setStep(this, CARD_STEP_PLAYER_MENU);
                        return;
                    default:
                        setStep(this, CARD_STEP_MENU);
                        return;
                    }
                }
                break;
            }
            break;
        case CARD_STEP_PLAYER_MENU:
            if (childClosed(this)) {
                setStep(this, CARD_STEP_PICK_PLAYER);
                return;
            }
            break;
        }
        break;
    case WINDOW_CLOSE:
        beginClose(this);
        _account = 0;
        return;
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* The steps of beNDMWShopCtrlA1 continue the numbering of beNDMWShopCtrlA0's; beNDMWShopCtrlA2
 * returns the step to resume with as its _retCode. */
enum CardPlayerStep { CARD_PLAYER_STEP_MENU = 4, CARD_PLAYER_STEP_BOOSTER = 5, CARD_PLAYER_STEP_ALBUM = 6 };
enum CardPlayerChoice { CARD_PLAYER_CHOICE_BOOSTER, CARD_PLAYER_CHOICE_ALBUM };
enum AlbumPhase { ALBUM_OPEN, ALBUM_SHOW_PAGE_COUNT, ALBUM_BROWSE };
/* _recNo of the card booster disk in the player's DISKFOLDER. */
enum { CARD_BOOSTER_REC_NO = 10 };

/* The cards of one player: a menu, then either a booster pack, which beNDMWShopCtrlA2 opens (a message when he has none), or his album, whose page
 * follows the cursor. The button guide (i_staccount) and the message window (i_messwn) close while the album is open. */
void beNDMWShopCtrlA1::update() {
    switch (_st0) {
    case WINDOW_OPEN:
        setState(this, CurrentState(this) + 1);
        setStep(this, CARD_PLAYER_STEP_MENU);
        return;
    case WINDOW_RUN:
        switch (_st1) {
        case CARD_PLAYER_STEP_MENU:
            switch (_st2) {
            case CHILD_OPEN:
                _messenger->selectReceivers("MODELCTRL", "j_shbase", _playerNo);
                _messenger->appendString("SQ_OPEN");
                _messenger->dispatchSelected("ISSEQNAME");
                if (_messenger->getBool(0) == true) {
                    return;
                }
                OPEN_CHILD(beNDMWShopSelect02, SHOP_MSG_CARD_MENU);
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    switch (_retCode) {
                    case CARD_PLAYER_CHOICE_BOOSTER:
                        setStep(this, CARD_PLAYER_STEP_BOOSTER);
                        return;
                    case CARD_PLAYER_CHOICE_ALBUM:
                        setStep(this, CARD_PLAYER_STEP_ALBUM);
                        return;
                    default:
                        nextState(this);
                        return;
                    }
                }
                break;
            }
            break;
        case CARD_PLAYER_STEP_BOOSTER:
            switch (_st2) {
            case CHILD_OPEN: {
                const igObjectList *disks = getPlayer(this)->searchObjectList("DISKFOLDER")->_data;
                int boosters = 0;
                int i = 0;
                while (i < disks->getCount()) {
                    beNDMWItemDisk *disk = (beNDMWItemDisk *)disks->get(i);
                    if (disk != 0 && disk->_recNo == CARD_BOOSTER_REC_NO) {
                        boosters = DiskCount(disk);
                        break;
                    }
                    i++;
                }
                if (boosters > 0) {
                    igSmartPointer<beNDMWShopCtrlA2> opener = beNDMWShopCtrlA2::_instantiateRefFromPool(userPool(this));
                    addChild(this, opener, boosters);
                } else {
                    igSmartPointer<beNDMWShopSelect03> message = beNDMWShopSelect03::_instantiateRefFromPool(userPool(this));
                    addChild(this, message, SHOP_MSG_CARD_NO_BOOSTER);
                    playSound(this, "CURSOR_NG");
                }
                countChildren(this);
                nextSubStep(this);
            }
            case CHILD_WAIT:
                if (childClosed(this)) {
                    switch (_retCode) {
                    case CARD_PLAYER_STEP_ALBUM:
                        setStep(this, CARD_PLAYER_STEP_ALBUM);
                        return;
                    case CARD_PLAYER_STEP_MENU:
                        setStep(this, CARD_PLAYER_STEP_MENU);
                        return;
                    default:
                    case 0:
                        setStep(this, CARD_PLAYER_STEP_MENU);
                        return;
                    }
                }
                break;
            }
            break;
        case CARD_PLAYER_STEP_ALBUM:
            switch (_st2) {
            case ALBUM_OPEN:
                _messenger->sendNamed("MODELCTRL", "i_staccount", 0, "SQ_CLOSE");
                _messenger->sendNamed("MODELCTRL", "i_messwn", 0, "SQ_CLOSE");
                switchCell(this, FIELD_ALBUM_KEYS, g_fontNames[2], "DISPOFF");
                OPEN_CHILD(beNDMWShopSelectA0, 0);
                showFirstAlbumPage();
                countChildren(this);
                nextSubStep(this);
                return;
            case ALBUM_SHOW_PAGE_COUNT:
                if (isPlaying(this, "j_shcardwin", "SQ_OPEN") == true) {
                    return;
                }
                /* page 1 of 9 */
                setCellText(this, FIELD_ALBUM_PAGE, "font000", "1");
                setCellText(this, FIELD_ALBUM_PAGE, "font001", "9");
                nextSubStep(this);
            case ALBUM_BROWSE:
                /* While the page selector is open its _retCode is the selected page; _st3 holds the page shown. */
                if (!childClosed(this)) {
                    if (_retCode != SELECT_NONE && _st3 != _retCode) {
                        showAlbumPage();
                        _st3 = _retCode;
                        return;
                    }
                } else {
                    closeAlbumPage();
                    runMessageScript("txt_status.lua", STATUS_MSG_KEY_HELP);
                    switchCell(this, FIELD_ALBUM_KEYS, g_fontNames[2], "DISPON");
                    _messenger->selectReceivers("MODELCTRL", "i_staccount", 0);
                    _messenger->appendString("SQ_OPEN");
                    _messenger->appendVec3(igVec3f(g_vec3Zero[0], g_vec3Zero[1], g_vec3Zero[2]));
                    _messenger->dispatchSelected("GENERATE");
                    _messenger->selectReceivers("MODELCTRL", "i_messwn", 0);
                    _messenger->appendString("SQ_OPEN");
                    _messenger->appendVec3(igVec3f(g_vec3Zero[0], g_vec3Zero[1], g_vec3Zero[2]));
                    _messenger->dispatchSelected("GENERATE");
                    setStep(this, CARD_PLAYER_STEP_MENU);
                    return;
                }
                break;
            }
            break;
        }
        break;
    case WINDOW_CLOSE:
        beginClose(this);
        return;
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* The pooled empty string token. */
static inline const char *EmptyString()
{
    return Gap::Core::igInternalStringPool::getDefault()->setString(0);
}

/* The album shows CARDS_PER_PAGE cards a page: models at ram number 0 for owned cards, the blank
 * card j_shcard00 at the slot's own ram number otherwise. */
enum { CARDS_PER_PAGE = 6, ALBUM_PAGES = 9, CARD_COUNT = 50, LAST_CARD_NO = CARD_COUNT - 1 };
/* _cardRamNoList entry of a slot with no model. */
enum { NO_MODEL = -1 };

void beNDMWShopCtrlA1::showFirstAlbumPage() {
    igBoolList *owned = getPlayer(this)->searchBoolList("CARDLIST")->_data;
    _messenger->sendNamed("DATABASE", "card", 0, "GETDATABASE");
    beDataBase *database;
    if (_messenger->getObjectCount() > 0) {
        database = (beDataBase *)_messenger->getObject(0);
    } else {
        return;
    }
    for (int slot = 0; slot < CARDS_PER_PAGE; slot++) {
        /* Both lookups are repeated below; these results are unused. */
        database->getRecordString(slot, "CARDINFO");
        database->getRecordString(slot, "SQALBUM");
        if (owned->get(slot)) {
            igStringRef name(database->getRecordString(slot, "CARDINFO"));
            presentModelAtOrigin(name.p, 0, database->getRecordString(slot, "SQALBUM"), 0);
            _cardInfoList->append(name);
            _cardRamNoList->append(0);
        } else {
            presentModelAtOrigin("j_shcard00", slot, database->getRecordString(slot, "SQALBUM"), 0);
            _cardInfoList->append("j_shcard00");
            _cardRamNoList->append(slot);
        }
    }
}

void beNDMWShopCtrlA1::showAlbumPage() {
    char pageText[2];
    beDataBase *database;
    igBoolList *owned = getPlayer(this)->searchBoolList("CARDLIST")->_data;
    int page = _retCode;
    _messenger->sendNamed("DATABASE", "card", 0, "GETDATABASE");
    if (_messenger->getObjectCount() > 0) {
        database = (beDataBase *)_messenger->getObject(0);
    } else {
        return;
    }
    pageText[1] = 0;
    pageText[0] = page + '1';
    setCellText(this, FIELD_ALBUM_PAGE, "font000", pageText);
    switch (page) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
        for (int slot = 0; slot < CARDS_PER_PAGE; slot++) {
            igStringRef shown = _cardInfoList->get(slot);
            int cardNo = page * CARDS_PER_PAGE + slot;
            int ramNo = _cardRamNoList->get(slot);
            if (cardNo > LAST_CARD_NO) {
                sendModelSequence(shown.p, ramNo, "SQ_CLOSE");
                _cardInfoList->set(slot, igStringRef("blank"));
                _cardRamNoList->set(slot, NO_MODEL);
            } else if (owned->get(cardNo)) {
                if (ramNo != NO_MODEL) sendModelSequence(shown.p, ramNo, "SQ_CLOSE");
                igStringRef name(database->getRecordString(cardNo, "CARDINFO"));
                presentModelAtOrigin(name.p, 0, database->getRecordString(cardNo, "SQALBUM"), 0);
                _cardInfoList->set(slot, name);
                _cardRamNoList->set(slot, 0);
            } else {
                if (ramNo != NO_MODEL) {
                    if (strcmp(shown.p, "j_shcard00") == 0)
                        continue;
                    sendModelSequence(shown.p, ramNo, "SQ_CLOSE");
                }
                presentModelAtOrigin("j_shcard00", slot, database->getRecordString(slot, "SQALBUM"), 0);
                _cardInfoList->set(slot, igStringRef("j_shcard00"));
                _cardRamNoList->set(slot, slot);
            }
        }
        break;
    }
}

void beNDMWShopCtrlA1::closeAlbumPage() {
    igStringRefList *names = _cardInfoList;
    for (int slot = 0; slot < names->getCount(); slot++) {
        {
            igStringRef name = names->get(slot);
            int ramNo = _cardRamNoList->get(slot);
            if (ramNo != NO_MODEL) {
                sendModelSequence(name.p, ramNo, "SQ_CLOSE");
            }
        }
        names = _cardInfoList;
    }
    _cardInfoList->removeAll();
    _cardRamNoList->_count = 0;
}

enum BoosterStep { BOOSTER_STEP_OFFER = 7, BOOSTER_STEP_OPEN_PACK = 8 };
enum BoosterOfferSubstep { OFFER_SHOW_PACKS, OFFER_WAIT_DESCRIPTION, OFFER_ASK, OFFER_WAIT_ANSWER };
enum BoosterOpenSubstep { OPEN_DRAW_CARDS, OPEN_WAIT_RESULT };
enum BoosterChoice { BOOSTER_CHOICE_OPEN = 0, BOOSTER_CHOICE_ALBUM = 1 };
/* Results the card shop (beNDMWShopCtrlA1) reads back from the booster window. */
enum BoosterResult { BOOSTER_RESULT_MENU = 4, BOOSTER_RESULT_ALBUM = 6 };
enum CardRarity { CARD_RARITY_NORMAL, CARD_RARITY_RARE, CARD_RARITY_SUPER_RARE };
enum {
    BOOSTER_PACK_REC_NO = 10, /* the booster-pack disk in the player's disk folder */
    BOOSTER_PACK_CARDS = 3,
    CARD_CHANCE_SCALE = 1000  /* KAKURITSU is in thousandths */
};

enum EvolveOpenStep { EVOLVE_OPEN_MESSAGE_WINDOW, EVOLVE_SET_UP_LIST };
enum EvolveStep {
    EVOLVE_STEP_OPEN_LIST,
    EVOLVE_STEP_SHOW_SELECTION,
    EVOLVE_STEP_SELECT,
    EVOLVE_STEP_CONFIRM,
    EVOLVE_STEP_REFUSE
};
enum EvolveConfirmSubstep {
    CONFIRM_ASK,
    CONFIRM_WAIT_ANSWER,
    CONFIRM_NOTICE,
    CONFIRM_WAIT_NOTICE,
    CONFIRM_ASK_AGAIN,
    CONFIRM_WAIT_SECOND_ANSWER,
    CONFIRM_EVOLVE,
    CONFIRM_WAIT_EVOLVED
};
/* EVOLVE_STEP_REFUSE keeps the reason in _st2 and counts its substeps in _st3. */
enum EvolveRefusal { REFUSE_CURRENT_SPECIES, REFUSE_EQUIPMENT };
enum EvolveRefuseSubstep { REFUSE_SHOW_MESSAGE, REFUSE_WAIT_MESSAGE };
/* Result the Digilabo window (beNDMWShopCtrlDigilabo) reads back: the player's Digimon changed. */
enum { EVOLVE_RESULT_EVOLVED = 1 };
enum {
    EVOLVE_MAX_PAGES = 2,
    EVOLVE_EMPTY_SELECT_MAX = 2
};

static inline beNDMWShinkaObjectList *EvolutionList(const beNDMWShopCtrlEvolve *self)
{
    return self->_shinkaCtrl->_list.p;
}

/* Sends TEXTCTL `command` with `value` to text element `name` of text type `type`. */
#define TEXT_CONTROL(window, type, name, value, command) { \
    (window)->_messenger->selectGroup("TEXTCTL"); \
    (window)->_messenger->appendString(type); \
    (window)->_messenger->appendString(name); \
    (window)->_messenger->appendString(value); \
    (window)->_messenger->dispatchSelected(command); }

/* The booster-pack window: shows the player's unopened packs, offers to open one and deals three
 * cards drawn by their KAKURITSU weights into the player's CARDLIST. */
void beNDMWShopCtrlA2::update() {
    unsigned cardRolls[BOOSTER_PACK_CARDS];
    beDataObjList *player;
    beNDMWStatus *status;
    BoosterCardTexts cardTextNames;
    const char *packSequence;
    int bestRarity;
    switch (_st0) {
    case WINDOW_OPEN:
        setState(this, CurrentState(this) + 1);
        setStep(this, BOOSTER_STEP_OFFER);
        return;
    case WINDOW_RUN:
        switch (_st1) {
        case BOOSTER_STEP_OFFER:
            switch (_st2) {
            case OFFER_SHOW_PACKS:
                /* The entry code is the number of packs the player holds. */
                switch (_entCode) {
                case 1: packSequence = "SQ_OPEN00"; break;
                case 2: packSequence = "SQ_OPEN01"; break;
                case 3: packSequence = "SQ_OPEN02"; break;
                case 4: packSequence = "SQ_OPEN03"; break;
                case 5: packSequence = "SQ_OPEN04"; break;
                case 6: packSequence = "SQ_OPEN05"; break;
                case 7: packSequence = "SQ_OPEN06"; break;
                case 8: packSequence = "SQ_OPEN07"; break;
                case 9: packSequence = "SQ_OPEN08"; break;
                }
                presentModelAtOrigin("j_shbooster", 0, packSequence, "SQ_CLOSE");
                OPEN_CHILD(beNDMWShopSelect03, SHOP_MSG_CARD_BOOSTER_LEFT);
                countChildren(this);
                nextSubStep(this);
            case OFFER_WAIT_DESCRIPTION:
                if (childClosed(this)) {
                    nextSubStep(this);
                }
                break;
            case OFFER_ASK:
                OPEN_CHILD(beNDMWShopSelect02, SHOP_MSG_CARD_OPEN_ANOTHER);
                countChildren(this);
                nextSubStep(this);
            case OFFER_WAIT_ANSWER:
                if (childClosed(this)) {
                    switch (_retCode) {
                    case BOOSTER_CHOICE_OPEN:
                        playQueuedModelClose();
                        _modelCloseInfoNameList->removeAll();
                        _modelCloseRamNoList->_count = 0;
                        _modelCloseSeqNameList->removeAll();
                        setStep(this, BOOSTER_STEP_OPEN_PACK);
                        return;
                    case BOOSTER_CHOICE_ALBUM:
                        _mother->_retCode = BOOSTER_RESULT_ALBUM;
                        nextState(this);
                        return;
                    default:
                        _mother->_retCode = BOOSTER_RESULT_MENU;
                        nextState(this);
                        return;
                    }
                }
                break;
            }
            break;
        case BOOSTER_STEP_OPEN_PACK:
            switch (_st2) {
            case OPEN_DRAW_CARDS:
                {
                    igSmartPointer<beNDMWShopSelect03> result = beNDMWShopSelect03::_instantiateRefFromPool(userPool(this));
                    addChild(this, result, 0);
                    selectPlayer(this);
                    player = (beDataObjList *)_messenger->getObject(0);
                    {
                        const igObjectList *disks = player->searchObjectList("DISKFOLDER")->_data.p;
                        for (int slot = 0; slot < disks->getCount(); slot++) {
                            beNDMWItemDisk *disk = (beNDMWItemDisk *)disks->get(slot);
                            if (disk != 0 && disk->_recNo == BOOSTER_PACK_REC_NO) {
                                if (DiskCount(disk) > 0) disk->_kazu = DiskCount(disk) - 1;
                                break;
                            }
                        }
                    }
                    _messenger->sendNamed("DATABASE", "card", 0, "GETDATABASE");
                    {
                        beDataBase *cards = (beDataBase *)_messenger->getObject(0);
                        status = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
                        bestRarity = 0;
                        cardTextNames = g_boosterCardNameTexts;
                        BoosterCardTexts cardModelSequences = g_boosterCardOpenSequences;
                        for (int i = 0; i < BOOSTER_PACK_CARDS; i++) {
                            bool drawn;
                            cardRolls[i] = (status->_system->_random.p->getNumber() % CARD_CHANCE_SCALE) * CARD_CHANCE_SCALE;
                            drawn = 0;
                            int chance = 0;
                            int cardNo = 0;
                            int cardCount = cards->getRecordCount();
                            for (; cardNo < cardCount; cardNo++) {
                                chance += cards->getRecordInt(cardNo, "KAKURITSU") * CARD_CHANCE_SCALE;
                                if (cardRolls[i] < (unsigned)chance) { drawn = 1; break; }
                            }
                            if (drawn == 0) cardNo = cardCount - 1;
                            {
                                igBoolList *obtainedCards = player->searchBoolList("CARDLIST")->_data;
                                obtainedCards->set(cardNo, true);
                            }
                            if (bestRarity < cards->getRecordInt(cardNo, "RARE")) bestRarity = cards->getRecordInt(cardNo, "RARE");
                            result.get()->queueText(FIELD_TALK, cardTextNames.text[i], cards->getRecordString(cardNo, "NAME"), "LEFT");
                            result.p->presentModelAtOrigin(cards->getRecordString(cardNo, "CARDINFO"), i, cardModelSequences.text[i], "SQ_CLOSE");
                            {
                                float red;
                                float green;
                                float blue;
                                switch (cards->getRecordInt(cardNo, "RARE")) {
                                case CARD_RARITY_SUPER_RARE: red = 0.0f; green = 1.0f; blue = 0.0f; break;
                                case CARD_RARITY_RARE: red = 1.0f; green = 1.0f; blue = 0.0f; break;
                                default: red = 1.0f; green = 1.0f; blue = 1.0f; break;
                                }
                                _messenger->selectGroup("TEXTCTL");
                                _messenger->appendString(FIELD_TALK);
                                _messenger->appendString(cardTextNames.text[i]);
                                _messenger->appendVec3(igVec3f(red, green, blue));
                                _messenger->dispatchSelected("COLOR");
                            }
                        }
                    }
                    switch (bestRarity) {
                    case CARD_RARITY_SUPER_RARE: result->_entCode = SHOP_MSG_CARD_RARE; break;
                    case CARD_RARITY_RARE: result->_entCode = SHOP_MSG_CARD_UNCOMMON; break;
                    default: result->_entCode = SHOP_MSG_CARD_ALL_COMMON; break;
                    }
                }
                countChildren(this);
                nextSubStep(this);
            case OPEN_WAIT_RESULT:
                if (childClosed(this)) {
                    BoosterCardTexts cardTextNamesToReset = g_boosterCardNameTextsReset;
                    for (int k = 0; k < BOOSTER_PACK_CARDS; k++) {
                        resetCellColor(this, FIELD_TALK, cardTextNamesToReset.text[k]);
                    }
                    _mother->_retCode = BOOSTER_RESULT_MENU;
                    nextState(this);
                    return;
                }
                break;
            }
            break;
        }
        break;
    case WINDOW_CLOSE:
        beginClose(this);
        return;
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* The Digivolution menu of the Digilabo: lists the evolutions the player's Digimon can take, eight
 * to a page with the selected one's stats and explanation, and evolves after two confirmations. _st3 is the row last described.
 * Refused are the form he has and one that cannot hold what he wears (WEAPONEQUIPCHECK); _st2 then says which. */
void beNDMWShopCtrlEvolve::update() {
    int count;

    switch (_st0) {
    case WINDOW_OPEN:
        switch (_st1) {
        case EVOLVE_OPEN_MESSAGE_WINDOW:
            presentModelAtOrigin("i_messwn", 0, "SQ_STOPEN", "SQ_STCLOSE");
            nextStep(this);
        case EVOLVE_SET_UP_LIST:
            if (isPlaying(this, "i_messwn", "SQ_STOPEN") != true) {
                _shinkaCtrl->setup(_insight, _playerNo);
                if (EvolutionList(this)->getCount() > TECHNIQUE_ROWS) {
                    _maxPage = EVOLVE_MAX_PAGES;
                } else {
                    _maxPage = 1;
                }
                _nowPage = 0;
                _cursor = 0;
                if (_maxPage > 1) {
                    presentModelAtOrigin("j_shwin", 0, "SQ_SINKAONOPEN", "SQ_CLOSE");
                    presentPageArrows(igVec3f(FORM_ARROW_LEFT_X, PAGE_ARROW_Y, 0.0f), igVec3f(FORM_ARROW_RIGHT_X, PAGE_ARROW_Y, 0.0f));
                    queueText(FIELD_FORM_PAGE, g_fontNames[0], " ", "RIGHT");
                    queueText(FIELD_FORM_PAGE, g_fontNames[1], " ", "RIGHT");
                } else {
                    presentModelAtOrigin("j_shwin", 0, "SQ_SINKAOFFOPEN", "SQ_CLOSE");
                }
                CLOSE_TEXT_LATER(this, FIELD_MESSAGE, "font100");
                runMessageScript("txt_shop.lua", SHOP_MSG_LAB_SELECT_TECH);
                CLOSE_TEXT_LATER(this, FIELD_LAB_TITLES, g_fontNames[0]);
                CLOSE_TEXT_LATER(this, FIELD_LAB_TITLES, g_fontNames[1]);
                runMessageScript("txt_shop.lua", SHOP_MSG_LAB_TITLES);
                {
                    int row;
                    for (int row = 0; row < TECHNIQUE_ROWS; row++) {
                        queueText(FIELD_FORM_NAMES, g_fontNames[row], " ", "LEFT");
                        queueText(FIELD_FORM_LEVEL_LABELS, g_fontNames[row], " ", "LEFT");
                        queueText(FIELD_FORM_LEVELS, g_fontNames[row], " ", "RIGHT");
                    }
                }
                {
                    int stat;
                    const StatRowNames *statRow;
                    for (stat = 0, statRow = g_evolveStatRowTexts; stat < EVOLVE_STAT_ROWS; stat++, statRow++) {
                        queueText(FIELD_FORM_STATS, statRow->label, " ", "LEFT");
                        queueText(FIELD_FORM_STATS, statRow->value, " ", "RIGHT");
                    }
                }
                runMessageScript("txt_shop.lua", SHOP_MSG_LAB_STAT_NAMES);
                queueText(FIELD_MESSAGE, g_fontNames[0], " ", "LEFT");
                nextState(this);
                setStep(this, EVOLVE_STEP_OPEN_LIST);
                return;
            }
            break;
        }
        break;
    case WINDOW_RUN:
        switch (_st1) {
        case EVOLVE_STEP_OPEN_LIST:
            {
                igSmartPointer<beNDMWStatusSelectE1> selector = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
                addChild(this, selector, 0);
                {
                    selector->_offsetPos.set(FORM_LIST_X, FORM_LIST_Y, 0.0f);
                    selector->_startPoint = _cursor;
                    count = EvolutionList(this)->getCount();
                    if (count == 0) {
                        selector->_selectMax = EVOLVE_EMPTY_SELECT_MAX;
                    } else {
                        switch (_nowPage) {
                        case 0:
                            if (count > TECHNIQUE_ROWS) {
                                selector->_selectMax = TECHNIQUE_ROWS;
                            } else {
                                selector->_selectMax = count;
                            }
                            break;
                        case 1:
                            selector->_selectMax = count - TECHNIQUE_ROWS;
                            break;
                        }
                    }
                }
            }
            countChildren(this);
            nextStep(this);
            _retCode = _cursor;
            refreshText(true, false);
        case EVOLVE_STEP_SHOW_SELECTION:
            if (_retCode != SELECT_NONE) {
                refreshText(false, true);
            }
            nextStep(this);
            _st3 = _retCode;
        case EVOLVE_STEP_SELECT:
            if (_subWindow.p->_count == _nowProcKazu) {
                if (_retCode != SELECT_NONE) {
                    if (_st3 != _retCode) {
                        setStep(this, EVOLVE_STEP_SHOW_SELECTION);
                        return;
                    }
                    {
                        beNDMWWindowSelect *selector;
                        FIND_CHILD(selector, beNDMWStatusSelectE1)
                        if (selector->canRequestFO2TOP()) {
                            bool pageTurned = false;
                            if (prevPage()) {
                                pageTurned = true;
                            } else if (nextPage()) {
                                pageTurned = true;
                            }
                            if (pageTurned) {
                                setState(selector, WINDOW_RELOAD);
                                count = EvolutionList(this)->getCount();
                                if (count == 0) {
                                    selector->_selectMax = EVOLVE_EMPTY_SELECT_MAX;
                                } else {
                                    switch (_nowPage) {
                                    case 0:
                                        if (count > TECHNIQUE_ROWS) {
                                            selector->_selectMax = TECHNIQUE_ROWS;
                                        } else {
                                            selector->_selectMax = count;
                                        }
                                        break;
                                    case 1:
                                        selector->_selectMax = count - TECHNIQUE_ROWS;
                                        break;
                                    }
                                }
                                setStep(this, EVOLVE_STEP_SHOW_SELECTION);
                                _retCode = 0;
                                refreshText(true, false);
                                return;
                            }
                        }
                    }
                }
            } else {
                switch (_retCode) {
                case SELECT_NONE:
                    _mother->_retCode = SELECT_NONE;
                    nextState(this);
                    return;
                default: {
                    _cursor = _retCode;
                    beNDMWShinkaObject *evolution = (beNDMWShinkaObject *)EvolutionList(this)->get(_cursor + _nowPage * TECHNIQUE_ROWS);
                    int currentSpecies = getPlayer(this)->searchInt("DIGIMONNO")->_data;
                    _messenger->selectGroup("GAMERAM");
                    _messenger->appendInt(_playerNo);
                    _messenger->appendInt(evolution->_id);
                    _messenger->dispatchSelected("WEAPONEQUIPCHECK");
                    if (currentSpecies == evolution->_id) {
                        setStep(this, EVOLVE_STEP_REFUSE);
                        _st2 = REFUSE_CURRENT_SPECIES;
                        _st3 = REFUSE_SHOW_MESSAGE;
                        playSound(this, "CURSOR_NG");
                        return;
                    }
                    if (_messenger->getBool(0) == 0) {
                        setStep(this, EVOLVE_STEP_REFUSE);
                        _st2 = REFUSE_EQUIPMENT;
                        _st3 = REFUSE_SHOW_MESSAGE;
                        playSound(this, "CURSOR_NG");
                        return;
                    }
                    setStep(this, EVOLVE_STEP_CONFIRM);
                    return;
                }
                }
            }
            break;
        case EVOLVE_STEP_CONFIRM:
            switch (_st2) {
            case CONFIRM_ASK:
                OPEN_CHILD(beNDMWShopSelect01, SHOP_MSG_LAB_USE_TECH);
                countChildren(this);
                nextSubStep(this);
            case CONFIRM_WAIT_ANSWER:
                if (childClosed(this)) {
                    switch (_retCode) {
                    case ANSWER_YES:
                        nextSubStep(this);
                        return;
                    case ANSWER_NO:
                    default:
                        setStep(this, EVOLVE_STEP_OPEN_LIST);
                        return;
                    }
                }
                break;
            case CONFIRM_NOTICE:
                OPEN_CHILD(beNDMWShopSelect00, SHOP_MSG_LAB_ITEMS_ARE_RESET);
                countChildren(this);
                nextSubStep(this);
            case CONFIRM_WAIT_NOTICE:
                if (!childClosed(this)) break;
                nextSubStep(this);
            case CONFIRM_ASK_AGAIN:
                OPEN_CHILD(beNDMWShopSelect01, SHOP_MSG_LAB_USE_TECH_OR_RETURN);
                countChildren(this);
                nextSubStep(this);
            case CONFIRM_WAIT_SECOND_ANSWER:
                if (childClosed(this)) {
                    switch (_retCode) {
                    case ANSWER_YES:
                        nextSubStep(this);
                        return;
                    case ANSWER_NO:
                    default:
                        setStep(this, EVOLVE_STEP_OPEN_LIST);
                        return;
                    }
                }
                break;
            case CONFIRM_EVOLVE: {
                int evolutionCount;
                {
                    igSmartPointer<beNDMWShopSelect00> message = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                    addChild(this, message, 0);
                    CLOSE_TEXT_LATER(message, FIELD_MESSAGE, "font100");
                    runMessageScript("txt_shop.lua", SHOP_MSG_LAB_REGISTERED);
                }
                beNDMWShinkaObjectList *evolutions = EvolutionList(this);
                int index = _cursor + _nowPage * TECHNIQUE_ROWS;
                evolutionCount = evolutions->_count;
                if (evolutionCount > 0 && index < evolutionCount) {
                    beNDMWShinkaObject *chosen = evolutions->get(index);
                    _messenger->sendNamed("DATABASE", "shinka", 0, "GETDATABASE");
                    const char *explanation = ((beDataBase *)_messenger->getObject(0))->getRecordString(chosen->_id, "EXPLANATION");
                    setCellText(this, FIELD_MESSAGE, g_fontNames[0], explanation);
                    switchCell(this, FIELD_MESSAGE, g_fontNames[0], "DISPON");
                    applyEvolution();
                }
                countChildren(this);
                nextSubStep(this);
            }
            case CONFIRM_WAIT_EVOLVED:
                if (childClosed(this)) {
                    _mother->_retCode = EVOLVE_RESULT_EVOLVED;
                    nextState(this);
                    return;
                }
                break;
            }
            break;
        case EVOLVE_STEP_REFUSE:
            switch (_st3) {
            case REFUSE_SHOW_MESSAGE:
                {
                    igSmartPointer<beNDMWShopSelect00> message = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                    addChild(this, message, 0);
                    CLOSE_TEXT_LATER(message, FIELD_MESSAGE, "font000");
                    if (_st2 == REFUSE_CURRENT_SPECIES) {
                        message->runMessageScript("txt_shop.lua", SHOP_MSG_LAB_OTHER_DIGIMON);
                    } else {
                        message->runMessageScript("txt_shop.lua", SHOP_MSG_LAB_NO_ITEM_TO_EQUIP);
                    }
                }
                countChildren(this);
                _st3++;
            case REFUSE_WAIT_MESSAGE:
                if (childClosed(this)) {
                    setStep(this, EVOLVE_STEP_OPEN_LIST);
                    return;
                }
                break;
            }
            break;
        }
        break;
    case WINDOW_CLOSE:
        beginClose(this);
        return;
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* Rewrites the Digivolution window texts: with `refreshRows`, the eight rows of the current page
 * (name, "Lv" and level, hidden past the end of the list) and the page counter; with
 * `refreshDescription`, the stats and explanation of the evolution under the cursor. */
void beNDMWShopCtrlEvolve::refreshText(int refreshRows, int refreshDescription) {
    char levelText[28];
    int stats[EVOLVE_STAT_ROWS];
    char statText[16];
    char pageText[4];
    beNDMWShinkaObjectList *evolutions;
    int row;
    int stat;
    const char *name;
    if (refreshRows != 0) {
        const char **rowName;
        evolutions = EvolutionList(this);
        for (row = 0, rowName = g_fontNames; row < TECHNIQUE_ROWS; row++, rowName++) {
            int index = row + _nowPage * TECHNIQUE_ROWS;
            if (evolutions->getCount() - 1 < index) {
                switchCell(this, FIELD_FORM_NAMES, *rowName, "DISPOFF");
                switchCell(this, FIELD_FORM_LEVEL_LABELS, *rowName, "DISPOFF");
                switchCell(this, FIELD_FORM_LEVELS, *rowName, "DISPOFF");
            } else {
                beNDMWShinkaObject *evolution = evolutions->get(index);
                name = evolution->_name.p;
                setCellText(this, FIELD_FORM_NAMES, *rowName, name);
                switchCell(this, FIELD_FORM_NAMES, *rowName, "DISPON");
                setLevelLabel(this, FIELD_FORM_LEVEL_LABELS, *rowName);
                switchCell(this, FIELD_FORM_LEVEL_LABELS, *rowName, "DISPON");
                sprintf(levelText, "%d", evolutions->get(index)->_level);
                setCellText(this, FIELD_FORM_LEVELS, *rowName, levelText);
                switchCell(this, FIELD_FORM_LEVELS, *rowName, "DISPON");
            }
        }
        if (_maxPage > 1) {
            pageText[1] = 0;
            pageText[0] = '1' + _nowPage;
            setCellText(this, FIELD_FORM_PAGE, g_fontNames[0], pageText);
            pageText[0] = '0' + _maxPage;
            setCellText(this, FIELD_FORM_PAGE, g_fontNames[1], pageText);
        }
    }
    beNDMWShinkaObject *selection;
    if (refreshDescription != 0) {
        int cursor = _retCode;
        if (cursor != SELECT_NONE) {
            beNDMWShinkaObjectList *selectionList = EvolutionList(this);
            int pageStart = _nowPage * TECHNIQUE_ROWS;
            int selected = pageStart + cursor;
            if (selected < selectionList->getCount()) {
                int *statValue;
                const StatRowNames *statRow;
                selection = (beNDMWShinkaObject *)selectionList->get(selected);
                stats[0] = selection->_hpMax;
                stats[1] = selection->_mpMax;
                stats[2] = selection->_tsuyosa;
                stats[3] = selection->_mamori;
                stats[4] = selection->_kashikosa;
                stats[5] = selection->_seishin;
                stats[6] = selection->_subayasa;
                stats[7] = selection->_blunt;
                stats[8] = selection->_slash;
                stats[9] = selection->_stab;
                stats[10] = selection->_bash;
                stats[11] = selection->_shot;
                stats[12] = selection->_crush;
                stats[13] = selection->_blast;
                stats[14] = selection->_heal;
                stats[15] = selection->_force;
                for (stat = 0, statValue = stats, statRow = g_evolveStatRowTexts; stat < EVOLVE_STAT_ROWS; stat++, statValue++, statRow++) {
                    sprintf(statText, "%d", *statValue);
                    setCellText(this, FIELD_FORM_STATS, statRow->value, statText);
                }
                _messenger->sendNamed("DATABASE", "shinka", 0, "GETDATABASE");
                const char *explanation = ((beDataBase *)_messenger->getObject(0))->getRecordString(selection->_id, "EXPLANATION");
                setCellText(this, FIELD_MESSAGE, g_fontNames[0], explanation);
                switchCell(this, FIELD_MESSAGE, g_fontNames[0], "DISPON");
            }
        }
    }
}

/* Evolves the player's Digimon into the evolution under the cursor: keeps the current stats as the
 * base, switches the model to the evolution's MODEL_NAME, re-equips the strongest weapons, empties
 * the four item slot lists and refreshes the status windows. */
void beNDMWShopCtrlEvolve::applyEvolution() {
    beDataObjList *player = getPlayer(this);
    beNDMWShinkaObject *evolution = EvolutionList(this)->get(_cursor + _nowPage * TECHNIQUE_ROWS);
    _messenger->sendNamed("DATABASE", "shinka", 0, "GETDATABASE");
    beDataBase *shinkaDataBase = (beDataBase *)_messenger->getObject(0);
    sendGameRam(this, "CURRENT2BASE");
    _messenger->selectGroup("GAMERAM");
    _messenger->appendInt(_playerNo);
    AppendRecordString(_messenger, shinkaDataBase, evolution->_id, "MODEL_NAME");
    _messenger->dispatchSelected("BASE2CURRENT");
    recalcPlayer(this);
    selectPlayer(this);
    sendGameRam(this, "WEAPONEQUIPSTRONG");
    clearItemSlots(player->searchObjectList("MAINSLOT")->_data);
    clearItemSlots(player->searchObjectList("SUBSLOT")->_data);
    clearItemSlots(player->searchObjectList("POWERPOCKET")->_data);
    clearItemSlots(player->searchObjectList("MAINPOCKET")->_data);
    recalcPlayer(this);
    sendSubWindow(this, "UPDATE");
    ((beNDMWShopCtrlDigilabo *)_mother.p)->showPlayerTitle(_playerNo, 1);
}

/* Unequips every item of an item slot list, drops the list's reference to it and empties the slot. */
void beNDMWShopCtrlEvolve::clearItemSlots(igObjectList *slots) {
    for (int i = 0; i < slots->getCount(); i++) {
        beNDMWItemBase *item = (beNDMWItemBase *)slots->get(i);
        if (item != 0) item->_isEquip = 0;
        slots->set(i, 0);
    }
}

enum DigilaboEquipPhase { EQUIP_SHOW_TITLE, EQUIP_OPEN, EQUIP_WAIT };
enum DigilaboLeavePhase { LEAVE_CHECK, LEAVE_WAIT_NOTICE, LEAVE_ASK, LEAVE_ANSWER, LEAVE_WAIT_ANSWER, LEAVE_CHANGE };
enum DigilaboStep { LABO_MENU, LABO_EVOLVE, LABO_EQUIP, LABO_OFFER_EQUIP, LABO_SWITCH_PLAYER = 5, LABO_LEAVE };
enum DigilaboChoice { LABO_CHOICE_EVOLVE, LABO_CHOICE_EQUIP, LABO_CHOICE_SWITCH_PLAYER, LABO_CHOICE_LEAVE };
enum { EVOLVE_DONE = 1 };

enum { NO_WEAPON = -1 };

enum EditBitPhase {
    EDITBIT_OPEN_INPUT, EDITBIT_SHOW_AMOUNTS, EDITBIT_EDIT, EDITBIT_OPEN_CONFIRM, EDITBIT_AWAIT_CONFIRM,
    EDITBIT_OPEN_JUNK_NOTICE, EDITBIT_AWAIT_JUNK_NOTICE
};
enum { MAX_JUNK_BIT = 999999999 };

/* The window's phase read afresh, as CurrentState does for _st0. */
static inline int CurrentPhase(const beNDMWShopCtrlEditBit *self) { return self->_st2; }

/* The Digilabo: evolve, change the equipment, let another player choose, or leave. When something has changed, leaving asks
 * first; with a yes the script demo_digilab.lua shows the change. */
void beNDMWShopCtrlDigilabo::update() {
    switch (_st0) {
    default:
        return;
    case WINDOW_OPEN:
        _isDigimonChange = 0;
        _isWeaponChange = 0;
        snapshotParty();
        OPEN_CHILD(beNDMWShopTitle00, 0);
        OPEN_CHILD(beNDMWStatusTitle03, 0);
        OPEN_CHILD(beNDMWShopTitle01, _entCode);
        nextState(this);
    case WINDOW_RUN:
        switch (_st1) {
        case LABO_MENU:
            switch (_st2) {
            case ASK_QUESTION:
                presentMessageWindow();
                showPlayerTitle(_playerNo, 0);
                nextSubStep(this);
                return;
            case ASK_ANSWER:
                if (isPlaying(this, "i_messwn", "SQ_OPEN") != true) {
                    OPEN_CHILD(beNDMWShopSelect02, _playerNoList->getCount());
                    countChildren(this);
                    nextSubStep(this);
                }
                break;
            case ASK_WAIT:
                if (childClosed(this)) {
                    switch (_retCode) {
                    case LABO_CHOICE_EVOLVE:
                        setStep(this, LABO_EVOLVE);
                        break;
                    case LABO_CHOICE_EQUIP:
                        setStep(this, LABO_EQUIP);
                        break;
                    case LABO_CHOICE_SWITCH_PLAYER:
                        if (_playerNoList->getCount() == 1) {
                            setStep(this, LABO_LEAVE);
                        } else {
                            setStep(this, LABO_SWITCH_PLAYER);
                        }
                        break;
                    default:
                    case LABO_CHOICE_LEAVE:
                        setStep(this, LABO_LEAVE);
                        break;
                    }
                    _topMenu = _retCode;
                    return;
                }
                break;
            }
            break;
        case LABO_EVOLVE:
            switch (_st2) {
            case CHILD_OPEN:
                OPEN_CHILD(beNDMWShopCtrlEvolve, 0);
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    switch (_retCode) {
                    case EVOLVE_DONE:
                        _isDigimonChange = 1;
                        setStep(this, LABO_OFFER_EQUIP);
                        break;
                    default:
                        setStep(this, LABO_MENU);
                        break;
                    }
                    presentMessageWindow();
                    return;
                }
                break;
            }
            break;
        case LABO_EQUIP:
            switch (_st2) {
            case EQUIP_SHOW_TITLE: {
                beNDMWStatusTitle01 *title = findChild<beNDMWStatusTitle01>(*this);
                if (title != 0) {
                    title->_playerNo = _playerNo;
                    title->showStatusLayout();
                }
                nextSubStep(this);
                return;
            }
            case EQUIP_OPEN:
                {
                    igSmartPointer<beNDMWStatusCtrlEquip> equip = beNDMWStatusCtrlEquip::_instantiateRefFromPool(userPool(this));
                    addChild(this, equip, beNDMWStatusCtrlEquip::IN_DIGILABO);
                    equip->presentModelAtOrigin("i_messwn", 0, "SQ_STOPEN", "SQ_STCLOSE");
                }
                countChildren(this);
                nextSubStep(this);
            case EQUIP_WAIT:
                if (childClosed(this)) {
                    switch (_retCode) {
                    case beNDMWStatusCtrlEquip::WEAPON_CHANGED:
                        _isWeaponChange = 1;
                        break;
                    }
                    setStep(this, LABO_MENU);
                    presentMessageWindow();
                    return;
                }
                break;
            }
            break;
        case LABO_OFFER_EQUIP:
            switch (_st2) {
            case ASK_QUESTION:
                if (isPlaying(this, "i_messwn", "SQ_OPEN") == true) break;
                OPEN_CHILD(beNDMWShopSelect03, SHOP_MSG_LAB_ASK_EQUIP);
                countChildren(this);
                nextSubStep(this);
            case ASK_ANSWER:
                if (!childClosed(this)) break;
                OPEN_CHILD(beNDMWShopSelect02, SHOP_MSG_LAB_EQUIP);
                countChildren(this);
                nextSubStep(this);
            case ASK_WAIT:
                if (!childClosed(this)) break;
                switch (_retCode) {
                case ANSWER_YES:
                    setStep(this, LABO_EQUIP);
                    return;
                default:
                    setStep(this, LABO_MENU);
                    return;
                }
                break;
            }
            break;
        case LABO_SWITCH_PLAYER:
            switch (_st2) {
            case ASK_QUESTION:
                if (_playerNoList->getCount() > 1) {
                    OPEN_CHILD(beNDMWShopSelect03, SHOP_MSG_LAB_WHICH_DIGIMON);
                    countChildren(this);
                    nextSubStep(this);
                    return;
                }
                setStep(this, LABO_MENU);
                return;
            case ASK_ANSWER:
                if (!childClosed(this)) break;
                {
                    igSmartPointer<beNDMWShopSelect02> chooser = beNDMWShopSelect02::_instantiateRefFromPool(userPool(this));
                    addChild(this, chooser, -1);
                    for (int i = 0; i < _playerNoList->getCount(); i++) {
                        chooser->_playerNoList->append(_playerNoList->get(i));
                    }
                }
                countChildren(this);
                nextSubStep(this);
            case ASK_WAIT:
                if (childClosed(this)) {
                    switch (_retCode) {
                    default:
                        _playerNo = _playerNoList->get(_retCode);
                        setStep(this, LABO_MENU);
                        return;
                    case SELECT_NONE:
                        setStep(this, LABO_MENU);
                        return;
                    }
                }
                break;
            }
            break;
        case LABO_LEAVE:
            switch (_st2) {
            case LEAVE_CHECK: {
                if (hasPartyChanged()) {
                    setSubStep(this, LEAVE_ASK);
                    return;
                }
                OPEN_CHILD(beNDMWShopSelect03, SHOP_MSG_LAB_NOTHING_TO_CHANGE);
                countChildren(this);
                nextSubStep(this);
                recalcPlayers();
                for (int i = 0; i < _playerNoList->getCount(); i++) {
                    _messenger->selectGroup("GAMERAM");
                    _messenger->appendInt(_playerNoList->get(i));
                    _messenger->dispatchSelected("GETPLAYER");
                    igStringRefList *socketNames = ((beDataObjList *)_messenger->getObject(0))->searchStringList("POWERSOCKETNAME")->_data;
                    _messenger->sendNamed("PLAYERARMS", socketNames->get(0).p, _playerNoList->get(i), "GENERATE");
                }
                break;
            }
            case LEAVE_WAIT_NOTICE:
                if (childClosed(this)) {
                    nextState(this);
                }
                break;
            case LEAVE_ASK:
                OPEN_CHILD(beNDMWShopSelect03, SHOP_MSG_LAB_ASK_CHANGE);
                countChildren(this);
                nextSubStep(this);
            case LEAVE_ANSWER:
                if (!childClosed(this)) break;
                OPEN_CHILD(beNDMWShopSelect02, SHOP_MSG_LAB_CHANGE);
                countChildren(this);
                nextSubStep(this);
            case LEAVE_WAIT_ANSWER:
                if (childClosed(this)) {
                    switch (_retCode) {
                    case ANSWER_YES:
                        nextSubStep(this);
                        ((beSystem *)_insight->getManagerByType(beSystem::getClassMeta()))->_isSResetEnable = 0;
                        break;
                    default:
                        setStep(this, LABO_SWITCH_PLAYER);
                        break;
                    }
                }
                break;
            case LEAVE_CHANGE:
                recalcPlayers();
                _isDemoRun = 1;
                nextState(this);
                break;
            }
            break;
        }
        break;
    case WINDOW_CLOSE:
        _messenger->sendNamed("MODELCTRL", "i_bgclear", 0, "OFFREEZE");
        beginClose(this);
        if (_isDemoRun) {
            ((beLua *)_insight->getManagerByType(beLua::getClassMeta()))->runNamedChunk("demo_digilab.lua", "stagML12/lua");
            return;
        }
        break;
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* Remembers every active player's digimon and the weapons in its power sockets, so that leaving
 * the lab can tell whether anything changed. */
void beNDMWShopCtrlDigilabo::snapshotParty() {
    _messenger->sendGroup("GAMERAM", "GETCOMMON");
    ((beDataObjList *)_messenger->getObject(0))->searchInt("NINZU");
    for (int playerNo = 0; playerNo < MAX_PLAYERS; playerNo++) {
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(playerNo);
        _messenger->dispatchSelected("GETPLAYER");
        beDataObjList *player = (beDataObjList *)_messenger->getObject(0);
        if (player->searchBool("ISUSE")->_data) {
            _playerNoList->append(playerNo);
            int digimonNo = player->searchInt("DIGIMONNO")->_data;
            _digimonNoList->append(digimonNo);
            igObjectList *sockets = player->searchObjectList("POWERSOCKET")->_data;
            igSmartPointer<igIntList> weaponNos = igIntList::_instantiateRefFromPool(userPool(this));
            for (int i = 0; i < sockets->getCount(); i++) {
                beNDMWItemBase *weapon = (beNDMWItemBase *)sockets->get(i);
                if (weapon != 0) {
                    int weaponNo = weapon->_recNo;
                    weaponNos->append(weaponNo);
                }
            }
            _wpuNoListList->append(weaponNos.p);
        }
    }
}

void beNDMWShopCtrlDigilabo::recalcPlayers() {
    for (int i = 0; i < _playerNoList->getCount(); i++) {
        _messenger->selectReceivers("GAMERAM", 0, 0);
        _messenger->appendInt(_playerNoList->get(i));
        _messenger->dispatchSelected("RECALCPLAYER");
    }
}

/* Whether the party differs from the snapshot taken on entry: another digimon, or another set of
 * power-socket weapons. Only checked after an evolution or an equipment change was confirmed. */
bool beNDMWShopCtrlDigilabo::hasPartyChanged() {
    int k;

    if (_isDigimonChange || _isWeaponChange) {
        for (int p = 0; p < _playerNoList->getCount(); p++) {
            int playerNo = _playerNoList->get(p);
            beDataObjList *player = getPlayer(this, playerNo);
            beDataObjInt *digimon = player->searchInt("DIGIMONNO");
            if (digimon->_data != _digimonNoList->get(p)) return 1;
            igObjectList *sockets = player->searchObjectList("POWERSOCKET")->_data.p;
            igIntList *savedWeaponNos = _wpuNoListList->get(p);
            igSmartPointer<igIntList> unmatched = igIntList::_instantiateRefFromPool(userPool(this));
            for (int i = 0; i < savedWeaponNos->getCount(); i++) {
                unmatched->append(savedWeaponNos->get(i));
            }
            /* Strike every equipped weapon off the saved list. */
            int weaponCount = 0;
            for (int s = 0; s < sockets->getCount(); s++) {
                beNDMWItemBase *weapon = (beNDMWItemBase *)sockets->get(s);
                if (weapon != 0) {
                    int weaponNo = weapon->_recNo;
                    weaponCount++;
                    for (k = 0; k < unmatched->getCount(); k++) {
                        int saved = unmatched->get(k);
                        if (saved != NO_WEAPON && weaponNo == saved) {
                            unmatched->set(k, NO_WEAPON);
                            break;
                        }
                    }
                }
            }
            if (weaponCount != savedWeaponNos->getCount()) return 1;
            for (int m = 0; m < unmatched->getCount(); m++) {
                if (unmatched->get(m) != NO_WEAPON) return 1;
            }
        }
    }
    return 0;
}

void beNDMWShopCtrlDigilabo::showPlayerTitle(int playerNo, int unused) {
    beNDMWStatusTitle01 *title = findChild<beNDMWStatusTitle01>(*this);
    if (title == 0) {
        igSmartPointer<beNDMWStatusTitle01> created = beNDMWStatusTitle01::_instantiateRefFromPool(userPool(this));
        created->bindContext(this, _insight, playerNo, 1);
        _subWindow->append(created.p);
    } else {
        title->_playerNo = playerNo;
        title->showShopLayout();
    }
}

void beNDMWShopCtrlDigilabo::presentMessageWindow() {
    presentModelAtOrigin("i_messwn", 0, "SQ_OPEN", "SQ_CLOSE");
}

void beNDMWShopCtrlEditBit::update() {
    char slotName[20];
    beNDMWShopSelect34 *input;
    int i;
    int step;
    int room;
    int digits;

    switch (_st0) {
    default:
        return;
    case WINDOW_OPEN:
        switch (_entCode) {
        case EDITBIT_DEPOSIT:
            presentModelAtOrigin("j_shwin", 0, "SQ_BITPUTINOPEN", "SQ_CLOSE");
            CLOSE_TEXT_LATER(this, FIELD_AMOUNT_TITLES, "font000");
            CLOSE_TEXT_LATER(this, FIELD_AMOUNT_TITLES, "font001");
            runMessageScript("txt_shop.lua", SHOP_MSG_BANK_BIT_TITLES);
            CLOSE_TEXT_LATER(this, FIELD_MESSAGE, "font100");
            runMessageScript("txt_shop.lua", SHOP_MSG_BANK_STORE_AMOUNT);
            break;
        case EDITBIT_WITHDRAW:
            presentModelAtOrigin("j_shwin", 0, "SQ_BITDRAWOUTOPEN", "SQ_CLOSE");
            CLOSE_TEXT_LATER(this, FIELD_AMOUNT_TITLES, "font000");
            CLOSE_TEXT_LATER(this, FIELD_AMOUNT_TITLES, "font001");
            CLOSE_TEXT_LATER(this, FIELD_AMOUNT_TITLES, "font002");
            runMessageScript("txt_shop.lua", SHOP_MSG_BANK_WITHDRAW_TITLES);
            CLOSE_TEXT_LATER(this, FIELD_MESSAGE, "font100");
            runMessageScript("txt_shop.lua", SHOP_MSG_BANK_WITHDRAW_AMOUNT);
            break;
        case EDITBIT_JUNK:
            presentModelAtOrigin("j_shwin", 0, "SQ_JUNKOPEN", "SQ_CLOSE");
            CLOSE_TEXT_LATER(this, FIELD_AMOUNT_TITLES, "font000");
            runMessageScript("txt_shop.lua", SHOP_MSG_BIT_FOLDER_TITLE);
            break;
        }
        nextState(this);
    case WINDOW_RUN:
        switch (_st2) {
        case EDITBIT_OPEN_INPUT:
            OPEN_CHILD(beNDMWShopSelect34, _entCode);
            countChildren(this);
            nextSubStep(this);
            return;
        case EDITBIT_SHOW_AMOUNTS: {
            beDataObjList *player = getPlayer(this);
            _editBit = 0;
            input = (beNDMWShopSelect34 *)_subWindow->get(0);
            int carried = player->searchInt("BIT")->_data;
            int banked = player->searchInt("BANKBIT")->_data;
            switch (_entCode) {
            case EDITBIT_DEPOSIT:
                input->showPaddedDigits(_editBit, 1, "font%03d");
                room = MAX_BIT - banked;
                carried = carried < room ? carried : room;
                _editMax = carried;
                input->showValueDigits(_entCode, banked);
                break;
            case EDITBIT_WITHDRAW:
                input->showPaddedDigits(_editBit, 1, "font01%d");
                room = MAX_BIT - carried;
                _editMax = banked < room ? banked : room;
                input->showValueDigits(_entCode, carried);
                input->showPaddedDigits(banked, 1, "font02%d");
                break;
            case EDITBIT_JUNK:
                input->showPaddedDigits(_editBit, 1, "font%03d");
                room = MAX_JUNK_BIT - carried;
                carried = carried < room ? carried : room;
                _editMax = carried;
                break;
            }
            nextSubStep(this);
            return;
        }
        case EDITBIT_EDIT:
            if (!childClosed(this)) {
                int column = _retCode;
                if (column != -1) {
                    if (_st3 == column) {
                        _messenger->sendNamed("SELECTCTRL", "i_stcursor03", _playerNo, "ISSELECTNOW");
                        if (_messenger->getBool(0) != false)
 {
                            bePadData *pad = _padManager->getPadForPlayer(_playerNo);
                            int pressed = pad->_trigger;
                            int repeated = pad->_repeat;
                            int stick = pad->_lTrg | pad->_lRpt;
                            bool up = (stick & STICK_UP) || ((pressed | repeated) & PAD_UP);
                            bool down = (stick & STICK_DOWN) || ((pressed | repeated) & PAD_DOWN);
                            if (up || down) {
                                int previous = _editBit;
                                step = 1;
                                digits = BIT_DIGITS - _retCode;
                                for (i = digits; i > 1; i--) step *= 10;
                                if (up) {
                                    _editBit = _editBit + step;
                                    if (_editBit >= _editMax) _editBit = _editMax;
                                } else if (down) {
                                    _editBit = _editBit - step;
                                    if (_editBit <= 0) _editBit = 0;
                                }
                                if (_editBit != previous) {
                                    input = (beNDMWShopSelect34 *)_subWindow->get(0);
                                    switch (_entCode) {
                                    case EDITBIT_JUNK:
                                    case EDITBIT_DEPOSIT:
                                        input->showPaddedDigits(_editBit, digits, "font%03d");
                                        break;
                                    case EDITBIT_WITHDRAW:
                                        input->showPaddedDigits(_editBit, digits, "font01%d");
                                        break;
                                    }
                                    playSound(this, "CURSOR_MOVE");
                                    return;
                                }
                            }
                        }
                    } else {
                        input = (beNDMWShopSelect34 *)_subWindow->get(0);
                        digits = BIT_DIGITS - column;
                        switch (_entCode) {
                        case EDITBIT_JUNK:
                        case EDITBIT_DEPOSIT:
                            input->showPaddedDigits(_editBit, digits, "font%03d");
                            break;
                        case EDITBIT_WITHDRAW:
                            input->showPaddedDigits(_editBit, digits, "font01%d");
                            break;
                        }
                        _st3 = _retCode;
                        return;
                    }
                }
            } else {
                if (_retCode == SELECT_NONE || _editBit <= 0) {
                    _mother->_retCode = SELECT_NONE;
                    nextState(this);
                    return;
                } else {
                    _mother->_retCode = _editBit;
                    nextSubStep(this);
                    switchCell(this, FIELD_MESSAGE, "font100", "DISPOFF");
                    return;
                }
            }
            break;
        case EDITBIT_OPEN_CONFIRM:
            {
                igSmartPointer<beNDMWShopSelect00> confirm = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                addChild(this, confirm, 0);
                switch (_entCode) {
                case EDITBIT_DEPOSIT:
                    confirm->_entCode = SHOP_MSG_BANK_STORE_BIT;
                    break;
                case EDITBIT_WITHDRAW:
                    confirm->_entCode = SHOP_MSG_BANK_WITHDRAW_BIT;
                    break;
                case EDITBIT_JUNK:
                    confirm->_entCode = SHOP_MSG_JUNK_ASK_DONATE;
                    break;
                }
            }
            countChildren(this);
            nextSubStep(this);
            return;
        case EDITBIT_AWAIT_CONFIRM:
            if (childClosed(this)) {
                if (_entCode == EDITBIT_JUNK) {
                    setSubStep(this, CurrentPhase(this) + 1);
                    return;
                }
                nextState(this);
                return;
            }
            break;
        case EDITBIT_OPEN_JUNK_NOTICE:
            OPEN_CHILD(beNDMWShopSelect01, SHOP_MSG_JUNK_DONATE);
            countChildren(this);
            nextSubStep(this);
            return;
        case EDITBIT_AWAIT_JUNK_NOTICE:
            if (childClosed(this)) {
                if (_retCode != ANSWER_YES) {
                    _mother->_retCode = SELECT_NONE;
                }
                nextState(this);
                return;
            }
            break;
        }
        break;
    case WINDOW_CLOSE:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        nextState(this);
        for (i = 0; i < BIT_DIGITS; i++) {
            sprintf(slotName, "font%03d", i);
            switchCell(this, FIELD_AMOUNT_DIGITS, slotName, "DISPOFF");
            sprintf(slotName, "font01%d", i);
            switchCell(this, FIELD_AMOUNT_DIGITS, slotName, "DISPOFF");
            sprintf(slotName, "font02%d", i);
            switchCell(this, FIELD_AMOUNT_DIGITS, slotName, "DISPOFF");
        }
        return;
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* beNDMWShopCtrlSell's steps (_st1) while running. */
enum SellStep { SELL_STEP_CHOOSE = 0, SELL_STEP_DEVICES = 1, SELL_STEP_DISKS = 2, SELL_STEP_NOTHING = 3 };
/* The answers of that choice. */
enum SellChoice { SELL_DEVICES, SELL_DISKS };
/* beNDMWShopCtrlSell's _st3 in SELL_STEP_CHOOSE: which choice to grey out. */
enum SellChoiceLimit { SELL_CHOICE_ALL = 0, SELL_CHOICE_NO_DEVICES = 1, SELL_CHOICE_NO_DISKS = 2 };

/* beNDMWShopCtrlDeviceSell's steps (_st1) while running. */
enum DeviceSellStep { DEVICESELL_STEP_LIST = 4, DEVICESELL_STEP_CONFIRM = 5 };

/* The sale: chooses between devices and disks, greys out the one the player has none of, and opens the window for the other.
 * With neither it says that there is nothing to sell. */
void beNDMWShopCtrlSell::update() {
    switch (CurrentState(this)) {
    case WINDOW_OPEN: {
        nextState(this);
        beDataObjList *player = getPlayer(this);
        igObjectList *devices = player->searchObjectList("DEVICEFOLDER")->_data;
        const igObjectList *disks = player->searchObjectList("DISKFOLDER")->_data.p;
        bool hasDevice = false;
        if (devices->getCount() > 0) {
            hasDevice = true;
        }
        bool hasDisk = false;
        for (int i = 0; i < disks->getCount(); i++) {
            beNDMWItemDisk *disk = (beNDMWItemDisk *)disks->get(i);
            if (disk != 0 && DiskCount(disk) > 0) {
                hasDisk = true;
                break;
            }
        }
        if (hasDevice || hasDisk) {
            setStep(this, SELL_STEP_CHOOSE);
            if (hasDevice == false) {
                _st3 = SELL_CHOICE_NO_DEVICES;
            } else if (hasDisk == false) {
                _st3 = SELL_CHOICE_NO_DISKS;
            }
        } else {
            setStep(this, SELL_STEP_NOTHING);
        }
    }
    case WINDOW_RUN:
        switch (_st1) {
        case SELL_STEP_CHOOSE:
            switch (_st2) {
            case CHILD_OPEN: {
                {
                igSmartPointer<beNDMWShopSelectB0> choice = beNDMWShopSelectB0::_instantiateRefFromPool(userPool(this));
                addChild(this, choice, 0);
                switch (_st3) {
                case SELL_CHOICE_NO_DEVICES: {
                    igSmartPointer<igBoolList> enabled = igBoolList::_instantiateRefFromPool(userPool(this));
                    appendTo(enabled.get(), false);
                    appendTo(enabled.get(), true);
                    choice->setDecideList(enabled);
                    break;
                }
                case SELL_CHOICE_NO_DISKS: {
                    igSmartPointer<igBoolList> enabled = igBoolList::_instantiateRefFromPool(userPool(this));
                    appendTo(enabled.get(), true);
                    appendTo(enabled.get(), false);
                    choice->setDecideList(enabled);
                    break;
                }
                }
                }
                countChildren(this);
                nextSubStep(this);
            }
            case CHILD_WAIT:
                if (childClosed(this)) {
                    resetCellColor(this, FIELD_MESSAGE, g_fontNames[0]);
                    resetCellColor(this, FIELD_MESSAGE, g_fontNames[1]);
                    switch (_retCode) {
                    case SELL_DEVICES:
                        setStep(this, SELL_STEP_DEVICES);
                        return;
                    case SELL_DISKS:
                        setStep(this, SELL_STEP_DISKS);
                        return;
                    default:
                        nextState(this);
                        return;
                    }
                }
                break;
            }
            break;
        case SELL_STEP_DEVICES:
        case SELL_STEP_DISKS:
            switch (_st2) {
            case CHILD_OPEN:
                if (_st1 == SELL_STEP_DEVICES) {
                    igSmartPointer<beNDMWShopCtrlDeviceSell> list = beNDMWShopCtrlDeviceSell::_instantiateRefFromPool(userPool(this));
                    addChild(this, list, 0);
                } else OPEN_CHILD(beNDMWShopCtrlDiskSell, 0);
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    setState(this, WINDOW_OPEN);
                    return;
                }
                break;
            }
            break;
        case SELL_STEP_NOTHING:
            switch (_st2) {
            case CHILD_OPEN: {
                OPEN_CHILD(beNDMWShopSelect00, SHOP_MSG_FOLDER_EMPTY);
                countChildren(this);
                nextSubStep(this);
            }
            case CHILD_WAIT:
                if (childClosed(this)) {
                    nextState(this);
                    _mother->_retCode = SELECT_NONE;
                    return;
                }
                break;
            }
            break;
        }
        break;
    case WINDOW_CLOSE:
        beginClose(this);
        return;
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

void beNDMWShopCtrlSell::moveRowCursor(int row) {
    moveRowMark(this, g_sellCursorOpenSequences, row);
}

/* The player's devices, on pages of twelve, each with what the shop pays; what is equipped or worth nothing cannot be chosen.
 * The list works like that of beNDMWShopCtrlSales. After a sale the mark goes one row up, or one page back, when it stood
 * behind the last device, and the window closes when none is left. */
void beNDMWShopCtrlDeviceSell::update() {
    switch (_st0) {
    case WINDOW_OPEN: {
        presentModelAtOrigin("j_shwin", 0, "SQ_AWINOPEN", "SQ_CLOSE");
        updatePageCount();
        presentPageArrows(igVec3f(PAGE_ARROW_LEFT_X, PAGE_ARROW_Y, 0.0f), igVec3f(PAGE_ARROW_RIGHT_X, PAGE_ARROW_Y, 0.0f));
        CLOSE_TEXT_LATER(this, FIELD_MESSAGE, "font100");
        runMessageScript("txt_shop.lua", SHOP_MSG_SELL_SELECT);
        CLOSE_TEXT_LATER(this, FIELD_LIST_TITLE, g_fontNames[0]);
        runMessageScript("txt_shop.lua", SHOP_MSG_TITLE_DEVICE_FOLDER);
        for (int row = 0; row < DEVICE_ROWS; row++) {
            queueText(FIELD_LIST_NAMES, g_fontNames[row], " ", "LEFT");
            queueText(FIELD_LIST_PRICES, g_fontNames[row], " ", "RIGHT");
        }
        queueText(FIELD_SHOP_PAGE, g_fontNames[0], " ", "RIGHT");
        queueText(FIELD_SHOP_PAGE, g_fontNames[1], " ", "RIGHT");
        _cursor = 0;
        _nowPage = 0;
        nextState(this);
        setStep(this, DEVICESELL_STEP_LIST);
    }
    case WINDOW_RUN:
        switch (_st1) {
        case DEVICESELL_STEP_LIST:
            switch (_st2) {
            case ROWS_OPEN: {
                {
                    igSmartPointer<beNDMWStatusSelectE1> selectWin = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
                    _retCode = _cursor;
                    addChild(this, selectWin, 0);
                    selectWin->_offsetPos.set(LIST_X, LIST_Y, 0.0f);
                    selectWin->_startPoint = _cursor;
                    selectWin->queueText(FIELD_MESSAGE, g_fontNames[0], " ", "LEFT");
                    selectWin.p->_selectMax = updatePageCount();
                    selectWin->setDecideList(_decideList);
                }
                countChildren(this);
                nextSubStep(this);
            }
            case ROWS_SHOW:
                refreshText(true, true);
                nextSubStep(this);
                return;
            case ROWS_CHOOSE: {
                igObjectList *subWindows = _subWindow;
                if (subWindows->_count == _nowProcKazu) {
                    int selected = _retCode;
                    if (selected != SELECT_NONE) {
                        if (selected != _st3) {
                            refreshText(false, true);
                            _st3 = _retCode;
                            return;
                        }
                        {
                            beNDMWStatusSelectE1 *selectWin = (beNDMWStatusSelectE1 *)subWindows->get(0);
                            if (selectWin->canRequestFO2TOP()) {
                                bool pageTurned = false;
                                if (prevPage()) {
                                    pageTurned = true;
                                } else if (nextPage()) {
                                    pageTurned = true;
                                }
                                if (pageTurned) {
                                    setState(selectWin, WINDOW_RELOAD);
                                    selectWin->_selectMax = updatePageCount();
                                    selectWin->setDecideList(_decideList);
                                    setSubStep(this, ROWS_SHOW);
                                    return;
                                }
                            }
                        }
                    }
                } else {
                    switch (_retCode) {
                    default:
                        setStep(this, DEVICESELL_STEP_CONFIRM);
                        _cursor = _retCode;
                        ((beNDMWShopCtrlSell *)_mother.p)->moveRowCursor(_cursor);
                        return;
                    case SELECT_NONE:
                        _mother->_retCode = SELECT_NONE;
                        nextState(this);
                        return;
                    }
                }
                break;
            }
            }
            break;
        case DEVICESELL_STEP_CONFIRM:
            switch (_st2) {
            case ASK_QUESTION: {
                OPEN_CHILD(beNDMWShopSelect00, SHOP_MSG_ASK_SELL);
            }
                countChildren(this);
                nextSubStep(this);
            case ASK_ANSWER:
                if (childClosed(this)) {
                    OPEN_CHILD(beNDMWShopSelect01, SHOP_MSG_SELL);
                    countChildren(this);
                    nextSubStep(this);
                    return;
                }
                break;
            case ASK_WAIT:
                if (childClosed(this)) {
                    int answer = _retCode;
                    switch (answer) {
                    case ANSWER_YES: {
                        beDataObjList *player;
                        igObjectList *devices;
                        int index;
                        int money;
                        sendGameRam(this, "GETPLAYER");
                        player = (beDataObjList *)_messenger->getObject(0);
                        devices = player->searchObjectList("DEVICEFOLDER")->_data.p;
                        index = _cursor + _nowPage * DEVICE_ROWS;
                        if (index < devices->getCount()) {
                            beNDMWStatus *status = statusOf(this);
                            beNDMWItemBase *device = (beNDMWItemBase *)devices->get(index);
                            int price = device->getPrice(status, "KAITORI");
                            money = player->searchInt("BIT")->_data;
                            money = money + price;
                            if (money > MAX_BIT) money = MAX_BIT;
                            player->searchInt("BIT")->_data = money;
                            devices->removeByValue(device, 0);
                            sendSubWindow(this, "UPDATE");
                            int remaining = devices->getCount();
                            if (remaining <= 0) {
                                nextState(this);
                            } else {
                                if (index >= remaining) {
                                    if (_cursor == 0) {
                                        if (_nowPage > 0) _nowPage--;
                                    } else {
                                        _cursor--;
                                    }
                                }
                                if (_nowPage == 0)
                                    _messenger->sendNamed("MODELCTRL", "i_stcursorleft", 0, "SQ_HIDE");
                                if (devices->getCount() <= (_nowPage + 1) * DEVICE_ROWS)
                                    _messenger->sendNamed("MODELCTRL", "i_stcursorright", 0, "SQ_HIDE");
                            }
                        } else {
                            nextState(this);
                        }
                        break;
                    }
                    case ANSWER_NO:
                        break;
                    }
                    setStep(this, DEVICESELL_STEP_LIST);
                    ((beNDMWShopCtrlSell *)_mother.p)->moveRowCursor(-1);
                    return;
                }
                break;
            }
            break;
        }
        break;
    case WINDOW_CLOSE:
        beginClose(this);
        resetRowColors();
        return;
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* Shows the page's device names, buy-back prices and page numbers (refreshRows) and the selected device's description (refreshDescription). */
void beNDMWShopCtrlDeviceSell::refreshText(int refreshRows, bool refreshDescription) {
    igObjectList *devices = getPlayer(this)->searchObjectList("DEVICEFOLDER")->_data;
    igSmartPointer<igStringObj> text(((beSystem *)_insight->getManagerByType(beSystem::getClassMeta()))->_globalStrObj);
    char pageText[2];
    char pocketText[2];
    char chipPocketText[2];
    char priceText[16];
    if (refreshRows != 0) {
        for (int row = 0; row < DEVICE_ROWS; row++) {
            int index = row + _nowPage * DEVICE_ROWS;
            const char *visibility;
            if (index < devices->getCount()) {
                beNDMWStatus *status = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
                beNDMWItemBase *device = (beNDMWItemBase *)devices->get(index);
                const char *deviceName = device->getRecordString(status, "NAME");
                text->set(deviceName);
                if (device->_isEquip) text->prepend("\x81\xba"); /* the mark of equipped devices */
                else text->prepend("\x8aq"); /* the blank of its width */
                _messenger->selectGroup("TEXTCTL");
                _messenger->appendString(FIELD_LIST_NAMES);
                _messenger->appendString(g_fontNames[row]);
                {
                    beMessenger *messenger = _messenger;
                    messenger->appendString(text->getBuffer());
                }
                _messenger->dispatchSelected("TEXTSET");
                sprintf(priceText, "%d", device->getPrice(status, "KAITORI"));
                setCellText(this, FIELD_LIST_PRICES, g_fontNames[row], priceText);
                igVec3f revisionColor;
                beNDMWItemBase::getRevisionColor(&revisionColor, device);
                _messenger->selectGroup("TEXTCTL");
                _messenger->appendString(FIELD_LIST_NAMES);
                _messenger->appendString(g_fontNames[row]);
                igVec3f colorArgument(revisionColor);
                _messenger->appendVec3(colorArgument);
                _messenger->dispatchSelected("COLOR");
                if (_decideList->get(row)) {
                    resetCellColor(this, FIELD_LIST_PRICES, g_fontNames[row]);
                } else {
                    dimCell(this, FIELD_LIST_PRICES, g_fontNames[row]);
                }
                visibility = "DISPON";
            } else {
                visibility = "DISPOFF";
            }
            switchCell(this, FIELD_LIST_NAMES, g_fontNames[row], visibility);
            switchCell(this, FIELD_LIST_PRICES, g_fontNames[row], visibility);
        }
        pageText[1] = 0;
        pageText[0] = _nowPage + '1';
        setCellText(this, FIELD_SHOP_PAGE, g_fontNames[0], pageText);
        pageText[0] = _maxPage + '0';
        setCellText(this, FIELD_SHOP_PAGE, g_fontNames[1], pageText);
    }
    if (refreshDescription) {
        int selected = _retCode;
        int pageStart = _nowPage * DEVICE_ROWS;
        int index = pageStart + selected;
        const char *visibility;
        if (index < devices->getCount()) {
            const char *description;
            beNDMWStatus *status = statusOf(this);
            beNDMWItemBase *device = (beNDMWItemBase *)devices->get(index);
            description = device->getRecordString(status, "TXT");
            int kind = device->_kindNo;
            if (kind == ITEM_KIND_WEAPON) {
                if (device->_recNo != UNIDENTIFIED_WEAPON) {
                    pocketText[1] = 0;
                    pocketText[0] = ((beNDMWItemRevisionPocketBase *)device)->_pocket + '0';
                    text->set(description);
                    text->append(pocketText);
                    description = text->getBuffer();
                }
            } else if (kind == ITEM_KIND_BLUE_ARMOR && device->_recNo != UNIDENTIFIED_BLUE_ARMOR) {
                chipPocketText[1] = 0;
                chipPocketText[0] = ((beNDMWItemRevisionPocketBase *)device)->_pocket + '0';
                text->set(description);
                text->append(chipPocketText);
                description = text->getBuffer();
            }
            setCellText(this, FIELD_MESSAGE, g_fontNames[0], description);
            visibility = "DISPON";
        } else {
            visibility = "DISPOFF";
        }
        switchCell(this, FIELD_MESSAGE, g_fontNames[0], visibility);
    }
}

/* Counts the pages, notes for each row of the current page whether its device can be sold, and gives the number of rows. */
int beNDMWShopCtrlDeviceSell::updatePageCount() {
    igObjectList *devices; int count; int pages; int row; bool sellable;
    devices = getPlayer(this)->searchObjectList("DEVICEFOLDER")->_data;
    count = devices->getCount();
    _maxPage = count % DEVICE_ROWS != 0 ? count / DEVICE_ROWS + 1 : count / DEVICE_ROWS;
    int remaining = count - _nowPage * DEVICE_ROWS;
    int rows = remaining >= DEVICE_ROWS ? DEVICE_ROWS : remaining % DEVICE_ROWS;
    _decideList->_count = 0;
    for (row = 0; row < DEVICE_ROWS; row++) {
        int index = row + _nowPage * DEVICE_ROWS;
        if (index < count) {
            beNDMWStatus *status = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
            beNDMWItemBase *device = (beNDMWItemBase *)devices->get(index);
            sellable = true;
            if (device->_isEquip) sellable = false;
            else if (device->getPrice(status, "KAITORI") <= 0) sellable = false;
            igBoolList *decide = _decideList;
            int slot = decide->_count;
            if (slot < decide->_capacity) decide->_count = slot + 1; else decide->resizeAndSetCount(slot + 1, 1);
            ((unsigned char *)decide->_data)[slot] = sellable;
        }
    }
    return rows;
}

/* Gives the names and prices of the list their own colour again: revised devices had another. */
void beNDMWShopCtrlDeviceSell::resetRowColors() {
    for (int row = 0; row < DEVICE_ROWS; row++) {
        resetCellColor(this, FIELD_LIST_NAMES, g_fontNames[row]);
        resetCellColor(this, FIELD_LIST_PRICES, g_fontNames[row]);
    }
}

enum DiskSellStep { DISKSELL_PICK_DISK = 6, DISKSELL_PICK_QUANTITY, DISKSELL_CONFIRM };

/* The sale of disks: the list, how many of one kind, the confirmation. */
void beNDMWShopCtrlDiskSell::update() {
    switch (_st0) {
    default:
        return;
    case WINDOW_OPEN: {
        presentModelAtOrigin("j_shwin", 0, "SQ_WAIT", "SQ_CLOSE");
        presentModel("i_stcursorleft", 0, "SQ_HIDE", "SQ_CLOSE", igVec3f(PAGE_ARROW_LEFT_X, PAGE_ARROW_Y, 0.0f));
        presentModel("i_stcursorright", 0, "SQ_HIDE", "SQ_CLOSE", igVec3f(PAGE_ARROW_RIGHT_X, PAGE_ARROW_Y, 0.0f));
        CLOSE_TEXT_LATER(this, FIELD_MESSAGE, "font100");
        CLOSE_TEXT_LATER(this, FIELD_LIST_TITLE, g_fontNames[0]);
        runMessageScript("txt_shop.lua", SHOP_MSG_TITLE_DISK_FOLDER);
        igObjectList *disks = getPlayer(this)->searchObjectList("DISKFOLDER")->_data;
        for (int i = 0; i < disks->getCount(); i++) {
            queueText(FIELD_LIST_NAMES, g_fontNames[i], " ", "LEFT");
            queueText(FIELD_LIST_COUNTS, g_fontNames[i], " ", "CENTER");
            queueText(FIELD_LIST_PRICES, g_fontNames[i], " ", "RIGHT");
        }
        _cursor = 0;
        nextState(this);
        setStep(this, DISKSELL_PICK_DISK);
    }
    case WINDOW_RUN:
        switch (_st1) {
        case DISKSELL_PICK_DISK:
            switch (_st2) {
            case ROWS_OPEN: {
                _messenger->sendNamed("MODELCTRL", "j_shwin", 0, "SQ_EWINOPEN");
                ((beNDMWShopCtrlSell *)_mother.p)->moveRowCursor(-1);
                {
                igSmartPointer<beNDMWStatusSelectE1> selector = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
                _retCode = _cursor;
                addChild(this, selector, 0);
                {
                    beNDMWStatusSelectE1 *window = selector.p;
                    window->_offsetPos.set(LIST_X, LIST_Y, 0.0f);
                }
                selector->_startPoint = _cursor;
                selector->queueText(FIELD_MESSAGE, g_fontNames[0], " ", "LEFT");
                igObjectList *offered = getPlayer(this)->searchObjectList("DISKFOLDER")->_data;
                selector->_selectMax = offered->getCount();
                igSmartPointer<igBoolList> sellable = igBoolList::_instantiateRefFromPool(userPool(this));
                for (int j = 0; j < offered->getCount(); j++) {
                    if (DiskCount((beNDMWItemDisk *)offered->get(j)) > 0) {
                        appendTo(sellable.get(), true);
                    } else {
                        appendTo(sellable.get(), false);
                    }
                }
                selector->setDecideList(sellable);
                runMessageScript("txt_shop.lua", SHOP_MSG_SELL_SELECT);
                }
                countChildren(this);
                nextSubStep(this);
            }
            case ROWS_SHOW:
                refreshText(true, true);
                nextSubStep(this);
                return;
            case ROWS_CHOOSE:
                if (!childClosed(this)) {
                    if (_retCode != SELECT_NONE) {
                        if (_st3 != _retCode) {
                            refreshText(false, true);
                            _st3 = _retCode;
                            return;
                        }
                    }
                } else {
                    if (_retCode != SELECT_NONE) {
                        setStep(this, DISKSELL_PICK_QUANTITY);
                        _cursor = _retCode;
                        ((beNDMWShopCtrlSell *)_mother.p)->moveRowCursor(_cursor);
                        _maxSell = DiskCount(((beNDMWItemDisk **)getPlayer(this)->searchObjectList("DISKFOLDER")->_data->_data)[_cursor]);
                        if (_maxSell == 0) {
                            setStep(this, DISKSELL_PICK_DISK);
                            return;
                        }
                        break;
                    }
                    _mother->_retCode = SELECT_NONE;
                    nextState(this);
                    return;
                }
                break;
            }
            break;
        case DISKSELL_PICK_QUANTITY:
            switch (_st2) {
            case CHILD_OPEN: {
                _messenger->sendNamed("MODELCTRL", "j_shwin", 0, "SQ_BWINOPEN");
                {
                igSmartPointer<beNDMWShopSelect52> quantity = beNDMWShopSelect52::_instantiateRefFromPool(userPool(this));
                addChild(this, quantity, _maxSell);
                {
                    beNDMWShopSelect52 *window = quantity.p;
                    window->_offsetPos.set(QUANTITY_X, SELL_QUANTITY_Y, 0.0f);
                }
                CLOSE_TEXT_LATER(quantity, FIELD_MESSAGE, "font100");
                runMessageScript("txt_shop.lua", SHOP_MSG_SELECT_AMOUNT);
                runMessageScript("txt_shop.lua", SHOP_MSG_SELL_HOW_MANY);
                _retCode = _maxSell - 1;
                showQuantity();
                }
                countChildren(this);
                nextSubStep(this);
            }
            case CHILD_WAIT:
                if (!childClosed(this)) {
                    if (_retCode != SELECT_NONE) {
                        if (_st3 != _retCode) {
                            showQuantity();
                        }
                        _st3 = _retCode;
                        return;
                    }
                } else {
                    if (_retCode != SELECT_NONE) {
                        setStep(this, DISKSELL_CONFIRM);
                        _kazu = _maxSell - _retCode;
                        return;
                    }
                    hideQuantity();
                    setStep(this, DISKSELL_PICK_DISK);
                    return;
                }
                break;
            }
            break;
        case DISKSELL_CONFIRM:
            switch (_st2) {
            case ASK_QUESTION: {
                OPEN_CHILD(beNDMWShopSelect00, SHOP_MSG_ASK_SELL);
                countChildren(this);
                nextSubStep(this);
            }
            case ASK_ANSWER:
                if (childClosed(this)) {
                    OPEN_CHILD(beNDMWShopSelect01, SHOP_MSG_SELL);
                    countChildren(this);
                    nextSubStep(this);
                    return;
                }
                break;
            case ASK_WAIT:
                if (childClosed(this)) {
                    hideQuantity();
                    switch (_retCode) {
                    case ANSWER_YES: {
                        beDataObjList *player = getPlayer(this);
                        igObjectList *stock = player->searchObjectList("DISKFOLDER")->_data;
                        int sale = _tanka * _kazu;
                        int bits = player->searchInt("BIT")->_data;
                        bits += sale;
                        if (bits > MAX_BIT) {
                            bits = MAX_BIT;
                        }
                        player->searchInt("BIT")->_data = bits;
                        sendSubWindow(this, "UPDATE");
                        beNDMWItemDisk *disk = (beNDMWItemDisk *)stock->get(_cursor);
                        disk->_kazu = DiskCount(disk) - _kazu;
                        break;
                    }
                    case ANSWER_NO:
                        break;
                    }
                    setStep(this, DISKSELL_PICK_DISK);
                    return;
                }
                break;
            }
            break;
        }
        break;
    case WINDOW_CLOSE:
        beginClose(this);
        ((beNDMWShopCtrlSell *)_mother.p)->moveRowCursor(-1);
        return;
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* Writes the disk rows (name, count, buy-back price) and/or the selected disk's description. */
void beNDMWShopCtrlDiskSell::refreshText(int refreshRows, int refreshDescription) {
    char price[28];
    char count[2];
    int i;
    beNDMWItemDisk *disk;

    igObjectList *disks = getPlayer(this)->searchObjectList("DISKFOLDER")->_data;
    beNDMWStatus *status = statusOf(this);
    const char *text;
    if (refreshRows != 0) {
        for (i = 0; i < disks->getCount(); i++) {
            disk = (beNDMWItemDisk *)disks->get(i);
            text = disk->getRecordString(status, "NAME");
            setCellText(this, FIELD_LIST_NAMES, g_fontNames[i], text);
            count[0] = '0' + DiskCount(disk);
            count[1] = 0;
            setCellText(this, FIELD_LIST_COUNTS, g_fontNames[i], count);
            sprintf(price, "%d", disk->getPrice(status, "KAITORI"));
            setCellText(this, FIELD_LIST_PRICES, g_fontNames[i], price);
            switchCell(this, FIELD_LIST_NAMES, g_fontNames[i], "DISPON");
            switchCell(this, FIELD_LIST_COUNTS, g_fontNames[i], "DISPON");
            switchCell(this, FIELD_LIST_PRICES, g_fontNames[i], "DISPON");
        }
    }
    if (refreshDescription != 0) {
        int row = _retCode;
        disk = 0;
        if (row != -1) {
            disk = (beNDMWItemDisk *)disks->get(row);
        }
        if (disk != 0) {
            text = disk->getRecordString(status, "TXT");
            setCellText(this, FIELD_MESSAGE, g_fontNames[0], text);
            switchCell(this, FIELD_MESSAGE, g_fontNames[0], "DISPON");
            _tanka = disk->getPrice(status, "KAITORI");
            return;
        }
        switchCell(this, FIELD_MESSAGE, g_fontNames[0], "DISPOFF");
    }
}

/* Shows how many disks the quantity window sells and what they fetch. */
void beNDMWShopCtrlDiskSell::showQuantity() {
    char text[16];

    int quantity = _maxSell - _retCode;
    sprintf(text, "%d", quantity);
    setCellText(this, FIELD_SHOP_PAGE, "font010", text);
    sprintf(text, "%d", quantity * _tanka);
    setCellText(this, FIELD_SHOP_PAGE, "font021", text);
}

void beNDMWShopCtrlDiskSell::hideQuantity() {
    switchCell(this, FIELD_SHOP_PAGE, "font020", "DISPOFF");
    switchCell(this, FIELD_SHOP_PAGE, "font010", "DISPOFF");
    switchCell(this, FIELD_SHOP_PAGE, "font021", "DISPOFF");
}

/* This ability chip is listed without a price and cannot be chosen. */
enum { UNPRICED_CHIP_RECORD = 185 };
#define SALES_ITEMS(self) ((self)->_salesItemList.p)

/* beNDMWShopCtrlSales's steps (_st1) while running. */
enum SalesStep { SALES_STEP_LIST, SALES_STEP_CONFIRM, SALES_STEP_MESSAGE };

/* The stock item shown in row `row` of the current page. */
static inline beNDMWItemRevisionPocketBase *SalesItemOnPage(beNDMWShopCtrlSales *self, int row)
{
    int pageStart = self->_nowPage * DEVICE_ROWS;
    return (beNDMWItemRevisionPocketBase *)SALES_ITEMS(self)->get(pageStart + row);
}

/* The goods of the weapon, armour, chip or junk shop, on pages of twelve. While the player moves over the list, _retCode is
 * the row under the mark and _st3 the row whose description stands below; a chosen row closes the choice. A full folder or too
 * few bits only give a message; otherwise the player is asked, and may buy what he cannot use yet. What is bought leaves a chip
 * without a price in its place, which cannot be chosen, so everything is sold once. */
void beNDMWShopCtrlSales::update() {
    int message;

    switch (_st0) {
    case WINDOW_OPEN:
        _messenger->selectGroup("SUBWND");
        _messenger->appendInt(_entCode);
        _messenger->dispatchSelected("GETSHOPDATA");
        if (_messenger->getObjectCount() <= 0) {
            setState(this, WINDOW_CLOSE);
        } else {
            _salesItemList = (beNDMWItemBaseList *)_messenger->getObject(0);
            presentModelAtOrigin("j_shwin", 0, "SQ_AWINOPEN", "SQ_CLOSE");
            updatePageCount();
            presentPageArrows(igVec3f(PAGE_ARROW_LEFT_X, PAGE_ARROW_Y, 0.0f), igVec3f(PAGE_ARROW_RIGHT_X, PAGE_ARROW_Y, 0.0f));
            CLOSE_TEXT_LATER(this, FIELD_MESSAGE, "font100");
            CLOSE_TEXT_LATER(this, FIELD_LIST_TITLE, "font000");
            switch (_entCode) {
            case beNDMWStatus::WPU:
                runMessageScript("txt_shop.lua", SHOP_MSG_WEAPON_SELECT);
                runMessageScript("txt_shop.lua", SHOP_MSG_TITLE_WEAPON_SHOP);
                break;
            case beNDMWStatus::APU:
                runMessageScript("txt_shop.lua", SHOP_MSG_ARMOR_SELECT);
                runMessageScript("txt_shop.lua", SHOP_MSG_TITLE_ARMOR_SHOP);
                break;
            case beNDMWStatus::CHIP:
                runMessageScript("txt_shop.lua", SHOP_MSG_CHIP_SELECT);
                runMessageScript("txt_shop.lua", SHOP_MSG_TITLE_CHIP_SHOP);
                break;
            case beNDMWStatus::JUNK:
                runMessageScript("txt_shop.lua", SHOP_MSG_JUNK_SELECT);
                runMessageScript("txt_shop.lua", SHOP_MSG_TITLE_JUNK_SHOP);
                break;
            }
            for (int row = 0; row < DEVICE_ROWS; row++) {
                queueText(FIELD_LIST_NAMES, g_fontNames[row], " ", "LEFT");
                queueText(FIELD_LIST_PRICES, g_fontNames[row], " ", "RIGHT");
            }
            queueText(FIELD_SHOP_PAGE, g_fontNames[0], " ", "RIGHT");
            queueText(FIELD_SHOP_PAGE, g_fontNames[1], " ", "RIGHT");
            _cursor = 0;
            nextState(this);
            setStep(this, SALES_STEP_LIST);
        }
    case WINDOW_RUN:
        switch (_st1) {
        case SALES_STEP_LIST:
            switch (_st2) {
            case ROWS_OPEN:
                {
                    igSmartPointer<beNDMWStatusSelectE1> selectWin(beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this)));
                    _retCode = _cursor;
                    addChild(this, selectWin, 0);
                    selectWin->_offsetPos.set(LIST_X, LIST_Y, 0.0f);
                    selectWin->_startPoint = _cursor;
                    selectWin->queueText(FIELD_MESSAGE, g_fontNames[0], " ", "LEFT");
                    selectWin.p->_selectMax = updatePageCount();
                    selectWin->setDecideList(_decideList);
                }
                countChildren(this);
                nextSubStep(this);
            case ROWS_SHOW:
                refreshText(true, true);
                nextSubStep(this);
            case ROWS_CHOOSE: {
                igObjectList *subWindows = _subWindow;
                if (subWindows->_count == _nowProcKazu) {
                    int selected = _retCode;
                    if (selected != SELECT_NONE) {
                        if (selected != _st3) {
                            refreshText(false, true);
                            _st3 = _retCode;
                            return;
                        }
                        {
                            beNDMWStatusSelectE1 *selectWin = (beNDMWStatusSelectE1 *)subWindows->get(0);
                            if (selectWin->canRequestFO2TOP()) {
                                bool pageTurned = false;
                                if (prevPage()) {
                                    pageTurned = true;
                                } else if (nextPage()) {
                                    pageTurned = true;
                                }
                                if (pageTurned) {
                                    setState(selectWin, WINDOW_RELOAD);
                                    setSubStep(this, ROWS_SHOW);
                                    selectWin->_selectMax = updatePageCount();
                                    selectWin->setDecideList(_decideList);
                                    return;
                                }
                            }
                        }
                    }
                } else {
                    previewSelected(0);
                    switch (_retCode) {
                    default: {
                        beNDMWItemRevisionPocketBase *item = SalesItemOnPage(this, _retCode);
                        int price = item->getPrice(statusOf(this), "HANBAI");
                        beDataObjList *player = getPlayer(this);
                        int bits = player->searchInt("BIT")->_data;
                        if (player->searchObjectList("DEVICEFOLDER")->_data->getCount() >= MAX_DEVICES) {
                            setStep(this, SALES_STEP_MESSAGE);
                            _st3 = SHOP_MSG_DEVICE_FOLDER_FULL;
                        } else if (bits < price) {
                            setStep(this, SALES_STEP_MESSAGE);
                            _st3 = SHOP_MSG_TOO_EXPENSIVE;
                        } else {
                            setStep(this, SALES_STEP_CONFIRM);
                            moveRowCursor(_retCode);
                        }
                        _cursor = _retCode;
                        return;
                    }
                    case SELECT_NONE:
                        _mother->_retCode = SELECT_NONE;
                        nextState(this);
                        return;
                    }
                }
                break;
            }
            }
            break;
        case SALES_STEP_CONFIRM:
            switch (_st2) {
            case ASK_QUESTION: {
                {
                    igSmartPointer<beNDMWShopSelect00> questionWin(beNDMWShopSelect00::_instantiateRefFromPool(userPool(this)));
                    message = 0;
                    beNDMWItemRevisionPocketBase *item = SalesItemOnPage(this, _retCode);
                    if (canPlayerUse(item) == false) {
                        CLOSE_TEXT_LATER(questionWin, FIELD_MESSAGE, "font000");
                        runMessageScript("txt_shop.lua", SHOP_MSG_CANNOT_EQUIP_YET);
                    } else {
                        if (item->_kindNo == ITEM_KIND_WEAPON) {
                            message = SHOP_MSG_WEAPON_ASK_BUY;
                        } else if (item->_kindNo == ITEM_KIND_BLUE_ARMOR || item->_kindNo == ITEM_KIND_YELLOW_ARMOR) {
                            message = SHOP_MSG_ARMOR_ASK_BUY;
                        } else {
                            message = SHOP_MSG_CHIP_ASK_BUY;
                        }
                    }
                    addChild(this, questionWin, message);
                }
                countChildren(this);
                nextSubStep(this);
            }
            case ASK_ANSWER:
                if (childClosed(this)) {
                    {
                        igSmartPointer<beNDMWShopSelect01> yesNoWin(beNDMWShopSelect01::_instantiateRefFromPool(userPool(this)));
                        int kind = SALES_ITEMS(this)->get(_cursor + _nowPage * DEVICE_ROWS)->_kindNo;
                        if (kind == ITEM_KIND_WEAPON) {
                            message = SHOP_MSG_WEAPON_BUY;
                        } else if (kind == ITEM_KIND_BLUE_ARMOR || kind == ITEM_KIND_YELLOW_ARMOR) {
                            message = SHOP_MSG_ARMOR_BUY;
                        } else {
                            message = SHOP_MSG_CHIP_BUY;
                        }
                        addChild(this, yesNoWin, message);
                    }
                    countChildren(this);
                    nextSubStep(this);
                    return;
                }
                break;
            case ASK_WAIT:
                if (childClosed(this)) {
                    switch (_retCode) {
                    case ANSWER_YES: {
                        int slot;
                        beDataObjList *player;
                        slot = _cursor + _nowPage * DEVICE_ROWS;
                        beNDMWItemRevisionPocketBase *item = (beNDMWItemRevisionPocketBase *)SALES_ITEMS(this)->get(slot);
                        int price = item->getPrice(statusOf(this), "HANBAI");
                        sendGameRam(this, "GETPLAYER");
                        player = (beDataObjList *)_messenger->getObject(0);
                        int bits = player->searchInt("BIT")->_data;
                        beDataObjInt *left = player->searchInt("BIT");
                        left->_data = bits - price;
                        player->searchObjectList("DEVICEFOLDER")->_data->append(item);
                        {
                            igSmartPointer<beNDMWItemAbilityChip> soldOut(beNDMWItemAbilityChip::_instantiateRefFromPool(userPool(this)));
                            soldOut.p->set(UNPRICED_CHIP_RECORD);
                            igObject *chip = soldOut.p;
                            igObjectList *items = SALES_ITEMS(this);
                            items->set(slot, chip);
                        }
                        sendSubWindow(this, "UPDATE");
                        break;
                    }
                    case ANSWER_NO:
                        break;
                    }
                    setStep(this, SALES_STEP_LIST);
                    moveRowCursor(-1);
                    return;
                }
                break;
            }
            break;
        case SALES_STEP_MESSAGE:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect00> messageWin(beNDMWShopSelect00::_instantiateRefFromPool(userPool(this)));
                    addChild(this, messageWin, _st3);
                }
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    setStep(this, SALES_STEP_LIST);
                    return;
                }
                break;
            }
            break;
        }
        break;
    case WINDOW_CLOSE:
        beginClose(this);
        for (int row = 0; row < DEVICE_ROWS; row++) resetCellColor(this, FIELD_LIST_NAMES, g_fontNames[row]);
        return;
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* Writes the page's rows (name in its revision colour, price) and page numbers, and/or the
 * selected item's description. */
void beNDMWShopCtrlSales::refreshText(int refreshRows, bool refreshDescription) {
    beNDMWStatus *status;
    int row;
    beNDMWItemRevisionPocketBase *item;
    status = statusOf(this);
    const char *text;
    if (refreshRows != 0) {
        for (row = 0; row < DEVICE_ROWS; row++) {
            igStringRef display;
            item = 0;
            int index = row + _nowPage * DEVICE_ROWS;
            if (index < SALES_ITEMS(this)->getCount()) item = (beNDMWItemRevisionPocketBase *)SALES_ITEMS(this)->get(index);
            if (item != 0) {
                char price[16];
                text = item->getRecordString(status, "NAME");
                setCellText(this, FIELD_LIST_NAMES, g_fontNames[row], text);
                igVec3f color;
                beNDMWItemBase::getRevisionColor(&color, item);
                _messenger->selectGroup("TEXTCTL");
                _messenger->appendString(FIELD_LIST_NAMES);
                _messenger->appendString(g_fontNames[row]);
                igVec3f colorArgument(color);
                _messenger->appendVec3(colorArgument);
                _messenger->dispatchSelected("COLOR");
                if (item->_kindNo == ITEM_KIND_ABILITY_CHIP && item->_recNo == UNPRICED_CHIP_RECORD) {
                    strcpy(price, "----");
                } else {
                    sprintf(price, "%d", item->getPrice(status, "HANBAI"));
                }
                setCellText(this, FIELD_LIST_PRICES, g_fontNames[row], price);
                display = "DISPON";
            } else {
                display = "DISPOFF";
            }
            TEXT_CONTROL(this, FIELD_LIST_NAMES, g_fontNames[row], display.p, "SWITCH")
            TEXT_CONTROL(this, FIELD_LIST_PRICES, g_fontNames[row], display.p, "SWITCH")
        }
        char digit[2];
        digit[1] = 0;
        digit[0] = '1' + _nowPage;
        setCellText(this, FIELD_SHOP_PAGE, g_fontNames[0], digit);
        digit[0] = '0' + _maxPage;
        setCellText(this, FIELD_SHOP_PAGE, g_fontNames[1], digit);
    }
    if (refreshDescription) {
        int base = _nowPage * DEVICE_ROWS;
        item = (beNDMWItemRevisionPocketBase *)SALES_ITEMS(this)->get(base + _retCode);
        const char *shown;
        if (item != 0) {
            text = item->getRecordString(status, "TXT");
            if (item->_kindNo == ITEM_KIND_WEAPON || item->_kindNo == ITEM_KIND_BLUE_ARMOR) {
                char pocket[2];
                pocket[1] = 0;
                pocket[0] = '0' + item->_pocket;
                igSmartPointer<igStringObj> label(((beSystem *)_insight->getManagerByType(beSystem::getClassMeta()))->_globalStrObj);
                label->set(text);
                label->append(pocket);
                text = label->getBuffer();
            }
            setCellText(this, FIELD_MESSAGE, g_fontNames[0], text);
            shown = "DISPON";
            previewSelected(1);
        } else {
            shown = "DISPOFF";
            previewSelected(0);
        }
        switchCell(this, FIELD_MESSAGE, g_fontNames[0], shown);
    }
}

/* Counts the pages, returns how many rows the current page shows and refills the decide list
 * (an empty row or the unpriced chip cannot be chosen). */
int beNDMWShopCtrlSales::updatePageCount() {
    int listed;
    int row;
    int i;
    int offset;
    int base;
    igObjectList *scan = SALES_ITEMS(this);
    listed = scan->getCount();
    i = 0;
    if (i < listed) {
        offset = 0;
        do {
            if (*(int *)(scan->_data + offset) != 0) listed = i + 1;
            i++;
            offset += 4;
            scan = SALES_ITEMS(this);
        } while (i < scan->getCount());
    }
    int pages;
    if (listed % DEVICE_ROWS != 0) pages = listed / DEVICE_ROWS + 1;
    else pages = listed / DEVICE_ROWS;
    _maxPage = pages;
    int rows = DEVICE_ROWS;
    base = _nowPage * DEVICE_ROWS;
    igObjectList *items = SALES_ITEMS(this);
    for (row = 0; row < DEVICE_ROWS; row++) {
        int index = base + row;
        if (index > items->getCount() - 1 || items->get(index) == 0) { rows = row; break; }
        items = SALES_ITEMS(this);
    }
    if (rows <= 0) rows = 1;
    else if (rows > DEVICE_ROWS) rows = DEVICE_ROWS;
    _decideList->_count = 0;
    for (int j = 0; j < rows; j++) {
        beNDMWItemBase *item = SALES_ITEMS(this)->get(base + j);
        if (item == 0) {
            appendTo(_decideList.get(), false);
        } else if (item->_kindNo == ITEM_KIND_ABILITY_CHIP && item->_recNo == UNPRICED_CHIP_RECORD) {
            appendTo(_decideList.get(), false);
        } else {
            appendTo(_decideList.get(), true);
        }
    }
    return rows;
}

/* Whether `player` can use `item`: a weapon needs the digimon's equip bit and enough points in
 * its skill, armour enough level; kind 3 always can. */
static inline bool PlayerCanUse(beNDMWShopCtrlSales *self, beNDMWItemBase *item, beDataObjList *player)
{
    if (item == 0) return false;
    if (item->_kindNo == ITEM_KIND_ABILITY_CHIP) return true;
    beNDMWStatus *status = (beNDMWStatus *)self->_insight->getManagerByType(beNDMWStatus::getClassMeta());
    if (item->_kindNo == ITEM_KIND_WEAPON) {
        int digimonNo = player->searchInt("DIGIMONNO")->_data;
        int equippable = (1 << digimonNo) & item->getRecordInt(status, "SOUBI");
        igIntList *skills = player->searchIntList("SKILL")->_data;
        int skill = item->getRecordInt(status, "SKILL");
        int required = item->getRecordInt(status, "SKILLPOINT");
        if (equippable != 0 && skills->get(skill) >= required) return true;
        return false;
    } else if (item->_kindNo == ITEM_KIND_BLUE_ARMOR || item->_kindNo == ITEM_KIND_YELLOW_ARMOR) {
        int level = player->searchInt("LEVEL")->_data;
        if (level >= item->getRecordInt(status, "LVPOINT")) return true;
        return false;
    }
    return false;
}

bool beNDMWShopCtrlSales::canPlayerUse(beNDMWItemBase *item) {
    return PlayerCanUse(this, item, getPlayer(this));
}

/* Previews the selected item: equips it with the slot's current equipment stashed, has GAMERAM
 * recalculate the player for SUBWND's preview, then puts the equipment back. */
void beNDMWShopCtrlSales::previewSelected(int preview) {
    beDataObjList *player = getPlayer(this);
    int show = (unsigned char)preview;
    beNDMWItemBase *item = 0;
    if (show == 1) {
        int base = _nowPage * DEVICE_ROWS;
        item = SALES_ITEMS(this)->get(base + _retCode);
    }
    if (show == 1 && item != 0) {
        igObjectList *weaponSockets = player->searchObjectList("POWERSOCKET")->_data;
        igObjectList *weaponPockets = player->searchObjectList("POWERPOCKET")->_data;
        igObjectList *mainSlots = player->searchObjectList("MAINSLOT")->_data;
        igObjectList *mainPockets = player->searchObjectList("MAINPOCKET")->_data;
        igObjectList *subSlots = player->searchObjectList("SUBSLOT")->_data;
        igSmartPointer<beNDMWItemBaseList> stashedSlots = beNDMWItemBaseList::_instantiateRefFromPool(userPool(this));
        igSmartPointer<beNDMWItemBaseList> stashedPockets = beNDMWItemBaseList::_instantiateRefFromPool(userPool(this));
        int kind = item->_kindNo;
        if (kind == ITEM_KIND_WEAPON) {
            stashEquipment(weaponSockets, stashedSlots, weaponPockets, stashedPockets);
            weaponSockets->set(0, item);
        } else if (kind == ITEM_KIND_BLUE_ARMOR) {
            stashEquipment(mainSlots, stashedSlots, mainPockets, stashedPockets);
            mainSlots->set(0, item);
        } else if (kind == ITEM_KIND_YELLOW_ARMOR) {
            stashEquipment(subSlots, stashedSlots, 0, 0);
            subSlots->set(0, item);
        }
        recalcPlayer(this);
        sendSubWindow(this, "ONPREVIEW");
        kind = item->_kindNo;
        if (kind == ITEM_KIND_WEAPON) restoreEquipment(weaponSockets, stashedSlots, weaponPockets, stashedPockets);
        else if (kind == ITEM_KIND_BLUE_ARMOR) restoreEquipment(mainSlots, stashedSlots, mainPockets, stashedPockets);
        else if (kind == ITEM_KIND_YELLOW_ARMOR) restoreEquipment(subSlots, stashedSlots, 0, 0);
        recalcPlayer(this);
    } else {
        sendSubWindow(this, "OFPREVIEW");
    }
}

/* Moves every item of the slot list (and of the pocket list, when given) into the stash lists,
 * unequipped, and empties the slots. */
void beNDMWShopCtrlSales::stashEquipment(igObjectList *slots, igObjectList *stashedSlots, igObjectList *pockets, igObjectList *stashedPockets) {
    for (int slot = 0; slot < slots->getCount(); slot++) {
        beNDMWItemBase *item = (beNDMWItemBase *)slots->get(slot);
        stashedSlots->append(item);
        if (item != 0) item->_isEquip = 0;
        slots->set(slot, 0);
    }
    if (pockets != 0 && stashedPockets != 0) {
        for (int pocket = 0; pocket < pockets->getCount(); pocket++) {
            beNDMWItemBase *item = (beNDMWItemBase *)pockets->get(pocket);
            stashedPockets->append(item);
            if (item != 0) item->_isEquip = 0;
            pockets->set(pocket, 0);
        }
    }
}

/* Puts the stashed items back into their slots (and pockets), equipped, and empties the stash. */
void beNDMWShopCtrlSales::restoreEquipment(igObjectList *slots, igObjectList *stashedSlots, igObjectList *pockets, igObjectList *stashedPockets) {
    for (int slot = 0; slot < stashedSlots->getCount(); slot++) {
        beNDMWItemBase *item = (beNDMWItemBase *)stashedSlots->get(slot);
        slots->set(slot, item);
        if (item != 0) item->_isEquip = 1;
        stashedSlots->set(slot, 0);
    }
    if (pockets != 0 && stashedPockets != 0) {
        for (int pocket = 0; pocket < stashedPockets->getCount(); pocket++) {
            beNDMWItemBase *item = (beNDMWItemBase *)stashedPockets->get(pocket);
            pockets->set(pocket, item);
            if (item != 0) item->_isEquip = 1;
            stashedPockets->set(pocket, 0);
        }
    }
}

/* Moves the row cursor model to `row` (opening it at the list's origin first), or closes it for -1. */
void beNDMWShopCtrlSales::moveRowCursor(int row) {
    moveRowMark(this, g_salesRowCursorSequences, row);
}

/* _st1 of beNDMWShopCtrlXdataChip in WINDOW_RUN. */
enum XdataChipStep {
    CHIP_STEP_LIST = 0,
    CHIP_STEP_REFRESH_PAGE = 1,
    CHIP_STEP_SELECT = 2,
    CHIP_STEP_CHECK_COST = 3,
    CHIP_STEP_UPGRADE = 4,
    CHIP_STEP_NO_CHIPS = 10,
    CHIP_STEP_REFUSED = 11
};

/* _st2 substeps: the list step opens the window only on LIST_OPEN; the dialogs open then wait. */
enum XdataChipSubstep {
    LIST_OPEN = 0,
    LIST_REBUILD = 1,
    UPGRADE_SHOW_INFO = 0,
    UPGRADE_CONFIRM = 1,
    UPGRADE_COMMIT = 2,
    NOTICE_OPEN = 0,
    NOTICE_WAIT = 1
};

enum { CHIP_STAT_PROMPTS = 8 };

#define CHIP_AT(window, index) (((beNDMWItemBase **)(window)->_itemBaseList.p->_data)[index])

/* Info-window message codes for the first stat a chip raises, in statKeys order (resistances last);
 * the table is copied by quadwords. */
union ChipStatPrompts { int code[CHIP_STAT_PROMPTS]; unsigned __int128 quad[2]; };

/* XDATA chip upgrade shop: lists the player's ability chips twelve to a page with their next-level
 * XDATA cost, previews the highlighted chip one level up and, on confirmation, spends the XDATA and
 * raises the chip's level. */
void beNDMWShopCtrlXdataChip::update() {
    char numberText[16];
    int result;
    beNDMWStatus *statusManager;
    igObjectList *deviceFolder;
    int row;

    switch (_st0) {
    case WINDOW_OPEN:
        CLOSE_TEXT_LATER(this, FIELD_LIST_TITLE, "font000");
        CLOSE_TEXT_LATER(this, FIELD_XDATA_HEADING, "font000");
        for (int row = 0; row < DEVICE_ROWS; row++) {
            queueText(FIELD_LIST_NAMES, g_fontNames[row], " ", "LEFT");
            queueText(FIELD_LIST_PRICES, g_fontNames[row], " ", "RIGHT");
        }
        queueText(FIELD_MESSAGE, g_fontNames[0], " ", "LEFT");
        queueText(FIELD_MESSAGE, "font100", " ", "LEFT");
        queueText(FIELD_SHOP_PAGE, g_fontNames[0], " ", "CENTER");
        queueText(FIELD_SHOP_PAGE, g_fontNames[1], " ", "CENTER");
        nextState(this);
    case WINDOW_RUN:
        switch (_st1) {
        case CHIP_STEP_LIST: {
            beDataObjObjectList *folderRecord = getPlayer(this)->searchObjectList("DEVICEFOLDER");
            igObjectList *chips = _itemBaseList;
            deviceFolder = folderRecord->_data;
            int count = chips->getCount();
            for (int slot = 0; slot < count; slot++) {
                igObject *held = chips->get(slot);
                igObject::release(held);
            }
            {
                int clearCount = chips->getCount();
                for (int clearSlot = 0; clearSlot < clearCount; clearSlot++) {
                    ((igObject **)chips->_data)[clearSlot] = 0;
                }
            }
            chips->_count = 0;
            for (int folderIndex = 0; folderIndex < deviceFolder->getCount(); folderIndex++) {
                beNDMWItemBase *device = (beNDMWItemBase *)deviceFolder->get(folderIndex);
                if (device != 0) {
                    int isChip = device->_kindNo == ITEM_KIND_ABILITY_CHIP;
                    if (isChip) _itemBaseList->append(device);
                }
            }
            if (_itemBaseList->getCount() <= 0) {
                setStep(this, CHIP_STEP_NO_CHIPS);
                _st3 = SHOP_MSG_CHIP_NONE;
                return;
            }
            int rowsOnPage = updatePageCount();
            if (_st2 == LIST_OPEN) {
                presentModelAtOrigin("j_shwin", 0, "SQ_XDATAITEMOPEN", "SQ_CLOSE");
                runMessageScript("txt_shop.lua", SHOP_MSG_CHIP_TITLES);
                presentPageArrows(igVec3f(PAGE_ARROW_LEFT_X, PAGE_ARROW_Y, 0.0f), igVec3f(PAGE_ARROW_RIGHT_X, PAGE_ARROW_Y, 0.0f));
            }
            {
                igSmartPointer<beNDMWStatusSelectE1> pageWin(beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this)));
                addChild(this, pageWin, 0);
                {
                    beNDMWStatusSelectE1 *window = pageWin.p;
                    window->_offsetPos.set(LIST_X, LIST_Y, 0.0f);
                }
                pageWin->_selectMax = rowsOnPage;
                pageWin->_startPoint = _cursor;
            }
            countChildren(this);
            nextStep(this);
            return;
        }
        case CHIP_STEP_REFRESH_PAGE:
            if (_retCode != SELECT_NONE) {
                refreshText(true, true);
            }
            nextStep(this);
        case CHIP_STEP_SELECT: {
            beNDMWWindowList *subWindows = _subWindow;
            if (subWindows->_count == _nowProcKazu) {
                result = _retCode;
                if (result != -1) {
                    /* _st3 remembers the row whose description is shown. */
                    if (_st3 != result) {
                        refreshText(false, true);
                        _st3 = _retCode;
                        return;
                    }
                    beNDMWStatusSelectE1 *selector = beNDMWStatusSelectE1::dynamicCast(subWindows->get(0));
                    if (selector != 0 && selector->canRequestFO2TOP()) {
                        bool pageTurned = false;
                        if (prevPage()) {
                            pageTurned = true;
                        } else if (nextPage()) {
                            pageTurned = true;
                        }
                        if (pageTurned) {
                            setState(selector, WINDOW_RELOAD);
                            setStep(this, CHIP_STEP_REFRESH_PAGE);
                            selector->_selectMax = updatePageCount();
                            return;
                        }
                    }
                }
            } else {
                result = _retCode;
                switch (result) {
                case SELECT_NONE:
                    nextState(this);
                    return;
                default:
                    _cursor = result;
                    nextStep(this);
                    return;
                }
            }
            break;
        }
        case CHIP_STEP_CHECK_COST: {
            int balance = getPlayer(this)->searchInt("XDATA")->_data;
            int index = _cursor + _nowPage * DEVICE_ROWS;
            int nextCost = CHIP_AT(this, index)->getRecordInt(statusOf(this), "NEXTX");
            if (nextCost == -1) {
                setStep(this, CHIP_STEP_REFUSED);
                _st3 = SHOP_MSG_CHIP_AT_LIMIT;
                return;
            }
            if (balance < nextCost) {
                setStep(this, CHIP_STEP_REFUSED);
                _st3 = SHOP_MSG_XDATA_TOO_LITTLE;
                return;
            }
            nextStep(this);
            return;
        }
        case CHIP_STEP_UPGRADE:
            switch (_st2) {
            case UPGRADE_SHOW_INFO: {
                {
                    igSmartPointer<beNDMWShopSelect00> infoWin(beNDMWShopSelect00::_instantiateRefFromPool(userPool(this)));
                    addChild(this, infoWin, 0);
                    int chipIndex = _cursor + _nowPage * DEVICE_ROWS;
                    beNDMWStatus *chipStatusManager = statusOf(this);
                    beNDMWItemBase *chip = _itemBaseList->get(chipIndex);
                    int level = chip->_recNo;
                    if (chip->_isEquip) {
                        /* Preview the equipped chip one level up, then restore it. */
                        chip->_recNo = level + 1;
                        recalcPlayer(this);
                        sendSubWindow(this, "ONPREVIEW");
                        chip->_recNo = level;
                        recalcPlayer(this);
                    }
                    igSmartPointer<beNDMWItemAbilityChip> nextLevel(beNDMWItemAbilityChip::_instantiateRefFromPool(userPool(this)));
                    nextLevel.p->set(level + 1);
                    infoWin.p->queueText(FIELD_MESSAGE, g_fontNames[0], nextLevel.p->getRecordString(chipStatusManager, "NAME"), "LEFT");
                    infoWin->queueText(FIELD_UPGRADE, g_fontNames[1], " ", "LEFT");
                    infoWin->queueText(FIELD_UPGRADE, g_fontNames[2], " ", "LEFT");
                    infoWin->queueText(FIELD_UPGRADE, g_fontNames[3], " ", "LEFT");
                    infoWin->queueText(FIELD_MESSAGE, g_fontNames[2], " ", "LEFT");
                    {
                        igSmartPointer<igStringRefList> statKeys = igStringRefList::_instantiateRefFromPool(userPool(this));
                        statKeys.p->append("TSUYOSA");
                        statKeys.p->append("KASHIKOSA");
                        statKeys.p->append("SEISHIN");
                        statKeys.p->append("SUBAYASA");
                        statKeys.p->append("RES_FIRE");
                        statKeys.p->append("RES_ICE");
                        statKeys.p->append("RES_THUNDER");
                        statKeys.p->append("RES_DARK");
                        statKeys.p->append("CHIMEIRITSU");
                        statKeys.p->append("HPDRAIN");
                        statKeys.p->append("MPDRAIN");
                        statKeys.p->append("CHOHATURITSU");
                        statusManager = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
                        igSmartPointer<igIntList> unusedValues = igIntList::_instantiateRefFromPool(userPool(this));
                        /* Show the first stat the next level raises, with its explanation. */
                        for (int statIndex = 0; statIndex < statKeys->getCount(); statIndex++) {
                            int statValue = nextLevel.p->getRecordInt(statusManager, statKeys->get(statIndex).p);
                            if (statValue > 0) {
                                sprintf(numberText, "%d", statValue);
                                infoWin->queueText(FIELD_UPGRADE, "font011", numberText, "RIGHT");
                                if (statIndex >= CHIP_STAT_PROMPTS) statIndex = CHIP_STAT_PROMPTS - 1;
                                ChipStatPrompts statPrompts = *(const ChipStatPrompts *)g_xdataChipStatPromptCodes;
                                infoWin->_entCode = statPrompts.code[statIndex];
                                break;
                            }
                        }
                    }
                    int remaining = getPlayer(this)->searchInt("XDATA")->_data;
                    sprintf(numberText, "%d", remaining - chip->getRecordInt(chipStatusManager, "NEXTX"));
                    infoWin->queueText(FIELD_UPGRADE, "font012", numberText, "RIGHT");
                }
                countChildren(this);
                nextSubStep(this);
            }
            case UPGRADE_CONFIRM:
                if (!childClosed(this)) break;
                {
                    igSmartPointer<beNDMWShopSelect01> confirmWin(beNDMWShopSelect01::_instantiateRefFromPool(userPool(this)));
                    addChild(this, confirmWin, SHOP_MSG_CHIP_RAISE);
                }
                countChildren(this);
                nextSubStep(this);
            case UPGRADE_COMMIT:
                if (!childClosed(this)) break;
                sendSubWindow(this, "OFPREVIEW");
                switch (_retCode) {
                case ANSWER_YES: {
                    beNDMWStatus *upgradeStatusManager;
                    int cost;
                    beDataObjList *player;
                    int chipIndex = _cursor + _nowPage * DEVICE_ROWS;
                    upgradeStatusManager = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
                    beNDMWItemBase *upgraded = _itemBaseList->get(chipIndex);
                    selectPlayer(this);
                    player = (beDataObjList *)_messenger->getObject(0);
                    int held = player->searchInt("XDATA")->_data;
                    cost = upgraded->getRecordInt(upgradeStatusManager, "NEXTX");
                    beDataObjInt *xdata = player->searchInt("XDATA");
                    xdata->_data = held - cost;
                    upgraded->_recNo = upgraded->_recNo + 1;
                    sendGameRam(this, "RECALCPLAYER");
                    sendSubWindow(this, "UPDATE");
                    break;
                }
                default:
                    break;
                }
                setStep(this, CHIP_STEP_LIST);
                setSubStep(this, LIST_REBUILD);
                return;
            }
            break;
        case CHIP_STEP_NO_CHIPS:
            switch (_st2) {
            case NOTICE_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect00> noticeWin(beNDMWShopSelect00::_instantiateRefFromPool(userPool(this)));
                    addChild(this, noticeWin, _st3);
                    noticeWin->setPanelName("font100");
                }
                countChildren(this);
                nextSubStep(this);
            case NOTICE_WAIT:
                if (childClosed(this)) {
                    nextState(this);
                    return;
                }
                break;
            }
            break;
        case CHIP_STEP_REFUSED:
            switch (_st2) {
            case NOTICE_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect00> noticeWin(beNDMWShopSelect00::_instantiateRefFromPool(userPool(this)));
                    addChild(this, noticeWin, _st3);
                }
                countChildren(this);
                nextSubStep(this);
            case NOTICE_WAIT:
                if (childClosed(this)) {
                    setStep(this, CHIP_STEP_LIST);
                    setSubStep(this, LIST_REBUILD);
                    return;
                }
                break;
            }
            break;
        }
        break;
    case WINDOW_CLOSE:
        beginClose(this);
        return;
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* The row the page's select window reported in _retCode. */
static inline int SelectedRow(const beNDMWShopCtrlXdataChip *self) { return self->_retCode; }

/* Recomputes _maxPage and returns how many chips the current page shows (at least one). */
int beNDMWShopCtrlXdataChip::updatePageCount() {
    int count = _itemBaseList->getCount();
    int pages;

    if (count % DEVICE_ROWS) {
        pages = count / DEVICE_ROWS + 1;
    } else {
        pages = count / DEVICE_ROWS;
    }
    _maxPage = pages;
    int remaining = _itemBaseList->getCount() - _nowPage * DEVICE_ROWS;
    int rows;
    if (remaining >= DEVICE_ROWS) {
        rows = DEVICE_ROWS;
    } else {
        rows = remaining % DEVICE_ROWS;
    }
    if (rows < 1) {
        rows = 1;
    }
    return rows;
}

/* Rewrites the chip names and next-level XDATA costs of the current page with the page counter
 * ("n" of "max"), and the description of the highlighted chip. */
void beNDMWShopCtrlXdataChip::refreshText(int refreshRows, int refreshDescription) {
    char pageDigit[4];
    beNDMWStatus *statusManager;
    int row;
    const char *name;

    statusManager = statusOf(this);
    char priceText[16];
    int nextCost;
    const char *visibility;
    if (refreshRows != 0) {
        const char **font = g_fontNames;
        for (row = 0; row < DEVICE_ROWS; row++, font++) {
            int index = row + _nowPage * DEVICE_ROWS;
            if (index < _itemBaseList->getCount()) {
                beNDMWItemBase *item = _itemBaseList->get(index);
                if (item == 0) {
                    continue;
                }
                name = item->getRecordString(statusManager, "NAME");
                nextCost = item->getRecordInt(statusManager, "NEXTX");
                setCellText(this, FIELD_LIST_NAMES, *font, name);
                if (nextCost > 0) {
                    sprintf(priceText, "%d", nextCost);
                } else {
                    strcpy(priceText, "----");
                }
                setCellText(this, FIELD_LIST_PRICES, *font, priceText);
                visibility = "DISPON";
            } else {
                visibility = "DISPOFF";
            }
            switchCell(this, FIELD_LIST_NAMES, *font, visibility);
            switchCell(this, FIELD_LIST_PRICES, *font, visibility);
        }
        pageDigit[1] = 0;
        pageDigit[0] = _nowPage + '1';
        setCellText(this, FIELD_SHOP_PAGE, g_fontNames[0], pageDigit);
        pageDigit[0] = _maxPage + '0';
        setCellText(this, FIELD_SHOP_PAGE, g_fontNames[1], pageDigit);
    }
    if (refreshDescription != 0) {
        int selectedIndex = _nowPage * DEVICE_ROWS + SelectedRow(this);
        if (selectedIndex < _itemBaseList->getCount()) {
            beNDMWItemBase *selectedItem = _itemBaseList->get(selectedIndex);
            if (selectedItem != 0) {
                const char *description = selectedItem->getRecordString(statusManager, "TXT");
                setCellText(this, FIELD_MESSAGE, g_fontNames[0], description);
                switchCell(this, FIELD_MESSAGE, g_fontNames[0], "DISPON");
            }
        }
    }
}

/* _st1 of beNDMWShopDevice in WINDOW_RUN; the menu's result picks the next step. */
enum DeviceShopStep {
    DEVICE_STEP_MENU = 0,
    DEVICE_STEP_BUY = 1,
    DEVICE_STEP_SELL = 2
};

enum DeviceShopChoice { DEVICE_CHOICE_BUY = 0, DEVICE_CHOICE_SELL = 1, DEVICE_CHOICE_LEAVE = 2 };

/* WPU / APU / chip device shop: a buy / sell / leave menu that opens the sales or sell controller
 * and comes back to the menu when it closes. */
void beNDMWShopDevice::update() {
    switch (_st0) {
    case WINDOW_OPEN:
        setState(this, CurrentState(this) + 1);
        setStep(this, DEVICE_STEP_MENU);
    case WINDOW_RUN:
        switch (_st1) {
        case DEVICE_STEP_MENU:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect01> menuWin = beNDMWShopSelect01::_instantiateRefFromPool(userPool(this));
                    addChild(this, menuWin, 0);
                    switch (_entCode) {
                    case beNDMWStatus::WPU: menuWin->_entCode = SHOP_MSG_WEAPON_MENU; break;
                    case beNDMWStatus::APU: menuWin->_entCode = SHOP_MSG_ARMOR_MENU; break;
                    case beNDMWStatus::CHIP: menuWin->_entCode = SHOP_MSG_CHIP_MENU; break;
                    }
                }
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    switch (_retCode) {
                    case DEVICE_CHOICE_BUY:
                        setStep(this, DEVICE_STEP_BUY);
                        return;
                    case DEVICE_CHOICE_SELL:
                        setStep(this, DEVICE_STEP_SELL);
                        return;
                    default:
                    case DEVICE_CHOICE_LEAVE:
                        nextState(this);
                        return;
                    }
                }
                break;
            }
            break;
        case DEVICE_STEP_BUY:
            switch (_st2) {
            case CHILD_OPEN:
                OPEN_CHILD(beNDMWShopCtrlSales, _entCode);
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    setStep(this, DEVICE_STEP_MENU);
                    return;
                }
                break;
            }
            break;
        case DEVICE_STEP_SELL:
            switch (_st2) {
            case CHILD_OPEN:
                OPEN_CHILD(beNDMWShopCtrlSell, 0);
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    setStep(this, DEVICE_STEP_MENU);
                    return;
                }
                break;
            }
            break;
        }
        break;
    case WINDOW_CLOSE:
        beginClose(this);
        return;
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}
}
}
