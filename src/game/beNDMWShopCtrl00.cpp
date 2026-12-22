#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igTDataList.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/core/igobject_release.h"
#define CHIPS_PER_PAGE 12

/* kept local: no include/dw4 home (only CoreLibrary.h declares these). */
#include "dw4/core/igInternalStringPool.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/listAppend.h"
#include "dw4/game/ndmw/beNDMWWindow.h"
#include "dw4/game/ndmw/windowMessages.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igDataLists.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igStringObj.h"
#include "dw4/game/stateSteps.h"
#include <stdio.h>
#include <string.h>

static const char *g_fontNames[12] = {
    "font000", "font001", "font002", "font003", "font004", "font005",
    "font006", "font007", "font008", "font009", "font010", "font011",
};
static const char *g_evolveStatRowTexts[32] = {
    "font000", "font030", "font001", "font031",
    "font010", "font040", "font011", "font041",
    "font012", "font042", "font013", "font043",
    "font014", "font044", "font020", "font050",
    "font021", "font051", "font022", "font052",
    "font023", "font053", "font024", "font054",
    "font025", "font055", "font026", "font056",
    "font027", "font057", "font028", "font058",
};
static int g_xdataChipStatPromptCodes[8] = {
    11765, 11769, 11773, 11777, 11781, 11785, 11789, 11793,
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
    11730, 11735, 11740, 11745, 11750, 11755, 11760,
}};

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

/* _st0 of every shop window: build the window, run it, close it, wait for the close to finish.
 * _st1 is the step inside SHOP_STATE_RUN, _st2 the step's phase and _st3 a step-local word. */
enum ShopWindowState { SHOP_STATE_OPEN, SHOP_STATE_RUN, SHOP_STATE_CLOSE, SHOP_STATE_WAIT_CLOSED };
/* The phases (_st2) of a step that opens one child window and waits for it to close. */
enum ChildWindowPhase { CHILD_OPEN, CHILD_WAIT };
/* Answers of a yes/no window. */
enum ShopAnswer { ANSWER_YES, ANSWER_NO };
enum { MAX_PLAYERS = 4 };
/* beNDMWWindowSelect state that resends the selection size and moves the cursor to the top. */
enum { SELECT_STATE_RELOAD_TO_TOP = 4 };


/* The window's state read afresh: `_st0 = CurrentState(self) + 1` reloads the value the switch tested. */
template <class Window> static inline int CurrentState(const Window *window)
{
    return window->_st0;
}

#define CHILD_COUNT(window) ((window)->_subWindow.p->_count)
/* Child `index` of the window's sub-window list, the list pointer re-read through its field. */
#define SUBWINDOW_AT(window, index) (subWindows(*(window))->get(index))
/* Sets `found` to the first child window that the `AsKind` cast accepts, or null. */
#define FIND_CHILD(found, window, AsKind) { \
    int childIndex; \
    (found) = 0; \
    for (childIndex = 0; childIndex < CHILD_COUNT(window); childIndex++) { \
        (found) = AsKind(SUBWINDOW_AT(window, childIndex)); \
        if ((found) != 0) break; \
    } }

/* Sends `selector` to the `group` receivers with the window's player number. */
#define SEND_PLAYER_MESSAGE(window, group, selector) { \
    (window)->_messenger->selectGroup(group); \
    (window)->_messenger->appendInt((window)->_playerNo); \
    (window)->_messenger->dispatchSelected(selector); }
/* GAMERAM: select the player's data object (the reply's first object). */
#define REQUEST_PLAYER(window) SEND_PLAYER_MESSAGE(window, "GAMERAM", "GETPLAYER")
/* GAMERAM: recompute the player's derived stats. */
#define RECALC_PLAYER(window) SEND_PLAYER_MESSAGE(window, "GAMERAM", "RECALCPLAYER")

/* A player's integer record (BIT, LEVEL, MHP...). */
static inline beDataObjInt *PlayerInt(beDataObjList *player, const char *record)
{
    return player->searchInt(record);
}

/* Drops one reference to a pooled string (reference count at text[-4], chunk header at text[-8]). */
static inline void ReleaseString(const char *text)
{
    if (text != 0) {
        int *header = (int *)text - 2;
        int references = header[1] - 1;
        header[1] = references;
        if (references == 0) ((Gap::Core::igStringPoolContainer *)header[0])->internalRelease((Gap::Core::igStringPoolItem *)header);
    }
}


/* The window as a device list, or null when it is another kind of window. */
static inline beNDMWStatusCtrlD0 *AsDeviceList(igObject *window)
{
    if (window != 0 && window->isOfType(beNDMWStatusCtrlD0::getClassMeta()) != 0) {
        return (beNDMWStatusCtrlD0 *)window;
    }
    return 0;
}

/* The window as a player title, or null when it is another kind of window. */
static inline beNDMWStatusTitle01 *AsPlayerTitle(igObject *window)
{
    if (window != 0 && window->isOfType(beNDMWStatusTitle01::getClassMeta()) != 0) {
        return (beNDMWStatusTitle01 *)window;
    }
    return 0;
}

/* The page selector, when the first child window is one. */
static inline beNDMWWindowSelect *AsPageSelector(igObject *window)
{
    if (window != 0 && window->isOfType(beNDMWStatusSelectE1::getClassMeta()) != 0) {
        return (beNDMWWindowSelect *)window;
    }
    return 0;
}

static inline void FillHpMp(beDataObjList *player)
{
    int value = player->searchInt("MHP")->_data;
    player->searchInt("HP")->_data = value;
    value = player->searchInt("MMP")->_data;
    player->searchInt("MP")->_data = value;
}

/* The service a shop root opens, by its entry code. */
enum ShopService {
    SHOP_SERVICE_XDATA = 1,
    SHOP_SERVICE_BANK = 3,
    SHOP_SERVICE_CNOS = 4,
    SHOP_SERVICE_DISK = 5,
    SHOP_SERVICE_WPU = 6,
    SHOP_SERVICE_APU = 7,
    SHOP_SERVICE_CHIP = 8,
    SHOP_SERVICE_JUNK = 9
};

/* Steps (_st1) of the root's run state. */
enum ShopRootStep {
    SHOP_ROOT_OPEN_SERVICE,
    SHOP_ROOT_WAIT_SERVICE
};

void beNDMWShopCtrl00::update() {
    igMemoryPool *allocator;

    switch (_st0) {
    case SHOP_STATE_OPEN:
        {
            igSmartPointer<beNDMWShopTitle00> shopTitle = beNDMWShopTitle00::_instantiateRefFromPool(userPool(this));
            shopTitle->bindContext(this, _insight, _playerNo, 0);
            _subWindow->append(shopTitle.p);
        }
        {
            igSmartPointer<beNDMWStatusTitle01> playerTitle = beNDMWStatusTitle01::_instantiateRefFromPool(userPool(this));
            playerTitle->bindContext(this, _insight, _playerNo, 0);
            _subWindow->append(playerTitle.p);
        }
        {
            igSmartPointer<beNDMWStatusTitle02> messagePlate = beNDMWStatusTitle02::_instantiateRefFromPool(userPool(this));
            messagePlate->bindContext(this, _insight, _playerNo, 0);
            _subWindow->append(messagePlate.p);
        }
        {
            igSmartPointer<beNDMWStatusTitle03> buttonGuide = beNDMWStatusTitle03::_instantiateRefFromPool(userPool(this));
            buttonGuide->bindContext(this, _insight, _playerNo, 0);
            _subWindow->append(buttonGuide.p);
        }
        {
            igSmartPointer<beNDMWShopTitle01> serviceTitle = beNDMWShopTitle01::_instantiateRefFromPool(userPool(this));
            serviceTitle->bindContext(this, _insight, _playerNo, _entCode);
            _subWindow->append(serviceTitle.p);
        }
        nextState(this);
        return;
    case SHOP_STATE_RUN:
        switch (_st1) {
        case SHOP_ROOT_OPEN_SERVICE:
            _messenger->selectReceivers("MODELCTRL", "i_messwn", 0);
            _messenger->appendString("SQ_STOPEN");
            _messenger->dispatchSelected("ISSEQNAME");
            if (_messenger->getBool(0) == 1) {
                /* the message window is still playing its open sequence */
                return;
            }
            {
                igSmartPointer<beNDMWWindow> service;
                switch (_entCode) {
                case SHOP_SERVICE_XDATA:
                    allocator = userPool(this);
                    service = beNDMWShopCtrl10::_instantiateRefFromPool(allocator);
                    break;
                case SHOP_SERVICE_BANK:
                    allocator = userPool(this);
                    service = beNDMWShopCtrl30::_instantiateRefFromPool(allocator);
                    break;
                case SHOP_SERVICE_CNOS:
                    allocator = userPool(this);
                    service = beNDMWShopCtrl40::_instantiateRefFromPool(allocator);
                    break;
                case SHOP_SERVICE_DISK:
                    allocator = userPool(this);
                    service = beNDMWShopCtrl50::_instantiateRefFromPool(allocator);
                    break;
                case SHOP_SERVICE_WPU:
                case SHOP_SERVICE_APU:
                case SHOP_SERVICE_CHIP:
                    allocator = userPool(this);
                    service = beNDMWShopDevice::_instantiateRefFromPool(allocator);
                    break;
                case SHOP_SERVICE_JUNK:
                    allocator = userPool(this);
                    service = beNDMWShopJunk::_instantiateRefFromPool(allocator);
                    break;
                default:
                    allocator = userPool(this);
                    service = beNDMWShopCtrl10::_instantiateRefFromPool(allocator);
                    break;
                }
                service->bindContext(this, _insight, _playerNo, _entCode);
                _subWindow->append(service.p);
            }
            _nowProcKazu = CHILD_COUNT(this);
            nextStep(this);
        case SHOP_ROOT_WAIT_SERVICE:
            if (CHILD_COUNT(this) != _nowProcKazu) {
                nextState(this);
                return;
            }
            break;
        }
        break;
    case SHOP_STATE_CLOSE:
        _messenger->sendNamed("MODELCTRL", "i_bgclear", 0, "OFFREEZE");
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        nextState(this);
        return;
    case SHOP_STATE_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* A selection window's result when nothing is chosen (cancelled, or no row highlighted). */
enum { SELECT_NONE = -1 };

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

/* Stats on the XDATA stat list, in list order. */
enum XdataStat {
    XDATA_STAT_STRENGTH,
    XDATA_STAT_DEFENSE,
    XDATA_STAT_WISDOM,
    XDATA_STAT_SPIRIT,
    XDATA_STAT_SPEED,
    XDATA_STAT_MAX_HP,
    XDATA_STAT_MAX_MP,
    XDATA_STAT_COUNT
};

/* Slots of the player's UPCNT list: upgrades bought per stat. */
enum UpgradeCountSlot {
    UPCNT_MAX_HP,
    UPCNT_MAX_MP,
    UPCNT_STRENGTH,
    UPCNT_DEFENSE,
    UPCNT_WISDOM,
    UPCNT_SPIRIT,
    UPCNT_SPEED
};

/* txt_shop.lua message numbers of the XDATA service. */
enum XdataMessage {
    XDATA_MSG_MAIN_MENU = 1150,
    XDATA_MSG_STAT_HELP = 1154,
    XDATA_MSG_NOT_ENOUGH_XDATA = 1161,
    XDATA_MSG_STAT_AT_LIMIT = 1162,
    XDATA_MSG_CONFIRM = 1163,
    XDATA_MSG_UPGRADED = 1165,
    XDATA_MSG_CONTINUE = 1166
};

enum {
    XDATA_STAT_CAP = 9999,
    XDATA_HP_MP_CAP = 99999,
    XDATA_COST_FREE_STAT = 45,
    XDATA_COST_STEP = 5,
    XDATA_COST_MAX = 400,
    QUOTE_PROMPT_ROWS = 4
};

/* XDATA price of one upgrade of a stat: one per started step of 5 above 45, at most 400 (a
 * negative price becomes 1). */
static inline void ComputeXdataCost(int &cost, int stat)
{
    int remainder = (stat - XDATA_COST_FREE_STAT) % XDATA_COST_STEP;
    int steps = (stat - XDATA_COST_FREE_STAT - remainder) / XDATA_COST_STEP;
    cost = steps + (remainder != 0);
    cost = cost > XDATA_COST_MAX ? XDATA_COST_MAX : (cost < 0 ? 1 : cost);
}

void beNDMWShopCtrl10::update() {
    XdataStatFonts statFonts;
    char remainingText[128];

    switch (_st0) {
    default:
        return;
    case SHOP_STATE_OPEN:
        setState(this, CurrentState(this) + 1);
        setStep(this, XDATA_STEP_MAIN_MENU);
    case SHOP_STATE_RUN:
        switch (_st1) {
        case XDATA_STEP_MAIN_MENU:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect01> menu = beNDMWShopSelect01::_instantiateRefFromPool(userPool(this));
                    menu->bindContext(this, _insight, _playerNo, XDATA_MSG_MAIN_MENU);
                    _subWindow->append(menu.p);
                    menu->_startPoint = _xdataMenu;
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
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
                {
                    igSmartPointer<beNDMWShopSelect11> statList = beNDMWShopSelect11::_instantiateRefFromPool(userPool(this));
                    statList->bindContext(this, _insight, _playerNo, _parameter);
                    _subWindow->append(statList.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
                /* _st3: the stat whose help text is shown */
                _st3 = _parameter;
                return;
            case XDATA_STATS_CHOOSE:
                if (CHILD_COUNT(this) == _nowProcKazu) {
                    int highlighted = _retCode;
                    if (highlighted != SELECT_NONE && highlighted != _st3) {
                        runMessageScript("txt_shop.lua", highlighted + XDATA_MSG_STAT_HELP);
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
                        _messenger->selectGroup("TEXTCTL");
                        _messenger->appendString("STWINFONT14");
                        _messenger->appendString(statFonts.font[i]);
                        _messenger->dispatchSelected("DEFAULTCOLOR");
                    }
                    REQUEST_PLAYER(this);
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
                        quote->bindContext(this, _insight, _playerNo, 0);
                        _subWindow->append(quote.p);
                        nextSubStep(this);
                        int xdata = player->searchInt("XDATA")->_data;
                        /* _st3: whether the quote offers the upgrade */
                        if (statValue >= statCap) {
                            quote->_entCode = XDATA_MSG_STAT_AT_LIMIT;
                            _st3 = 0;
                        } else if (xdata < cost) {
                            quote->_entCode = XDATA_MSG_NOT_ENOUGH_XDATA;
                            _st3 = 0;
                        } else {
                            quote->queueText("STWINFONT41", "font011", "+1", "RIGHT");
                            sprintf(remainingText, "%d", xdata - cost);
                            quote->queueText("STWINFONT41", "font012", remainingText, "RIGHT");
                            for (int j = 0; j < QUOTE_PROMPT_ROWS; j++) {
                                quote->_textCloseTypeList->append("STWINFONT41");
                                quote->_textCloseNameList->append(statFonts.font[j]);
                            }
                            quote->_textCloseTypeList->append("STWINFONT41");
                            quote->_textCloseNameList->append("font011");
                            quote->_textCloseTypeList->append("STWINFONT41");
                            quote->_textCloseNameList->append("font012");
                            quote->_textCloseTypeList->append("STWINFONT29");
                            quote->_textCloseNameList->append(statFonts.font[2]);
                            XdataStatPrompts quotePrompts = g_xdataStatPromptIds;
                            quote->_entCode = quotePrompts.prompt[_retCode];
                            _st3 = 1;
                        }
                    }
                    _nowProcKazu = CHILD_COUNT(this);
                    return;
                }
                break;
            case XDATA_STATS_QUOTE:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    switch (_st3) {
                    case 0:
                    default:
                        setStep(this, XDATA_STEP_STATS);
                        return;
                    case 1:
                        break;
                    }
                    {
                        igSmartPointer<beNDMWShopSelect01> confirm = beNDMWShopSelect01::_instantiateRefFromPool(userPool(this));
                        confirm->bindContext(this, _insight, _playerNo, XDATA_MSG_CONFIRM);
                        _subWindow->append(confirm.p);
                    }
                    _nowProcKazu = CHILD_COUNT(this);
                    nextSubStep(this);
                    return;
                }
                break;
            case XDATA_STATS_CONFIRM:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    switch (_retCode) {
                    case ANSWER_YES: {
                        beDataObjList *player;
                        const char *statKey;
                        int cost;
                        REQUEST_PLAYER(this);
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
                        PlayerInt(player, "XDATA")->_data = xdata - cost;
                        igIntList *upgradeCounts = player->searchIntList("UPCNT")->_data;
                        switch (_parameter) {
                        case XDATA_STAT_STRENGTH: upgradeCounts->set(UPCNT_STRENGTH, upgradeCounts->get(UPCNT_STRENGTH) + 1); break;
                        case XDATA_STAT_DEFENSE: upgradeCounts->set(UPCNT_DEFENSE, upgradeCounts->get(UPCNT_DEFENSE) + 1); break;
                        case XDATA_STAT_WISDOM: upgradeCounts->set(UPCNT_WISDOM, upgradeCounts->get(UPCNT_WISDOM) + 1); break;
                        case XDATA_STAT_SPIRIT: upgradeCounts->set(UPCNT_SPIRIT, upgradeCounts->get(UPCNT_SPIRIT) + 1); break;
                        case XDATA_STAT_SPEED: upgradeCounts->set(UPCNT_SPEED, upgradeCounts->get(UPCNT_SPEED) + 1); break;
                        case XDATA_STAT_MAX_HP: upgradeCounts->set(UPCNT_MAX_HP, upgradeCounts->get(UPCNT_MAX_HP) + 1); break;
                        case XDATA_STAT_MAX_MP: upgradeCounts->set(UPCNT_MAX_MP, upgradeCounts->get(UPCNT_MAX_MP) + 1); break;
                        }
                        RECALC_PLAYER(this);
                        player = getPlayer(this);
                        FillHpMp(player);
                        sendSubWindow(this, "UPDATE");
                        {
                            igSmartPointer<beNDMWShopSelect00> notice = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                            notice->bindContext(this, _insight, _playerNo, XDATA_MSG_UPGRADED);
                            _subWindow->append(notice.p);
                        }
                        _nowProcKazu = CHILD_COUNT(this);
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
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    {
                        igSmartPointer<beNDMWShopSelect01> question = beNDMWShopSelect01::_instantiateRefFromPool(userPool(this));
                        question->bindContext(this, _insight, _playerNo, XDATA_MSG_CONTINUE);
                        _subWindow->append(question.p);
                    }
                    _nowProcKazu = CHILD_COUNT(this);
                    nextSubStep(this);
                    return;
                }
                break;
            case XDATA_STATS_CONTINUE:
                if (CHILD_COUNT(this) != _nowProcKazu) {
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
                RECALC_PLAYER(this);
                {
                    igSmartPointer<beNDMWShopCtrlXdataChip> chips = beNDMWShopCtrlXdataChip::_instantiateRefFromPool(userPool(this));
                    chips->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(chips.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    setStep(this, XDATA_STEP_MAIN_MENU);
                    _st3 = 1;
                    return;
                }
                break;
            }
            break;
        }
        break;
    case SHOP_STATE_CLOSE: {
        beDataObjList *player;
        RECALC_PLAYER(this);
        REQUEST_PLAYER(this);
        player = (beDataObjList *)_messenger->getObject(0);
        FillHpMp(player);
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        nextState(this);
        return;
    }
    case SHOP_STATE_WAIT_CLOSED:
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

/* txt_shop.lua message numbers of the BANK service. */
enum BankMessage {
    BANK_MSG_MAIN_MENU = 1350,
    BANK_MSG_KIND_MENU = 1355,
    BANK_MSG_DEPOSIT_DEVICE = 1357,
    BANK_MSG_BANK_FULL = 1358,
    BANK_MSG_WITHDRAW_DEVICE = 1364,
    BANK_MSG_DEVICE_FOLDER_FULL = 1365,
    BANK_MSG_BANK_EMPTY = 1374
};

enum {
    BANK_DEVICE_CAPACITY = 96,
    DEVICE_FOLDER_CAPACITY = 36
};

/* The beNDMWStatusCtrlD0 run step in which a row has been picked, and the substep of it that
 * reopens the list. */
enum {
    DEVICE_LIST_STEP_PICKED = 2,
    DEVICE_LIST_REOPEN = 1
};

/* Hides the device step's prompt (the STWINFONT29 font100 text of messages 1357/1364). */
template <class Window> static inline void HideDevicePrompt(Window *window)
{
    window->_messenger->selectGroup("TEXTCTL");
    window->_messenger->appendString("STWINFONT29");
    window->_messenger->appendString("font100");
    window->_messenger->appendString("DISPOFF");
    window->_messenger->dispatchSelected("SWITCH");
}

void beNDMWShopCtrl30::update() {

    switch (_st0) {
    case SHOP_STATE_OPEN:
        setState(this, CurrentState(this) + 1);
    case SHOP_STATE_RUN:
        switch (_st1) {
        case BANK_STEP_MAIN_MENU:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect01> menu = beNDMWShopSelect01::_instantiateRefFromPool(userPool(this));
                    menu->bindContext(this, _insight, _playerNo, BANK_MSG_MAIN_MENU);
                    _subWindow->append(menu.p);
                    menu->_startPoint = _bankMenu;
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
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
                {
                    igSmartPointer<beNDMWShopSelect01> menu = beNDMWShopSelect01::_instantiateRefFromPool(userPool(this));
                    menu->bindContext(this, _insight, _playerNo, BANK_MSG_KIND_MENU);
                    _subWindow->append(menu.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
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
                            _st3 = BANK_MSG_BANK_EMPTY;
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
                    list->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(list.p);
                    list->_isAutoClose = 0;
                    list->_isEquipDisable = 1;
                    if (_st1 == BANK_STEP_WITHDRAW_DEVICES) list->_isBankFolder = 1;
                }
                switch (_st1) {
                case BANK_STEP_DEPOSIT_DEVICES:
                    runMessageScript("txt_shop.lua", BANK_MSG_DEPOSIT_DEVICE);
                    break;
                case BANK_STEP_WITHDRAW_DEVICES:
                    runMessageScript("txt_shop.lua", BANK_MSG_WITHDRAW_DEVICE);
                    break;
                }
                _nowProcKazu = CHILD_COUNT(this);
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
                    if (list->_st0 == SHOP_STATE_RUN && list->_st1 == DEVICE_LIST_STEP_PICKED) {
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
                                _st3 = BANK_MSG_BANK_FULL;
                                return;
                            }
                            if (device->_isEquip == 0) {
                                bank->append(device);
                                folder->removeByValue(device, 0);
                            }
                            setSubStep(list, DEVICE_LIST_REOPEN);
                            return;
                        case BANK_STEP_WITHDRAW_DEVICES:
                            device = (beNDMWItemBase *)bank->get(picked);
                            if (folder->getCount() >= DEVICE_FOLDER_CAPACITY) {
                                setSubStep(this, BANK_DEVICES_OPEN_NOTICE);
                                _st3 = BANK_MSG_DEVICE_FOLDER_FULL;
                                return;
                            }
                            folder->append(device);
                            bank->removeByValue(device, 0);
                            if (bank->getCount() <= 0) {
                                setSubStep(this, BANK_DEVICES_OPEN_NOTICE);
                                _st3 = BANK_MSG_BANK_EMPTY;
                                list->refreshText(1, 0);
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
                {
                    igSmartPointer<beNDMWShopSelect00> notice = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                    notice->bindContext(this, _insight, _playerNo, _st3);
                    _subWindow->append(notice.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case BANK_DEVICES_WAIT_NOTICE:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    beNDMWStatusCtrlD0 *list;
                    FIND_CHILD(list, this, AsDeviceList)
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
                {
                    igSmartPointer<beNDMWShopCtrlEditBit> editor = beNDMWShopCtrlEditBit::_instantiateRefFromPool(userPool(this));
                    editor->bindContext(this, _insight, _playerNo, _bankMenu);
                    _subWindow->append(editor.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    if (_retCode != SELECT_NONE) {
                        int amount;
                        beDataObjList *player;
                        int bits;
                        int bankBits;
                        REQUEST_PLAYER(this);
                        player = (beDataObjList *)_messenger->getObject(0);
                        amount = _retCode;
                        if (_bankMenu == BANK_MENU_DEPOSIT) {
                            bits = player->searchInt("BIT")->_data;
                            bankBits = player->searchInt("BANKBIT")->_data;
                            bits = bits - amount;
                            bankBits = bankBits + amount;
                            player->searchInt("BIT")->_data = bits;
                            player->searchInt("BANKBIT")->_data = bankBits;
                        } else {
                            bits = player->searchInt("BIT")->_data;
                            bankBits = player->searchInt("BANKBIT")->_data;
                            bits = bits + amount;
                            bankBits = bankBits - amount;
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
                {
                    igSmartPointer<beNDMWShopSelect00> notice = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                    notice->bindContext(this, _insight, _playerNo, _st3);
                    _subWindow->append(notice.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    setStep(this, BANK_STEP_MAIN_MENU);
                    return;
                }
                break;
            }
            break;
        }
        break;
    case SHOP_STATE_CLOSE:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        nextState(this);
        return;
    case SHOP_STATE_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}


/* beNDMWStatusCtrlD0::_st1 while its selection is paused on a decided row, and the substep that
 * reopens the selection. */
enum { DEVICE_LIST_DECIDED = 2, DEVICE_LIST_RESELECT = 1 };

/* beNDMWShopCtrl40::_st1 */
enum CnosStep { CNOS_SELECT_DEVICE, CNOS_CONVERT, CNOS_SHORT_OF_BITS, CNOS_CLOSE_LIST };

/* beNDMWShopCtrl40::_st2 in CNOS_SELECT_DEVICE. */
enum CnosSelectSubstep { SELECT_OPEN_LIST, SELECT_WAIT_DECISION };

/* beNDMWItemBase::_kindNo of a device. */
enum DeviceKind { DEVICE_WEAPON, DEVICE_BLUE_ARMOR, DEVICE_YELLOW_ARMOR };

#define CNOS_PRICE 300
#define RATE_TOTAL 10000U

void beNDMWShopCtrl40::update() {
    switch (_st0) {
    case SHOP_STATE_OPEN:
        queueText("STWINFONT29", "font100", " ", "LEFT");
        nextState(this);
    case SHOP_STATE_RUN:
        switch (_st1) {
        case CNOS_SELECT_DEVICE:
            switch (_st2) {
            case SELECT_OPEN_LIST:
                {
                    igSmartPointer<beNDMWStatusCtrlD0> list = beNDMWStatusCtrlD0::_instantiateRefFromPool(userPool(this));
                    list->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(list.p);
                    list->_isAutoClose = 0;
                    list->_isUnknownEnable = 1;
                }
                runMessageScript("txt_shop.lua", 0x5AA);
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
                return;
            case SELECT_WAIT_DECISION: {
                beNDMWStatusCtrlD0 *decidedList = findChild<beNDMWStatusCtrlD0>(*this);
                if (decidedList != 0) {
                    if (_retCode == -1) {
                        setStep(this, CNOS_CLOSE_LIST);
                        return;
                    }
                    if (decidedList->_st0 == SHOP_STATE_RUN && decidedList->_st1 == DEVICE_LIST_DECIDED) {
                        _selectCursor = _retCode;
                        if (getPlayer(this)->searchInt("BIT")->_data < CNOS_PRICE) {
                            setStep(this, CNOS_SHORT_OF_BITS);
                        } else {
                            setStep(this, CNOS_CONVERT);
                        }
                        switchCell(this, "STWINFONT29", "font100", "DISPOFF");
                        return;
                    }
                }
                break;
            }
            }
            break;
        case CNOS_CONVERT:
            switch (_st2) {
            case 0:
                {
                    igSmartPointer<beNDMWShopSelect00> message = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                    message->bindContext(this, _insight, _playerNo, 0x5AC);
                    _subWindow->append(message.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case 1:
                if (CHILD_COUNT(this) == _nowProcKazu) break;
                {
                    igSmartPointer<beNDMWShopSelect01> yesNo = beNDMWShopSelect01::_instantiateRefFromPool(userPool(this));
                    yesNo->bindContext(this, _insight, _playerNo, 0x5AD);
                    _subWindow->append(yesNo.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case 2: {
                if (CHILD_COUNT(this) == _nowProcKazu) break;
                if (_retCode == ANSWER_YES) {
                    int bandRow;
                    beDataBase *table;
                    unsigned int roll;
                    int band;
                    int rateSum;
                    int entryCount;
                    beDataObjList *player;
                    REQUEST_PLAYER(this)
                    player = (beDataObjList *)_messenger->getObject(0);
                    {
                        int bits = player->searchInt("BIT")->_data;
                        beDataObjInt *money = player->searchInt("BIT");
                        money->_data = bits - CNOS_PRICE;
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
                    if (device->_kindNo == DEVICE_WEAPON) {
                        tableName = "coweapon";
                    } else if (device->_kindNo == DEVICE_BLUE_ARMOR) {
                        tableName = "coarmor1";
                    } else if (device->_kindNo == DEVICE_YELLOW_ARMOR) {
                        tableName = "coarmor2";
                    }
                    _messenger->sendNamed("DATABASE", tableName.p, 0, "GETDATABASE");
                    table = (beDataBase *)_messenger->getObject(0);
                    /* Row band*100 holds the band's entry count; its entries follow it. */
                    bandRow = band * 100;
                    entryCount = table->getRecordInt(bandRow, "ID");
                    roll = ((beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()))->_system->_random.p->getNumber() % RATE_TOTAL;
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
                    setStep(this, CNOS_SELECT_DEVICE);
                    setSubStep(this, SELECT_WAIT_DECISION);
                    setSubStep(convertedList, DEVICE_LIST_RESELECT);
                    switchCell(this, "STWINFONT29", "font100", "DISPOFF");
                    return;
                }
                break;
            }
            }
            break;
        case CNOS_SHORT_OF_BITS:
            switch (_st2) {
            case 0:
                {
                    igSmartPointer<beNDMWShopSelect00> message = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                    message->bindContext(this, _insight, _playerNo, 0x5AB);
                    _subWindow->append(message.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    setStep(this, CNOS_CLOSE_LIST);
                    return;
                }
                break;
            }
            break;
        case CNOS_CLOSE_LIST: {
            beNDMWStatusCtrlD0 *closingList = findChild<beNDMWStatusCtrlD0>(*this);
            switch (_st2) {
            case 0:
                if (closingList != 0) {
                    setState(closingList, SHOP_STATE_CLOSE);
                }
                nextSubStep(this);
                return;
            case 1:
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
    case SHOP_STATE_CLOSE:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        nextState(this);
        return;
    case SHOP_STATE_WAIT_CLOSED:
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

#define DISK_ROWS 10
#define DISK_STACK_MAX 9

/* Appends field `key` of `database` record `record` to the selected message. */
static inline void AppendRecordString(beMessenger *messenger, int database, int record, const char *key)
{
    messenger->appendString(((beDataBase *)database)->getRecordString(record, key));
}

/* How many of a disk item the player holds. */
static inline int DiskCount(const beNDMWItemDisk *disk) { return disk->_kazu; }

void beNDMWShopCtrl50::update() {
    int totalPrice;
    int conItems;
    beDataObjList *player;

    switch (_st0) {
    case SHOP_STATE_OPEN:
        playQueuedModelClose();
        _modelCloseInfoNameList->removeAll();
        _modelCloseRamNoList->removeAll();
        _modelCloseSeqNameList->removeAll();
        clearQueuedText();
        nextState(this);
        setStep(this, DISK_MENU);
    case SHOP_STATE_RUN:
        switch (_st1) {
        case DISK_MENU:
            switch (_st2) {
            case 0:
                {
                    igSmartPointer<beNDMWShopSelect01> menu = beNDMWShopSelect01::_instantiateRefFromPool(userPool(this));
                    menu->bindContext(this, _insight, _playerNo, 0x60E);
                    _subWindow->append(menu.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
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
                presentModel("i_stcursorleft", 0, "SQ_HIDE", "SQ_CLOSE", igVec3f(-146.0f, 25.0f, 0.0f));
                presentModel("i_stcursorright", 0, "SQ_HIDE", "SQ_CLOSE", igVec3f(236.0f, 25.0f, 0.0f));
                _messenger->sendNamed("DATABASE", "conItem", 0, "GETDATABASE");
                conItems = (int)_messenger->getObject(0);
                _textCloseTypeList->append("STWINFONT13");
                _textCloseNameList->append(g_fontNames[0]);
                runMessageScript("txt_shop.lua", 0x5DD);
                int row = 0;
                const char **font = g_fontNames;
                do {
                    queueText("STWINFONT14", *font, ((beDataBase *)conItems)->getRecordString(row, "NAME"), "LEFT");
                    queueNumberText("STWINFONT17", *font, ((beDataBase *)conItems)->getRecordInt(row, "HANBAI"), "RIGHT");
                    row += 1;
                    font += 1;
                } while (row < DISK_ROWS);
                queueText("STWINFONT29", g_fontNames[0], " ", "LEFT");
                nextSubStep(this);
            }
            case LIST_SELECT:
                moveRowCursor(-1);
                _messenger->sendNamed("MODELCTRL", "j_shwin", 0, "SQ_CWINOPEN");
                {
                    igSmartPointer<beNDMWStatusSelectE1> select = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
                    select->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(select.p);
                    select->_offsetPos.set(-121.0f, 128.0f, 0.0f);
                    select->_startPoint = _cursor;
                    select->_selectMax = DISK_ROWS;
                    select->_textCloseTypeList->append("STWINFONT29");
                    select->_textCloseNameList->append("font100");
                    select->runMessageScript("txt_shop.lua", 0x611);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
                _retCode = _cursor;
            case LIST_DESCRIBE:
                if (_retCode != -1) {
                    _messenger->sendNamed("DATABASE", "conItem", 0, "GETDATABASE");
                    conItems = (int)_messenger->getObject(0);
                    _messenger->selectGroup("TEXTCTL");
                    _messenger->appendString("STWINFONT29");
                    _messenger->appendString(g_fontNames[0]);
                    AppendRecordString(_messenger, conItems, _retCode, "TXT");
                    _messenger->dispatchSelected("TEXTSET");
                    _messenger->selectGroup("TEXTCTL");
                    _messenger->appendString("STWINFONT29");
                    _messenger->appendString(g_fontNames[0]);
                    _messenger->appendString("DISPON");
                    _messenger->dispatchSelected("SWITCH");
                }
                nextSubStep(this);
                _st3 = _retCode;
            case LIST_WAIT:
                if (CHILD_COUNT(this) == _nowProcKazu) {
                    if (_retCode != -1) {
                        if (_retCode != _st3) {
                            setSubStep(this, LIST_DESCRIBE);
                            return;
                        }
                    }
                } else {
                    if (_retCode != -1) {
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
                                slot += 1;
                            } while (slot < heldDisks->getCount());
                        }
                        if (heldCount == DISK_STACK_MAX) {
                            setStep(this, DISK_NOTICE);
                            _st3 = 0x623;
                            return;
                        }
                        setStep(this, DISK_QUANTITY);
                        _diskCnt = heldCount;
                        return;
                    }
                    setState(this, SHOP_STATE_OPEN);
                    return;
                }
                break;
            }
            break;
        case DISK_QUANTITY:
            switch (_st2) {
            case 0:
                _messenger->sendNamed("MODELCTRL", "j_shwin", 0, "SQ_DWINOPEN");
                {
                    igSmartPointer<beNDMWShopSelect52> quantity = beNDMWShopSelect52::_instantiateRefFromPool(userPool(this));
                    quantity->bindContext(this, _insight, _playerNo, DISK_STACK_MAX - _diskCnt);
                    _subWindow->append(quantity.p);
                    quantity->_offsetPos.set(52.0f, -69.0f, 0.0f);
                    quantity->_textCloseTypeList->append("STWINFONT29");
                    quantity->_textCloseNameList->append("font100");
                    runMessageScript("txt_shop.lua", 0x624);
                    runMessageScript("txt_shop.lua", 0x5DE);
                    _retCode = (DISK_STACK_MAX - 1) - _diskCnt;
                    showQuantity();
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case 1:
                if (CHILD_COUNT(this) == _nowProcKazu) {
                    if (_retCode != -1) {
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
                        _st3 = (DISK_STACK_MAX - _diskCnt) - _retCode;
                        return;
                    case -1:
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
                _tanka = ((beDataBase *)(_messenger->getObject(0)))->getRecordInt(_conItemNo, "HANBAI");
                _kazu = _st3;
                int cost = _tanka * _kazu;
                if (cost <= getPlayer(this)->searchInt("BIT")->_data) {
                    nextSubStep(this);
                    return;
                }
                setStep(this, DISK_NOTICE);
                _st3 = 0x622;
                return;
            }
            case PURCHASE_ANNOUNCE:
                {
                    igSmartPointer<beNDMWShopSelect00> message = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                    message->bindContext(this, _insight, _playerNo, 0x613);
                    _subWindow->append(message.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case PURCHASE_CONFIRM:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    {
                        igSmartPointer<beNDMWShopSelect01> yesNo = beNDMWShopSelect01::_instantiateRefFromPool(userPool(this));
                        yesNo->bindContext(this, _insight, _playerNo, 0x614);
                        _subWindow->append(yesNo.p);
                    }
                    _nowProcKazu = CHILD_COUNT(this);
                    nextSubStep(this);
                    return;
                }
                break;
            case PURCHASE_APPLY:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    hideQuantity();
                    switch (_retCode) {
                    case ANSWER_YES: {
                        totalPrice = _tanka * _kazu;
                        REQUEST_PLAYER(this)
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
                                ownedSlot += 1;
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
            case 0:
                {
                    igSmartPointer<beNDMWShopSelect00> message = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                    message->bindContext(this, _insight, _playerNo, _st3);
                    _subWindow->append(message.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    hideQuantity();
                    setStep(this, DISK_LIST);
                    return;
                }
                break;
            }
            break;
        case DISK_SELL:
            switch (_st2) {
            case 0:
                {
                    igSmartPointer<beNDMWShopCtrlSell> sell = beNDMWShopCtrlSell::_instantiateRefFromPool(userPool(this));
                    sell->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(sell.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    setStep(this, DISK_MENU);
                    return;
                }
                break;
            }
            break;
        }
        break;
    case SHOP_STATE_CLOSE:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        nextState(this);
        return;
    case SHOP_STATE_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* Shows the chosen quantity (font010) and its total price (font021) in the quantity window. */
void beNDMWShopCtrl50::showQuantity() {
    char text[16];

    _messenger->sendNamed("DATABASE", "conItem", 0, "GETDATABASE");
    beDataBase *conItems = (beDataBase *)_messenger->getObject(0);
    int quantity = (DISK_STACK_MAX - _diskCnt) - _retCode;
    int unitPrice = conItems->getRecordInt(_conItemNo, "HANBAI");
    sprintf(text, "%d", quantity);
    _messenger->selectGroup("TEXTCTL");
    _messenger->appendString("STWINFONT32");
    _messenger->appendString("font010");
    _messenger->appendString(text);
    _messenger->dispatchSelected("TEXTSET");
    sprintf(text, "%d", quantity * unitPrice);
    _messenger->selectGroup("TEXTCTL");
    _messenger->appendString("STWINFONT32");
    _messenger->appendString("font021");
    _messenger->appendString(text);
    _messenger->dispatchSelected("TEXTSET");
}

/* Hides the quantity window's labels: the caption (font020), the quantity and the total price. */
void beNDMWShopCtrl50::hideQuantity() {
    switchCell(this, "STWINFONT32", "font020", "DISPOFF");
    switchCell(this, "STWINFONT32", "font010", "DISPOFF");
    switchCell(this, "STWINFONT32", "font021", "DISPOFF");
}

/* Moves the disk list's row cursor model to `row` (generating it on first use), or closes it
 * for a negative row. */
void beNDMWShopCtrl50::moveRowCursor(int row) {
    if (row > -1) {
        RowCursorSequences rowSequences = g_diskListCursorSequences;
        _messenger->sendNamed("MODELCTRL", "i_stcursor04", 0, "ISRUN");
        if (_messenger->getBool(0)) {
            _messenger->sendNamed("MODELCTRL", "i_stcursor04", 0, rowSequences.row[row]);
            return;
        }
        _messenger->selectReceivers("MODELCTRL", "i_stcursor04", 0);
        _messenger->appendString(rowSequences.row[row]);
        _messenger->appendVec3(igVec3f(-121.0f, 128.0f, 0));
        _messenger->dispatchSelected("GENERATE");
        return;
    }
    _messenger->sendNamed("MODELCTRL", "i_stcursor04", 0, "ISRUN");
    if (_messenger->getBool(0)) {
        _messenger->sendNamed("MODELCTRL", "i_stcursor04", 0, "SQ_CLOSE");
    }
}

/* _retCode of a child window closed with cancel. */
enum { RET_CANCEL = -1 };

enum SubWndMode { SUBWND_MODE_JUNK = 9, SUBWND_MODE_CARD = 10 };

enum JunkStep { JUNK_STEP_MENU, JUNK_STEP_DONATE, JUNK_STEP_BUY, JUNK_STEP_FAREWELL };
enum JunkMenuChoice { JUNK_CHOICE_DONATE, JUNK_CHOICE_BUY, JUNK_CHOICE_LEAVE, JUNK_MENU_CHOICES };
/* Index of the lifetime junk donation total in the GAMERAM common COUNTER list. */
enum { COUNTER_JUNK_GIFT = 1 };
/* Donating stops once the lifetime total reaches the last reward threshold. */
enum { JUNK_GIFT_MAX = 3956000 };
/* beNDMWShopCtrlEditBit entry code: 0 deposit and 1 withdraw at the bank, 2 donate here. */
enum { EDITBIT_MODE_DONATE = 2 };

void beNDMWShopJunk::update() {
    switch (_st0) {
    case SHOP_STATE_OPEN:
        _messenger->selectGroup("SUBWND");
        _messenger->appendInt(SUBWND_MODE_JUNK);
        _messenger->dispatchSelected("GETSHOPDATA");
        if (_messenger->getObjectCount() > 0) {
            _junkItemList = (beNDMWItemBaseList *)_messenger->getObject(0);
            _totalGift = _messenger->getInt(1);
        }
        nextState(this);
        setStep(this, JUNK_STEP_MENU);
    case SHOP_STATE_RUN:
        switch (_st1) {
        case JUNK_STEP_MENU:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect01> menu = beNDMWShopSelect01::_instantiateRefFromPool(userPool(this));
                    menu->bindContext(this, _insight, _playerNo, 0x79e);
                    _subWindow->append(menu.p);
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
                        _messenger->appendString("STWINFONT29");
                        _messenger->appendString(g_fontNames[i]);
                        if (enabled->get(i)) {
                            _messenger->dispatchSelected("DEFAULTCOLOR");
                        } else {
                            _messenger->dispatchSelected("CANCELCOLOR");
                        }
                    }
                    beNDMWShopSelect01 *window = menu.p;
                    window->setDecideList(enabled);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    {
                        for (int i = 0; i < JUNK_MENU_CHOICES; i++) {
                            _messenger->selectGroup("TEXTCTL");
                            _messenger->appendString("STWINFONT29");
                            _messenger->appendString(g_fontNames[i]);
                            _messenger->dispatchSelected("DEFAULTCOLOR");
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
                {
                    igSmartPointer<beNDMWShopCtrlEditBit> amount = beNDMWShopCtrlEditBit::_instantiateRefFromPool(userPool(this));
                    amount->bindContext(this, _insight, _playerNo, EDITBIT_MODE_DONATE);
                    _subWindow->append(amount.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    if (_retCode != RET_CANCEL) {
                        _messenger->sendGroup("GAMERAM", "GETCOMMON");
                        igIntList *counters = (igIntList *)((beDataObjList *)_messenger->getObject(0))->searchIntList("COUNTER")->_data;
                        {
                            int count = counters->getCount();
                            int *giftTotal = &counters->get(COUNTER_JUNK_GIFT);
                            int newTotal = *giftTotal + (int)_retCode;
                            if (count != 0 && count > COUNTER_JUNK_GIFT) *giftTotal = newTotal;
                        }
                        _messenger->selectGroup("GAMERAM");
                        _messenger->appendInt(_playerNo);
                        _messenger->dispatchSelected("GETPLAYER");
                        {
                            beDataObjList *player = (beDataObjList *)_messenger->getObject(0);
                            int bitsLeft = player->searchInt("BIT")->_data - _retCode;
                            player->searchInt("BIT")->_data = bitsLeft;
                        }
                        _messenger->selectGroup("SUBWND");
                        _messenger->appendInt(_playerNo);
                        _messenger->dispatchSelected("UPDATE");
                        setStep(this, JUNK_STEP_MENU);
                        {
                            int thresholds[] = { 1000, 6000, 26000, 86000, 206000, 456000, 956000, 1956000, 3956000, -1 };
                            int *threshold = thresholds;
                            if (*threshold != -1) {
                                do {
                                    if (_totalGift < *threshold && counters->get(COUNTER_JUNK_GIFT) >= *threshold) {
                                        ((beLua *)_insight->getManagerByType(beLua::getClassMeta()))->runNamedChunk("junkexit.lua", "stagML13/lua");
                                        setStep(this, JUNK_STEP_FAREWELL);
                                        return;
                                    }
                                    threshold++;
                                } while (*threshold != -1);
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
                {
                    igSmartPointer<beNDMWShopCtrlSales> sales = beNDMWShopCtrlSales::_instantiateRefFromPool(userPool(this));
                    sales->bindContext(this, _insight, _playerNo, SUBWND_MODE_JUNK);
                    _subWindow->append(sales.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    setStep(this, JUNK_STEP_MENU);
                    return;
                }
                break;
            }
            break;
        case JUNK_STEP_FAREWELL:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect00> message = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                    message->bindContext(this, _insight, _playerNo, 0x7b2);
                    _subWindow->append(message.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    nextState(this);
                    return;
                }
                break;
            }
            break;
        }
        break;
    case SHOP_STATE_CLOSE:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        nextState(this);
        return;
    case SHOP_STATE_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

enum CardSetupStep { CARD_SETUP_PRESENT, CARD_SETUP_TITLES };
enum CardStep { CARD_STEP_WAIT_OPEN, CARD_STEP_MENU, CARD_STEP_PICK_PLAYER, CARD_STEP_PLAYER_MENU };
enum CardMenuChoice { CARD_CHOICE_ENTER, CARD_CHOICE_LEAVE };

void beNDMWShopCtrlA0::update() {

    switch (_st0) {
    case SHOP_STATE_OPEN:
        switch (_st1) {
        case CARD_SETUP_PRESENT:
            presentModelAtOrigin("j_shback", 0, "SQ_OPENCARD", "SQ_CLOSE");
            presentModelAtOrigin("i_bgclear", 0, "SQ_OPEN", "SQ_CLOSE");
            nextStep(this);
            return;
        case CARD_SETUP_TITLES:
            _messenger->selectReceivers("MODELCTRL", "j_shback", 0);
            _messenger->appendString("SQ_OPENCARD");
            _messenger->dispatchSelected("ISSEQNAME");
            if (_messenger->getBool(0) != 1) {
                {
                    igSmartPointer<beNDMWShopTitle03> shopTitle(beNDMWShopTitle03::_instantiateRefFromPool(userPool(this)));
                    shopTitle->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(shopTitle.p);
                }
                {
                    igSmartPointer<beNDMWStatusTitle03> account(beNDMWStatusTitle03::_instantiateRefFromPool(userPool(this)));
                    account->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(account.p);
                    _account = account;
                    _account->setCancelPromptEnabled(0);
                }
                {
                    igSmartPointer<beNDMWShopTitle01> serviceTitle(beNDMWShopTitle01::_instantiateRefFromPool(userPool(this)));
                    serviceTitle->bindContext(this, _insight, _playerNo, _entCode);
                    _subWindow->append(serviceTitle.p);
                }
                for (int i = 0; i < MAX_PLAYERS; i++) {
                    _messenger->selectGroup("GAMERAM");
                    _messenger->appendInt(i);
                    _messenger->dispatchSelected("GETPLAYER");
                    if (((beDataObjList *)_messenger->getObject(0))->searchBool("ISUSE")->_data != 0) {
                        _playerNoList->append(i);
                    }
                }
                {
                    igSmartPointer<beNDMWStatusTitle01> playerTitle(beNDMWStatusTitle01::_instantiateRefFromPool(userPool(this)));
                    playerTitle->bindContext(this, _insight, _playerNo, 1);
                    _subWindow->append(playerTitle.p);
                }
                nextState(this);
                return;
            }
            break;
        }
        break;
    case SHOP_STATE_RUN:
        switch (_st1) {
        case CARD_STEP_WAIT_OPEN:
            _messenger->selectReceivers("MODELCTRL", "i_messwn", 0);
            _messenger->appendString("SQ_OPEN");
            _messenger->dispatchSelected("ISSEQNAME");
            if ((_messenger->getBool(0) != 1) && (_entCode == SUBWND_MODE_CARD)) {
                setStep(this, CARD_STEP_MENU);
                return;
            }
            break;
        case CARD_STEP_MENU:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect02> menu(beNDMWShopSelect02::_instantiateRefFromPool(userPool(this)));
                    menu->bindContext(this, _insight, _playerNo, 0x7D3);
                    _subWindow->append(menu.p);
                    _account->setCancelPromptEnabled(0);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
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
                    picker->bindContext(this, _insight, _playerNo, -1);
                    _subWindow->append(picker.p);
                    {
                        for (int j = 0; j < _playerNoList->getCount(); j++) {
                            picker->_playerNoList->append(_playerNoList->get(j));
                        }
                    }
                }
                _account->setCancelPromptEnabled(1);
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    switch (_retCode) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                        {
                            beNDMWStatusTitle01 *playerTitle;
                            FIND_CHILD(playerTitle, this, AsPlayerTitle)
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
                        _nowProcKazu = CHILD_COUNT(this);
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
            if (CHILD_COUNT(this) != _nowProcKazu) {
                setStep(this, CARD_STEP_PICK_PLAYER);
                return;
            }
            break;
        }
        break;
    case SHOP_STATE_CLOSE:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        nextState(this);
        _account = 0;
        return;
    case SHOP_STATE_WAIT_CLOSED:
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

void beNDMWShopCtrlA1::update() {
    switch (_st0) {
    case SHOP_STATE_OPEN:
        setState(this, CurrentState(this) + 1);
        setStep(this, CARD_PLAYER_STEP_MENU);
        return;
    case SHOP_STATE_RUN:
        switch (_st1) {
        case CARD_PLAYER_STEP_MENU:
            switch (_st2) {
            case CHILD_OPEN:
                _messenger->selectReceivers("MODELCTRL", "j_shbase", _playerNo);
                _messenger->appendString("SQ_OPEN");
                _messenger->dispatchSelected("ISSEQNAME");
                if (_messenger->getBool(0) == 1) {
                    return;
                }
                {
                    igSmartPointer<beNDMWShopSelect02> menu = beNDMWShopSelect02::_instantiateRefFromPool(userPool(this));
                    menu->bindContext(this, _insight, _playerNo, 0x7D5);
                    _subWindow->append(menu.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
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
                    opener->bindContext(this, _insight, _playerNo, boosters);
                    _subWindow->append(opener.p);
                } else {
                    igSmartPointer<beNDMWShopSelect03> message = beNDMWShopSelect03::_instantiateRefFromPool(userPool(this));
                    message->bindContext(this, _insight, _playerNo, 0x7D7);
                    _subWindow->append(message.p);
                    _messenger->selectGroup("SOUND");
                    _messenger->appendString("CURSOR_NG");
                    _messenger->dispatchSelected("PLAY");
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            }
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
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
                _messenger->selectGroup("TEXTCTL");
                _messenger->appendString("STWINFONT34");
                _messenger->appendString(g_fontNames[2]);
                _messenger->appendString("DISPOFF");
                _messenger->dispatchSelected("SWITCH");
                {
                    igSmartPointer<beNDMWShopSelectA0> pager = beNDMWShopSelectA0::_instantiateRefFromPool(userPool(this));
                    pager->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(pager.p);
                }
                showFirstAlbumPage();
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
                return;
            case ALBUM_SHOW_PAGE_COUNT:
                _messenger->selectReceivers("MODELCTRL", "j_shcardwin", 0);
                _messenger->appendString("SQ_OPEN");
                _messenger->dispatchSelected("ISSEQNAME");
                if (_messenger->getBool(0) == 1) {
                    return;
                }
                _messenger->selectGroup("TEXTCTL");
                _messenger->appendString("STWINFONT33");
                _messenger->appendString("font000");
                _messenger->appendString("1");
                _messenger->dispatchSelected("TEXTSET");
                _messenger->selectGroup("TEXTCTL");
                _messenger->appendString("STWINFONT33");
                _messenger->appendString("font001");
                _messenger->appendString("9");
                _messenger->dispatchSelected("TEXTSET");
                nextSubStep(this);
            case ALBUM_BROWSE:
                /* While the page selector is open its _retCode is the selected page; _st3 holds the page shown. */
                if (CHILD_COUNT(this) == _nowProcKazu) {
                    if (_retCode != RET_CANCEL && _st3 != _retCode) {
                        showAlbumPage();
                        _st3 = _retCode;
                        return;
                    }
                } else {
                    closeAlbumPage();
                    runMessageScript("txt_status.lua", 0);
                    _messenger->selectGroup("TEXTCTL");
                    _messenger->appendString("STWINFONT34");
                    _messenger->appendString(g_fontNames[2]);
                    _messenger->appendString("DISPON");
                    _messenger->dispatchSelected("SWITCH");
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
    case SHOP_STATE_CLOSE:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        nextState(this);
        return;
    case SHOP_STATE_WAIT_CLOSED:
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
        if (*(owned->_data + slot) != 0) {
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
    _messenger->selectGroup("TEXTCTL");
    _messenger->appendString("STWINFONT33");
    _messenger->appendString("font000");
    _messenger->appendString(pageText);
    _messenger->dispatchSelected("TEXTSET");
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
            } else if (*(owned->_data + cardNo) != 0) {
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


#define PLAY_CURSOR_NG(window) { \
    (window)->_messenger->selectGroup("SOUND"); \
    (window)->_messenger->appendString("CURSOR_NG"); \
    (window)->_messenger->dispatchSelected("PLAY"); }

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
    EVOLVE_PAGE_ROWS = 8,
    EVOLVE_MAX_PAGES = 2,
    EVOLVE_EMPTY_SELECT_MAX = 2,
    EVOLVE_STAT_ROWS = 16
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

/* The two text-element names of one stat row: its label and its value. */
struct StatRowNames {
    const char *label;
    const char *value;
};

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
    case SHOP_STATE_OPEN:
        setState(this, CurrentState(this) + 1);
        setStep(this, BOOSTER_STEP_OFFER);
        return;
    case SHOP_STATE_RUN:
        switch (_st1) {
        case BOOSTER_STEP_OFFER:
            switch (_st2) {
            case OFFER_SHOW_PACKS:
                /* The entry code is the number of packs the player holds. */
                switch ((unsigned)_entCode) {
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
                {
                    igSmartPointer<beNDMWShopSelect03> description = beNDMWShopSelect03::_instantiateRefFromPool(userPool(this));
                    description->bindContext(this, _insight, _playerNo, 0x7DD);
                    _subWindow->append(description.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case OFFER_WAIT_DESCRIPTION:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    nextSubStep(this);
                }
                break;
            case OFFER_ASK:
                {
                    igSmartPointer<beNDMWShopSelect02> question = beNDMWShopSelect02::_instantiateRefFromPool(userPool(this));
                    question->bindContext(this, _insight, _playerNo, 0x7D8);
                    _subWindow->append(question.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case OFFER_WAIT_ANSWER:
                if (CHILD_COUNT(this) != _nowProcKazu) {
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
                    result->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(result.p);
                    SEND_PLAYER_MESSAGE(this, "GAMERAM", "GETPLAYER");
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
                            result.get()->queueText("TALKFONT01", cardTextNames.text[i], cards->getRecordString(cardNo, "NAME"), "LEFT");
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
                                _messenger->appendString("TALKFONT01");
                                _messenger->appendString(cardTextNames.text[i]);
                                _messenger->appendVec3(igVec3f(red, green, blue));
                                _messenger->dispatchSelected("COLOR");
                            }
                        }
                    }
                    switch (bestRarity) {
                    case CARD_RARITY_SUPER_RARE: result->_entCode = 0x7DA; break;
                    case CARD_RARITY_RARE: result->_entCode = 0x7DB; break;
                    default: result->_entCode = 0x7DC; break;
                    }
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case OPEN_WAIT_RESULT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    BoosterCardTexts cardTextNamesToReset = g_boosterCardNameTextsReset;
                    for (int k = 0; k < BOOSTER_PACK_CARDS; k++) {
                        _messenger->selectGroup("TEXTCTL");
                        _messenger->appendString("TALKFONT01");
                        _messenger->appendString(cardTextNamesToReset.text[k]);
                        _messenger->dispatchSelected("DEFAULTCOLOR");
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
    case SHOP_STATE_CLOSE:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        nextState(this);
        return;
    case SHOP_STATE_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* The Digivolution menu of the Digilabo: lists the evolutions the player's Digimon can take, eight
 * to a page with the selected one's stats and explanation, and evolves after two confirmations. */
void beNDMWShopCtrlEvolve::update() {
    int count;

    switch (_st0) {
    case SHOP_STATE_OPEN:
        switch (_st1) {
        case EVOLVE_OPEN_MESSAGE_WINDOW:
            presentModelAtOrigin("i_messwn", 0, "SQ_STOPEN", "SQ_STCLOSE");
            nextStep(this);
        case EVOLVE_SET_UP_LIST:
            _messenger->selectReceivers("MODELCTRL", "i_messwn", 0);
            _messenger->appendString("SQ_STOPEN");
            _messenger->dispatchSelected("ISSEQNAME");
            if (_messenger->getBool(0) != 1) {
                _shinkaCtrl->setup(_insight, _playerNo);
                if (EvolutionList(this)->getCount() > EVOLVE_PAGE_ROWS) {
                    _maxPage = EVOLVE_MAX_PAGES;
                } else {
                    _maxPage = 1;
                }
                _nowPage = 0;
                _cursor = 0;
                if (_maxPage > 1) {
                    presentModelAtOrigin("j_shwin", 0, "SQ_SINKAONOPEN", "SQ_CLOSE");
                    presentPageArrows(igVec3f(-308.0f, 25.0f, 0.0f), igVec3f(-51.0f, 25.0f, 0.0f));
                    queueText("STWINFONT31", g_fontNames[0], " ", "RIGHT");
                    queueText("STWINFONT31", g_fontNames[1], " ", "RIGHT");
                } else {
                    presentModelAtOrigin("j_shwin", 0, "SQ_SINKAOFFOPEN", "SQ_CLOSE");
                }
                _textCloseTypeList->append("STWINFONT29");
                _textCloseNameList->append("font100");
                runMessageScript("txt_shop.lua", 0x4E6);
                _textCloseTypeList->append("STWINFONT37");
                _textCloseNameList->append(g_fontNames[0]);
                _textCloseTypeList->append("STWINFONT37");
                _textCloseNameList->append(g_fontNames[1]);
                runMessageScript("txt_shop.lua", 0x4C2);
                {
                    int row;
                    for (int row = 0; row < EVOLVE_PAGE_ROWS; row++) {
                        queueText("STWINFONT20", g_fontNames[row], " ", "LEFT");
                        queueText("STWINFONT43", g_fontNames[row], " ", "LEFT");
                        queueText("STWINFONT21", g_fontNames[row], " ", "RIGHT");
                    }
                }
                {
                    int stat;
                    const StatRowNames *statRow;
                    for (stat = 0, statRow = (const StatRowNames *)g_evolveStatRowTexts; stat < EVOLVE_STAT_ROWS; stat++, statRow++) {
                        queueText("STWINFONT22", statRow->label, " ", "LEFT");
                        queueText("STWINFONT22", statRow->value, " ", "RIGHT");
                    }
                }
                runMessageScript("txt_shop.lua", 0x4B2);
                queueText("STWINFONT29", g_fontNames[0], " ", "LEFT");
                nextState(this);
                setStep(this, EVOLVE_STEP_OPEN_LIST);
                return;
            }
            break;
        }
        break;
    case SHOP_STATE_RUN:
        switch (_st1) {
        case EVOLVE_STEP_OPEN_LIST:
            {
                igSmartPointer<beNDMWStatusSelectE1> selector = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
                selector->bindContext(this, _insight, _playerNo, 0);
                _subWindow->append(selector.p);
                {
                    float *offset = selector->_offsetPos.vec;
                    offset[0] = -283.0f;
                    offset[1] = 92.0f;
                    offset[2] = 0.0f;
                    selector->_startPoint = _cursor;
                    count = EvolutionList(this)->getCount();
                    if (count == 0) {
                        selector->_selectMax = EVOLVE_EMPTY_SELECT_MAX;
                    } else {
                        switch (_nowPage) {
                        case 0:
                            if (count > EVOLVE_PAGE_ROWS) {
                                selector->_selectMax = EVOLVE_PAGE_ROWS;
                            } else {
                                selector->_selectMax = count;
                            }
                            break;
                        case 1:
                            selector->_selectMax = count - EVOLVE_PAGE_ROWS;
                            break;
                        }
                    }
                }
            }
            _nowProcKazu = CHILD_COUNT(this);
            nextStep(this);
            _retCode = _cursor;
            refreshText(1, 0);
        case EVOLVE_STEP_SHOW_SELECTION:
            if (_retCode != -1) {
                refreshText(0, 1);
            }
            nextStep(this);
            _st3 = _retCode;
        case EVOLVE_STEP_SELECT:
            if (CHILD_COUNT(this) == _nowProcKazu) {
                if (_retCode != -1) {
                    if (_st3 != _retCode) {
                        setStep(this, EVOLVE_STEP_SHOW_SELECTION);
                        return;
                    }
                    {
                        beNDMWWindowSelect *selector;
                        FIND_CHILD(selector, this, AsPageSelector)
                        if (selector->canRequestFO2TOP()) {
                            bool pageTurned = false;
                            if (prevPage()) {
                                pageTurned = true;
                            } else if (nextPage()) {
                                pageTurned = true;
                            }
                            if (pageTurned) {
                                setState(selector, SELECT_STATE_RELOAD_TO_TOP);
                                count = EvolutionList(this)->getCount();
                                if (count == 0) {
                                    selector->_selectMax = EVOLVE_EMPTY_SELECT_MAX;
                                } else {
                                    switch (_nowPage) {
                                    case 0:
                                        if (count > EVOLVE_PAGE_ROWS) {
                                            selector->_selectMax = EVOLVE_PAGE_ROWS;
                                        } else {
                                            selector->_selectMax = count;
                                        }
                                        break;
                                    case 1:
                                        selector->_selectMax = count - EVOLVE_PAGE_ROWS;
                                        break;
                                    }
                                }
                                setStep(this, EVOLVE_STEP_SHOW_SELECTION);
                                _retCode = 0;
                                refreshText(1, 0);
                                return;
                            }
                        }
                    }
                }
            } else {
                switch (_retCode) {
                case -1:
                    _mother->_retCode = -1;
                    nextState(this);
                    return;
                default: {
                    _cursor = _retCode;
                    beNDMWShinkaObject *evolution = (beNDMWShinkaObject *)EvolutionList(this)->get(_cursor + _nowPage * EVOLVE_PAGE_ROWS);
                    int currentSpecies = getPlayer(this)->searchInt("DIGIMONNO")->_data;
                    _messenger->selectGroup("GAMERAM");
                    _messenger->appendInt(_playerNo);
                    _messenger->appendInt(evolution->_id);
                    _messenger->dispatchSelected("WEAPONEQUIPCHECK");
                    if (currentSpecies == evolution->_id) {
                        setStep(this, EVOLVE_STEP_REFUSE);
                        _st2 = REFUSE_CURRENT_SPECIES;
                        _st3 = REFUSE_SHOW_MESSAGE;
                        PLAY_CURSOR_NG(this);
                        return;
                    }
                    if (_messenger->getBool(0) == 0) {
                        setStep(this, EVOLVE_STEP_REFUSE);
                        _st2 = REFUSE_EQUIPMENT;
                        _st3 = REFUSE_SHOW_MESSAGE;
                        PLAY_CURSOR_NG(this);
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
                {
                    igSmartPointer<beNDMWShopSelect01> question = beNDMWShopSelect01::_instantiateRefFromPool(userPool(this));
                    question->bindContext(this, _insight, _playerNo, 0x4E7);
                    _subWindow->append(question.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case CONFIRM_WAIT_ANSWER:
                if (CHILD_COUNT(this) != _nowProcKazu) {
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
                {
                    igSmartPointer<beNDMWShopSelect00> notice = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                    notice->bindContext(this, _insight, _playerNo, 0x4E9);
                    _subWindow->append(notice.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case CONFIRM_WAIT_NOTICE:
                if (CHILD_COUNT(this) == _nowProcKazu) break;
                nextSubStep(this);
            case CONFIRM_ASK_AGAIN:
                {
                    igSmartPointer<beNDMWShopSelect01> question = beNDMWShopSelect01::_instantiateRefFromPool(userPool(this));
                    question->bindContext(this, _insight, _playerNo, 0x4EA);
                    _subWindow->append(question.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case CONFIRM_WAIT_SECOND_ANSWER:
                if (CHILD_COUNT(this) != _nowProcKazu) {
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
                    message->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(message.p);
                    message->_textCloseTypeList->append("STWINFONT29");
                    message->_textCloseNameList->append("font100");
                    runMessageScript("txt_shop.lua", 0x4EC);
                }
                beNDMWShinkaObjectList *evolutions = EvolutionList(this);
                int index = _cursor + _nowPage * EVOLVE_PAGE_ROWS;
                evolutionCount = evolutions->_count;
                if (evolutionCount > 0 && index < evolutionCount) {
                    beNDMWShinkaObject *chosen = evolutions->get(index);
                    _messenger->sendNamed("DATABASE", "shinka", 0, "GETDATABASE");
                    const char *explanation = ((beDataBase *)(_messenger->getObject(0)))->getRecordString(chosen->_id, "EXPLANATION");
                    TEXT_CONTROL(this, "STWINFONT29", g_fontNames[0], explanation, "TEXTSET");
                    TEXT_CONTROL(this, "STWINFONT29", g_fontNames[0], "DISPON", "SWITCH");
                    applyEvolution();
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            }
            case CONFIRM_WAIT_EVOLVED:
                if (CHILD_COUNT(this) != _nowProcKazu) {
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
                    message->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(message.p);
                    message->_textCloseTypeList->append("STWINFONT29");
                    message->_textCloseNameList->append("font000");
                    if (_st2 == REFUSE_CURRENT_SPECIES) {
                        message->runMessageScript("txt_shop.lua", 0x7E4);
                    } else {
                        message->runMessageScript("txt_shop.lua", 0x7E5);
                    }
                }
                _nowProcKazu = CHILD_COUNT(this);
                _st3++;
            case REFUSE_WAIT_MESSAGE:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    setStep(this, EVOLVE_STEP_OPEN_LIST);
                    return;
                }
                break;
            }
            break;
        }
        break;
    case SHOP_STATE_CLOSE:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        nextState(this);
        return;
    case SHOP_STATE_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* Rewrites the Digivolution window texts: with `refreshList`, the eight rows of the current page
 * (name, "Lv" and level, hidden past the end of the list) and the page counter; with
 * `refreshSelection`, the stats and explanation of the evolution under the cursor. */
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
        for (row = 0, rowName = g_fontNames; row < EVOLVE_PAGE_ROWS; row++, rowName++) {
            int index = row + _nowPage * EVOLVE_PAGE_ROWS;
            if (evolutions->getCount() - 1 < index) {
                TEXT_CONTROL(this, "STWINFONT20", *rowName, "DISPOFF", "SWITCH");
                TEXT_CONTROL(this, "STWINFONT43", *rowName, "DISPOFF", "SWITCH");
                TEXT_CONTROL(this, "STWINFONT21", *rowName, "DISPOFF", "SWITCH");
            } else {
                beNDMWShinkaObject *evolution = evolutions->get(index);
                name = evolution->_name.p;
                TEXT_CONTROL(this, "STWINFONT20", *rowName, name, "TEXTSET");
                TEXT_CONTROL(this, "STWINFONT20", *rowName, "DISPON", "SWITCH");
                TEXT_CONTROL(this, "STWINFONT43", *rowName, "Lv", "TEXTSET");
                TEXT_CONTROL(this, "STWINFONT43", *rowName, "DISPON", "SWITCH");
                sprintf(levelText, "%d", evolutions->get(index)->_level);
                TEXT_CONTROL(this, "STWINFONT21", *rowName, levelText, "TEXTSET");
                TEXT_CONTROL(this, "STWINFONT21", *rowName, "DISPON", "SWITCH");
            }
        }
        if (_maxPage > 1) {
            pageText[1] = 0;
            pageText[0] = '1' + _nowPage;
            TEXT_CONTROL(this, "STWINFONT31", g_fontNames[0], pageText, "TEXTSET");
            pageText[0] = '0' + _maxPage;
            TEXT_CONTROL(this, "STWINFONT31", g_fontNames[1], pageText, "TEXTSET");
        }
    }
    beNDMWShinkaObject *selection;
    if (refreshDescription != 0) {
        int cursor = _retCode;
        if (cursor != -1) {
            beNDMWShinkaObjectList *selectionList = EvolutionList(this);
            int pageStart = _nowPage * EVOLVE_PAGE_ROWS;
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
                for (stat = 0, statValue = stats, statRow = (const StatRowNames *)g_evolveStatRowTexts; stat < EVOLVE_STAT_ROWS; stat++, statValue++, statRow++) {
                    sprintf(statText, "%d", *statValue);
                    TEXT_CONTROL(this, "STWINFONT22", statRow->value, statText, "TEXTSET");
                }
                _messenger->sendNamed("DATABASE", "shinka", 0, "GETDATABASE");
                const char *explanation = ((beDataBase *)(_messenger->getObject(0)))->getRecordString(selection->_id, "EXPLANATION");
                TEXT_CONTROL(this, "STWINFONT29", g_fontNames[0], explanation, "TEXTSET");
                TEXT_CONTROL(this, "STWINFONT29", g_fontNames[0], "DISPON", "SWITCH");
            }
        }
    }
}

/* Evolves the player's Digimon into the evolution under the cursor: keeps the current stats as the
 * base, switches the model to the evolution's MODEL_NAME, re-equips the strongest weapons, empties
 * the four item slot lists and refreshes the status windows. */
void beNDMWShopCtrlEvolve::applyEvolution() {

    beDataObjList *player = getPlayer(this);
    beNDMWShinkaObject *evolution = EvolutionList(this)->get(_cursor + _nowPage * EVOLVE_PAGE_ROWS);
    _messenger->sendNamed("DATABASE", "shinka", 0, "GETDATABASE");
    int shinkaDataBase = (int)_messenger->getObject(0);
    SEND_PLAYER_MESSAGE(this, "GAMERAM", "CURRENT2BASE");
    _messenger->selectGroup("GAMERAM");
    _messenger->appendInt(_playerNo);
    AppendRecordString(_messenger, shinkaDataBase, evolution->_id, "MODEL_NAME");
    _messenger->dispatchSelected("BASE2CURRENT");
    _messenger->selectReceivers("GAMERAM", 0, 0);
    _messenger->appendInt(_playerNo);
    _messenger->dispatchSelected("RECALCPLAYER");
    SEND_PLAYER_MESSAGE(this, "GAMERAM", "GETPLAYER");
    SEND_PLAYER_MESSAGE(this, "GAMERAM", "WEAPONEQUIPSTRONG");
    clearItemSlots(player->searchObjectList("MAINSLOT")->_data);
    clearItemSlots(player->searchObjectList("SUBSLOT")->_data);
    clearItemSlots(player->searchObjectList("POWERPOCKET")->_data);
    clearItemSlots(player->searchObjectList("MAINPOCKET")->_data);
    _messenger->selectReceivers("GAMERAM", 0, 0);
    _messenger->appendInt(_playerNo);
    _messenger->dispatchSelected("RECALCPLAYER");
    SEND_PLAYER_MESSAGE(this, "SUBWND", "UPDATE");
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


/* Creates a child window of `Type` for this window's player and adds it to the sub-windows. */
#define OPEN_CHILD(Type, entCode) { \
    igSmartPointer<Type> child = Type::_instantiateRefFromPool(userPool(this)); \
    child->bindContext(this, _insight, _playerNo, entCode); \
    _subWindow->append(child.p); }
/* Remembers the child count and moves on to the phase that waits for the child to close. */
#define AWAIT_CHILD(window) { (window)->_nowProcKazu = CHILD_COUNT(window); nextSubStep(window); }
#define CHILD_CLOSED(window) (CHILD_COUNT(window) != (window)->_nowProcKazu)

enum DigilaboStep { LABO_MENU, LABO_EVOLVE, LABO_EQUIP, LABO_OFFER_EQUIP, LABO_SWITCH_PLAYER = 5, LABO_LEAVE };
enum DigilaboChoice { LABO_CHOICE_EVOLVE, LABO_CHOICE_EQUIP, LABO_CHOICE_SWITCH_PLAYER, LABO_CHOICE_LEAVE };
enum { EVOLVE_DONE = 1, EQUIP_CHANGED = 100 };

enum { NO_WEAPON = -1 };

/* Queues a text that the window switches off when it closes. */
#define QUEUE_TEXT_CLOSE(window, type, name) \
    (window)->_textCloseTypeList->append((const char *)(type)); \
    (window)->_textCloseNameList->append((const char *)(name));

enum EditBitMode { EDITBIT_DEPOSIT, EDITBIT_WITHDRAW, EDITBIT_JUNK };
enum EditBitPhase {
    EDITBIT_OPEN_INPUT, EDITBIT_SHOW_AMOUNTS, EDITBIT_EDIT, EDITBIT_OPEN_CONFIRM, EDITBIT_AWAIT_CONFIRM,
    EDITBIT_OPEN_JUNK_NOTICE, EDITBIT_AWAIT_JUNK_NOTICE
};
enum { BIT_DIGITS = 7, MAX_BANK_BIT = 9999999, MAX_JUNK_BIT = 999999999 };
enum { STICK_UP = 0x1, STICK_DOWN = 0x4, PAD_UP = 0x10, PAD_DOWN = 0x40 };

/* The window's phase read afresh, as CurrentState does for _st0. */
static inline int CurrentPhase(const beNDMWShopCtrlEditBit *self) { return self->_st2; }

void beNDMWShopCtrlDigilabo::update() {

    switch (_st0) {
    default:
        return;
    case SHOP_STATE_OPEN:
        _isDigimonChange = 0;
        _isWeaponChange = 0;
        snapshotParty();
        OPEN_CHILD(beNDMWShopTitle00, 0)
        OPEN_CHILD(beNDMWStatusTitle03, 0)
        OPEN_CHILD(beNDMWShopTitle01, _entCode)
        nextState(this);
    case SHOP_STATE_RUN:
        switch (_st1) {
        case LABO_MENU:
            switch (_st2) {
            case 0:
                presentMessageWindow();
                showPlayerTitle(_playerNo, 0);
                nextSubStep(this);
                return;
            case 1:
                _messenger->selectReceivers("MODELCTRL", "i_messwn", 0);
                _messenger->appendString("SQ_OPEN");
                _messenger->dispatchSelected("ISSEQNAME");
                if (_messenger->getBool(0) != 1) {
                    OPEN_CHILD(beNDMWShopSelect02, _playerNoList->getCount())
                    AWAIT_CHILD(this)
                }
                break;
            case 2:
                if (CHILD_CLOSED(this)) {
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
            case 0:
                OPEN_CHILD(beNDMWShopCtrlEvolve, 0)
                AWAIT_CHILD(this)
            case 1:
                if (CHILD_CLOSED(this)) {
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
            case 0: {
                beNDMWStatusTitle01 *title = findChild<beNDMWStatusTitle01>(*this);
                if (title != 0) {
                    title->_playerNo = _playerNo;
                    title->showStatusLayout();
                }
                nextSubStep(this);
                return;
            }
            case 1:
                {
                    igSmartPointer<beNDMWStatusCtrlEquip> equip = beNDMWStatusCtrlEquip::_instantiateRefFromPool(userPool(this));
                    equip->bindContext(this, _insight, _playerNo, 1);
                    _subWindow->append(equip.p);
                    equip->presentModelAtOrigin("i_messwn", 0, "SQ_STOPEN", "SQ_STCLOSE");
                }
                AWAIT_CHILD(this)
            case 2:
                if (CHILD_CLOSED(this)) {
                    switch (_retCode) {
                    case EQUIP_CHANGED:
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
            case 0:
                _messenger->selectReceivers("MODELCTRL", "i_messwn", 0);
                _messenger->appendString("SQ_OPEN");
                _messenger->dispatchSelected("ISSEQNAME");
                if (_messenger->getBool(0) == 1) break;
                OPEN_CHILD(beNDMWShopSelect03, 0x4ED)
                AWAIT_CHILD(this)
            case 1:
                if (!CHILD_CLOSED(this)) break;
                OPEN_CHILD(beNDMWShopSelect02, 0x4EE)
                AWAIT_CHILD(this)
            case 2:
                if (!CHILD_CLOSED(this)) break;
                switch (_retCode) {
                case 0:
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
            case 0:
                if (1 < _playerNoList->getCount()) {
                    OPEN_CHILD(beNDMWShopSelect03, 0x4E2)
                    AWAIT_CHILD(this)
                    return;
                }
                setStep(this, LABO_MENU);
                return;
            case 1:
                if (!CHILD_CLOSED(this)) break;
                {
                    igSmartPointer<beNDMWShopSelect02> chooser = beNDMWShopSelect02::_instantiateRefFromPool(userPool(this));
                    chooser->bindContext(this, _insight, _playerNo, -1);
                    _subWindow->append(chooser.p);
                    for (int j = 0; j < _playerNoList->getCount(); j++) {
                        int *playerNo = &_playerNoList->get(j);
                        igIntList *choices = chooser->_playerNoList;
                        int index = choices->_count;
                        if (index < choices->_capacity) {
                            choices->_count = choices->getCount() + 1;
                        } else {
                            choices->resizeAndSetCount(index + 1, 4);
                        }
                        ((int *)choices->_data)[index] = *playerNo;
                    }
                }                AWAIT_CHILD(this)
            case 2:
                if (CHILD_CLOSED(this)) {
                    switch (_retCode) {
                    default:
                        _playerNo = _playerNoList->get(_retCode);
                        setStep(this, LABO_MENU);
                        return;
                    case -1:
                        setStep(this, LABO_MENU);
                        return;
                    }
                }
                break;
            }
            break;
        case LABO_LEAVE:
            switch (_st2) {
            case 0: {
                if (hasPartyChanged()) {
                    setSubStep(this, 2);
                    return;
                }
                OPEN_CHILD(beNDMWShopSelect03, 0x4FB)
                AWAIT_CHILD(this)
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
            case 1:
                if (CHILD_CLOSED(this)) {
                    nextState(this);
                }
                break;
            case 2:
                OPEN_CHILD(beNDMWShopSelect03, 0x4F3)
                AWAIT_CHILD(this)
            case 3:
                if (!CHILD_CLOSED(this)) break;
                OPEN_CHILD(beNDMWShopSelect02, 0x4F4)
                AWAIT_CHILD(this)
            case 4:
                if (CHILD_CLOSED(this)) {
                    switch (_retCode) {
                    case 0:
                        nextSubStep(this);
                        ((beSystem *)_insight->getManagerByType(beSystem::getClassMeta()))->_isSResetEnable = 0;
                        break;
                    default:
                        setStep(this, LABO_SWITCH_PLAYER);
                        break;
                    }
                }
                break;
            case 5:
                recalcPlayers();
                _isDemoRun = 1;
                nextState(this);
                break;
            }
            break;
        }
        break;
    case SHOP_STATE_CLOSE:
        _messenger->sendNamed("MODELCTRL", "i_bgclear", 0, "OFFREEZE");
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        nextState(this);
        if (_isDemoRun != 0) {
            ((beLua *)_insight->getManagerByType(beLua::getClassMeta()))->runNamedChunk("demo_digilab.lua", "stagML12/lua");
            return;
        }
        break;
    case SHOP_STATE_WAIT_CLOSED:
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
    int playerNo = 0;
    do {
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(playerNo);
        _messenger->dispatchSelected("GETPLAYER");
        beDataObjList *player = (beDataObjList *)_messenger->getObject(0);
        if (player->searchBool("ISUSE")->_data != 0) {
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
        playerNo += 1;
    } while (playerNo < MAX_PLAYERS);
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

    if (_isDigimonChange != 0 || _isWeaponChange != 0) {
        for (int p = 0; p < _playerNoList->getCount(); p++) {
            int playerNo = _playerNoList->get(p);
            _messenger->selectGroup("GAMERAM");
            _messenger->appendInt(playerNo);
            _messenger->dispatchSelected("GETPLAYER");
            beDataObjList *player = (beDataObjList *)_messenger->getObject(0);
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
    case SHOP_STATE_OPEN:
        switch (_entCode) {
        case EDITBIT_DEPOSIT:
            presentModelAtOrigin("j_shwin", 0, "SQ_BITPUTINOPEN", "SQ_CLOSE");
            QUEUE_TEXT_CLOSE(this, "STWINFONT36", "font000")
            QUEUE_TEXT_CLOSE(this, "STWINFONT36", "font001")
            runMessageScript("txt_shop.lua", 0x515);
            QUEUE_TEXT_CLOSE(this, "STWINFONT29", "font100")
            runMessageScript("txt_shop.lua", 0x550);
            break;
        case EDITBIT_WITHDRAW:
            presentModelAtOrigin("j_shwin", 0, "SQ_BITDRAWOUTOPEN", "SQ_CLOSE");
            QUEUE_TEXT_CLOSE(this, "STWINFONT36", "font000")
            QUEUE_TEXT_CLOSE(this, "STWINFONT36", "font001")
            QUEUE_TEXT_CLOSE(this, "STWINFONT36", "font002")
            runMessageScript("txt_shop.lua", 0x55F);
            QUEUE_TEXT_CLOSE(this, "STWINFONT29", "font100")
            runMessageScript("txt_shop.lua", 0x557);
            break;
        case EDITBIT_JUNK:
            presentModelAtOrigin("j_shwin", 0, "SQ_JUNKOPEN", "SQ_CLOSE");
            QUEUE_TEXT_CLOSE(this, "STWINFONT36", "font000")
            runMessageScript("txt_shop.lua", 0x562);
            break;
        }
        nextState(this);
    case SHOP_STATE_RUN:
        switch (_st2) {
        case EDITBIT_OPEN_INPUT:
            OPEN_CHILD(beNDMWShopSelect34, _entCode)
            AWAIT_CHILD(this)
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
                room = MAX_BANK_BIT - banked;
                carried = carried < room ? carried : room;
                _editMax = carried;
                input->showValueDigits(_entCode, banked);
                break;
            case EDITBIT_WITHDRAW:
                input->showPaddedDigits(_editBit, 1, "font01%d");
                room = MAX_BANK_BIT - carried;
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
            if (CHILD_COUNT(this) == _nowProcKazu) {
                int column = _retCode;
                if (column != -1) {
                    if (_st3 == column) {
                        _messenger->sendNamed("SELECTCTRL", "i_stcursor03", _playerNo, "ISSELECTNOW");
                        if (_messenger->getBool(0) != 0) {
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
                                    _messenger->selectGroup("SOUND");
                                    _messenger->appendString("CURSOR_MOVE");
                                    _messenger->dispatchSelected("PLAY");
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
                if (_retCode == -1 || _editBit <= 0) {
                    _mother->_retCode = -1;
                    nextState(this);
                    return;
                } else {
                    _mother->_retCode = _editBit;
                    nextSubStep(this);
                    _messenger->selectGroup("TEXTCTL");
                    _messenger->appendString("STWINFONT29");
                    _messenger->appendString("font100");
                    _messenger->appendString("DISPOFF");
                    _messenger->dispatchSelected("SWITCH");
                    return;
                }
            }
            break;
        case EDITBIT_OPEN_CONFIRM:
            {
                igSmartPointer<beNDMWShopSelect00> confirm = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                confirm->bindContext(this, _insight, _playerNo, 0);
                _subWindow->append(confirm.p);
                switch (_entCode) {
                case EDITBIT_DEPOSIT:
                    confirm->_entCode = 0x552;
                    break;
                case EDITBIT_WITHDRAW:
                    confirm->_entCode = 0x559;
                    break;
                case EDITBIT_JUNK:
                    confirm->_entCode = 0x7A9;
                    break;
                }
            }
            AWAIT_CHILD(this)
            return;
        case EDITBIT_AWAIT_CONFIRM:
            if (CHILD_CLOSED(this)) {
                if (_entCode == EDITBIT_JUNK) {
                    setSubStep(this, CurrentPhase(this) + 1);
                    return;
                }
                nextState(this);
                return;
            }
            break;
        case EDITBIT_OPEN_JUNK_NOTICE:
            OPEN_CHILD(beNDMWShopSelect01, 0x7AA)
            AWAIT_CHILD(this)
            return;
        case EDITBIT_AWAIT_JUNK_NOTICE:
            if (CHILD_CLOSED(this)) {
                if (_retCode != 0) {
                    _mother->_retCode = -1;
                }
                nextState(this);
                return;
            }
            break;
        }
        break;
    case SHOP_STATE_CLOSE:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        i = 0;
        nextState(this);
        do {
            sprintf(slotName, "font%03d", i);
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("STWINFONT25");
            _messenger->appendString(slotName);
            _messenger->appendString("DISPOFF");
            _messenger->dispatchSelected("SWITCH");
            sprintf(slotName, "font01%d", i);
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("STWINFONT25");
            _messenger->appendString(slotName);
            _messenger->appendString("DISPOFF");
            _messenger->dispatchSelected("SWITCH");
            sprintf(slotName, "font02%d", i);
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("STWINFONT25");
            _messenger->appendString(slotName);
            _messenger->appendString("DISPOFF");
            _messenger->dispatchSelected("SWITCH");
            i += 1;
        } while (i < BIT_DIGITS);
        return;
    case SHOP_STATE_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* The rows a sell list shows per page. */
enum { SELL_PAGE_ROWS = 12 };
/* Money is capped at this amount. */
enum { MONEY_MAX = 9999999 };

/* beNDMWShopCtrlSell's steps (_st1) while running. */
enum SellStep { SELL_STEP_CHOOSE = 0, SELL_STEP_DEVICES = 1, SELL_STEP_DISKS = 2, SELL_STEP_NOTHING = 3 };
/* beNDMWShopCtrlSell's _st3 in SELL_STEP_CHOOSE: which choice to grey out. */
enum SellChoiceLimit { SELL_CHOICE_ALL = 0, SELL_CHOICE_NO_DEVICES = 1, SELL_CHOICE_NO_DISKS = 2 };

/* beNDMWShopCtrlDeviceSell's steps (_st1) while running. */
enum DeviceSellStep { DEVICESELL_STEP_LIST = 4, DEVICESELL_STEP_CONFIRM = 5 };


void beNDMWShopCtrlSell::update() {

    switch (CurrentState(this)) {
    case SHOP_STATE_OPEN: {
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
            if (hasDevice == 0) {
                _st3 = SELL_CHOICE_NO_DEVICES;
            } else if (hasDisk == 0) {
                _st3 = SELL_CHOICE_NO_DISKS;
            }
        } else {
            setStep(this, SELL_STEP_NOTHING);
        }
    }
    case SHOP_STATE_RUN:
        switch (_st1) {
        case SELL_STEP_CHOOSE:
            switch (_st2) {
            case 0: {
                {
                igSmartPointer<beNDMWShopSelectB0> choice = beNDMWShopSelectB0::_instantiateRefFromPool(userPool(this));
                choice->bindContext(this, _insight, _playerNo, 0);
                _subWindow->append(choice.p);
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
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            }
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    _messenger->selectGroup("TEXTCTL");
                    _messenger->appendString("STWINFONT29");
                    _messenger->appendString(g_fontNames[0]);
                    _messenger->dispatchSelected("DEFAULTCOLOR");
                    _messenger->selectGroup("TEXTCTL");
                    _messenger->appendString("STWINFONT29");
                    _messenger->appendString(g_fontNames[1]);
                    _messenger->dispatchSelected("DEFAULTCOLOR");
                    switch (_retCode) {
                    case 0:
                        setStep(this, SELL_STEP_DEVICES);
                        return;
                    case 1:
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
            case 0:
                if (_st1 == SELL_STEP_DEVICES) {
                    igSmartPointer<beNDMWShopCtrlDeviceSell> list = beNDMWShopCtrlDeviceSell::_instantiateRefFromPool(userPool(this));
                    list->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(list.p);
                } else {
                    igSmartPointer<beNDMWShopCtrlDiskSell> list = beNDMWShopCtrlDiskSell::_instantiateRefFromPool(userPool(this));
                    list->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(list.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    setState(this, SHOP_STATE_OPEN);
                    return;
                }
                break;
            }
            break;
        case SELL_STEP_NOTHING:
            switch (_st2) {
            case 0: {
                {
                igSmartPointer<beNDMWShopSelect00> notice = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                notice->bindContext(this, _insight, _playerNo, 0x628);
                _subWindow->append(notice.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            }
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    nextState(this);
                    _mother->_retCode = -1;
                    return;
                }
                break;
            }
            break;
        }
        break;
    case SHOP_STATE_CLOSE:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        nextState(this);
        return;
    case SHOP_STATE_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

void beNDMWShopCtrlSell::moveRowCursor(int row) {
    if (row > -1) {
        RowCursorSequences rowSequences = g_sellCursorOpenSequences;
        _messenger->sendNamed("MODELCTRL", "i_stcursor04", 0, "ISRUN");
        if (_messenger->getBool(0)) {
            _messenger->sendNamed("MODELCTRL", "i_stcursor04", 0, rowSequences.row[row]);
            return;
        }
        _messenger->selectReceivers("MODELCTRL", "i_stcursor04", 0);
        _messenger->appendString(rowSequences.row[row]);
        _messenger->appendVec3(igVec3f(-121.0f, 128.0f, 0));
        _messenger->dispatchSelected("GENERATE");
        return;
    }
    _messenger->sendNamed("MODELCTRL", "i_stcursor04", 0, "ISRUN");
    if (_messenger->getBool(0)) {
        _messenger->sendNamed("MODELCTRL", "i_stcursor04", 0, "SQ_CLOSE");
    }
}

void beNDMWShopCtrlDeviceSell::update() {
    switch (_st0) {
    case SHOP_STATE_OPEN: {
        presentModelAtOrigin("j_shwin", 0, "SQ_AWINOPEN", "SQ_CLOSE");
        updatePageCount();
        presentPageArrows(igVec3f(-146.0f, 25.0f, 0.0f), igVec3f(236.0f, 25.0f, 0.0f));
        _textCloseTypeList->append("STWINFONT29");
        _textCloseNameList->append("font100");
        runMessageScript("txt_shop.lua", 0x676);
        _textCloseTypeList->append("STWINFONT13");
        _textCloseNameList->append(g_fontNames[0]);
        runMessageScript("txt_shop.lua", 0x3E8);
        int row = 0;
        {
            const char **rowFont = g_fontNames;
            do {
                queueText("STWINFONT14", *rowFont, " ", "LEFT");
                queueText("STWINFONT17", *rowFont, " ", "RIGHT");
                row++;
                rowFont++;
            } while (row < SELL_PAGE_ROWS);
        }
        queueText("STWINFONT30", g_fontNames[0], " ", "RIGHT");
        queueText("STWINFONT30", g_fontNames[1], " ", "RIGHT");
        _cursor = 0;
        _nowPage = 0;
        nextState(this);
        setStep(this, DEVICESELL_STEP_LIST);
    }
    case SHOP_STATE_RUN:
        switch (_st1) {
        case DEVICESELL_STEP_LIST:
            switch (_st2) {
            case 0: {
                {
                    igSmartPointer<beNDMWStatusSelectE1> selectWin = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
                    _retCode = _cursor;
                    selectWin->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(selectWin.p);
                    {
                        beNDMWStatusSelectE1 *select = selectWin.p;
                        select->_offsetPos[0] = -121.0f;
                        select->_offsetPos[1] = 128.0f;
                        select->_offsetPos[2] = 0.0f;
                    }
                    selectWin->_startPoint = _cursor;
                    selectWin->queueText("STWINFONT29", g_fontNames[0], " ", "LEFT");
                    selectWin.p->_selectMax = updatePageCount();
                    selectWin->setDecideList(_decideList);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            }
            case 1:
                refreshText(1, 1);
                nextSubStep(this);
                return;
            case 2: {
                igObjectList *subWindows = _subWindow;
                if (subWindows->_count == _nowProcKazu) {
                    int selected = _retCode;
                    if (selected != -1) {
                        if (selected != _st3) {
                            refreshText(0, 1);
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
                                    setState(selectWin, 4);
                                    selectWin->_selectMax = updatePageCount();
                                    selectWin->setDecideList(_decideList);
                                    setSubStep(this, 1);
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
                    case -1:
                        _mother->_retCode = -1;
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
            case 0: {
                {
                    igSmartPointer<beNDMWShopSelect00> priceWin = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                    priceWin->bindContext(this, _insight, _playerNo, 0x619);
                    _subWindow->append(priceWin.p);
                }
            }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    {
                        igSmartPointer<beNDMWShopSelect01> yesNoWin = beNDMWShopSelect01::_instantiateRefFromPool(userPool(this));
                        yesNoWin->bindContext(this, _insight, _playerNo, 0x61A);
                        _subWindow->append(yesNoWin.p);
                    }
                    _nowProcKazu = CHILD_COUNT(this);
                    nextSubStep(this);
                    return;
                }
                break;
            case 2:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    int answer = _retCode;
                    switch (answer) {
                    case 0: {
                        beDataObjList *player;
                        igObjectList *devices;
                        int index;
                        int money;
                        _messenger->selectGroup("GAMERAM");
                        _messenger->appendInt(_playerNo);
                        _messenger->dispatchSelected("GETPLAYER");
                        player = (beDataObjList *)_messenger->getObject(0);
                        devices = player->searchObjectList("DEVICEFOLDER")->_data.p;
                        index = _cursor + _nowPage * SELL_PAGE_ROWS;
                        if (index < devices->getCount()) {
                            beNDMWStatus *status = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
                            beNDMWItemBase *device = (beNDMWItemBase *)devices->get(index);
                            int price = ((beNDMWItemRevisionPocketBase *)device)->getPrice(status, "KAITORI");
                            money = player->searchInt("BIT")->_data;
                            money = money + price;
                            if (money > MONEY_MAX) money = MONEY_MAX;
                            player->searchInt("BIT")->_data = money;
                            devices->removeByValue(device, 0);
                            _messenger->selectGroup("SUBWND");
                            _messenger->appendInt(_playerNo);
                            _messenger->dispatchSelected("UPDATE");
                            int remaining = devices->getCount();
                            if (remaining <= 0) {
                                nextState(this);
                            } else {
                                if (index >= remaining) {
                                    if (_cursor == 0) {
                                        if (_nowPage > 0) _nowPage = _nowPage - 1;
                                    } else {
                                        _cursor = _cursor - 1;
                                    }
                                }
                                if (_nowPage == 0)
                                    _messenger->sendNamed("MODELCTRL", "i_stcursorleft", 0, "SQ_HIDE");
                                if (devices->getCount() <= (_nowPage + 1) * SELL_PAGE_ROWS)
                                    _messenger->sendNamed("MODELCTRL", "i_stcursorright", 0, "SQ_HIDE");
                            }
                        } else {
                            nextState(this);
                        }
                        break;
                    }
                    case 1:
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
    case SHOP_STATE_CLOSE:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        nextState(this);
        resetRowColors();
        return;
    case SHOP_STATE_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* Shows the page's device names, buy-back prices and page numbers (drawRows) and the selected device's description (drawDescription). */
void beNDMWShopCtrlDeviceSell::refreshText(int refreshRows, bool refreshDescription) {
    igObjectList *devices = getPlayer(this)->searchObjectList("DEVICEFOLDER")->_data;
    igSmartPointer<igStringObj> text(((beSystem *)_insight->getManagerByType(beSystem::getClassMeta()))->_globalStrObj);
    char pageText[2];
    char pocketText[2];
    char chipPocketText[2];
    char priceText[16];
    if (refreshRows != 0) {
        int row = 0;
        do {
            int index = row + _nowPage * SELL_PAGE_ROWS;
            const char *visibility;
            if (index < devices->getCount()) {
                beNDMWStatus *status = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
                beNDMWItemBase *device = (beNDMWItemBase *)devices->get(index);
                const char *deviceName = device->getRecordString(status, "NAME");
                text->set(deviceName);
                if (device->_isEquip != 0) { igStringObj *name = text.p; name->prepend("\x81\xba"); }
                else { igStringObj *name = text.p; name->prepend("\x8aq"); }
                _messenger->selectGroup("TEXTCTL");
                _messenger->appendString("STWINFONT14");
                _messenger->appendString(g_fontNames[row]);
                {
                    beMessenger *messenger = _messenger;
                    messenger->appendString(text->getBuffer());
                }
                _messenger->dispatchSelected("TEXTSET");
                sprintf(priceText, "%d", ((beNDMWItemRevisionPocketBase *)device)->getPrice(status, "KAITORI"));
                _messenger->selectGroup("TEXTCTL");
                _messenger->appendString("STWINFONT17");
                _messenger->appendString(g_fontNames[row]);
                _messenger->appendString(priceText);
                _messenger->dispatchSelected("TEXTSET");
                igVec3f revisionColor;
                beNDMWItemBase::getRevisionColor(&revisionColor, device);
                _messenger->selectGroup("TEXTCTL");
                _messenger->appendString("STWINFONT14");
                _messenger->appendString(g_fontNames[row]);
                igVec3f colorArgument(revisionColor);
                _messenger->appendVec3(colorArgument);
                _messenger->dispatchSelected("COLOR");
                if (*(_decideList->_data + row) != 0) {
                    _messenger->selectGroup("TEXTCTL");
                    _messenger->appendString("STWINFONT17");
                    _messenger->appendString(g_fontNames[row]);
                    _messenger->dispatchSelected("DEFAULTCOLOR");
                } else {
                    _messenger->selectGroup("TEXTCTL");
                    _messenger->appendString("STWINFONT17");
                    _messenger->appendString(g_fontNames[row]);
                    _messenger->dispatchSelected("CANCELCOLOR");
                }
                visibility = "DISPON";
            } else {
                visibility = "DISPOFF";
            }
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("STWINFONT14");
            _messenger->appendString(g_fontNames[row]);
            _messenger->appendString(visibility);
            _messenger->dispatchSelected("SWITCH");
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("STWINFONT17");
            _messenger->appendString(g_fontNames[row]);
            _messenger->appendString(visibility);
            _messenger->dispatchSelected("SWITCH");
            row++;
        } while (row < SELL_PAGE_ROWS);
        pageText[1] = 0;
        pageText[0] = _nowPage + '1';
        _messenger->selectGroup("TEXTCTL");
        _messenger->appendString("STWINFONT30");
        _messenger->appendString(g_fontNames[0]);
        _messenger->appendString(pageText);
        _messenger->dispatchSelected("TEXTSET");
        pageText[0] = _maxPage + '0';
        _messenger->selectGroup("TEXTCTL");
        _messenger->appendString("STWINFONT30");
        _messenger->appendString(g_fontNames[1]);
        _messenger->appendString(pageText);
        _messenger->dispatchSelected("TEXTSET");
    }
    if (refreshDescription) {
        int selected = _retCode;
        int pageStart = _nowPage * SELL_PAGE_ROWS;
        int index = pageStart + selected;
        const char *visibility;
        if (index < devices->getCount()) {
            const char *description;
            beNDMWStatus *status = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
            beNDMWItemBase *device = (beNDMWItemBase *)devices->get(index);
            description = device->getRecordString(status, "TXT");
            int kind = device->_kindNo;
            if (kind == 0) {
                if (device->_recNo != 0x114) {
                    pocketText[1] = 0;
                    pocketText[0] = ((beNDMWItemRevisionPocketBase *)device)->_pocket + '0';
                    text->set(description);
                    text->append(pocketText);
                    description = (char *)text->getBuffer();
                }
            } else if (kind == 1 && device->_recNo != 0x1f) {
                chipPocketText[1] = 0;
                chipPocketText[0] = ((beNDMWItemRevisionPocketBase *)device)->_pocket + '0';
                text->set(description);
                text->append(chipPocketText);
                description = (char *)text->getBuffer();
            }
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("STWINFONT29");
            _messenger->appendString(g_fontNames[0]);
            _messenger->appendString(description);
            _messenger->dispatchSelected("TEXTSET");
            visibility = "DISPON";
        } else {
            visibility = "DISPOFF";
        }
        _messenger->selectGroup("TEXTCTL");
        _messenger->appendString("STWINFONT29");
        _messenger->appendString(g_fontNames[0]);
        _messenger->appendString(visibility);
        _messenger->dispatchSelected("SWITCH");
    }
}

int beNDMWShopCtrlDeviceSell::updatePageCount() {
    igObjectList *devices; int count; int pages; int remaining; int rows; int row; int index; beNDMWStatus *status;
    beNDMWItemBase *device; bool sellable; int slot; igBoolList *decide;
    devices = getPlayer(this)->searchObjectList("DEVICEFOLDER")->_data;
    count = devices->getCount();
    if (count % SELL_PAGE_ROWS != 0) pages = count / SELL_PAGE_ROWS + 1; else pages = count / SELL_PAGE_ROWS;
    _maxPage = pages;
    remaining = count - _nowPage * SELL_PAGE_ROWS;
    rows = (remaining >= SELL_PAGE_ROWS) ? SELL_PAGE_ROWS : remaining % SELL_PAGE_ROWS;
    row = 0;
    _decideList->_count = 0;
    do {
        index = row + _nowPage * SELL_PAGE_ROWS;
        if (index < count) {
            status = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
            device = (beNDMWItemBase *)devices->get(index);
            sellable = true;
            if (device->_isEquip != 0) sellable = false;
            else if (((beNDMWItemRevisionPocketBase *)device)->getPrice((beNDMWStatus *)status, "KAITORI") <= 0) sellable = false;
            decide = _decideList;
            slot = decide->_count;
            if (slot < decide->_capacity) decide->_count = slot + 1; else decide->resizeAndSetCount(slot + 1, 1);
            ((unsigned char *)decide->_data)[slot] = sellable;
        }
        row++;
    } while (row < SELL_PAGE_ROWS);
    return rows;
}

void beNDMWShopCtrlDeviceSell::resetRowColors() {
    int row;
    const char **rowFont = g_fontNames;
    for (row = 0; row < SELL_PAGE_ROWS; row++) {
        _messenger->selectGroup("TEXTCTL");
        _messenger->appendString("STWINFONT14");
        _messenger->appendString(*rowFont);
        _messenger->dispatchSelected("DEFAULTCOLOR");
        _messenger->selectGroup("TEXTCTL");
        _messenger->appendString("STWINFONT17");
        _messenger->appendString(*rowFont);
        _messenger->dispatchSelected("DEFAULTCOLOR");
        rowFont++;
    }
}


enum { MAX_BITS = 9999999 };

enum DiskSellStep { DISKSELL_PICK_DISK = 6, DISKSELL_PICK_QUANTITY, DISKSELL_CONFIRM };

void beNDMWShopCtrlDiskSell::update() {

    switch (_st0) {
    default:
        return;
    case SHOP_STATE_OPEN: {
        presentModelAtOrigin("j_shwin", 0, "SQ_WAIT", "SQ_CLOSE");
        presentModel("i_stcursorleft", 0, "SQ_HIDE", "SQ_CLOSE", igVec3f(-146.0f, 25.0f, 0.0f));
        presentModel("i_stcursorright", 0, "SQ_HIDE", "SQ_CLOSE", igVec3f(236.0f, 25.0f, 0.0f));
        _textCloseTypeList->append("STWINFONT29");
        _textCloseNameList->append("font100");
        _textCloseTypeList->append("STWINFONT13");
        _textCloseNameList->append(g_fontNames[0]);
        runMessageScript("txt_shop.lua", 1001);
        igObjectList *disks = getPlayer(this)->searchObjectList("DISKFOLDER")->_data;
        for (int i = 0; i < disks->getCount(); i++) {
            queueText("STWINFONT14", g_fontNames[i], " ", "LEFT");
            queueText("STWINFONT15", g_fontNames[i], " ", "CENTER");
            queueText("STWINFONT17", g_fontNames[i], " ", "RIGHT");
        }
        _cursor = 0;
        nextState(this);
        setStep(this, DISKSELL_PICK_DISK);
    }
    case SHOP_STATE_RUN:
        switch (_st1) {
        case DISKSELL_PICK_DISK:
            switch (_st2) {
            case 0: {
                _messenger->sendNamed("MODELCTRL", "j_shwin", 0, "SQ_EWINOPEN");
                ((beNDMWShopCtrlSell *)_mother.p)->moveRowCursor(-1);
                {
                igSmartPointer<beNDMWStatusSelectE1> selector = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
                _retCode = _cursor;
                selector->bindContext(this, _insight, _playerNo, 0);
                _subWindow->append(selector.p);
                {
                    beNDMWStatusSelectE1 *window = selector.p;
                    window->_offsetPos[0] = -121.0f;
                    window->_offsetPos[1] = 128.0f;
                    window->_offsetPos[2] = 0.0f;
                }
                selector->_startPoint = _cursor;
                selector->queueText("STWINFONT29", g_fontNames[0], " ", "LEFT");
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
                runMessageScript("txt_shop.lua", 1654);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            }
            case 1:
                refreshText(1, 1);
                nextSubStep(this);
                return;
            case 2:
                if (CHILD_COUNT(this) == _nowProcKazu) {
                    if (_retCode != -1) {
                        if (_st3 != _retCode) {
                            refreshText(0, 1);
                            _st3 = _retCode;
                            return;
                        }
                    }
                } else {
                    if (_retCode != -1) {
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
                    _mother->_retCode = -1;
                    nextState(this);
                    return;
                }
                break;
            }
            break;
        case DISKSELL_PICK_QUANTITY:
            switch (_st2) {
            case 0: {
                _messenger->sendNamed("MODELCTRL", "j_shwin", 0, "SQ_BWINOPEN");
                {
                igSmartPointer<beNDMWShopSelect52> quantity = beNDMWShopSelect52::_instantiateRefFromPool(userPool(this));
                quantity->bindContext(this, _insight, _playerNo, _maxSell);
                _subWindow->append(quantity.p);
                {
                    beNDMWShopSelect52 *window = quantity.p;
                    window->_offsetPos[0] = 52.0f;
                    window->_offsetPos[1] = -104.0f;
                    window->_offsetPos[2] = 0.0f;
                }
                quantity->_textCloseTypeList->append("STWINFONT29");
                quantity->_textCloseNameList->append("font100");
                runMessageScript("txt_shop.lua", 1572);
                runMessageScript("txt_shop.lua", 1505);
                _retCode = _maxSell - 1;
                showQuantity();
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            }
            case 1:
                if (CHILD_COUNT(this) == _nowProcKazu) {
                    if (_retCode != -1) {
                        if (_st3 != _retCode) {
                            showQuantity();
                        }
                        _st3 = _retCode;
                        return;
                    }
                } else {
                    if (_retCode != -1) {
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
            case 0: {
                {
                igSmartPointer<beNDMWShopSelect00> question = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                question->bindContext(this, _insight, _playerNo, 1561);
                _subWindow->append(question.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            }
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    {
                    igSmartPointer<beNDMWShopSelect01> answer = beNDMWShopSelect01::_instantiateRefFromPool(userPool(this));
                    answer->bindContext(this, _insight, _playerNo, 1562);
                    _subWindow->append(answer.p);
                    }
                    _nowProcKazu = CHILD_COUNT(this);
                    nextSubStep(this);
                    return;
                }
                break;
            case 2:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    hideQuantity();
                    switch (_retCode) {
                    case ANSWER_YES: {
                        beDataObjList *player = getPlayer(this);
                        igObjectList *stock = player->searchObjectList("DISKFOLDER")->_data;
                        int sale = _tanka * _kazu;
                        int bits = player->searchInt("BIT")->_data;
                        bits += sale;
                        if (bits > MAX_BITS) {
                            bits = MAX_BITS;
                        }
                        player->searchInt("BIT")->_data = bits;
                        _messenger->selectGroup("SUBWND");
                        _messenger->appendInt(_playerNo);
                        _messenger->dispatchSelected("UPDATE");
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
    case SHOP_STATE_CLOSE:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        nextState(this);
        ((beNDMWShopCtrlSell *)_mother.p)->moveRowCursor(-1);
        return;
    case SHOP_STATE_WAIT_CLOSED:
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
    beNDMWStatus *status = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
    const char *text;
    if (refreshRows != 0) {
        for (i = 0; i < disks->getCount(); i++) {
            disk = (beNDMWItemDisk *)disks->get(i);
            text = disk->getRecordString(status, "NAME");
            TEXT_CONTROL(this, "STWINFONT14", g_fontNames[i], text, "TEXTSET")
            count[0] = '0' + DiskCount(disk);
            count[1] = 0;
            TEXT_CONTROL(this, "STWINFONT15", g_fontNames[i], count, "TEXTSET")
            sprintf(price, "%d", ((beNDMWItemRevisionPocketBase *)disk)->getPrice(status, "KAITORI"));
            TEXT_CONTROL(this, "STWINFONT17", g_fontNames[i], price, "TEXTSET")
            TEXT_CONTROL(this, "STWINFONT14", g_fontNames[i], "DISPON", "SWITCH")
            TEXT_CONTROL(this, "STWINFONT15", g_fontNames[i], "DISPON", "SWITCH")
            TEXT_CONTROL(this, "STWINFONT17", g_fontNames[i], "DISPON", "SWITCH")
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
            TEXT_CONTROL(this, "STWINFONT29", g_fontNames[0], text, "TEXTSET")
            TEXT_CONTROL(this, "STWINFONT29", g_fontNames[0], "DISPON", "SWITCH")
            _tanka = ((beNDMWItemRevisionPocketBase *)disk)->getPrice(status, "KAITORI");
            return;
        }
        TEXT_CONTROL(this, "STWINFONT29", g_fontNames[0], "DISPOFF", "SWITCH")
    }
}

/* Shows how many disks the quantity window sells and what they fetch. */
void beNDMWShopCtrlDiskSell::showQuantity() {
    char text[16];

    int quantity = _maxSell - _retCode;
    sprintf(text, "%d", quantity);
    setCellText(this, "STWINFONT30", "font010", text);
    sprintf(text, "%d", quantity * _tanka);
    setCellText(this, "STWINFONT30", "font021", text);
}

void beNDMWShopCtrlDiskSell::hideQuantity() {
    switchCell(this, "STWINFONT30", "font020", "DISPOFF");
    switchCell(this, "STWINFONT30", "font010", "DISPOFF");
    switchCell(this, "STWINFONT30", "font021", "DISPOFF");
}

enum { SALES_PAGE_ROWS = 12 };
enum ItemKind { ITEM_WEAPON, ITEM_BLUE_ARMOR, ITEM_YELLOW_ARMOR, ITEM_ABILITY_CHIP };
/* This ability chip is listed without a price and cannot be chosen. */
enum { UNPRICED_CHIP_RECORD = 185 };
#define SALES_ITEMS(self) ((self)->_salesItemList.p)

/* beNDMWShopCtrlSales's steps (_st1) while running. */
enum SalesStep { SALES_STEP_LIST, SALES_STEP_CONFIRM, SALES_STEP_MESSAGE };
/* beNDMWShopCtrlSales_Update's _st3 in SALES_STEP_MESSAGE: the txt_shop code to show. */
enum { SALES_MESSAGE_FOLDER_FULL = 0x686, SALES_MESSAGE_TOO_EXPENSIVE = 0x622 };
/* The device folder holds this many devices. */
enum { DEVICE_FOLDER_MAX = 36 };

/* The stock item shown in row `row` of the current page. */
static inline beNDMWItemRevisionPocketBase *SalesItemOnPage(beNDMWShopCtrlSales *self, int row)
{
    int pageStart = self->_nowPage * SALES_PAGE_ROWS;
    return ((beNDMWItemRevisionPocketBase *)SALES_ITEMS(self)->get(pageStart + row));
}

/* Walks the stock list of one shop (WPU, APU, CHIP or JUNK entry code): a page of up to twelve
 * rows, a price check and a confirmation before the device moves to the player's folder. */
void beNDMWShopCtrlSales::update() {
    int row;
    const char **rowFont;
    int message;

    switch (_st0) {
    case SHOP_STATE_OPEN:
        _messenger->selectGroup("SUBWND");
        _messenger->appendInt(_entCode);
        _messenger->dispatchSelected("GETSHOPDATA");
        if (_messenger->getObjectCount() <= 0) {
            setState(this, SHOP_STATE_CLOSE);
        } else {
            _salesItemList = (beNDMWItemBaseList *)_messenger->getObject(0);
            presentModelAtOrigin("j_shwin", 0, "SQ_AWINOPEN", "SQ_CLOSE");
            updatePageCount();
            presentPageArrows(igVec3f(-146.0f, 25.0f, 0.0f), igVec3f(236.0f, 25.0f, 0.0f));
            _textCloseTypeList->append("STWINFONT29");
            _textCloseNameList->append("font100");
            _textCloseTypeList->append("STWINFONT13");
            _textCloseNameList->append("font000");
            switch (_entCode) {
            case SHOP_SERVICE_WPU:
                runMessageScript("txt_shop.lua", 0x675);
                runMessageScript("txt_shop.lua", 0x641);
                break;
            case SHOP_SERVICE_APU:
                runMessageScript("txt_shop.lua", 0x6D9);
                runMessageScript("txt_shop.lua", 0x6A5);
                break;
            case SHOP_SERVICE_CHIP:
                runMessageScript("txt_shop.lua", 0x73D);
                runMessageScript("txt_shop.lua", 0x709);
                break;
            case SHOP_SERVICE_JUNK:
                runMessageScript("txt_shop.lua", 0x7A1);
                runMessageScript("txt_shop.lua", 0x76D);
                break;
            }
            row = 0;
            rowFont = g_fontNames;
            do {
                queueText("STWINFONT14", *rowFont, " ", "LEFT");
                queueText("STWINFONT17", *rowFont, " ", "RIGHT");
                row++;
                rowFont++;
            } while (row < SALES_PAGE_ROWS);
            queueText("STWINFONT30", g_fontNames[0], " ", "RIGHT");
            queueText("STWINFONT30", g_fontNames[1], " ", "RIGHT");
            _cursor = 0;
            nextState(this);
            setStep(this, SALES_STEP_LIST);
        }
    case SHOP_STATE_RUN:
        switch (_st1) {
        case SALES_STEP_LIST:
            switch (_st2) {
            case 0:
                {
                    igSmartPointer<beNDMWStatusSelectE1> selectWin(beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this)));
                    _retCode = _cursor;
                    selectWin->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(selectWin.p);
                    {
                        beNDMWStatusSelectE1 *select = selectWin.p;
                        select->_offsetPos[0] = -121.0f;
                        select->_offsetPos[1] = 128.0f;
                        select->_offsetPos[2] = 0.0f;
                    }
                    selectWin->_startPoint = _cursor;
                    selectWin->queueText("STWINFONT29", g_fontNames[0], " ", "LEFT");
                    selectWin.p->_selectMax = updatePageCount();
                    selectWin->setDecideList(_decideList);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case 1:
                refreshText(1, 1);
                nextSubStep(this);
            case 2: {
                igObjectList *subWindows = _subWindow;
                if (subWindows->_count == _nowProcKazu) {
                    int selected = _retCode;
                    if (selected != -1) {
                        if (selected != _st3) {
                            refreshText(0, 1);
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
                                    setState(selectWin, SELECT_STATE_RELOAD_TO_TOP);
                                    setSubStep(this, 1);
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
                        int price = item->getPrice((beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()), "HANBAI");
                        beDataObjList *player;
                        player = getPlayer(this);
                        int bits = player->searchInt("BIT")->_data;
                        if (player->searchObjectList("DEVICEFOLDER")->_data->getCount() >= DEVICE_FOLDER_MAX) {
                            setStep(this, SALES_STEP_MESSAGE);
                            _st3 = SALES_MESSAGE_FOLDER_FULL;
                        } else if (bits < price) {
                            setStep(this, SALES_STEP_MESSAGE);
                            _st3 = SALES_MESSAGE_TOO_EXPENSIVE;
                        } else {
                            setStep(this, SALES_STEP_CONFIRM);
                            moveRowCursor(_retCode);
                        }
                        _cursor = _retCode;
                        return;
                    }
                    case -1:
                        _mother->_retCode = -1;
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
            case 0: {
                {
                    igSmartPointer<beNDMWShopSelect00> questionWin(beNDMWShopSelect00::_instantiateRefFromPool(userPool(this)));
                    message = 0;
                    beNDMWItemRevisionPocketBase *item = SalesItemOnPage(this, _retCode);
                    if (canPlayerUse(item) == false) {
                        questionWin->_textCloseTypeList->append("STWINFONT29");
                        questionWin->_textCloseNameList->append("font000");
                        runMessageScript("txt_shop.lua", 0x7F8);
                    } else {
                        if (item->_kindNo == ITEM_WEAPON) {
                            message = 0x677;
                        } else if (item->_kindNo == ITEM_BLUE_ARMOR || item->_kindNo == ITEM_YELLOW_ARMOR) {
                            message = 0x6DB;
                        } else {
                            message = 0x73F;
                        }
                    }
                    questionWin->bindContext(this, _insight, _playerNo, message);
                    _subWindow->append(questionWin.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            }
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    {
                        igSmartPointer<beNDMWShopSelect01> yesNoWin(beNDMWShopSelect01::_instantiateRefFromPool(userPool(this)));
                        int kind = SALES_ITEMS(this)->get(_cursor + _nowPage * SALES_PAGE_ROWS)->_kindNo;
                        if (kind == ITEM_WEAPON) {
                            message = 0x678;
                        } else if (kind == ITEM_BLUE_ARMOR || kind == ITEM_YELLOW_ARMOR) {
                            message = 0x6DC;
                        } else {
                            message = 0x740;
                        }
                        yesNoWin->bindContext(this, _insight, _playerNo, message);
                        _subWindow->append(yesNoWin.p);
                    }
                    _nowProcKazu = CHILD_COUNT(this);
                    nextSubStep(this);
                    return;
                }
                break;
            case 2:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    switch (_retCode) {
                    case ANSWER_YES: {
                        int slot;
                        beDataObjList *player;
                        slot = _cursor + _nowPage * SALES_PAGE_ROWS;
                        beNDMWItemRevisionPocketBase *item = (beNDMWItemRevisionPocketBase *)SALES_ITEMS(this)->get(slot);
                        int price = item->getPrice((beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()), "HANBAI");
                        _messenger->selectGroup("GAMERAM");
                        _messenger->appendInt(_playerNo);
                        _messenger->dispatchSelected("GETPLAYER");
                        player = (beDataObjList *)_messenger->getObject(0);
                        int bits = player->searchInt("BIT")->_data;
                        PlayerInt(player, "BIT")->_data = bits - price;
                        (player->searchObjectList("DEVICEFOLDER")->_data)->append(item);
                        {
                            igSmartPointer<beNDMWItemAbilityChip> soldOut(beNDMWItemAbilityChip::_instantiateRefFromPool(userPool(this)));
                            soldOut.p->set(UNPRICED_CHIP_RECORD);
                            igObject *chip = soldOut.p;
                            igObjectList *items = SALES_ITEMS(this);
                            items->set(slot, chip);
                        }
                        _messenger->selectGroup("SUBWND");
                        _messenger->appendInt(_playerNo);
                        _messenger->dispatchSelected("UPDATE");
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
            case 0:
                {
                    igSmartPointer<beNDMWShopSelect00> messageWin(beNDMWShopSelect00::_instantiateRefFromPool(userPool(this)));
                    messageWin->bindContext(this, _insight, _playerNo, _st3);
                    _subWindow->append(messageWin.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    setStep(this, SALES_STEP_LIST);
                    return;
                }
                break;
            }
            break;
        }
        break;
    case SHOP_STATE_CLOSE:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        nextState(this);
        row = 0;
        rowFont = g_fontNames;
        do {
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("STWINFONT14");
            _messenger->appendString(*rowFont);
            _messenger->dispatchSelected("DEFAULTCOLOR");
            row++;
            rowFont++;
        } while (row < SALES_PAGE_ROWS);
        return;
    case SHOP_STATE_WAIT_CLOSED:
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
    status = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
    const char *text;
    if (refreshRows != 0) {
        row = 0;
        do {
            igStringRef display;
            item = 0;
            int index = row + _nowPage * SALES_PAGE_ROWS;
            if (index < SALES_ITEMS(this)->getCount()) item = (beNDMWItemRevisionPocketBase *)SALES_ITEMS(this)->get(index);
            if (item != 0) {
                char price[16];
                text = item->getRecordString(status, "NAME");
                TEXT_CONTROL(this, "STWINFONT14", g_fontNames[row], text, "TEXTSET")
                igVec3f color;
                beNDMWItemBase::getRevisionColor(&color, item);
                _messenger->selectGroup("TEXTCTL");
                _messenger->appendString("STWINFONT14");
                _messenger->appendString(g_fontNames[row]);
                igVec3f colorArgument(color);
                _messenger->appendVec3(colorArgument);
                _messenger->dispatchSelected("COLOR");
                if (item->_kindNo == ITEM_ABILITY_CHIP && item->_recNo == UNPRICED_CHIP_RECORD) {
                    strcpy(price, "----");
                } else {
                    sprintf(price, "%d", item->getPrice(status, "HANBAI"));
                }
                TEXT_CONTROL(this, "STWINFONT17", g_fontNames[row], price, "TEXTSET")
                display = "DISPON";
            } else {
                display = "DISPOFF";
            }
            TEXT_CONTROL(this, "STWINFONT14", g_fontNames[row], display.p, "SWITCH")
            TEXT_CONTROL(this, "STWINFONT17", g_fontNames[row], display.p, "SWITCH")
        } while (++row < SALES_PAGE_ROWS);
        char digit[2];
        digit[1] = 0;
        digit[0] = '1' + _nowPage;
        TEXT_CONTROL(this, "STWINFONT30", g_fontNames[0], digit, "TEXTSET")
        digit[0] = '0' + _maxPage;
        TEXT_CONTROL(this, "STWINFONT30", g_fontNames[1], digit, "TEXTSET")
    }
    if (refreshDescription) {
        int base = _nowPage * SALES_PAGE_ROWS;
        item = (beNDMWItemRevisionPocketBase *)SALES_ITEMS(this)->get(base + _retCode);
        const char *shown;
        if (item != 0) {
            text = item->getRecordString(status, "TXT");
            if (item->_kindNo == ITEM_WEAPON || item->_kindNo == ITEM_BLUE_ARMOR) {
                char pocket[2];
                pocket[1] = 0;
                pocket[0] = '0' + item->_pocket;
                igSmartPointer<igStringObj> label(((beSystem *)_insight->getManagerByType(beSystem::getClassMeta()))->_globalStrObj);
                label->set(text);
                label->append(pocket);
                text = label->getBuffer();
            }
            TEXT_CONTROL(this, "STWINFONT29", g_fontNames[0], text, "TEXTSET")
            shown = "DISPON";
            previewSelected(1);
        } else {
            shown = "DISPOFF";
            previewSelected(0);
        }
        TEXT_CONTROL(this, "STWINFONT29", g_fontNames[0], shown, "SWITCH")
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
    if (listed % SALES_PAGE_ROWS != 0) pages = listed / SALES_PAGE_ROWS + 1;
    else pages = listed / SALES_PAGE_ROWS;
    _maxPage = pages;
    int rows = SALES_PAGE_ROWS;
    base = _nowPage * SALES_PAGE_ROWS;
    igObjectList *items = SALES_ITEMS(this);
    for (row = 0; row < SALES_PAGE_ROWS; row++) {
        int index = base + row;
        if (index > items->getCount() - 1 || items->get(index) == 0) { rows = row; break; }
        items = SALES_ITEMS(this);
    }
    if (rows <= 0) rows = 1;
    else if (rows > SALES_PAGE_ROWS) rows = SALES_PAGE_ROWS;
    _decideList->_count = 0;
    for (int j = 0; j < rows; j++) {
        beNDMWItemBase *item = SALES_ITEMS(this)->get(base + j);
        if (item == 0) {
            appendTo(_decideList.get(), false);
        } else if (item->_kindNo == ITEM_ABILITY_CHIP && item->_recNo == UNPRICED_CHIP_RECORD) {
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
    if (item->_kindNo == 3) return true;
    beNDMWStatus *status = (beNDMWStatus *)self->_insight->getManagerByType(beNDMWStatus::getClassMeta());
    if (item->_kindNo == 0) {
        int digimonNo = player->searchInt("DIGIMONNO")->_data;
        int equippable = (1 << digimonNo) & item->getRecordInt(status, "SOUBI");
        igIntList *skills = player->searchIntList("SKILL")->_data;
        int skill = item->getRecordInt(status, "SKILL");
        int required = item->getRecordInt(status, "SKILLPOINT");
        if (equippable != 0 && skills->get(skill) >= required) return true;
        return false;
    } else if (item->_kindNo == 1 || item->_kindNo == 2) {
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
        int base = _nowPage * SALES_PAGE_ROWS;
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
        if (kind == ITEM_WEAPON) {
            stashEquipment(weaponSockets, stashedSlots, weaponPockets, stashedPockets);
            weaponSockets->set(0, item);
        } else if (kind == ITEM_BLUE_ARMOR) {
            stashEquipment(mainSlots, stashedSlots, mainPockets, stashedPockets);
            mainSlots->set(0, item);
        } else if (kind == ITEM_YELLOW_ARMOR) {
            stashEquipment(subSlots, stashedSlots, 0, 0);
            subSlots->set(0, item);
        }
        _messenger->selectReceivers("GAMERAM", 0, 0);
        _messenger->appendInt(_playerNo);
        _messenger->dispatchSelected("RECALCPLAYER");
        _messenger->selectGroup("SUBWND");
        _messenger->appendInt(_playerNo);
        _messenger->dispatchSelected("ONPREVIEW");
        kind = item->_kindNo;
        if (kind == ITEM_WEAPON) restoreEquipment(weaponSockets, stashedSlots, weaponPockets, stashedPockets);
        else if (kind == ITEM_BLUE_ARMOR) restoreEquipment(mainSlots, stashedSlots, mainPockets, stashedPockets);
        else if (kind == ITEM_YELLOW_ARMOR) restoreEquipment(subSlots, stashedSlots, 0, 0);
        _messenger->selectReceivers("GAMERAM", 0, 0);
        _messenger->appendInt(_playerNo);
        _messenger->dispatchSelected("RECALCPLAYER");
    } else {
        _messenger->selectGroup("SUBWND");
        _messenger->appendInt(_playerNo);
        _messenger->dispatchSelected("OFPREVIEW");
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
    if (row > -1) {
        RowCursorSequences rowSequences = g_salesRowCursorSequences;
        _messenger->sendNamed("MODELCTRL", "i_stcursor04", 0, "ISRUN");
        if (_messenger->getBool(0)) {
            _messenger->sendNamed("MODELCTRL", "i_stcursor04", 0, rowSequences.row[row]);
            return;
        }
        _messenger->selectReceivers("MODELCTRL", "i_stcursor04", 0);
        _messenger->appendString(rowSequences.row[row]);
        _messenger->appendVec3(igVec3f(-121.0f, 128.0f, 0.0f));
        _messenger->dispatchSelected("GENERATE");
        return;
    }
    _messenger->sendNamed("MODELCTRL", "i_stcursor04", 0, "ISRUN");
    if (_messenger->getBool(0)) {
        _messenger->sendNamed("MODELCTRL", "i_stcursor04", 0, "SQ_CLOSE");
    }
}


/* _st1 of beNDMWShopCtrlXdataChip in SHOP_STATE_RUN. */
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

/* Shop message codes shown by the chip upgrade dialogs. */
enum XdataChipMessage {
    CHIP_MSG_GUIDE_SCRIPT = 1110,
    CHIP_MSG_SHORT_OF_XDATA = 1161,
    CHIP_MSG_NO_CHIPS = 1169,
    CHIP_MSG_MAX_LEVEL = 1170,
    CHIP_MSG_CONFIRM = 1171
};

enum { CHIP_KIND = 3, CHIP_STAT_PROMPTS = 8 };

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
    case SHOP_STATE_OPEN:
        _textCloseTypeList->append("STWINFONT13");
        _textCloseNameList->append("font000");
        _textCloseTypeList->append("STWINFONT35");
        _textCloseNameList->append("font000");
        for (int row = 0; row < CHIPS_PER_PAGE; row++) {
            queueText("STWINFONT14", g_fontNames[row], " ", "LEFT");
            queueText("STWINFONT17", g_fontNames[row], " ", "RIGHT");
        }
        queueText("STWINFONT29", g_fontNames[0], " ", "LEFT");
        queueText("STWINFONT29", "font100", " ", "LEFT");
        queueText("STWINFONT30", g_fontNames[0], " ", "CENTER");
        queueText("STWINFONT30", g_fontNames[1], " ", "CENTER");
        nextState(this);
    case SHOP_STATE_RUN:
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
                    int isChip = device->_kindNo == CHIP_KIND;
                    if (isChip) _itemBaseList->append(device);
                }
            }
            if (_itemBaseList->getCount() <= 0) {
                setStep(this, CHIP_STEP_NO_CHIPS);
                _st3 = CHIP_MSG_NO_CHIPS;
                return;
            }
            int rowsOnPage = updatePageCount();
            if (_st2 == LIST_OPEN) {
                presentModelAtOrigin("j_shwin", 0, "SQ_XDATAITEMOPEN", "SQ_CLOSE");
                runMessageScript("txt_shop.lua", CHIP_MSG_GUIDE_SCRIPT);
                presentPageArrows(igVec3f(-146.0f, 25.0f, 0.0f), igVec3f(236.0f, 25.0f, 0.0f));
            }
            {
                igSmartPointer<beNDMWStatusSelectE1> pageWin(beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this)));
                pageWin->bindContext(this, _insight, _playerNo, 0);
                _subWindow->append(pageWin.p);
                {
                    beNDMWStatusSelectE1 *window = pageWin.p;
                    window->_offsetPos[0] = -121.0f;
                    window->_offsetPos[1] = 128.0f;
                    window->_offsetPos[2] = 0.0f;
                }
                pageWin->_selectMax = rowsOnPage;
                pageWin->_startPoint = _cursor;
            }
            _nowProcKazu = CHILD_COUNT(this);
            nextStep(this);
            return;
        }
        case CHIP_STEP_REFRESH_PAGE:
            if (_retCode != -1) {
                refreshText(1, 1);
            }
            nextStep(this);
        case CHIP_STEP_SELECT: {
            beNDMWWindowList *subWindows = _subWindow;
            if (subWindows->_count == _nowProcKazu) {
                result = _retCode;
                if (result != -1) {
                    /* _st3 remembers the row whose description is shown. */
                    if (_st3 != result) {
                        refreshText(0, 1);
                        _st3 = _retCode;
                        return;
                    }
                    beNDMWWindowSelect *selector = AsPageSelector(subWindows->get(0));
                    if (selector != 0 && selector->canRequestFO2TOP()) {
                        bool pageTurned = false;
                        if (prevPage()) {
                            pageTurned = true;
                        } else if (nextPage()) {
                            pageTurned = true;
                        }
                        if (pageTurned) {
                            setState(selector, SELECT_STATE_RELOAD_TO_TOP);
                            setStep(this, CHIP_STEP_REFRESH_PAGE);
                            selector->_selectMax = updatePageCount();
                            return;
                        }
                    }
                }
            } else {
                result = _retCode;
                switch (result) {
                case -1:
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
            int index = _cursor + _nowPage * CHIPS_PER_PAGE;
            int nextCost = (CHIP_AT(this, index))->getRecordInt((beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()), "NEXTX");
            if (nextCost == -1) {
                setStep(this, CHIP_STEP_REFUSED);
                _st3 = CHIP_MSG_MAX_LEVEL;
                return;
            }
            if (balance < nextCost) {
                setStep(this, CHIP_STEP_REFUSED);
                _st3 = CHIP_MSG_SHORT_OF_XDATA;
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
                    infoWin->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(infoWin.p);
                    int chipIndex = _cursor + _nowPage * CHIPS_PER_PAGE;
                    beNDMWStatus *chipStatusManager = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
                    beNDMWItemBase *chip = _itemBaseList->get(chipIndex);
                    int level = chip->_recNo;
                    if (chip->_isEquip != 0) {
                        /* Preview the equipped chip one level up, then restore it. */
                        chip->_recNo = level + 1;
                        recalcPlayer(this);
                        SEND_PLAYER_MESSAGE(this, "SUBWND", "ONPREVIEW")
                        chip->_recNo = level;
                        recalcPlayer(this);
                    }
                    igSmartPointer<beNDMWItemAbilityChip> nextLevel(beNDMWItemAbilityChip::_instantiateRefFromPool(userPool(this)));
                    nextLevel.p->set(level + 1);
                    infoWin.p->queueText("STWINFONT29", g_fontNames[0], nextLevel.p->getRecordString(chipStatusManager, "NAME"), "LEFT");
                    infoWin->queueText("STWINFONT41", g_fontNames[1], " ", "LEFT");
                    infoWin->queueText("STWINFONT41", g_fontNames[2], " ", "LEFT");
                    infoWin->queueText("STWINFONT41", g_fontNames[3], " ", "LEFT");
                    infoWin->queueText("STWINFONT29", g_fontNames[2], " ", "LEFT");
                    {
                        igMemoryPool *allocator = userPool(this);
                        igSmartPointer<igStringRefList> statKeys(igStringRefList::_instantiateRefFromPool(allocator));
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
                                infoWin->queueText("STWINFONT41", "font011", numberText, "RIGHT");
                                if (statIndex >= CHIP_STAT_PROMPTS) statIndex = CHIP_STAT_PROMPTS - 1;
                                ChipStatPrompts statPrompts = *(const ChipStatPrompts *)g_xdataChipStatPromptCodes;
                                infoWin->_entCode = statPrompts.code[statIndex];
                                break;
                            }
                        }
                    }
                    int remaining = getPlayer(this)->searchInt("XDATA")->_data;
                    sprintf(numberText, "%d", remaining - chip->getRecordInt(chipStatusManager, "NEXTX"));
                    infoWin->queueText("STWINFONT41", "font012", numberText, "RIGHT");
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            }
            case UPGRADE_CONFIRM:
                if (CHILD_COUNT(this) == _nowProcKazu) break;
                {
                    igSmartPointer<beNDMWShopSelect01> confirmWin(beNDMWShopSelect01::_instantiateRefFromPool(userPool(this)));
                    confirmWin->bindContext(this, _insight, _playerNo, CHIP_MSG_CONFIRM);
                    _subWindow->append(confirmWin.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case UPGRADE_COMMIT:
                if (CHILD_COUNT(this) == _nowProcKazu) break;
                SEND_PLAYER_MESSAGE(this, "SUBWND", "OFPREVIEW")
                switch (_retCode) {
                case ANSWER_YES: {
                    beNDMWStatus *upgradeStatusManager;
                    int cost;
                    beDataObjList *player;
                    int chipIndex = _cursor + _nowPage * CHIPS_PER_PAGE;
                    upgradeStatusManager = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
                    beNDMWItemBase *upgraded = _itemBaseList->get(chipIndex);
                    SEND_PLAYER_MESSAGE(this, "GAMERAM", "GETPLAYER")
                    player = (beDataObjList *)_messenger->getObject(0);
                    int held = player->searchInt("XDATA")->_data;
                    cost = upgraded->getRecordInt(upgradeStatusManager, "NEXTX");
                    beDataObjInt *xdata = player->searchInt("XDATA");
                    xdata->_data = held - cost;
                    upgraded->_recNo = upgraded->_recNo + 1;
                    SEND_PLAYER_MESSAGE(this, "GAMERAM", "RECALCPLAYER")
                    SEND_PLAYER_MESSAGE(this, "SUBWND", "UPDATE")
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
                    noticeWin->bindContext(this, _insight, _playerNo, _st3);
                    _subWindow->append(noticeWin.p);
                    noticeWin->setPanelName("font100");
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case NOTICE_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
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
                    noticeWin->bindContext(this, _insight, _playerNo, _st3);
                    _subWindow->append(noticeWin.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case NOTICE_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    setStep(this, CHIP_STEP_LIST);
                    setSubStep(this, LIST_REBUILD);
                    return;
                }
                break;
            }
            break;
        }
        break;
    case SHOP_STATE_CLOSE:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        nextState(this);
        return;
    case SHOP_STATE_WAIT_CLOSED:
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

    if (count % CHIPS_PER_PAGE) {
        pages = count / CHIPS_PER_PAGE + 1;
    } else {
        pages = count / CHIPS_PER_PAGE;
    }
    _maxPage = pages;
    int remaining = _itemBaseList->getCount() - _nowPage * CHIPS_PER_PAGE;
    int rows;
    if (remaining >= CHIPS_PER_PAGE) {
        rows = CHIPS_PER_PAGE;
    } else {
        rows = remaining % CHIPS_PER_PAGE;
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

    statusManager = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
    char priceText[16];
    int nextCost;
    const char *visibility;
    if (refreshRows != 0) {
        const char **font = g_fontNames;
        for (row = 0; row < CHIPS_PER_PAGE; row++, font++) {
            int index = row + _nowPage * CHIPS_PER_PAGE;
            if (index < _itemBaseList->getCount()) {
                beNDMWItemBase *item = _itemBaseList->get(index);
                if (item == 0) {
                    continue;
                }
                name = item->getRecordString(statusManager, "NAME");
                nextCost = item->getRecordInt(statusManager, "NEXTX");
                TEXT_CONTROL(this, "STWINFONT14", *font, name, "TEXTSET")
                if (nextCost > 0) {
                    sprintf(priceText, "%d", nextCost);
                } else {
                    strcpy(priceText, "----");
                }
                TEXT_CONTROL(this, "STWINFONT17", *font, priceText, "TEXTSET")
                visibility = "DISPON";
            } else {
                visibility = "DISPOFF";
            }
            TEXT_CONTROL(this, "STWINFONT14", *font, visibility, "SWITCH")
            TEXT_CONTROL(this, "STWINFONT17", *font, visibility, "SWITCH")
        }
        pageDigit[1] = 0;
        pageDigit[0] = _nowPage + '1';
        TEXT_CONTROL(this, "STWINFONT30", g_fontNames[0], pageDigit, "TEXTSET")
        pageDigit[0] = _maxPage + '0';
        TEXT_CONTROL(this, "STWINFONT30", g_fontNames[1], pageDigit, "TEXTSET")
    }
    if (refreshDescription != 0) {
        int selectedIndex = _nowPage * CHIPS_PER_PAGE + SelectedRow(this);
        if (selectedIndex < _itemBaseList->getCount()) {
            beNDMWItemBase *selectedItem = _itemBaseList->get(selectedIndex);
            if (selectedItem != 0) {
                const char *description = selectedItem->getRecordString(statusManager, "TXT");
                TEXT_CONTROL(this, "STWINFONT29", g_fontNames[0], description, "TEXTSET")
                TEXT_CONTROL(this, "STWINFONT29", g_fontNames[0], "DISPON", "SWITCH")
            }
        }
    }
}

/* Shop entry codes (_entCode) served by beNDMWShopDevice. */
enum DeviceShop {
    DEVICE_SHOP_WPU = 6,
    DEVICE_SHOP_APU = 7,
    DEVICE_SHOP_CHIP = 8
};

/* Message codes of each device shop's buy / sell / leave menu. */
enum DeviceShopMenuMessage {
    WPU_MENU_MESSAGE = 1650,
    APU_MENU_MESSAGE = 1750,
    CHIP_MENU_MESSAGE = 1850
};

/* _st1 of beNDMWShopDevice in SHOP_STATE_RUN; the menu's result picks the next step. */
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
    case SHOP_STATE_OPEN:
        setState(this, CurrentState(this) + 1);
        setStep(this, DEVICE_STEP_MENU);
    case SHOP_STATE_RUN:
        switch (_st1) {
        case DEVICE_STEP_MENU:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect01> menuWin = beNDMWShopSelect01::_instantiateRefFromPool(userPool(this));
                    menuWin->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(menuWin.p);
                    switch (_entCode) {
                    case DEVICE_SHOP_WPU: menuWin->_entCode = WPU_MENU_MESSAGE; break;
                    case DEVICE_SHOP_APU: menuWin->_entCode = APU_MENU_MESSAGE; break;
                    case DEVICE_SHOP_CHIP: menuWin->_entCode = CHIP_MENU_MESSAGE; break;
                    }
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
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
                {
                    igSmartPointer<beNDMWShopCtrlSales> salesWin = beNDMWShopCtrlSales::_instantiateRefFromPool(userPool(this));
                    salesWin->bindContext(this, _insight, _playerNo, _entCode);
                    _subWindow->append(salesWin.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    setStep(this, DEVICE_STEP_MENU);
                    return;
                }
                break;
            }
            break;
        case DEVICE_STEP_SELL:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopCtrlSell> sellWin = beNDMWShopCtrlSell::_instantiateRefFromPool(userPool(this));
                    sellWin->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(sellWin.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    setStep(this, DEVICE_STEP_MENU);
                    return;
                }
                break;
            }
            break;
        }
        break;
    case SHOP_STATE_CLOSE:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        nextState(this);
        return;
    case SHOP_STATE_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}
}
}
