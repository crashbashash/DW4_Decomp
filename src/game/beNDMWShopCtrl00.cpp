#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igTDataList.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/core/igobject_release.h"
#define RELEASE(p) IG_OBJECT_RELEASE((p));
#define CHIPS_PER_PAGE 12

/* kept local: no include/dw4 home (only CoreLibrary.h declares these). */
#include "dw4/core/igInternalStringPool.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beDataBase.h"
#include "dw4/game/ndmw/beNDMWItemRevisionPocketBase.h"
#include "dw4/game/ndmw/beNDMWWindow.h"
#include "dw4/core/igDataLists.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igStringObj.h"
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

struct ChipPriceText { char text[5]; } __attribute__((aligned(16)));
extern "C" ChipPriceText dashdashdashdash_2;
/* The window's own allocator, or the default selector's when owner allocation is off. */
static inline igMemoryPool *OwnerAllocator(const igObject *owner)
{
    igMemoryPool *allocator = owner->getMemoryPool();
    if (g_useOwnerAllocator != 0) return allocator;
    return igGetMemoryPool(kIGMemoryPoolHandleUser1);
}
static RowCursorSequences g_salesRowCursorSequences = {{
    "SQ_OPEN00", "SQ_OPEN01", "SQ_OPEN02", "SQ_OPEN03", "SQ_OPEN04", "SQ_OPEN05",
    "SQ_OPEN06", "SQ_OPEN07", "SQ_OPEN08", "SQ_OPEN09", "SQ_OPEN10", "SQ_OPEN11",
}};

/* `count` is declared ahead of the list it counts: MWCC numbers the locals in that order, which is
 * what gives the list the lower saved register where a caller keeps both across Gap::Core::igDataList::resizeAndSetCount. */
static inline void BoolList_Append(igBoolList *list, const bool &value)
{
    int count;
    count = list->_count;
    if (count < list->_capacity) {
        list->_count = count + 1;
    } else {
        list->resizeAndSetCount(count + 1, 1);
    }
    ((bool *)list->_data)[count] = value;
}

static inline void BoolList_Set(igBoolList *list, int index, const bool &value)
{
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        ((bool *)list->_data)[index] = value;
    }
}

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

#define NEXT_STATE(window) { (window)->_st0 = (window)->_st0 + 1; (window)->_st3 = 0; (window)->_st2 = 0; (window)->_st1 = 0; }
#define ENTER_STATE(window, state) { (window)->_st0 = (state); (window)->_st3 = 0; (window)->_st2 = 0; (window)->_st1 = 0; }
#define NEXT_STEP(window) { (window)->_st1 = (window)->_st1 + 1; (window)->_st3 = 0; (window)->_st2 = 0; }
#define ENTER_STEP(window, step) { (window)->_st1 = (step); (window)->_st3 = 0; (window)->_st2 = 0; }
#define NEXT_PHASE(window) { (window)->_st2 = (window)->_st2 + 1; (window)->_st3 = 0; }
#define ENTER_PHASE(window, phase) { (window)->_st2 = (phase); (window)->_st3 = 0; }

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
/* SUBWND: redraw the player's status windows. */
#define UPDATE_SUBWINDOW(window) SEND_PLAYER_MESSAGE(window, "SUBWND", "UPDATE")

/* The window player's data object. */
template <class Window> static inline beDataObjList *GetPlayer(Window *window)
{
    window->_messenger->selectGroup("GAMERAM");
    window->_messenger->appendInt(window->_playerNo);
    window->_messenger->dispatchSelected("GETPLAYER");
    return (beDataObjList *)window->_messenger->getObject(0);
}

/* A player's integer record (BIT, LEVEL, MHP...). */
static inline beDataObjInt *PlayerInt(beDataObjList *player, const char *record)
{
    return player->searchInt(record);
}

/* The item list of a player's folder record (DEVICEFOLDER, DISKFOLDER...). */
static inline igObjectList *PlayerFolder(beDataObjList *player, const char *record)
{
    return player->searchObjectList(record)->_data.p;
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

/* Appends the pooled copy of `text` to a string list. */
#define APPEND_INTERNED(list, text) { (list)->append((text)); }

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
    int value = PlayerInt(player, "MHP")->_data;
    PlayerInt(player, "HP")->_data = value;
    value = PlayerInt(player, "MMP")->_data;
    PlayerInt(player, "MP")->_data = value;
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
            igSmartPointer<beNDMWShopTitle00> shopTitle = beNDMWShopTitle00::_instantiateRefFromPool(OwnerAllocator(this));
            shopTitle->bindContext(this, _insight, _playerNo, 0);
            _subWindow->append(shopTitle.p);
        }
        {
            igSmartPointer<beNDMWStatusTitle01> statusTitle1 = beNDMWStatusTitle01::_instantiateRefFromPool(OwnerAllocator(this));
            statusTitle1->bindContext(this, _insight, _playerNo, 0);
            _subWindow->append(statusTitle1.p);
        }
        {
            igSmartPointer<beNDMWStatusTitle02> statusTitle2 = beNDMWStatusTitle02::_instantiateRefFromPool(OwnerAllocator(this));
            statusTitle2->bindContext(this, _insight, _playerNo, 0);
            _subWindow->append(statusTitle2.p);
        }
        {
            igSmartPointer<beNDMWStatusTitle03> statusTitle3 = beNDMWStatusTitle03::_instantiateRefFromPool(OwnerAllocator(this));
            statusTitle3->bindContext(this, _insight, _playerNo, 0);
            _subWindow->append(statusTitle3.p);
        }
        {
            igSmartPointer<beNDMWShopTitle01> serviceTitle = beNDMWShopTitle01::_instantiateRefFromPool(OwnerAllocator(this));
            serviceTitle->bindContext(this, _insight, _playerNo, _entCode);
            _subWindow->append(serviceTitle.p);
        }
        NEXT_STATE(this);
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
                    allocator = OwnerAllocator(this);
                    service = beNDMWShopCtrl10::_instantiateRefFromPool(allocator);
                    break;
                case SHOP_SERVICE_BANK:
                    allocator = OwnerAllocator(this);
                    service = beNDMWShopCtrl30::_instantiateRefFromPool(allocator);
                    break;
                case SHOP_SERVICE_CNOS:
                    allocator = OwnerAllocator(this);
                    service = beNDMWShopCtrl40::_instantiateRefFromPool(allocator);
                    break;
                case SHOP_SERVICE_DISK:
                    allocator = OwnerAllocator(this);
                    service = beNDMWShopCtrl50::_instantiateRefFromPool(allocator);
                    break;
                case SHOP_SERVICE_WPU:
                case SHOP_SERVICE_APU:
                case SHOP_SERVICE_CHIP:
                    allocator = OwnerAllocator(this);
                    service = beNDMWShopDevice::_instantiateRefFromPool(allocator);
                    break;
                case SHOP_SERVICE_JUNK:
                    allocator = OwnerAllocator(this);
                    service = beNDMWShopJunk::_instantiateRefFromPool(allocator);
                    break;
                default:
                    allocator = OwnerAllocator(this);
                    service = beNDMWShopCtrl10::_instantiateRefFromPool(allocator);
                    break;
                }
                service->bindContext(this, _insight, _playerNo, _entCode);
                _subWindow->append(service.p);
            }
            _nowProcKazu = CHILD_COUNT(this);
            NEXT_STEP(this);
        case SHOP_ROOT_WAIT_SERVICE:
            if (CHILD_COUNT(this) != _nowProcKazu) {
                NEXT_STATE(this);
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
        NEXT_STATE(this);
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

/* Adds one to a list entry; the entry is read before the bounds test. */
static inline void IntList_Increment(igIntList *list, int index)
{
    int count;
    int *entries;
    int *slot;
    int incremented;
    entries = (int *)list->_data;
    slot = &entries[index];
    count = list->_count;
    incremented = *slot + 1;
    if (count != 0 && index < count) *slot = incremented;
}

void beNDMWShopCtrl10::update() {
    XdataStatFonts statFonts;
    char remainingText[128];
    XdataStatPrompts quotePrompts;

    switch (_st0) {
    default:
        return;
    case SHOP_STATE_OPEN:
        _st0 = CurrentState(this) + 1;
        _st3 = 0;
        _st2 = 0;
        _st1 = 0;
        ENTER_STEP(this, XDATA_STEP_MAIN_MENU);
    case SHOP_STATE_RUN:
        switch (_st1) {
        case XDATA_STEP_MAIN_MENU:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect01> menu = beNDMWShopSelect01::_instantiateRefFromPool(OwnerAllocator(this));
                    menu->bindContext(this, _insight, _playerNo, XDATA_MSG_MAIN_MENU);
                    _subWindow->append(menu.p);
                    menu->_startPoint = _xdataMenu;
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    _parameter = XDATA_STAT_STRENGTH;
                    switch (_retCode) {
                    case XDATA_MENU_STATS:
                        _xdataMenu = XDATA_MENU_STATS;
                        ENTER_STEP(this, XDATA_STEP_STATS);
                        return;
                    case XDATA_MENU_CHIPS:
                        _xdataMenu = XDATA_MENU_CHIPS;
                        ENTER_STEP(this, XDATA_STEP_CHIPS);
                        return;
                    case XDATA_MENU_LEAVE:
                    default:
                        NEXT_STATE(this);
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
                    igSmartPointer<beNDMWShopSelect11> statList = beNDMWShopSelect11::_instantiateRefFromPool(OwnerAllocator(this));
                    statList->bindContext(this, _insight, _playerNo, _parameter);
                    _subWindow->append(statList.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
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
                    int xdata;
                    int statValue;
                    const char *statKey;
                    int i;
                    statFonts = g_xdataStatFontNames;
                    for (i = 0; i < XDATA_STAT_COUNT; i++) {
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
                        ENTER_STEP(this, XDATA_STEP_MAIN_MENU);
                        return;
                    case XDATA_STAT_STRENGTH: statKey = "TSUYOSA"; break;
                    case XDATA_STAT_DEFENSE: statKey = "MAMORI"; break;
                    case XDATA_STAT_WISDOM: statKey = "KASHIKOSA"; break;
                    case XDATA_STAT_SPIRIT: statKey = "SEISHIN"; break;
                    case XDATA_STAT_SPEED: statKey = "SUBAYASA"; break;
                    case XDATA_STAT_MAX_HP: statKey = "MHP"; statCap = XDATA_HP_MP_CAP; break;
                    case XDATA_STAT_MAX_MP: statKey = "MMP"; statCap = XDATA_HP_MP_CAP; break;
                    }
                    statValue = PlayerInt(player, statKey)->_data;
                    ComputeXdataCost(cost, statValue);
                    _parameter = _retCode;
                    {
                        igSmartPointer<beNDMWShopSelect00> quote = beNDMWShopSelect00::_instantiateRefFromPool(OwnerAllocator(this));
                        quote->bindContext(this, _insight, _playerNo, 0);
                        _subWindow->append(quote.p);
                        NEXT_PHASE(this);
                        xdata = PlayerInt(player, "XDATA")->_data;
                        /* _st3: whether the quote offers the upgrade */
                        if (statValue >= statCap) {
                            quote->_entCode = XDATA_MSG_STAT_AT_LIMIT;
                            _st3 = 0;
                        } else if (xdata < cost) {
                            quote->_entCode = XDATA_MSG_NOT_ENOUGH_XDATA;
                            _st3 = 0;
                        } else {
                            int j;
                            quote->queueText("STWINFONT41", "font011", "+1", "RIGHT");
                            sprintf(remainingText, "%d", xdata - cost);
                            quote->queueText("STWINFONT41", "font012", remainingText, "RIGHT");
                            for (j = 0; j < QUOTE_PROMPT_ROWS; j++) {
                                quote->_textCloseTypeList->append("STWINFONT41");
                                quote->_textCloseNameList->append(statFonts.font[j]);
                            }
                            quote->_textCloseTypeList->append("STWINFONT41");
                            quote->_textCloseNameList->append("font011");
                            quote->_textCloseTypeList->append("STWINFONT41");
                            quote->_textCloseNameList->append("font012");
                            quote->_textCloseTypeList->append("STWINFONT29");
                            quote->_textCloseNameList->append(statFonts.font[2]);
                            quotePrompts = g_xdataStatPromptIds;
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
                        ENTER_STEP(this, XDATA_STEP_STATS);
                        return;
                    case 1:
                        break;
                    }
                    {
                        igSmartPointer<beNDMWShopSelect01> confirm = beNDMWShopSelect01::_instantiateRefFromPool(OwnerAllocator(this));
                        confirm->bindContext(this, _insight, _playerNo, XDATA_MSG_CONFIRM);
                        _subWindow->append(confirm.p);
                    }
                    _nowProcKazu = CHILD_COUNT(this);
                    NEXT_PHASE(this);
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
                        int xdata;
                        igIntList *upgradeCounts;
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
                        ComputeXdataCost(cost, PlayerInt(player, statKey)->_data);
                        xdata = PlayerInt(player, "XDATA")->_data;
                        PlayerInt(player, "XDATA")->_data = xdata - cost;
                        upgradeCounts = player->searchIntList("UPCNT")->_data;
                        switch (_parameter) {
                        case XDATA_STAT_STRENGTH: IntList_Increment(upgradeCounts, UPCNT_STRENGTH); break;
                        case XDATA_STAT_DEFENSE: IntList_Increment(upgradeCounts, UPCNT_DEFENSE); break;
                        case XDATA_STAT_WISDOM: IntList_Increment(upgradeCounts, UPCNT_WISDOM); break;
                        case XDATA_STAT_SPIRIT: IntList_Increment(upgradeCounts, UPCNT_SPIRIT); break;
                        case XDATA_STAT_SPEED: IntList_Increment(upgradeCounts, UPCNT_SPEED); break;
                        case XDATA_STAT_MAX_HP: IntList_Increment(upgradeCounts, UPCNT_MAX_HP); break;
                        case XDATA_STAT_MAX_MP: IntList_Increment(upgradeCounts, UPCNT_MAX_MP); break;
                        }
                        RECALC_PLAYER(this);
                        REQUEST_PLAYER(this);
                        player = (beDataObjList *)_messenger->getObject(0);
                        FillHpMp(player);
                        UPDATE_SUBWINDOW(this);
                        {
                            igSmartPointer<beNDMWShopSelect00> notice = beNDMWShopSelect00::_instantiateRefFromPool(OwnerAllocator(this));
                            notice->bindContext(this, _insight, _playerNo, XDATA_MSG_UPGRADED);
                            _subWindow->append(notice.p);
                        }
                        _nowProcKazu = CHILD_COUNT(this);
                        NEXT_PHASE(this);
                        return;
                    }
                    case ANSWER_NO:
                    default:
                        ENTER_STEP(this, XDATA_STEP_STATS);
                        return;
                    }
                }
                break;
            case XDATA_STATS_UPGRADED:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    {
                        igSmartPointer<beNDMWShopSelect01> question = beNDMWShopSelect01::_instantiateRefFromPool(OwnerAllocator(this));
                        question->bindContext(this, _insight, _playerNo, XDATA_MSG_CONTINUE);
                        _subWindow->append(question.p);
                    }
                    _nowProcKazu = CHILD_COUNT(this);
                    NEXT_PHASE(this);
                    return;
                }
                break;
            case XDATA_STATS_CONTINUE:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    switch (_retCode) {
                    case ANSWER_YES:
                        ENTER_STEP(this, XDATA_STEP_STATS);
                        return;
                    case ANSWER_NO:
                    default:
                        ENTER_STEP(this, XDATA_STEP_MAIN_MENU);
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
                    igSmartPointer<beNDMWShopCtrlXdataChip> chips = beNDMWShopCtrlXdataChip::_instantiateRefFromPool(OwnerAllocator(this));
                    chips->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(chips.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    ENTER_STEP(this, XDATA_STEP_MAIN_MENU);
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
        NEXT_STATE(this);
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
        _st0 = CurrentState(this) + 1;
        _st3 = 0;
        _st2 = 0;
        _st1 = 0;
    case SHOP_STATE_RUN:
        switch (_st1) {
        case BANK_STEP_MAIN_MENU:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect01> menu = beNDMWShopSelect01::_instantiateRefFromPool(OwnerAllocator(this));
                    menu->bindContext(this, _insight, _playerNo, BANK_MSG_MAIN_MENU);
                    _subWindow->append(menu.p);
                    menu->_startPoint = _bankMenu;
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    switch (_retCode) {
                    case BANK_MENU_DEPOSIT:
                    case BANK_MENU_WITHDRAW:
                        _bankMenu = _retCode;
                        ENTER_STEP(this, BANK_STEP_KIND_MENU);
                        return;
                    case BANK_MENU_LEAVE:
                    default:
                        NEXT_STATE(this);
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
                    igSmartPointer<beNDMWShopSelect01> menu = beNDMWShopSelect01::_instantiateRefFromPool(OwnerAllocator(this));
                    menu->bindContext(this, _insight, _playerNo, BANK_MSG_KIND_MENU);
                    _subWindow->append(menu.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    switch (_retCode) {
                    case BANK_KIND_DEVICES: {
                        beDataObjList *player;
                        igObjectList *bank;
                        REQUEST_PLAYER(this);
                        player = (beDataObjList *)_messenger->getObject(0);
                        player->searchObjectList("DEVICEFOLDER");
                        bank = player->searchObjectList("BANKDEVICE")->_data;
                        if (_bankMenu == BANK_MENU_DEPOSIT) {
                            ENTER_STEP(this, BANK_STEP_DEPOSIT_DEVICES);
                            return;
                        }
                        if (bank->_count <= 0) {
                            ENTER_STEP(this, BANK_STEP_NOTICE);
                            /* _st3: the notice's message */
                            _st3 = BANK_MSG_BANK_EMPTY;
                            return;
                        }
                        ENTER_STEP(this, BANK_STEP_WITHDRAW_DEVICES);
                        return;
                    }
                    case BANK_KIND_BITS:
                        if (_bankMenu == BANK_MENU_DEPOSIT) {
                            ENTER_STEP(this, BANK_STEP_DEPOSIT_BITS);
                            return;
                        }
                        ENTER_STEP(this, BANK_STEP_WITHDRAW_BITS);
                        return;
                    default:
                        ENTER_STEP(this, BANK_STEP_MAIN_MENU);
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
                    igSmartPointer<beNDMWStatusCtrlD0> list = beNDMWStatusCtrlD0::_instantiateRefFromPool(OwnerAllocator(this));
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
                NEXT_PHASE(this);
                return;
            case BANK_DEVICES_CHOOSE: {
                beNDMWStatusCtrlD0 *list;
                FIND_CHILD(list, this, AsDeviceList)
                if (list != 0) {
                    if (_retCode == SELECT_NONE) {
                        NEXT_STATE(list);
                        ENTER_PHASE(this, BANK_DEVICES_WAIT_LIST_CLOSED);
                        HideDevicePrompt(this);
                        return;
                    }
                    if (list->_st0 == SHOP_STATE_RUN && list->_st1 == DEVICE_LIST_STEP_PICKED) {
                        beDataObjList *player;
                        igObjectList *folder;
                        igObjectList *bank;
                        beNDMWItemBase *device;
                        int picked;
                        REQUEST_PLAYER(this);
                        player = (beDataObjList *)_messenger->getObject(0);
                        folder = player->searchObjectList("DEVICEFOLDER")->_data;
                        bank = player->searchObjectList("BANKDEVICE")->_data;
                        picked = _retCode;
                        switch (_st1) {
                        case BANK_STEP_DEPOSIT_DEVICES:
                            device = (beNDMWItemBase *)folder->get(picked);
                            if (bank->_count >= BANK_DEVICE_CAPACITY) {
                                ENTER_PHASE(this, BANK_DEVICES_OPEN_NOTICE);
                                _st3 = BANK_MSG_BANK_FULL;
                                return;
                            }
                            if (device->_isEquip == 0) {
                                bank->append(device);
                                ((igObjectList *)((igTDataList<igObject *> *)folder))->removeByValue(device, 0);
                            }
                            ENTER_PHASE(list, DEVICE_LIST_REOPEN);
                            return;
                        case BANK_STEP_WITHDRAW_DEVICES:
                            device = (beNDMWItemBase *)bank->get(picked);
                            if (folder->_count >= DEVICE_FOLDER_CAPACITY) {
                                ENTER_PHASE(this, BANK_DEVICES_OPEN_NOTICE);
                                _st3 = BANK_MSG_DEVICE_FOLDER_FULL;
                                return;
                            }
                            folder->append(device);
                            ((igObjectList *)((igTDataList<igObject *> *)bank))->removeByValue(device, 0);
                            if (bank->_count <= 0) {
                                ENTER_PHASE(this, BANK_DEVICES_OPEN_NOTICE);
                                _st3 = BANK_MSG_BANK_EMPTY;
                                list->refreshText(1, 0);
                                return;
                            }
                            ENTER_PHASE(list, DEVICE_LIST_REOPEN);
                            return;
                        }
                    }
                }
                break;
            }
            case BANK_DEVICES_OPEN_NOTICE:
                HideDevicePrompt(this);
                {
                    igSmartPointer<beNDMWShopSelect00> notice = beNDMWShopSelect00::_instantiateRefFromPool(OwnerAllocator(this));
                    notice->bindContext(this, _insight, _playerNo, _st3);
                    _subWindow->append(notice.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
            case BANK_DEVICES_WAIT_NOTICE:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    beNDMWStatusCtrlD0 *list;
                    FIND_CHILD(list, this, AsDeviceList)
                    if (list != 0) {
                        NEXT_STATE(list);
                        ENTER_PHASE(this, BANK_DEVICES_WAIT_LIST_CLOSED);
                        return;
                    }
                }
                break;
            case BANK_DEVICES_WAIT_LIST_CLOSED: {
                beNDMWStatusCtrlD0 *list;
                FIND_CHILD(list, this, AsDeviceList)
                if (list == 0) {
                    ENTER_STEP(this, BANK_STEP_MAIN_MENU);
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
                    igSmartPointer<beNDMWShopCtrlEditBit> editor = beNDMWShopCtrlEditBit::_instantiateRefFromPool(OwnerAllocator(this));
                    editor->bindContext(this, _insight, _playerNo, _bankMenu);
                    _subWindow->append(editor.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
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
                            bits = PlayerInt(player, "BIT")->_data;
                            bankBits = PlayerInt(player, "BANKBIT")->_data;
                            bits = bits - amount;
                            bankBits = bankBits + amount;
                            PlayerInt(player, "BIT")->_data = bits;
                            PlayerInt(player, "BANKBIT")->_data = bankBits;
                        } else {
                            bits = PlayerInt(player, "BIT")->_data;
                            bankBits = PlayerInt(player, "BANKBIT")->_data;
                            bits = bits + amount;
                            bankBits = bankBits - amount;
                            PlayerInt(player, "BIT")->_data = bits;
                            PlayerInt(player, "BANKBIT")->_data = bankBits;
                        }
                        UPDATE_SUBWINDOW(this);
                    }
                    ENTER_STEP(this, BANK_STEP_MAIN_MENU);
                    return;
                }
                break;
            }
            break;
        case BANK_STEP_NOTICE:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect00> notice = beNDMWShopSelect00::_instantiateRefFromPool(OwnerAllocator(this));
                    notice->bindContext(this, _insight, _playerNo, _st3);
                    _subWindow->append(notice.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    ENTER_STEP(this, BANK_STEP_MAIN_MENU);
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
        NEXT_STATE(this);
        return;
    case SHOP_STATE_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* Switches a text label of a font window off. */
#define HIDE_TEXT(window, font, label) { \
    (window)->_messenger->selectGroup("TEXTCTL"); \
    (window)->_messenger->appendString(font); \
    (window)->_messenger->appendString(label); \
    (window)->_messenger->appendString("DISPOFF"); \
    (window)->_messenger->dispatchSelected("SWITCH"); }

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
    beNDMWStatusCtrlD0 *decidedList;
    beNDMWStatusCtrlD0 *convertedList;
    beNDMWStatusCtrlD0 *closingList;
    switch (_st0) {
    case SHOP_STATE_OPEN:
        queueText("STWINFONT29", "font100", " ", "LEFT");
        NEXT_STATE(this)
    case SHOP_STATE_RUN:
        switch (_st1) {
        case CNOS_SELECT_DEVICE:
            switch (_st2) {
            case SELECT_OPEN_LIST:
                {
                    igSmartPointer<beNDMWStatusCtrlD0> list = beNDMWStatusCtrlD0::_instantiateRefFromPool(OwnerAllocator(this));
                    list->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(list.p);
                    list->_isAutoClose = 0;
                    list->_isUnknownEnable = 1;
                }
                runMessageScript("txt_shop.lua", 0x5AA);
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
                return;
            case SELECT_WAIT_DECISION:
                FIND_CHILD(decidedList, this, AsDeviceList)
                if (decidedList != 0) {
                    if (_retCode == -1) {
                        ENTER_STEP(this, CNOS_CLOSE_LIST)
                        return;
                    }
                    if (decidedList->_st0 == SHOP_STATE_RUN && decidedList->_st1 == DEVICE_LIST_DECIDED) {
                        _selectCursor = _retCode;
                        REQUEST_PLAYER(this)
                        if (PlayerInt((beDataObjList *)_messenger->getObject(0), "BIT")->_data < CNOS_PRICE) {
                            ENTER_STEP(this, CNOS_SHORT_OF_BITS)
                        } else {
                            ENTER_STEP(this, CNOS_CONVERT)
                        }
                        HIDE_TEXT(this, "STWINFONT29", "font100")
                        return;
                    }
                }
                break;
            }
            break;
        case CNOS_CONVERT:
            switch (_st2) {
            case 0:
                {
                    igSmartPointer<beNDMWShopSelect00> message = beNDMWShopSelect00::_instantiateRefFromPool(OwnerAllocator(this));
                    message->bindContext(this, _insight, _playerNo, 0x5AC);
                    _subWindow->append(message.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case 1:
                if (CHILD_COUNT(this) == _nowProcKazu) break;
                {
                    igSmartPointer<beNDMWShopSelect01> yesNo = beNDMWShopSelect01::_instantiateRefFromPool(OwnerAllocator(this));
                    yesNo->bindContext(this, _insight, _playerNo, 0x5AD);
                    _subWindow->append(yesNo.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case 2:
                if (CHILD_COUNT(this) == _nowProcKazu) break;
                if (_retCode == ANSWER_YES) {
                    int bandRow;
                    int table;
                    int level;
                    unsigned int roll;
                    int band;
                    int rateSum;
                    int entryCount;
                    int entry;
                    beDataObjList *player;
                    beNDMWItemBase *device;
                    int row;
                    REQUEST_PLAYER(this)
                    player = (beDataObjList *)_messenger->getObject(0);
                    {
                        int bits = PlayerInt(player, "BIT")->_data;
                        beDataObjInt *money = PlayerInt(player, "BIT");
                        money->_data = bits - CNOS_PRICE;
                    }
                    UPDATE_SUBWINDOW(this)
                    device = ((beNDMWItemBase **)PlayerFolder(player, "DEVICEFOLDER")->_data)[_selectCursor];
                    level = PlayerInt(player, "LEVEL")->_data;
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
                    table = (int)_messenger->getObject(0);
                    /* Row band*100 holds the band's entry count; its entries follow it. */
                    bandRow = band * 100;
                    entryCount = ((beDataBase *)table)->getRecordInt(bandRow, "ID");
                    roll = ((beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()))->_system->_random.p->getNumber() % RATE_TOTAL;
                    rateSum = 0;
                    entry = 1;
                    if (entryCount > 0) {
                        do {
                            row = bandRow + entry;
                            rateSum += ((beDataBase *)table)->getRecordInt(row, "RATE");
                            if (rateSum >= (int)roll) {
                                int id = ((beDataBase *)table)->getRecordInt(row, "ID");
                                ((beDataBase *)table)->getRecordInt(row, "RANK");
                                device->_recNo = id;
                                break;
                            }
                            entry++;
                        } while (entryCount >= entry);
                    }
                }
                _retCode = _selectCursor;
                FIND_CHILD(convertedList, this, AsDeviceList)
                if (convertedList != 0) {
                    ENTER_STEP(this, CNOS_SELECT_DEVICE)
                    ENTER_PHASE(this, SELECT_WAIT_DECISION)
                    ENTER_PHASE(convertedList, DEVICE_LIST_RESELECT)
                    HIDE_TEXT(this, "STWINFONT29", "font100")
                    return;
                }
                break;
            }
            break;
        case CNOS_SHORT_OF_BITS:
            switch (_st2) {
            case 0:
                {
                    igSmartPointer<beNDMWShopSelect00> message = beNDMWShopSelect00::_instantiateRefFromPool(OwnerAllocator(this));
                    message->bindContext(this, _insight, _playerNo, 0x5AB);
                    _subWindow->append(message.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    ENTER_STEP(this, CNOS_CLOSE_LIST)
                    return;
                }
                break;
            }
            break;
        case CNOS_CLOSE_LIST:
            FIND_CHILD(closingList, this, AsDeviceList)
            switch (_st2) {
            case 0:
                if (closingList != 0) {
                    ENTER_STATE(closingList, SHOP_STATE_CLOSE)
                }
                NEXT_PHASE(this)
                return;
            case 1:
                if (closingList == 0) {
                    NEXT_STATE(this)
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
        NEXT_STATE(this)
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
    const igObjectList *heldDisks;
    int conItems;
    int row;
    int cost;
    int totalPrice;
    beDataObjList *player;
    int heldCount;
    int slot;
    int bits;
    beDataObjInt *money;
    const igObjectList *ownedDisks;
    int ownedSlot;
    beNDMWItemDisk *disk;
    beNDMWItemDisk *ownedDisk;
    const char **font;

    switch (_st0) {
    case SHOP_STATE_OPEN:
        playQueuedModelClose();
        _modelCloseInfoNameList->removeAll();
        _modelCloseRamNoList->removeAll();
        _modelCloseSeqNameList->removeAll();
        clearQueuedText();
        NEXT_STATE(this)
        ENTER_STEP(this, DISK_MENU)
    case SHOP_STATE_RUN:
        switch (_st1) {
        case DISK_MENU:
            switch (_st2) {
            case 0:
                {
                    igSmartPointer<beNDMWShopSelect01> menu = beNDMWShopSelect01::_instantiateRefFromPool(OwnerAllocator(this));
                    menu->bindContext(this, _insight, _playerNo, 0x60E);
                    _subWindow->append(menu.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    switch (_retCode) {
                    case DISK_MENU_BUY:
                        ENTER_STEP(this, DISK_LIST)
                        _cursor = 0;
                        return;
                    case DISK_MENU_SELL:
                        ENTER_STEP(this, DISK_SELL)
                        return;
                    case DISK_MENU_EXIT:
                    default:
                        NEXT_STATE(this)
                        return;
                    }
                }
                break;
            }
            break;
        case DISK_LIST:
            switch (_st2) {
            case LIST_PRESENT:
                presentModelAtOrigin("j_shwin", 0, "SQ_WAIT", "SQ_CLOSE");
                presentModel("i_stcursorleft", 0, "SQ_HIDE", "SQ_CLOSE", igVec3f(-146.0f, 25.0f, 0.0f));
                presentModel("i_stcursorright", 0, "SQ_HIDE", "SQ_CLOSE", igVec3f(236.0f, 25.0f, 0.0f));
                _messenger->sendNamed("DATABASE", "conItem", 0, "GETDATABASE");
                conItems = (int)_messenger->getObject(0);
                _textCloseTypeList->append("STWINFONT13");
                _textCloseNameList->append(g_fontNames[0]);
                runMessageScript("txt_shop.lua", 0x5DD);
                row = 0;
                font = g_fontNames;
                do {
                    queueText("STWINFONT14", *font, ((beDataBase *)conItems)->getRecordString(row, "NAME"), "LEFT");
                    queueNumberText("STWINFONT17", *font, ((beDataBase *)conItems)->getRecordInt(row, "HANBAI"), "RIGHT");
                    row += 1;
                    font += 1;
                } while (row < DISK_ROWS);
                queueText("STWINFONT29", g_fontNames[0], " ", "LEFT");
                NEXT_PHASE(this)
            case LIST_SELECT:
                moveRowCursor(-1);
                _messenger->sendNamed("MODELCTRL", "j_shwin", 0, "SQ_CWINOPEN");
                {
                    igSmartPointer<beNDMWStatusSelectE1> select = beNDMWStatusSelectE1::_instantiateRefFromPool(OwnerAllocator(this));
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
                NEXT_PHASE(this)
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
                NEXT_PHASE(this)
                _st3 = _retCode;
            case LIST_WAIT:
                if (CHILD_COUNT(this) == _nowProcKazu) {
                    if (_retCode != -1) {
                        if (_retCode != _st3) {
                            ENTER_PHASE(this, LIST_DESCRIBE)
                            return;
                        }
                    }
                } else {
                    if (_retCode != -1) {
                        _cursor = _retCode;
                        moveRowCursor(_cursor);
                        _conItemNo = _retCode;
                        REQUEST_PLAYER(this)
                        heldDisks = PlayerFolder((beDataObjList *)_messenger->getObject(0), "DISKFOLDER");
                        heldCount = 0;
                        slot = 0;
                        if (0 < heldDisks->_count) {
                            do {
                                disk = ((beNDMWItemDisk **)heldDisks->_data)[slot];
                                if (disk != 0 && _conItemNo == disk->_recNo) {
                                    heldCount = DiskCount(disk);
                                    break;
                                }
                                slot += 1;
                            } while (slot < heldDisks->_count);
                        }
                        if (heldCount == DISK_STACK_MAX) {
                            ENTER_STEP(this, DISK_NOTICE)
                            _st3 = 0x623;
                            return;
                        }
                        ENTER_STEP(this, DISK_QUANTITY)
                        _diskCnt = heldCount;
                        return;
                    }
                    ENTER_STATE(this, SHOP_STATE_OPEN)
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
                    igSmartPointer<beNDMWShopSelect52> quantity = beNDMWShopSelect52::_instantiateRefFromPool(OwnerAllocator(this));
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
                NEXT_PHASE(this)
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
                        ENTER_STEP(this, DISK_PURCHASE)
                        _st3 = (DISK_STACK_MAX - _diskCnt) - _retCode;
                        return;
                    case -1:
                        hideQuantity();
                        ENTER_STEP(this, DISK_LIST)
                        ENTER_PHASE(this, LIST_SELECT)
                    }
                    return;
                }
                break;
            }
            break;
        case DISK_PURCHASE:
            switch (_st2) {
            case PURCHASE_CHECK_BITS:
                _messenger->sendNamed("DATABASE", "conItem", 0, "GETDATABASE");
                _tanka = ((beDataBase *)(_messenger->getObject(0)))->getRecordInt(_conItemNo, "HANBAI");
                _kazu = _st3;
                cost = _tanka * _kazu;
                REQUEST_PLAYER(this)
                if (cost <= PlayerInt((beDataObjList *)_messenger->getObject(0), "BIT")->_data) {
                    NEXT_PHASE(this)
                    return;
                }
                ENTER_STEP(this, DISK_NOTICE)
                _st3 = 0x622;
                return;
            case PURCHASE_ANNOUNCE:
                {
                    igSmartPointer<beNDMWShopSelect00> message = beNDMWShopSelect00::_instantiateRefFromPool(OwnerAllocator(this));
                    message->bindContext(this, _insight, _playerNo, 0x613);
                    _subWindow->append(message.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case PURCHASE_CONFIRM:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    {
                        igSmartPointer<beNDMWShopSelect01> yesNo = beNDMWShopSelect01::_instantiateRefFromPool(OwnerAllocator(this));
                        yesNo->bindContext(this, _insight, _playerNo, 0x614);
                        _subWindow->append(yesNo.p);
                    }
                    _nowProcKazu = CHILD_COUNT(this);
                    NEXT_PHASE(this)
                    return;
                }
                break;
            case PURCHASE_APPLY:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    hideQuantity();
                    switch (_retCode) {
                    case ANSWER_YES:
                        totalPrice = _tanka * _kazu;
                        REQUEST_PLAYER(this)
                        player = (beDataObjList *)_messenger->getObject(0);
                        bits = PlayerInt(player, "BIT")->_data;
                        money = PlayerInt(player, "BIT");
                        money->_data = bits - totalPrice;
                        UPDATE_SUBWINDOW(this)
                        ownedDisks = PlayerFolder(player, "DISKFOLDER");
                        ownedSlot = 0;
                        if (0 < ownedDisks->_count) {
                            do {
                                ownedDisk = ((beNDMWItemDisk **)ownedDisks->_data)[ownedSlot];
                                if (ownedDisk != 0 && _conItemNo == ownedDisk->_recNo) {
                                    ownedDisk->_kazu = DiskCount(ownedDisk) + _kazu;
                                    break;
                                }
                                ownedSlot += 1;
                            } while (ownedSlot < ownedDisks->_count);
                        }
                        break;
                    case ANSWER_NO:
                    default:
                        break;
                    }
                    ENTER_STEP(this, DISK_LIST)
                    ENTER_PHASE(this, LIST_SELECT)
                    return;
                }
                break;
            }
            break;
        case DISK_NOTICE:
            switch (_st2) {
            case 0:
                {
                    igSmartPointer<beNDMWShopSelect00> message = beNDMWShopSelect00::_instantiateRefFromPool(OwnerAllocator(this));
                    message->bindContext(this, _insight, _playerNo, _st3);
                    _subWindow->append(message.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    hideQuantity();
                    ENTER_STEP(this, DISK_LIST)
                    return;
                }
                break;
            }
            break;
        case DISK_SELL:
            switch (_st2) {
            case 0:
                {
                    igSmartPointer<beNDMWShopCtrlSell> sell = beNDMWShopCtrlSell::_instantiateRefFromPool(OwnerAllocator(this));
                    sell->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(sell.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    ENTER_STEP(this, DISK_MENU)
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
        NEXT_STATE(this)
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
    int conItems;
    int quantity;
    int unitPrice;

    _messenger->sendNamed("DATABASE", "conItem", 0, "GETDATABASE");
    conItems = (int)_messenger->getObject(0);
    quantity = (DISK_STACK_MAX - _diskCnt) - _retCode;
    unitPrice = ((beDataBase *)conItems)->getRecordInt(_conItemNo, "HANBAI");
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
    HIDE_TEXT(this, "STWINFONT32", "font020")
    HIDE_TEXT(this, "STWINFONT32", "font010")
    HIDE_TEXT(this, "STWINFONT32", "font021")
}

/* Moves the disk list's row cursor model to `row` (generating it on first use), or closes it
 * for a negative row. */
void beNDMWShopCtrl50::moveRowCursor(int row) {
    RowCursorSequences rowSequences;
    if (row > -1) {
        rowSequences = g_diskListCursorSequences;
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
        NEXT_STATE(this);
        ENTER_STEP(this, JUNK_STEP_MENU);
    case SHOP_STATE_RUN:
        switch (_st1) {
        case JUNK_STEP_MENU:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect01> menu = beNDMWShopSelect01::_instantiateRefFromPool(OwnerAllocator(this));
                    menu->bindContext(this, _insight, _playerNo, 0x79e);
                    _subWindow->append(menu.p);
                    menu->_startPoint = _junkMenu;
                    igSmartPointer<igBoolList> enabled = igBoolList::_instantiateRefFromPool(OwnerAllocator(this));
                    if (_totalGift >= JUNK_GIFT_MAX) {
                        BoolList_Append(enabled, false);
                    } else {
                        BoolList_Append(enabled, true);
                    }
                    if (_junkItemList->_count <= 0) {
                        BoolList_Append(enabled, false);
                    } else {
                        BoolList_Append(enabled, true);
                    }
                    BoolList_Append(enabled, true);
                    int i;
                    for (i = 0; i < enabled->_count; i++) {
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
                NEXT_PHASE(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    {
                        int i;
                        for (i = 0; i < JUNK_MENU_CHOICES; i++) {
                            _messenger->selectGroup("TEXTCTL");
                            _messenger->appendString("STWINFONT29");
                            _messenger->appendString(g_fontNames[i]);
                            _messenger->dispatchSelected("DEFAULTCOLOR");
                        }
                    }
                    switch (_retCode) {
                    case JUNK_CHOICE_DONATE:
                        _junkMenu = JUNK_CHOICE_DONATE;
                        ENTER_STEP(this, JUNK_STEP_DONATE);
                        return;
                    case JUNK_CHOICE_BUY:
                        _junkMenu = JUNK_CHOICE_BUY;
                        ENTER_STEP(this, JUNK_STEP_BUY);
                        return;
                    default:
                    case JUNK_CHOICE_LEAVE:
                        NEXT_STATE(this);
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
                    igSmartPointer<beNDMWShopCtrlEditBit> amount = beNDMWShopCtrlEditBit::_instantiateRefFromPool(OwnerAllocator(this));
                    amount->bindContext(this, _insight, _playerNo, EDITBIT_MODE_DONATE);
                    _subWindow->append(amount.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    if (_retCode != RET_CANCEL) {
                        igIntList *counters;
                        _messenger->sendGroup("GAMERAM", "GETCOMMON");
                        counters = (igIntList *)((beDataObjList *)_messenger->getObject(0))->searchIntList("COUNTER")->_data;
                        {
                            int count = counters->_count;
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
                        ENTER_STEP(this, JUNK_STEP_MENU);
                        {
                            int thresholds[] = { 1000, 6000, 26000, 86000, 206000, 456000, 956000, 1956000, 3956000, -1 };
                            int *threshold = thresholds;
                            if (*threshold != -1) {
                                do {
                                    if (_totalGift < *threshold && counters->get(COUNTER_JUNK_GIFT) >= *threshold) {
                                        ((beLua *)_insight->getManagerByType(beLua::getClassMeta()))->runNamedChunk("junkexit.lua", "stagML13/lua");
                                        ENTER_STEP(this, JUNK_STEP_FAREWELL);
                                        return;
                                    }
                                    threshold++;
                                } while (*threshold != -1);
                            }
                        }
                    } else {
                        ENTER_STEP(this, JUNK_STEP_MENU);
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
                    igSmartPointer<beNDMWShopCtrlSales> sales = beNDMWShopCtrlSales::_instantiateRefFromPool(OwnerAllocator(this));
                    sales->bindContext(this, _insight, _playerNo, SUBWND_MODE_JUNK);
                    _subWindow->append(sales.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    ENTER_STEP(this, JUNK_STEP_MENU);
                    return;
                }
                break;
            }
            break;
        case JUNK_STEP_FAREWELL:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect00> message = beNDMWShopSelect00::_instantiateRefFromPool(OwnerAllocator(this));
                    message->bindContext(this, _insight, _playerNo, 0x7b2);
                    _subWindow->append(message.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    NEXT_STATE(this);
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
        NEXT_STATE(this);
        return;
    case SHOP_STATE_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* Reads the count again instead of reusing a value already loaded. */
static inline int countOf(const igIntList *l) { return l->_count; }

enum CardSetupStep { CARD_SETUP_PRESENT, CARD_SETUP_TITLES };
enum CardStep { CARD_STEP_WAIT_OPEN, CARD_STEP_MENU, CARD_STEP_PICK_PLAYER, CARD_STEP_PLAYER_MENU };
enum CardMenuChoice { CARD_CHOICE_ENTER, CARD_CHOICE_LEAVE };

void beNDMWShopCtrlA0::update() {
    int i;

    switch (_st0) {
    case SHOP_STATE_OPEN:
        switch (_st1) {
        case CARD_SETUP_PRESENT:
            presentModelAtOrigin("j_shback", 0, "SQ_OPENCARD", "SQ_CLOSE");
            presentModelAtOrigin("i_bgclear", 0, "SQ_OPEN", "SQ_CLOSE");
            NEXT_STEP(this);
            return;
        case CARD_SETUP_TITLES:
            _messenger->selectReceivers("MODELCTRL", "j_shback", 0);
            _messenger->appendString("SQ_OPENCARD");
            _messenger->dispatchSelected("ISSEQNAME");
            if (_messenger->getBool(0) != 1) {
                {
                    igSmartPointer<beNDMWShopTitle03> shopTitle(beNDMWShopTitle03::_instantiateRefFromPool(OwnerAllocator(this)));
                    shopTitle->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(shopTitle.p);
                }
                {
                    igSmartPointer<beNDMWStatusTitle03> account(beNDMWStatusTitle03::_instantiateRefFromPool(OwnerAllocator(this)));
                    account->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(account.p);
                    _account = account;
                    _account->setCancelPromptEnabled(0);
                }
                {
                    igSmartPointer<beNDMWShopTitle01> serviceTitle(beNDMWShopTitle01::_instantiateRefFromPool(OwnerAllocator(this)));
                    serviceTitle->bindContext(this, _insight, _playerNo, _entCode);
                    _subWindow->append(serviceTitle.p);
                }
                for (i = 0; i < MAX_PLAYERS; i++) {
                    _messenger->selectGroup("GAMERAM");
                    _messenger->appendInt(i);
                    _messenger->dispatchSelected("GETPLAYER");
                    if (((beDataObjList *)_messenger->getObject(0))->searchBool("ISUSE")->_data != 0) {
                        _playerNoList->append(i);
                    }
                }
                {
                    igSmartPointer<beNDMWStatusTitle01> playerTitle(beNDMWStatusTitle01::_instantiateRefFromPool(OwnerAllocator(this)));
                    playerTitle->bindContext(this, _insight, _playerNo, 1);
                    _subWindow->append(playerTitle.p);
                }
                NEXT_STATE(this);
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
                ENTER_STEP(this, CARD_STEP_MENU);
                return;
            }
            break;
        case CARD_STEP_MENU:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect02> menu(beNDMWShopSelect02::_instantiateRefFromPool(OwnerAllocator(this)));
                    menu->bindContext(this, _insight, _playerNo, 0x7D3);
                    _subWindow->append(menu.p);
                    _account->setCancelPromptEnabled(0);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    switch (_retCode) {
                    case CARD_CHOICE_ENTER:
                        ENTER_STEP(this, CARD_STEP_PICK_PLAYER);
                        return;
                    default:
                    case CARD_CHOICE_LEAVE:
                        NEXT_STATE(this);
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
                    igSmartPointer<beNDMWShopSelect02> picker(beNDMWShopSelect02::_instantiateRefFromPool(OwnerAllocator(this)));
                    picker->bindContext(this, _insight, _playerNo, -1);
                    _subWindow->append(picker.p);
                    {
                        int j;
                        for (j = 0; j < _playerNoList->_count; j++) {
                            picker->_playerNoList->append(_playerNoList->get(j));
                        }
                    }
                }
                _account->setCancelPromptEnabled(1);
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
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
                            igSmartPointer<beNDMWShopCtrlA1> playerMenu(beNDMWShopCtrlA1::_instantiateRefFromPool(OwnerAllocator(this)));
                            playerMenu.p->bindContext(this, _insight, _playerNoList->get(_retCode), 0);
                            _subWindow->append(playerMenu.p);
                        }
                        _nowProcKazu = CHILD_COUNT(this);
                        ENTER_STEP(this, CARD_STEP_PLAYER_MENU);
                        return;
                    default:
                        ENTER_STEP(this, CARD_STEP_MENU);
                        return;
                    }
                }
                break;
            }
            break;
        case CARD_STEP_PLAYER_MENU:
            if (CHILD_COUNT(this) != _nowProcKazu) {
                ENTER_STEP(this, CARD_STEP_PICK_PLAYER);
                return;
            }
            break;
        }
        break;
    case SHOP_STATE_CLOSE:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        NEXT_STATE(this);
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
    const igObjectList *disks;
    int boosters;
    int i;
    beNDMWItemDisk *disk;
    switch (_st0) {
    case SHOP_STATE_OPEN:
        _st0 = CurrentState(this) + 1;
        _st3 = 0;
        _st2 = 0;
        _st1 = 0;
        ENTER_STEP(this, CARD_PLAYER_STEP_MENU);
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
                    igSmartPointer<beNDMWShopSelect02> menu = beNDMWShopSelect02::_instantiateRefFromPool(OwnerAllocator(this));
                    menu->bindContext(this, _insight, _playerNo, 0x7D5);
                    _subWindow->append(menu.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    switch (_retCode) {
                    case CARD_PLAYER_CHOICE_BOOSTER:
                        ENTER_STEP(this, CARD_PLAYER_STEP_BOOSTER);
                        return;
                    case CARD_PLAYER_CHOICE_ALBUM:
                        ENTER_STEP(this, CARD_PLAYER_STEP_ALBUM);
                        return;
                    default:
                        NEXT_STATE(this);
                        return;
                    }
                }
                break;
            }
            break;
        case CARD_PLAYER_STEP_BOOSTER:
            switch (_st2) {
            case CHILD_OPEN:
                _messenger->selectGroup("GAMERAM");
                _messenger->appendInt(_playerNo);
                _messenger->dispatchSelected("GETPLAYER");
                disks = ((beDataObjList *)_messenger->getObject(0))->searchObjectList("DISKFOLDER")->_data;
                boosters = 0;
                i = 0;
                while (i < disks->_count) {
                    disk = ((beNDMWItemDisk **)disks->_data)[i];
                    if (disk != 0 && disk->_recNo == CARD_BOOSTER_REC_NO) {
                        boosters = DiskCount(disk);
                        break;
                    }
                    i++;
                }
                if (boosters > 0) {
                    igSmartPointer<beNDMWShopCtrlA2> opener = beNDMWShopCtrlA2::_instantiateRefFromPool(OwnerAllocator(this));
                    opener->bindContext(this, _insight, _playerNo, boosters);
                    _subWindow->append(opener.p);
                } else {
                    igSmartPointer<beNDMWShopSelect03> message = beNDMWShopSelect03::_instantiateRefFromPool(OwnerAllocator(this));
                    message->bindContext(this, _insight, _playerNo, 0x7D7);
                    _subWindow->append(message.p);
                    _messenger->selectGroup("SOUND");
                    _messenger->appendString("CURSOR_NG");
                    _messenger->dispatchSelected("PLAY");
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    switch (_retCode) {
                    case CARD_PLAYER_STEP_ALBUM:
                        ENTER_STEP(this, CARD_PLAYER_STEP_ALBUM);
                        return;
                    case CARD_PLAYER_STEP_MENU:
                        ENTER_STEP(this, CARD_PLAYER_STEP_MENU);
                        return;
                    default:
                    case 0:
                        ENTER_STEP(this, CARD_PLAYER_STEP_MENU);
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
                    igSmartPointer<beNDMWShopSelectA0> pager = beNDMWShopSelectA0::_instantiateRefFromPool(OwnerAllocator(this));
                    pager->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(pager.p);
                }
                showFirstAlbumPage();
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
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
                NEXT_PHASE(this);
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
                    ENTER_STEP(this, CARD_PLAYER_STEP_MENU);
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
        NEXT_STATE(this);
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

/* Pooled strings keep their reference count in the word before the text and their chunk header
 * in the word before that. */
static inline void RetainString(const char *text)
{
    if (text) ((int *)text)[-1] = ((int *)text)[-1] + 1;
}

/* Stores a retained `name` into slot `index` of the igStringRefList held in `listField`. */
static inline void StringList_SetRetained(int listField, int index, const igStringRef &name)
{
    igStringRefList *list = (igStringRefList *)listField;
    int count = list->_count;
    if (count != 0 && index >= 0 && index < count) {
        const char **slot = &((const char **)list->_data)[index];
        RetainString(name.p);
        ReleaseString(*slot);
        *slot = name.p;
    }
}

static inline void IntList_SetAt(int listField, int index, const int &value)
{
    igIntList *list = (igIntList *)listField;
    int count = list->_count;
    if (count != 0 && index >= 0 && index < count) ((int *)list->_data)[index] = value;
}

/* The album shows CARDS_PER_PAGE cards a page: models at ram number 0 for owned cards, the blank
 * card j_shcard00 at the slot's own ram number otherwise. */
enum { CARDS_PER_PAGE = 6, ALBUM_PAGES = 9, CARD_COUNT = 50, LAST_CARD_NO = CARD_COUNT - 1 };
/* _cardRamNoList entry of a slot with no model. */
enum { NO_MODEL = -1 };

void beNDMWShopCtrlA1::showFirstAlbumPage() {
    igBoolList *owned;
    int database;
    int slot;
    _messenger->selectGroup("GAMERAM");
    _messenger->appendInt(_playerNo);
    _messenger->dispatchSelected("GETPLAYER");
    owned = ((beDataObjList *)_messenger->getObject(0))->searchBoolList("CARDLIST")->_data;
    _messenger->sendNamed("DATABASE", "card", 0, "GETDATABASE");
    if (_messenger->getObjectCount() > 0) {
        database = (int)_messenger->getObject(0);
    } else {
        return;
    }
    for (slot = 0; slot < CARDS_PER_PAGE; slot++) {
        /* Both lookups are repeated below; these results are unused. */
        ((beDataBase *)database)->getRecordString(slot, "CARDINFO");
        ((beDataBase *)database)->getRecordString(slot, "SQALBUM");
        if (*(owned->_data + slot) != 0) {
            igStringRef name(((beDataBase *)database)->getRecordString(slot, "CARDINFO"));
            presentModelAtOrigin(name.p, 0, ((beDataBase *)database)->getRecordString(slot, "SQALBUM"), 0);
            _cardInfoList->append(name);
            _cardRamNoList->append(0);
        } else {
            presentModelAtOrigin("j_shcard00", slot, ((beDataBase *)database)->getRecordString(slot, "SQALBUM"), 0);
            _cardInfoList->append("j_shcard00");
            _cardRamNoList->append(slot);
        }
    }
}

void beNDMWShopCtrlA1::showAlbumPage() {
    char pageText[2];
    igBoolList *owned;
    int page;
    int database;
    int slot;
    _messenger->selectGroup("GAMERAM");
    _messenger->appendInt(_playerNo);
    _messenger->dispatchSelected("GETPLAYER");
    owned = ((beDataObjList *)_messenger->getObject(0))->searchBoolList("CARDLIST")->_data;
    page = _retCode;
    _messenger->sendNamed("DATABASE", "card", 0, "GETDATABASE");
    if (_messenger->getObjectCount() > 0) {
        database = (int)_messenger->getObject(0);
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
        for (slot = 0; slot < CARDS_PER_PAGE; slot++) {
            igStringRef shown = _cardInfoList->get(slot);
            int cardNo = page * CARDS_PER_PAGE + slot;
            int ramNo = _cardRamNoList->get(slot);
            if (cardNo > LAST_CARD_NO) {
                sendModelSequence(shown.p, ramNo, "SQ_CLOSE");
                StringList_SetRetained((int)_cardInfoList.p, slot, igStringRef("blank"));
                IntList_SetAt((int)_cardRamNoList.p, slot, NO_MODEL);
            } else if (*(owned->_data + cardNo) != 0) {
                if (ramNo != NO_MODEL) sendModelSequence(shown.p, ramNo, "SQ_CLOSE");
                igStringRef name(((beDataBase *)database)->getRecordString(cardNo, "CARDINFO"));
                presentModelAtOrigin(name.p, 0, ((beDataBase *)database)->getRecordString(cardNo, "SQALBUM"), 0);
                StringList_SetRetained((int)_cardInfoList.p, slot, name);
                IntList_SetAt((int)_cardRamNoList.p, slot, 0);
            } else {
                if (ramNo != NO_MODEL) {
                    if (strcmp(shown.p, "j_shcard00") == 0)
                        continue;
                    sendModelSequence(shown.p, ramNo, "SQ_CLOSE");
                }
                presentModelAtOrigin("j_shcard00", slot, ((beDataBase *)database)->getRecordString(slot, "SQALBUM"), 0);
                StringList_SetRetained((int)_cardInfoList.p, slot, igStringRef("j_shcard00"));
                IntList_SetAt((int)_cardRamNoList.p, slot, slot);
            }
        }
        break;
    }
}

void beNDMWShopCtrlA1::closeAlbumPage() {
    igStringRefList *names;
    igStringRefList *cleared;
    int count;
    int slot;
    int index;

    names = _cardInfoList;
    for (slot = 0; slot < names->_count; slot++) {
        {
            igStringRef name = names->get(slot);
            int ramNo = _cardRamNoList->get(slot);
            if (ramNo != NO_MODEL) {
                sendModelSequence(name.p, ramNo, "SQ_CLOSE");
            }
        }
        names = _cardInfoList;
    }
    cleared = (igStringRefList *)names;
    count = cleared->_count;
    for (index = 0; index < count; index++) {
        const char **entry = &((const char **)cleared->_data)[index];
        const char *empty = EmptyString();
        ReleaseString(*entry);
        *entry = empty;
    }
    cleared->_count = 0;
    _cardRamNoList->_count = 0;
}

/* Replaces every entry of a string list with the pool's interned null string and empties the list. */
#define CLEAR_STRING_LIST(list) (list)->removeAll();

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
#define EVOLUTION_AT(list, index) (((beNDMWShinkaObject **)(list)->_data)[index])

/* The two text-element names of one stat row: its label and its value. */
struct StatRowNames {
    const char *label;
    const char *value;
};

/* The booster-pack window: shows the player's unopened packs, offers to open one and deals three
 * cards drawn by their KAKURITSU weights into the player's CARDLIST. */
void beNDMWShopCtrlA2::update() {
    const char *packSequence;
    unsigned cardRolls[BOOSTER_PACK_CARDS];
    BoosterCardTexts cardTextNames;
    BoosterCardTexts cardModelSequences;
    BoosterCardTexts cardTextNamesToReset;
    beDataObjList *player;
    beNDMWStatus *status;
    int bestRarity;
    int i;
    switch (_st0) {
    case SHOP_STATE_OPEN:
        _st0 = CurrentState(this) + 1;
        _st3 = 0;
        _st2 = 0;
        _st1 = 0;
        ENTER_STEP(this, BOOSTER_STEP_OFFER);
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
                    igSmartPointer<beNDMWShopSelect03> description = beNDMWShopSelect03::_instantiateRefFromPool(OwnerAllocator(this));
                    description->bindContext(this, _insight, _playerNo, 0x7DD);
                    _subWindow->append(description.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
            case OFFER_WAIT_DESCRIPTION:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    NEXT_PHASE(this);
                }
                break;
            case OFFER_ASK:
                {
                    igSmartPointer<beNDMWShopSelect02> question = beNDMWShopSelect02::_instantiateRefFromPool(OwnerAllocator(this));
                    question->bindContext(this, _insight, _playerNo, 0x7D8);
                    _subWindow->append(question.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
            case OFFER_WAIT_ANSWER:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    switch (_retCode) {
                    case BOOSTER_CHOICE_OPEN:
                        playQueuedModelClose();
                        CLEAR_STRING_LIST(_modelCloseInfoNameList)
                        _modelCloseRamNoList->_count = 0;
                        CLEAR_STRING_LIST(_modelCloseSeqNameList)
                        ENTER_STEP(this, BOOSTER_STEP_OPEN_PACK);
                        return;
                    case BOOSTER_CHOICE_ALBUM:
                        _mother->_retCode = BOOSTER_RESULT_ALBUM;
                        NEXT_STATE(this);
                        return;
                    default:
                        _mother->_retCode = BOOSTER_RESULT_MENU;
                        NEXT_STATE(this);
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
                    igSmartPointer<beNDMWShopSelect03> result = beNDMWShopSelect03::_instantiateRefFromPool(OwnerAllocator(this));
                    result->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(result.p);
                    SEND_PLAYER_MESSAGE(this, "GAMERAM", "GETPLAYER");
                    player = (beDataObjList *)_messenger->getObject(0);
                    {
                        const igObjectList *disks = player->searchObjectList("DISKFOLDER")->_data.p;
                        int slot;
                        for (slot = 0; slot < disks->_count; slot++) {
                            beNDMWItemDisk *disk = ((beNDMWItemDisk **)disks->_data)[slot];
                            if (disk != 0 && disk->_recNo == BOOSTER_PACK_REC_NO) {
                                if (DiskCount(disk) > 0) disk->_kazu = DiskCount(disk) - 1;
                                break;
                            }
                        }
                    }
                    _messenger->sendNamed("DATABASE", "card", 0, "GETDATABASE");
                    {
                        int cards = (int)_messenger->getObject(0);
                        status = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
                        bestRarity = 0;
                        cardTextNames = g_boosterCardNameTexts;
                        cardModelSequences = g_boosterCardOpenSequences;
                        for (i = 0; i < BOOSTER_PACK_CARDS; i++) {
                            bool drawn;
                            int chance;
                            int cardNo;
                            int cardCount;
                            cardRolls[i] = (status->_system->_random.p->getNumber() % CARD_CHANCE_SCALE) * CARD_CHANCE_SCALE;
                            drawn = 0;
                            chance = 0;
                            cardNo = 0;
                            cardCount = ((beDataBase *)cards)->getRecordCount();
                            for (; cardNo < cardCount; cardNo++) {
                                chance += ((beDataBase *)cards)->getRecordInt(cardNo, "KAKURITSU") * CARD_CHANCE_SCALE;
                                if (cardRolls[i] < (unsigned)chance) { drawn = 1; break; }
                            }
                            if (drawn == 0) cardNo = cardCount - 1;
                            {
                                igBoolList *obtainedCards = player->searchBoolList("CARDLIST")->_data;
                                BoolList_Set(obtainedCards, cardNo, true);
                            }
                            if (bestRarity < ((beDataBase *)cards)->getRecordInt(cardNo, "RARE")) bestRarity = ((beDataBase *)cards)->getRecordInt(cardNo, "RARE");
                            result.get()->queueText("TALKFONT01", cardTextNames.text[i], ((beDataBase *)cards)->getRecordString(cardNo, "NAME"), "LEFT");
                            result.p->presentModelAtOrigin(((beDataBase *)cards)->getRecordString(cardNo, "CARDINFO"), i, cardModelSequences.text[i], "SQ_CLOSE");
                            {
                                float red, green, blue;
                                switch (((beDataBase *)cards)->getRecordInt(cardNo, "RARE")) {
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
                NEXT_PHASE(this);
            case OPEN_WAIT_RESULT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    int k;
                    cardTextNamesToReset = g_boosterCardNameTextsReset;
                    for (k = 0; k < BOOSTER_PACK_CARDS; k++) {
                        _messenger->selectGroup("TEXTCTL");
                        _messenger->appendString("TALKFONT01");
                        _messenger->appendString(cardTextNamesToReset.text[k]);
                        _messenger->dispatchSelected("DEFAULTCOLOR");
                    }
                    _mother->_retCode = BOOSTER_RESULT_MENU;
                    NEXT_STATE(this);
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
        NEXT_STATE(this);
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
    beNDMWShinkaObject *evolution;
    int currentSpecies;

    switch (_st0) {
    case SHOP_STATE_OPEN:
        switch (_st1) {
        case EVOLVE_OPEN_MESSAGE_WINDOW:
            presentModelAtOrigin("i_messwn", 0, "SQ_STOPEN", "SQ_STCLOSE");
            NEXT_STEP(this);
        case EVOLVE_SET_UP_LIST:
            _messenger->selectReceivers("MODELCTRL", "i_messwn", 0);
            _messenger->appendString("SQ_STOPEN");
            _messenger->dispatchSelected("ISSEQNAME");
            if (_messenger->getBool(0) != 1) {
                _shinkaCtrl->setup(_insight, _playerNo);
                if (EvolutionList(this)->_count > EVOLVE_PAGE_ROWS) {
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
                APPEND_INTERNED(_textCloseTypeList, "STWINFONT29");
                APPEND_INTERNED(_textCloseNameList, "font100");
                runMessageScript("txt_shop.lua", 0x4E6);
                APPEND_INTERNED(_textCloseTypeList, "STWINFONT37");
                APPEND_INTERNED(_textCloseNameList, g_fontNames[0]);
                APPEND_INTERNED(_textCloseTypeList, "STWINFONT37");
                APPEND_INTERNED(_textCloseNameList, g_fontNames[1]);
                runMessageScript("txt_shop.lua", 0x4C2);
                {
                    int row;
                    const char **rowName;
                    for (row = 0, rowName = g_fontNames; row < EVOLVE_PAGE_ROWS; row++, rowName++) {
                        queueText("STWINFONT20", *rowName, " ", "LEFT");
                        queueText("STWINFONT43", *rowName, " ", "LEFT");
                        queueText("STWINFONT21", *rowName, " ", "RIGHT");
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
                NEXT_STATE(this);
                ENTER_STEP(this, EVOLVE_STEP_OPEN_LIST);
                return;
            }
            break;
        }
        break;
    case SHOP_STATE_RUN:
        switch (_st1) {
        case EVOLVE_STEP_OPEN_LIST:
            {
                igSmartPointer<beNDMWStatusSelectE1> selector = beNDMWStatusSelectE1::_instantiateRefFromPool(OwnerAllocator(this));
                selector->bindContext(this, _insight, _playerNo, 0);
                _subWindow->append(selector.p);
                {
                    float *offset = selector->_offsetPos.vec;
                    offset[0] = -283.0f;
                    offset[1] = 92.0f;
                    offset[2] = 0.0f;
                    selector->_startPoint = _cursor;
                    count = EvolutionList(this)->_count;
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
            NEXT_STEP(this);
            _retCode = _cursor;
            refreshText(1, 0);
        case EVOLVE_STEP_SHOW_SELECTION:
            if (_retCode != -1) {
                refreshText(0, 1);
            }
            NEXT_STEP(this);
            _st3 = _retCode;
        case EVOLVE_STEP_SELECT:
            if (CHILD_COUNT(this) == _nowProcKazu) {
                if (_retCode != -1) {
                    if (_st3 != _retCode) {
                        ENTER_STEP(this, EVOLVE_STEP_SHOW_SELECTION);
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
                                ENTER_STATE(selector, SELECT_STATE_RELOAD_TO_TOP);
                                count = EvolutionList(this)->_count;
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
                                ENTER_STEP(this, EVOLVE_STEP_SHOW_SELECTION);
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
                    NEXT_STATE(this);
                    return;
                default:
                    _cursor = _retCode;
                    evolution = EVOLUTION_AT(EvolutionList(this), _cursor + _nowPage * EVOLVE_PAGE_ROWS);
                    currentSpecies = GetPlayer(this)->searchInt("DIGIMONNO")->_data;
                    _messenger->selectGroup("GAMERAM");
                    _messenger->appendInt(_playerNo);
                    _messenger->appendInt(evolution->_id);
                    _messenger->dispatchSelected("WEAPONEQUIPCHECK");
                    if (currentSpecies == evolution->_id) {
                        ENTER_STEP(this, EVOLVE_STEP_REFUSE);
                        _st2 = REFUSE_CURRENT_SPECIES;
                        _st3 = REFUSE_SHOW_MESSAGE;
                        PLAY_CURSOR_NG(this);
                        return;
                    }
                    if (_messenger->getBool(0) == 0) {
                        ENTER_STEP(this, EVOLVE_STEP_REFUSE);
                        _st2 = REFUSE_EQUIPMENT;
                        _st3 = REFUSE_SHOW_MESSAGE;
                        PLAY_CURSOR_NG(this);
                        return;
                    }
                    ENTER_STEP(this, EVOLVE_STEP_CONFIRM);
                    return;
                }
            }
            break;
        case EVOLVE_STEP_CONFIRM:
            switch (_st2) {
            case CONFIRM_ASK:
                {
                    igSmartPointer<beNDMWShopSelect01> question = beNDMWShopSelect01::_instantiateRefFromPool(OwnerAllocator(this));
                    question->bindContext(this, _insight, _playerNo, 0x4E7);
                    _subWindow->append(question.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
            case CONFIRM_WAIT_ANSWER:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    switch (_retCode) {
                    case ANSWER_YES:
                        NEXT_PHASE(this);
                        return;
                    case ANSWER_NO:
                    default:
                        ENTER_STEP(this, EVOLVE_STEP_OPEN_LIST);
                        return;
                    }
                }
                break;
            case CONFIRM_NOTICE:
                {
                    igSmartPointer<beNDMWShopSelect00> notice = beNDMWShopSelect00::_instantiateRefFromPool(OwnerAllocator(this));
                    notice->bindContext(this, _insight, _playerNo, 0x4E9);
                    _subWindow->append(notice.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
            case CONFIRM_WAIT_NOTICE:
                if (CHILD_COUNT(this) == _nowProcKazu) break;
                NEXT_PHASE(this);
            case CONFIRM_ASK_AGAIN:
                {
                    igSmartPointer<beNDMWShopSelect01> question = beNDMWShopSelect01::_instantiateRefFromPool(OwnerAllocator(this));
                    question->bindContext(this, _insight, _playerNo, 0x4EA);
                    _subWindow->append(question.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
            case CONFIRM_WAIT_SECOND_ANSWER:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    switch (_retCode) {
                    case ANSWER_YES:
                        NEXT_PHASE(this);
                        return;
                    case ANSWER_NO:
                    default:
                        ENTER_STEP(this, EVOLVE_STEP_OPEN_LIST);
                        return;
                    }
                }
                break;
            case CONFIRM_EVOLVE: {
                beNDMWShinkaObjectList *evolutions;
                int evolutionCount;
                int index;
                {
                    igSmartPointer<beNDMWShopSelect00> message = beNDMWShopSelect00::_instantiateRefFromPool(OwnerAllocator(this));
                    message->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(message.p);
                    APPEND_INTERNED(message->_textCloseTypeList, "STWINFONT29");
                    APPEND_INTERNED(message->_textCloseNameList, "font100");
                    runMessageScript("txt_shop.lua", 0x4EC);
                }
                evolutions = EvolutionList(this);
                index = _cursor + _nowPage * EVOLVE_PAGE_ROWS;
                evolutionCount = evolutions->_count;
                if (evolutionCount > 0 && index < evolutionCount) {
                    beNDMWShinkaObject *chosen = EVOLUTION_AT(evolutions, index);
                    char *explanation;
                    _messenger->sendNamed("DATABASE", "shinka", 0, "GETDATABASE");
                    explanation = ((beDataBase *)(_messenger->getObject(0)))->getRecordString(chosen->_id, "EXPLANATION");
                    TEXT_CONTROL(this, "STWINFONT29", g_fontNames[0], explanation, "TEXTSET");
                    TEXT_CONTROL(this, "STWINFONT29", g_fontNames[0], "DISPON", "SWITCH");
                    applyEvolution();
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
            }
            case CONFIRM_WAIT_EVOLVED:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    _mother->_retCode = EVOLVE_RESULT_EVOLVED;
                    NEXT_STATE(this);
                    return;
                }
                break;
            }
            break;
        case EVOLVE_STEP_REFUSE:
            switch (_st3) {
            case REFUSE_SHOW_MESSAGE:
                {
                    igSmartPointer<beNDMWShopSelect00> message = beNDMWShopSelect00::_instantiateRefFromPool(OwnerAllocator(this));
                    message->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(message.p);
                    APPEND_INTERNED(message->_textCloseTypeList, "STWINFONT29");
                    APPEND_INTERNED(message->_textCloseNameList, "font000");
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
                    ENTER_STEP(this, EVOLVE_STEP_OPEN_LIST);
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
        NEXT_STATE(this);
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
    char *name;
    const char **rowName;
    int stat;
    int pageStart;
    int cursor;
    int selected;
    beNDMWShinkaObjectList *selectionList;
    int index;
    beNDMWShinkaObject *evolution;
    beNDMWShinkaObject *selection;
    char *explanation;
    int *statValue;
    const StatRowNames *statRow;
    if (refreshRows != 0) {
        evolutions = EvolutionList(this);
        for (row = 0, rowName = g_fontNames; row < EVOLVE_PAGE_ROWS; row++, rowName++) {
            index = row + _nowPage * EVOLVE_PAGE_ROWS;
            if (evolutions->_count - 1 < index) {
                TEXT_CONTROL(this, "STWINFONT20", *rowName, "DISPOFF", "SWITCH");
                TEXT_CONTROL(this, "STWINFONT43", *rowName, "DISPOFF", "SWITCH");
                TEXT_CONTROL(this, "STWINFONT21", *rowName, "DISPOFF", "SWITCH");
            } else {
                evolution = EVOLUTION_AT(evolutions, index);
                name = evolution->_name.p;
                TEXT_CONTROL(this, "STWINFONT20", *rowName, name, "TEXTSET");
                TEXT_CONTROL(this, "STWINFONT20", *rowName, "DISPON", "SWITCH");
                TEXT_CONTROL(this, "STWINFONT43", *rowName, "Lv", "TEXTSET");
                TEXT_CONTROL(this, "STWINFONT43", *rowName, "DISPON", "SWITCH");
                sprintf(levelText, "%d", EVOLUTION_AT(evolutions, index)->_level);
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
    if (refreshDescription != 0) {
        cursor = _retCode;
        if (cursor != -1) {
            selectionList = EvolutionList(this);
            pageStart = _nowPage * EVOLVE_PAGE_ROWS;
            selected = pageStart + cursor;
            if (selected < selectionList->_count) {
                selection = EVOLUTION_AT(selectionList, selected);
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
                explanation = ((beDataBase *)(_messenger->getObject(0)))->getRecordString(selection->_id, "EXPLANATION");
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
    beDataObjList *player;
    int shinkaDataBase;
    beNDMWShinkaObject *evolution;

    player = GetPlayer(this);
    evolution = EVOLUTION_AT(EvolutionList(this), _cursor + _nowPage * EVOLVE_PAGE_ROWS);
    _messenger->sendNamed("DATABASE", "shinka", 0, "GETDATABASE");
    shinkaDataBase = (int)_messenger->getObject(0);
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
    clearItemSlots(PlayerFolder(player, "MAINSLOT"));
    clearItemSlots(PlayerFolder(player, "SUBSLOT"));
    clearItemSlots(PlayerFolder(player, "POWERPOCKET"));
    clearItemSlots(PlayerFolder(player, "MAINPOCKET"));
    _messenger->selectReceivers("GAMERAM", 0, 0);
    _messenger->appendInt(_playerNo);
    _messenger->dispatchSelected("RECALCPLAYER");
    SEND_PLAYER_MESSAGE(this, "SUBWND", "UPDATE");
    ((beNDMWShopCtrlDigilabo *)_mother.p)->showPlayerTitle(_playerNo, 1);
}

/* Unequips every item of an item slot list, drops the list's reference to it and empties the slot. */
void beNDMWShopCtrlEvolve::clearItemSlots(igObjectList *slots) {
    for (int i = 0; i < slots->_count; i++) {
        beNDMWItemBase *item = (beNDMWItemBase *)slots->get(i);
        if (item != 0) item->_isEquip = 0;
        slots->set(i, 0);
    }
}

#define PLAYER_COUNT(self) ((self)->_playerNoList->_count)
#define PLAYER_NO(self, index) (((int *)(self)->_playerNoList->_data)[index])

/* Creates a child window of `Type` for this window's player and adds it to the sub-windows. */
#define OPEN_CHILD(Type, entCode) { \
    igSmartPointer<Type> child = Type::_instantiateRefFromPool(OwnerAllocator(this)); \
    child->bindContext(this, _insight, _playerNo, entCode); \
    _subWindow->append(child.p); }
/* Remembers the child count and moves on to the phase that waits for the child to close. */
#define AWAIT_CHILD(window) { (window)->_nowProcKazu = CHILD_COUNT(window); NEXT_PHASE(window) }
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
    beNDMWStatusTitle01 *title;
    int p;
    int j;
    int index;
    int *playerNo;
    igIntList *choices;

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
        NEXT_STATE(this)
    case SHOP_STATE_RUN:
        switch (_st1) {
        case LABO_MENU:
            switch (_st2) {
            case 0:
                presentMessageWindow();
                showPlayerTitle(_playerNo, 0);
                NEXT_PHASE(this)
                return;
            case 1:
                _messenger->selectReceivers("MODELCTRL", "i_messwn", 0);
                _messenger->appendString("SQ_OPEN");
                _messenger->dispatchSelected("ISSEQNAME");
                if (_messenger->getBool(0) != 1) {
                    OPEN_CHILD(beNDMWShopSelect02, PLAYER_COUNT(this))
                    AWAIT_CHILD(this)
                }
                break;
            case 2:
                if (CHILD_CLOSED(this)) {
                    switch (_retCode) {
                    case LABO_CHOICE_EVOLVE:
                        ENTER_STEP(this, LABO_EVOLVE)
                        break;
                    case LABO_CHOICE_EQUIP:
                        ENTER_STEP(this, LABO_EQUIP)
                        break;
                    case LABO_CHOICE_SWITCH_PLAYER:
                        if (PLAYER_COUNT(this) == 1) {
                            ENTER_STEP(this, LABO_LEAVE)
                        } else {
                            ENTER_STEP(this, LABO_SWITCH_PLAYER)
                        }
                        break;
                    default:
                    case LABO_CHOICE_LEAVE:
                        ENTER_STEP(this, LABO_LEAVE)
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
                        ENTER_STEP(this, LABO_OFFER_EQUIP)
                        break;
                    default:
                        ENTER_STEP(this, LABO_MENU)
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
            case 0:
                FIND_CHILD(title, this, AsPlayerTitle)
                if (title != 0) {
                    title->_playerNo = _playerNo;
                    title->showStatusLayout();
                }
                NEXT_PHASE(this)
                return;
            case 1:
                {
                    igMemoryPool *allocator;
                    igSmartPointer<beNDMWStatusCtrlEquip> equip = beNDMWStatusCtrlEquip::_instantiateRefFromPool(OwnerAllocator(this));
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
                    ENTER_STEP(this, LABO_MENU)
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
                    ENTER_STEP(this, LABO_EQUIP)
                    return;
                default:
                    ENTER_STEP(this, LABO_MENU)
                    return;
                }
                break;
            }
            break;
        case LABO_SWITCH_PLAYER:
            switch (_st2) {
            case 0:
                if (1 < PLAYER_COUNT(this)) {
                    OPEN_CHILD(beNDMWShopSelect03, 0x4E2)
                    AWAIT_CHILD(this)
                    return;
                }
                ENTER_STEP(this, LABO_MENU)
                return;
            case 1:
                if (!CHILD_CLOSED(this)) break;
                {
                    igMemoryPool *allocator;
                    igSmartPointer<beNDMWShopSelect02> chooser = beNDMWShopSelect02::_instantiateRefFromPool(OwnerAllocator(this));
                    chooser->bindContext(this, _insight, _playerNo, -1);
                    _subWindow->append(chooser.p);
                    for (j = 0; j < PLAYER_COUNT(this); j++) {
                        playerNo = &PLAYER_NO(this, j);
                        choices = chooser->_playerNoList;
                        index = choices->_count;
                        if (index < choices->_capacity) {
                            choices->_count = countOf(choices) + 1;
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
                        _playerNo = PLAYER_NO(this, _retCode);
                        ENTER_STEP(this, LABO_MENU)
                        return;
                    case -1:
                        ENTER_STEP(this, LABO_MENU)
                        return;
                    }
                }
                break;
            }
            break;
        case LABO_LEAVE:
            switch (_st2) {
            case 0:
                if (hasPartyChanged()) {
                    ENTER_PHASE(this, 2)
                    return;
                }
                OPEN_CHILD(beNDMWShopSelect03, 0x4FB)
                AWAIT_CHILD(this)
                recalcPlayers();
                p = 0;
                if (0 < PLAYER_COUNT(this)) {
                    do {
                        _messenger->selectGroup("GAMERAM");
                        _messenger->appendInt(PLAYER_NO(this, p));
                        _messenger->dispatchSelected("GETPLAYER");
                        igStringRefList *socketNames = ((beDataObjList *)_messenger->getObject(0))->searchStringList("POWERSOCKETNAME")->_data;
                        _messenger->sendNamed("PLAYERARMS", socketNames->get(0).p, PLAYER_NO(this, p), "GENERATE");
                        p += 1;
                    } while (p < PLAYER_COUNT(this));
                }
                break;
            case 1:
                if (CHILD_CLOSED(this)) {
                    NEXT_STATE(this)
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
                        NEXT_PHASE(this)
                        ((beSystem *)_insight->getManagerByType(beSystem::getClassMeta()))->_isSResetEnable = 0;
                        break;
                    default:
                        ENTER_STEP(this, LABO_SWITCH_PLAYER)
                        break;
                    }
                }
                break;
            case 5:
                recalcPlayers();
                _isDemoRun = 1;
                NEXT_STATE(this)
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
        NEXT_STATE(this)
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
    int playerNo;
    beDataObjList *player;
    igObjectList *sockets;
    int i;
    int digimonNo;
    int weaponNo;

    _messenger->sendGroup("GAMERAM", "GETCOMMON");
    ((beDataObjList *)_messenger->getObject(0))->searchInt("NINZU");
    playerNo = 0;
    do {
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(playerNo);
        _messenger->dispatchSelected("GETPLAYER");
        player = (beDataObjList *)_messenger->getObject(0);
        if (player->searchBool("ISUSE")->_data != 0) {
            _playerNoList->append(playerNo);
            digimonNo = player->searchInt("DIGIMONNO")->_data;
            _digimonNoList->append(digimonNo);
            sockets = player->searchObjectList("POWERSOCKET")->_data;
            igSmartPointer<igIntList> weaponNos = igIntList::_instantiateRefFromPool(OwnerAllocator(this));
            for (i = 0; i < sockets->_count; i++) {
                beNDMWItemBase *weapon = ((beNDMWItemBase **)sockets->_data)[i];
                if (weapon != 0) {
                    weaponNo = weapon->_recNo;
                    weaponNos->append(weaponNo);
                }
            }
            _wpuNoListList->append(weaponNos.p);
        }
        playerNo += 1;
    } while (playerNo < MAX_PLAYERS);
}

void beNDMWShopCtrlDigilabo::recalcPlayers() {
    int i;
    for (i = 0; i < PLAYER_COUNT(this); i++) {
        _messenger->selectReceivers("GAMERAM", 0, 0);
        _messenger->appendInt(PLAYER_NO(this, i));
        _messenger->dispatchSelected("RECALCPLAYER");
    }
}

/* Whether the party differs from the snapshot taken on entry: another digimon, or another set of
 * power-socket weapons. Only checked after an evolution or an equipment change was confirmed. */
bool beNDMWShopCtrlDigilabo::hasPartyChanged() {
    int p;
    beDataObjList *player;
    igObjectList *sockets;
    igIntList *savedWeaponNos;
    int weaponCount;
    int i;
    int s;
    int k;
    int m;
    int weaponNo;

    if (_isDigimonChange != 0 || _isWeaponChange != 0) {
        for (p = 0; p < PLAYER_COUNT(this); p++) {
            int playerNo = PLAYER_NO(this, p);
            _messenger->selectGroup("GAMERAM");
            _messenger->appendInt(playerNo);
            _messenger->dispatchSelected("GETPLAYER");
            player = (beDataObjList *)_messenger->getObject(0);
            beDataObjInt *digimon = player->searchInt("DIGIMONNO");
            if (digimon->_data != _digimonNoList->get(p)) return 1;
            sockets = player->searchObjectList("POWERSOCKET")->_data.p;
            savedWeaponNos = ((igIntList **)_wpuNoListList->_data)[p];
            igSmartPointer<igIntList> unmatched = igIntList::_instantiateRefFromPool(OwnerAllocator(this));
            for (i = 0; i < savedWeaponNos->_count; i++) {
                unmatched->append(savedWeaponNos->get(i));
            }
            /* Strike every equipped weapon off the saved list. */
            weaponCount = 0;
            for (s = 0; s < sockets->_count; s++) {
                beNDMWItemBase *weapon = ((beNDMWItemBase **)sockets->_data)[s];
                if (weapon != 0) {
                    weaponNo = weapon->_recNo;
                    weaponCount++;
                    for (k = 0; k < countOf(unmatched); k++) {
                        int saved = unmatched->get(k);
                        if (saved != NO_WEAPON && weaponNo == saved) {
                            unmatched->set(k, NO_WEAPON);
                            break;
                        }
                    }
                }
            }
            if (weaponCount != savedWeaponNos->_count) return 1;
            for (m = 0; m < countOf(unmatched); m++) {
                if (unmatched->get(m) != NO_WEAPON) return 1;
            }
        }
    }
    return 0;
}

void beNDMWShopCtrlDigilabo::showPlayerTitle(int playerNo, int unused) {
    beNDMWStatusTitle01 *title;

    FIND_CHILD(title, this, AsPlayerTitle)
    if (title == 0) {
        igSmartPointer<beNDMWStatusTitle01> created = beNDMWStatusTitle01::_instantiateRefFromPool(OwnerAllocator(this));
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
    beDataObjList *player;
    beNDMWShopSelect34 *input;
    int carried;
    int banked;
    int i;
    int step;
    int stick;
    bePadData *pad;
    int pressed;
    int repeated;
    int previous;
    int room;
    int digits;
    int column;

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
        NEXT_STATE(this)
    case SHOP_STATE_RUN:
        switch (_st2) {
        case EDITBIT_OPEN_INPUT:
            OPEN_CHILD(beNDMWShopSelect34, _entCode)
            AWAIT_CHILD(this)
            return;
        case EDITBIT_SHOW_AMOUNTS:
            _messenger->selectGroup("GAMERAM");
            _messenger->appendInt(_playerNo);
            _messenger->dispatchSelected("GETPLAYER");
            player = (beDataObjList *)_messenger->getObject(0);
            _editBit = 0;
            input = (beNDMWShopSelect34 *)_subWindow->get(0);
            carried = player->searchInt("BIT")->_data;
            banked = player->searchInt("BANKBIT")->_data;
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
            NEXT_PHASE(this)
            return;
        case EDITBIT_EDIT:
            if (CHILD_COUNT(this) == _nowProcKazu) {
                column = _retCode;
                if (column != -1) {
                    if (_st3 == column) {
                        _messenger->sendNamed("SELECTCTRL", "i_stcursor03", _playerNo, "ISSELECTNOW");
                        if (_messenger->getBool(0) != 0) {
                            pad = _padManager->getPadForPlayer(_playerNo);
                            pressed = pad->_trigger;
                            repeated = pad->_repeat;
                            stick = pad->_lTrg | pad->_lRpt;
                            bool up = (stick & STICK_UP) || ((pressed | repeated) & PAD_UP);
                            bool down = (stick & STICK_DOWN) || ((pressed | repeated) & PAD_DOWN);
                            if (up || down) {
                                previous = _editBit;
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
                    NEXT_STATE(this)
                    return;
                } else {
                    _mother->_retCode = _editBit;
                    NEXT_PHASE(this)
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
                igSmartPointer<beNDMWShopSelect00> confirm = beNDMWShopSelect00::_instantiateRefFromPool(OwnerAllocator(this));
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
                    _st2 = CurrentPhase(this) + 1;
                    _st3 = 0;
                    return;
                }
                NEXT_STATE(this)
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
                NEXT_STATE(this)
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
        NEXT_STATE(this)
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

/* The object list held by the player's folder record `name` (DEVICEFOLDER, DISKFOLDER). */
#define PlayerFolder(player, name) ((player)->searchObjectList(name)->_data.p)

void beNDMWShopCtrlSell::update() {
    igObjectList *devices;
    const igObjectList *disks;
    beNDMWItemDisk *disk;
    bool hasDevice;
    bool hasDisk;
    int i;
    beDataObjList *player;

    switch (CurrentState(this)) {
    case SHOP_STATE_OPEN:
        NEXT_STATE(this)
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(_playerNo);
        _messenger->dispatchSelected("GETPLAYER");
        player = (beDataObjList *)_messenger->getObject(0);
        devices = PlayerFolder(player, "DEVICEFOLDER");
        disks = PlayerFolder(player, "DISKFOLDER");
        hasDevice = false;
        if (devices->_count > 0) {
            hasDevice = true;
        }
        hasDisk = false;
        for (i = 0; i < disks->_count; i++) {
            disk = ((beNDMWItemDisk **)disks->_data)[i];
            if (disk != 0 && DiskCount(disk) > 0) {
                hasDisk = true;
                break;
            }
        }
        if (hasDevice || hasDisk) {
            ENTER_STEP(this, SELL_STEP_CHOOSE)
            if (hasDevice == 0) {
                _st3 = SELL_CHOICE_NO_DEVICES;
            } else if (hasDisk == 0) {
                _st3 = SELL_CHOICE_NO_DISKS;
            }
        } else {
            ENTER_STEP(this, SELL_STEP_NOTHING)
        }
    case SHOP_STATE_RUN:
        switch (_st1) {
        case SELL_STEP_CHOOSE:
            switch (_st2) {
            case 0:
                {
                igSmartPointer<beNDMWShopSelectB0> choice = beNDMWShopSelectB0::_instantiateRefFromPool(OwnerAllocator(this));
                choice->bindContext(this, _insight, _playerNo, 0);
                _subWindow->append(choice.p);
                switch (_st3) {
                case SELL_CHOICE_NO_DEVICES: {
                    igSmartPointer<igBoolList> enabled = igBoolList::_instantiateRefFromPool(OwnerAllocator(this));
                    BoolList_Append(enabled, false);
                    BoolList_Append(enabled, true);
                    choice->setDecideList(enabled);
                    break;
                }
                case SELL_CHOICE_NO_DISKS: {
                    igSmartPointer<igBoolList> enabled = igBoolList::_instantiateRefFromPool(OwnerAllocator(this));
                    BoolList_Append(enabled, true);
                    BoolList_Append(enabled, false);
                    choice->setDecideList(enabled);
                    break;
                }
                }
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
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
                        ENTER_STEP(this, SELL_STEP_DEVICES)
                        return;
                    case 1:
                        ENTER_STEP(this, SELL_STEP_DISKS)
                        return;
                    default:
                        NEXT_STATE(this)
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
                    igSmartPointer<beNDMWShopCtrlDeviceSell> list = beNDMWShopCtrlDeviceSell::_instantiateRefFromPool(OwnerAllocator(this));
                    list->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(list.p);
                } else {
                    igSmartPointer<beNDMWShopCtrlDiskSell> list = beNDMWShopCtrlDiskSell::_instantiateRefFromPool(OwnerAllocator(this));
                    list->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(list.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    ENTER_STATE(this, SHOP_STATE_OPEN)
                    return;
                }
                break;
            }
            break;
        case SELL_STEP_NOTHING:
            switch (_st2) {
            case 0:
                {
                igSmartPointer<beNDMWShopSelect00> notice = beNDMWShopSelect00::_instantiateRefFromPool(OwnerAllocator(this));
                notice->bindContext(this, _insight, _playerNo, 0x628);
                _subWindow->append(notice.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    NEXT_STATE(this)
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
        NEXT_STATE(this)
        return;
    case SHOP_STATE_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

void beNDMWShopCtrlSell::moveRowCursor(int row) {
    RowCursorSequences rowSequences;
    if (row > -1) {
        rowSequences = g_sellCursorOpenSequences;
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
        int row;
        presentModelAtOrigin("j_shwin", 0, "SQ_AWINOPEN", "SQ_CLOSE");
        updatePageCount();
        presentPageArrows(igVec3f(-146.0f, 25.0f, 0.0f), igVec3f(236.0f, 25.0f, 0.0f));
        APPEND_INTERNED(_textCloseTypeList, "STWINFONT29")
        APPEND_INTERNED(_textCloseNameList, "font100")
        runMessageScript("txt_shop.lua", 0x676);
        APPEND_INTERNED(_textCloseTypeList, "STWINFONT13")
        APPEND_INTERNED(_textCloseNameList, g_fontNames[0])
        runMessageScript("txt_shop.lua", 0x3E8);
        row = 0;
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
        NEXT_STATE(this)
        ENTER_STEP(this, DEVICESELL_STEP_LIST)
    }
    case SHOP_STATE_RUN:
        switch (_st1) {
        case DEVICESELL_STEP_LIST:
            switch (_st2) {
            case 0: {
                igMemoryPool *allocator;
                {
                    igSmartPointer<beNDMWStatusSelectE1> selectWin = beNDMWStatusSelectE1::_instantiateRefFromPool(OwnerAllocator(this));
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
                NEXT_PHASE(this)
            }
            case 1:
                refreshText(1, 1);
                NEXT_PHASE(this)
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
                            beNDMWStatusSelectE1 *selectWin = ((beNDMWStatusSelectE1 **)subWindows->_data)[0];
                            if (selectWin->canRequestFO2TOP()) {
                                bool pageTurned = false;
                                if (prevPage()) {
                                    pageTurned = true;
                                } else if (nextPage()) {
                                    pageTurned = true;
                                }
                                if (pageTurned) {
                                    ENTER_STATE(selectWin, 4)
                                    selectWin->_selectMax = updatePageCount();
                                    selectWin->setDecideList(_decideList);
                                    _st2 = 1;
                                    _st3 = 0;
                                    return;
                                }
                            }
                        }
                    }
                } else {
                    switch (_retCode) {
                    default:
                        ENTER_STEP(this, DEVICESELL_STEP_CONFIRM)
                        _cursor = _retCode;
                        ((beNDMWShopCtrlSell *)_mother.p)->moveRowCursor(_cursor);
                        return;
                    case -1:
                        _mother->_retCode = -1;
                        NEXT_STATE(this)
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
                igMemoryPool *allocator;
                {
                    igSmartPointer<beNDMWShopSelect00> priceWin = beNDMWShopSelect00::_instantiateRefFromPool(OwnerAllocator(this));
                    priceWin->bindContext(this, _insight, _playerNo, 0x619);
                    _subWindow->append(priceWin.p);
                }
            }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    igMemoryPool *allocator;
                    {
                        igSmartPointer<beNDMWShopSelect01> yesNoWin = beNDMWShopSelect01::_instantiateRefFromPool(OwnerAllocator(this));
                        yesNoWin->bindContext(this, _insight, _playerNo, 0x61A);
                        _subWindow->append(yesNoWin.p);
                    }
                    _nowProcKazu = CHILD_COUNT(this);
                    NEXT_PHASE(this)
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
                        int remaining;
                        int index;
                        int money;
                        int price;
                        beNDMWStatus *status;
                        beNDMWItemBase *device;
                        _messenger->selectGroup("GAMERAM");
                        _messenger->appendInt(_playerNo);
                        _messenger->dispatchSelected("GETPLAYER");
                        player = (beDataObjList *)_messenger->getObject(0);
                        devices = PlayerFolder(player, "DEVICEFOLDER");
                        index = _cursor + _nowPage * SELL_PAGE_ROWS;
                        if (index < devices->_count) {
                            status = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
                            device = ((beNDMWItemBase **)devices->_data)[index];
                            price = ((beNDMWItemRevisionPocketBase *)device)->getPrice(status, "KAITORI");
                            money = player->searchInt("BIT")->_data;
                            money = money + price;
                            if (money > MONEY_MAX) money = MONEY_MAX;
                            player->searchInt("BIT")->_data = money;
                            ((igObjectList *)((igTDataList<igObject *> *)devices))->removeByValue(device, 0);
                            _messenger->selectGroup("SUBWND");
                            _messenger->appendInt(_playerNo);
                            _messenger->dispatchSelected("UPDATE");
                            remaining = devices->_count;
                            if (remaining <= 0) {
                                NEXT_STATE(this)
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
                                if (devices->_count <= (_nowPage + 1) * SELL_PAGE_ROWS)
                                    _messenger->sendNamed("MODELCTRL", "i_stcursorright", 0, "SQ_HIDE");
                            }
                        } else {
                            NEXT_STATE(this)
                        }
                        break;
                    }
                    case 1:
                        break;
                    }
                    ENTER_STEP(this, DEVICESELL_STEP_LIST)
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
        NEXT_STATE(this)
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
    _messenger->selectGroup("GAMERAM");
    _messenger->appendInt(_playerNo);
    _messenger->dispatchSelected("GETPLAYER");
    igObjectList *devices = PlayerFolder((beDataObjList *)_messenger->getObject(0), "DEVICEFOLDER");
    igSmartPointer<igStringObj> text(((beSystem *)_insight->getManagerByType(beSystem::getClassMeta()))->_globalStrObj, kRetainReference);
    char pageText[2];
    char pocketText[2];
    char chipPocketText[2];
    char priceText[16];
    if (refreshRows != 0) {
        int row = 0;
        do {
            int index = row + _nowPage * SELL_PAGE_ROWS;
            const char *visibility;
            if (index < devices->_count) {
                beNDMWStatus *status = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
                beNDMWItemBase *device = ((beNDMWItemBase **)devices->_data)[index];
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
        if (index < devices->_count) {
            char *description;
            beNDMWStatus *status = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
            beNDMWItemBase *device = ((beNDMWItemBase **)devices->_data)[index];
            int kind;
            description = device->getRecordString(status, "TXT");
            kind = device->_kindNo;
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
    _messenger->selectGroup("GAMERAM");
    _messenger->appendInt(_playerNo);
    _messenger->dispatchSelected("GETPLAYER");
    devices = PlayerFolder((beDataObjList *)_messenger->getObject(0), "DEVICEFOLDER");
    count = devices->_count;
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
            device = ((beNDMWItemBase **)devices->_data)[index];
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

#define SET_TEXT(window, font, label, text) { \
    (window)->_messenger->selectGroup("TEXTCTL"); \
    (window)->_messenger->appendString(font); \
    (window)->_messenger->appendString(label); \
    (window)->_messenger->appendString(text); \
    (window)->_messenger->dispatchSelected("TEXTSET"); }
#define SWITCH_TEXT(window, font, label, display) { \
    (window)->_messenger->selectGroup("TEXTCTL"); \
    (window)->_messenger->appendString(font); \
    (window)->_messenger->appendString(label); \
    (window)->_messenger->appendString(display); \
    (window)->_messenger->dispatchSelected("SWITCH"); }

enum { MAX_BITS = 9999999 };

static inline void ReleaseObject(igObject *o)
{
    if (o) {
        o->release();
    }
}

enum DiskSellStep { DISKSELL_PICK_DISK = 6, DISKSELL_PICK_QUANTITY, DISKSELL_CONFIRM };

void beNDMWShopCtrlDiskSell::update() {
    igObjectList *disks;
    igObjectList *offered;
    beNDMWItemDisk *disk;
    int i;
    int j;
    beDataObjList *player;
    igObjectList *stock;
    int sale;
    int bits;

    switch (_st0) {
    default:
        return;
    case SHOP_STATE_OPEN:
        presentModelAtOrigin("j_shwin", 0, "SQ_WAIT", "SQ_CLOSE");
        presentModel("i_stcursorleft", 0, "SQ_HIDE", "SQ_CLOSE", igVec3f(-146.0f, 25.0f, 0.0f));
        presentModel("i_stcursorright", 0, "SQ_HIDE", "SQ_CLOSE", igVec3f(236.0f, 25.0f, 0.0f));
        _textCloseTypeList->append("STWINFONT29");
        _textCloseNameList->append("font100");
        _textCloseTypeList->append("STWINFONT13");
        _textCloseNameList->append(g_fontNames[0]);
        runMessageScript("txt_shop.lua", 1001);
        disks = PlayerFolder(GetPlayer(this), "DISKFOLDER");
        for (i = 0; i < disks->_count; i++) {
            queueText("STWINFONT14", g_fontNames[i], " ", "LEFT");
            queueText("STWINFONT15", g_fontNames[i], " ", "CENTER");
            queueText("STWINFONT17", g_fontNames[i], " ", "RIGHT");
        }
        _cursor = 0;
        NEXT_STATE(this)
        ENTER_STEP(this, DISKSELL_PICK_DISK)
    case SHOP_STATE_RUN:
        switch (_st1) {
        case DISKSELL_PICK_DISK:
            switch (_st2) {
            case 0:
                _messenger->sendNamed("MODELCTRL", "j_shwin", 0, "SQ_EWINOPEN");
                ((beNDMWShopCtrlSell *)_mother.p)->moveRowCursor(-1);
                {
                igSmartPointer<beNDMWStatusSelectE1> selector = beNDMWStatusSelectE1::_instantiateRefFromPool(OwnerAllocator(this));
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
                offered = PlayerFolder(GetPlayer(this), "DISKFOLDER");
                selector->_selectMax = offered->_count;
                igSmartPointer<igBoolList> sellable = igBoolList::_instantiateRefFromPool(OwnerAllocator(this));
                for (j = 0; j < offered->_count; j++) {
                    if (DiskCount(((beNDMWItemDisk **)offered->_data)[j]) > 0) {
                        BoolList_Append(sellable, true);
                    } else {
                        BoolList_Append(sellable, false);
                    }
                }
                selector->setDecideList(sellable);
                runMessageScript("txt_shop.lua", 1654);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case 1:
                refreshText(1, 1);
                NEXT_PHASE(this)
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
                        ENTER_STEP(this, DISKSELL_PICK_QUANTITY)
                        _cursor = _retCode;
                        ((beNDMWShopCtrlSell *)_mother.p)->moveRowCursor(_cursor);
                        _maxSell = DiskCount(((beNDMWItemDisk **)PlayerFolder(GetPlayer(this), "DISKFOLDER")->_data)[_cursor]);
                        if (_maxSell == 0) {
                            ENTER_STEP(this, DISKSELL_PICK_DISK)
                            return;
                        }
                        break;
                    }
                    _mother->_retCode = -1;
                    NEXT_STATE(this)
                    return;
                }
                break;
            }
            break;
        case DISKSELL_PICK_QUANTITY:
            switch (_st2) {
            case 0:
                _messenger->sendNamed("MODELCTRL", "j_shwin", 0, "SQ_BWINOPEN");
                {
                igSmartPointer<beNDMWShopSelect52> quantity = beNDMWShopSelect52::_instantiateRefFromPool(OwnerAllocator(this));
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
                NEXT_PHASE(this)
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
                        ENTER_STEP(this, DISKSELL_CONFIRM)
                        _kazu = _maxSell - _retCode;
                        return;
                    }
                    hideQuantity();
                    ENTER_STEP(this, DISKSELL_PICK_DISK)
                    return;
                }
                break;
            }
            break;
        case DISKSELL_CONFIRM:
            switch (_st2) {
            case 0:
                {
                igSmartPointer<beNDMWShopSelect00> question = beNDMWShopSelect00::_instantiateRefFromPool(OwnerAllocator(this));
                question->bindContext(this, _insight, _playerNo, 1561);
                _subWindow->append(question.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    {
                    igSmartPointer<beNDMWShopSelect01> answer = beNDMWShopSelect01::_instantiateRefFromPool(OwnerAllocator(this));
                    answer->bindContext(this, _insight, _playerNo, 1562);
                    _subWindow->append(answer.p);
                    }
                    _nowProcKazu = CHILD_COUNT(this);
                    NEXT_PHASE(this)
                    return;
                }
                break;
            case 2:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    hideQuantity();
                    switch (_retCode) {
                    case ANSWER_YES:
                        player = GetPlayer(this);
                        stock = PlayerFolder(player, "DISKFOLDER");
                        sale = _tanka * _kazu;
                        bits = PlayerInt(player, "BIT")->_data;
                        bits += sale;
                        if (bits > MAX_BITS) {
                            bits = MAX_BITS;
                        }
                        PlayerInt(player, "BIT")->_data = bits;
                        _messenger->selectGroup("SUBWND");
                        _messenger->appendInt(_playerNo);
                        _messenger->dispatchSelected("UPDATE");
                        disk = ((beNDMWItemDisk **)stock->_data)[_cursor];
                        disk->_kazu = DiskCount(disk) - _kazu;
                        break;
                    case ANSWER_NO:
                        break;
                    }
                    ENTER_STEP(this, DISKSELL_PICK_DISK)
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
        NEXT_STATE(this)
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
    igObjectList *disks;
    beNDMWStatus *status;
    int i;
    beNDMWItemDisk *disk;
    char *text;

    disks = PlayerFolder(GetPlayer(this), "DISKFOLDER");
    status = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
    if (refreshRows != 0) {
        for (i = 0; i < disks->_count; i++) {
            disk = ((beNDMWItemDisk **)disks->_data)[i];
            text = disk->getRecordString(status, "NAME");
            SET_TEXT(this, "STWINFONT14", g_fontNames[i], text)
            count[0] = '0' + DiskCount(disk);
            count[1] = 0;
            SET_TEXT(this, "STWINFONT15", g_fontNames[i], count)
            sprintf(price, "%d", ((beNDMWItemRevisionPocketBase *)disk)->getPrice(status, "KAITORI"));
            SET_TEXT(this, "STWINFONT17", g_fontNames[i], price)
            SWITCH_TEXT(this, "STWINFONT14", g_fontNames[i], "DISPON")
            SWITCH_TEXT(this, "STWINFONT15", g_fontNames[i], "DISPON")
            SWITCH_TEXT(this, "STWINFONT17", g_fontNames[i], "DISPON")
        }
    }
    if (refreshDescription != 0) {
        int row = _retCode;
        disk = 0;
        if (row != -1) {
            disk = ((beNDMWItemDisk **)disks->_data)[row];
        }
        if (disk != 0) {
            text = disk->getRecordString(status, "TXT");
            SET_TEXT(this, "STWINFONT29", g_fontNames[0], text)
            SWITCH_TEXT(this, "STWINFONT29", g_fontNames[0], "DISPON")
            _tanka = ((beNDMWItemRevisionPocketBase *)disk)->getPrice(status, "KAITORI");
            return;
        }
        SWITCH_TEXT(this, "STWINFONT29", g_fontNames[0], "DISPOFF")
    }
}

/* Shows how many disks the quantity window sells and what they fetch. */
void beNDMWShopCtrlDiskSell::showQuantity() {
    char text[16];
    int quantity;

    quantity = _maxSell - _retCode;
    sprintf(text, "%d", quantity);
    SET_TEXT(this, "STWINFONT30", "font010", text)
    sprintf(text, "%d", quantity * _tanka);
    SET_TEXT(this, "STWINFONT30", "font021", text)
}

void beNDMWShopCtrlDiskSell::hideQuantity() {
    SWITCH_TEXT(this, "STWINFONT30", "font020", "DISPOFF")
    SWITCH_TEXT(this, "STWINFONT30", "font010", "DISPOFF")
    SWITCH_TEXT(this, "STWINFONT30", "font021", "DISPOFF")
}

enum { SALES_PAGE_ROWS = 12 };
enum ItemKind { ITEM_WEAPON, ITEM_BLUE_ARMOR, ITEM_YELLOW_ARMOR, ITEM_ABILITY_CHIP };
/* This ability chip is listed without a price and cannot be chosen. */
enum { UNPRICED_CHIP_RECORD = 185 };
/* Puts `item` (retained) into slot 0, releasing what was there. */
#define EQUIP_FIRST_SLOT(slots, item) { \
    beNDMWItemBase *replaced; \
    if ((item) != 0) (item)->ref(); \
    replaced = ((beNDMWItemBase **)(slots)->_data)[0]; \
    ReleaseObject(replaced); \
    if ((slots)->_count != 0 && 0 < (slots)->_count) ((beNDMWItemBase **)(slots)->_data)[0] = (item); }
#define SALES_ITEMS(self) ((self)->_salesItemList.p)

/* beNDMWShopCtrlSales's steps (_st1) while running. */
enum SalesStep { SALES_STEP_LIST, SALES_STEP_CONFIRM, SALES_STEP_MESSAGE };
/* beNDMWShopCtrlSales_Update's _st3 in SALES_STEP_MESSAGE: the txt_shop code to show. */
enum { SALES_MESSAGE_FOLDER_FULL = 0x686, SALES_MESSAGE_TOO_EXPENSIVE = 0x622 };
/* The device folder holds this many devices. */
enum { DEVICE_FOLDER_MAX = 36 };

/* Stores `object` in slot `index` of the list, retaining it, and releases the object the slot held. */
static inline void ObjectList_SetRetained(igObjectList *list, int index, igObject *object)
{
    if (object != 0) object->ref();
    ReleaseObject(((igObject **)list->_data)[index]);
    if (list->_count != 0 && index >= 0 && index < list->_count) ((igObject **)list->_data)[index] = object;
}

/* The stock item shown in row `row` of the current page. */
static inline beNDMWItemRevisionPocketBase *SalesItemOnPage(beNDMWShopCtrlSales *self, int row)
{
    int pageStart = self->_nowPage * SALES_PAGE_ROWS;
    return ((beNDMWItemRevisionPocketBase **)SALES_ITEMS(self)->_data)[pageStart + row];
}

/* Walks the stock list of one shop (WPU, APU, CHIP or JUNK entry code): a page of up to twelve
 * rows, a price check and a confirmation before the device moves to the player's folder. */
void beNDMWShopCtrlSales::update() {
    int row;
    const char **rowFont;
    int message;
    int kind;

    switch (_st0) {
    case SHOP_STATE_OPEN:
        _messenger->selectGroup("SUBWND");
        _messenger->appendInt(_entCode);
        _messenger->dispatchSelected("GETSHOPDATA");
        if (_messenger->getObjectCount() <= 0) {
            ENTER_STATE(this, SHOP_STATE_CLOSE)
        } else {
            _salesItemList = (beNDMWItemBaseList *)_messenger->getObject(0);
            presentModelAtOrigin("j_shwin", 0, "SQ_AWINOPEN", "SQ_CLOSE");
            updatePageCount();
            presentPageArrows(igVec3f(-146.0f, 25.0f, 0.0f), igVec3f(236.0f, 25.0f, 0.0f));
            APPEND_INTERNED(_textCloseTypeList, "STWINFONT29")
            APPEND_INTERNED(_textCloseNameList, "font100")
            APPEND_INTERNED(_textCloseTypeList, "STWINFONT13")
            APPEND_INTERNED(_textCloseNameList, "font000")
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
            NEXT_STATE(this)
            ENTER_STEP(this, SALES_STEP_LIST)
        }
    case SHOP_STATE_RUN:
        switch (_st1) {
        case SALES_STEP_LIST:
            switch (_st2) {
            case 0:
                {
                    igSmartPointer<beNDMWStatusSelectE1> selectWin(beNDMWStatusSelectE1::_instantiateRefFromPool(OwnerAllocator(this)));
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
                NEXT_PHASE(this)
            case 1:
                refreshText(1, 1);
                NEXT_PHASE(this)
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
                            beNDMWStatusSelectE1 *selectWin = ((beNDMWStatusSelectE1 **)subWindows->_data)[0];
                            if (selectWin->canRequestFO2TOP()) {
                                bool pageTurned = false;
                                if (prevPage()) {
                                    pageTurned = true;
                                } else if (nextPage()) {
                                    pageTurned = true;
                                }
                                if (pageTurned) {
                                    ENTER_STATE(selectWin, SELECT_STATE_RELOAD_TO_TOP)
                                    _st2 = 1;
                                    _st3 = 0;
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
                        int bits;
                        _messenger->selectGroup("GAMERAM");
                        _messenger->appendInt(_playerNo);
                        _messenger->dispatchSelected("GETPLAYER");
                        player = (beDataObjList *)_messenger->getObject(0);
                        bits = PlayerInt(player, "BIT")->_data;
                        if (PlayerFolder(player, "DEVICEFOLDER")->_count >= DEVICE_FOLDER_MAX) {
                            ENTER_STEP(this, SALES_STEP_MESSAGE)
                            _st3 = SALES_MESSAGE_FOLDER_FULL;
                        } else if (bits < price) {
                            ENTER_STEP(this, SALES_STEP_MESSAGE)
                            _st3 = SALES_MESSAGE_TOO_EXPENSIVE;
                        } else {
                            ENTER_STEP(this, SALES_STEP_CONFIRM)
                            moveRowCursor(_retCode);
                        }
                        _cursor = _retCode;
                        return;
                    }
                    case -1:
                        _mother->_retCode = -1;
                        NEXT_STATE(this)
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
                beNDMWItemRevisionPocketBase *item;
                {
                    igSmartPointer<beNDMWShopSelect00> questionWin(beNDMWShopSelect00::_instantiateRefFromPool(OwnerAllocator(this)));
                    message = 0;
                    item = SalesItemOnPage(this, _retCode);
                    if (canPlayerUse(item) == false) {
                        APPEND_INTERNED(questionWin->_textCloseTypeList, "STWINFONT29")
                        APPEND_INTERNED(questionWin->_textCloseNameList, "font000")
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
                NEXT_PHASE(this)
            }
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    {
                        igSmartPointer<beNDMWShopSelect01> yesNoWin(beNDMWShopSelect01::_instantiateRefFromPool(OwnerAllocator(this)));
                        kind = ((beNDMWItemRevisionPocketBase **)SALES_ITEMS(this)->_data)[_cursor + _nowPage * SALES_PAGE_ROWS]->_kindNo;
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
                    NEXT_PHASE(this)
                    return;
                }
                break;
            case 2:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    switch (_retCode) {
                    case ANSWER_YES: {
                        int slot;
                        beDataObjList *player;
                        beNDMWItemRevisionPocketBase *item;
                        int price;
                        int bits;
                        slot = _cursor + _nowPage * SALES_PAGE_ROWS;
                        item = ((beNDMWItemRevisionPocketBase **)SALES_ITEMS(this)->_data)[slot];
                        price = item->getPrice((beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()), "HANBAI");
                        _messenger->selectGroup("GAMERAM");
                        _messenger->appendInt(_playerNo);
                        _messenger->dispatchSelected("GETPLAYER");
                        player = (beDataObjList *)_messenger->getObject(0);
                        bits = PlayerInt(player, "BIT")->_data;
                        PlayerInt(player, "BIT")->_data = bits - price;
                        (PlayerFolder(player, "DEVICEFOLDER"))->append(item);
                        {
                            igSmartPointer<beNDMWItemAbilityChip> soldOut(beNDMWItemAbilityChip::_instantiateRefFromPool(OwnerAllocator(this)));
                            soldOut.p->set(UNPRICED_CHIP_RECORD);
                            igObject *chip = soldOut.p;
                            igObjectList *items = SALES_ITEMS(this);
                            ObjectList_SetRetained(items, slot, chip);
                        }
                        _messenger->selectGroup("SUBWND");
                        _messenger->appendInt(_playerNo);
                        _messenger->dispatchSelected("UPDATE");
                        break;
                    }
                    case ANSWER_NO:
                        break;
                    }
                    ENTER_STEP(this, SALES_STEP_LIST)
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
                    igSmartPointer<beNDMWShopSelect00> messageWin(beNDMWShopSelect00::_instantiateRefFromPool(OwnerAllocator(this)));
                    messageWin->bindContext(this, _insight, _playerNo, _st3);
                    _subWindow->append(messageWin.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    ENTER_STEP(this, SALES_STEP_LIST)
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
        NEXT_STATE(this)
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
    char *text;
    status = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
    if (refreshRows != 0) {
        row = 0;
        do {
            igStringRef display;
            item = 0;
            int index = row + _nowPage * SALES_PAGE_ROWS;
            if (index < SALES_ITEMS(this)->_count) item = ((beNDMWItemRevisionPocketBase **)SALES_ITEMS(this)->_data)[index];
            if (item != 0) {
                ChipPriceText price;
                text = item->getRecordString(status, "NAME");
                SET_TEXT(this, "STWINFONT14", g_fontNames[row], text)
                igVec3f color;
                beNDMWItemBase::getRevisionColor(&color, item);
                _messenger->selectGroup("TEXTCTL");
                _messenger->appendString("STWINFONT14");
                _messenger->appendString(g_fontNames[row]);
                igVec3f colorArgument(color);
                _messenger->appendVec3(colorArgument);
                _messenger->dispatchSelected("COLOR");
                if (item->_kindNo == ITEM_ABILITY_CHIP && item->_recNo == UNPRICED_CHIP_RECORD) {
                    price = dashdashdashdash_2;
                } else {
                    sprintf(price.text, "%d", item->getPrice(status, "HANBAI"));
                }
                SET_TEXT(this, "STWINFONT17", g_fontNames[row], (char *)&price)
                display = "DISPON";
            } else {
                display = "DISPOFF";
            }
            SWITCH_TEXT(this, "STWINFONT14", g_fontNames[row], display.p)
            SWITCH_TEXT(this, "STWINFONT17", g_fontNames[row], display.p)
        } while (++row < SALES_PAGE_ROWS);
        char digit[2];
        digit[1] = 0;
        digit[0] = '1' + _nowPage;
        SET_TEXT(this, "STWINFONT30", g_fontNames[0], digit)
        digit[0] = '0' + _maxPage;
        SET_TEXT(this, "STWINFONT30", g_fontNames[1], digit)
    }
    if (refreshDescription) {
        int base = _nowPage * SALES_PAGE_ROWS;
        item = ((beNDMWItemRevisionPocketBase **)SALES_ITEMS(this)->_data)[base + _retCode];
        char *shown;
        if (item != 0) {
            text = item->getRecordString(status, "TXT");
            if (item->_kindNo == ITEM_WEAPON || item->_kindNo == ITEM_BLUE_ARMOR) {
                char pocket[2];
                pocket[1] = 0;
                pocket[0] = '0' + item->_pocket;
                igSmartPointer<igStringObj> label(((beSystem *)_insight->getManagerByType(beSystem::getClassMeta()))->_globalStrObj, kRetainReference);
                label->set(text);
                label->append(pocket);
                text = (char *)label->getBuffer();
            }
            SET_TEXT(this, "STWINFONT29", g_fontNames[0], text)
            shown = "DISPON";
            previewSelected(1);
        } else {
            shown = "DISPOFF";
            previewSelected(0);
        }
        SWITCH_TEXT(this, "STWINFONT29", g_fontNames[0], shown)
    }
}

/* Counts the pages, returns how many rows the current page shows and refills the decide list
 * (an empty row or the unpriced chip cannot be chosen). */
int beNDMWShopCtrlSales::updatePageCount() {
    int listed;
    int pages;
    int row;
    int i;
    int offset;
    int index;
    int base;
    int rows;
    igObjectList *items;
    int j;
    beNDMWItemBase *item;
    igObjectList *scan;
    scan = SALES_ITEMS(this);
    listed = scan->_count;
    i = 0;
    if (i < listed) {
        offset = 0;
        do {
            if (*(int *)(scan->_data + offset) != 0) listed = i + 1;
            i++;
            offset += 4;
            scan = SALES_ITEMS(this);
        } while (i < scan->_count);
    }
    if (listed % SALES_PAGE_ROWS != 0) pages = listed / SALES_PAGE_ROWS + 1;
    else pages = listed / SALES_PAGE_ROWS;
    _maxPage = pages;
    rows = SALES_PAGE_ROWS;
    base = _nowPage * SALES_PAGE_ROWS;
    items = SALES_ITEMS(this);
    for (row = 0; row < SALES_PAGE_ROWS; row++) {
        index = base + row;
        if (index > items->_count - 1 || items->get(index) == 0) { rows = row; break; }
        items = SALES_ITEMS(this);
    }
    if (rows <= 0) rows = 1;
    else if (rows > SALES_PAGE_ROWS) rows = SALES_PAGE_ROWS;
    _decideList->_count = 0;
    for (j = 0; j < rows; j++) {
        item = ((beNDMWItemBase **)SALES_ITEMS(this)->_data)[base + j];
        if (item == 0) {
            BoolList_Append(_decideList, false);
        } else if (item->_kindNo == ITEM_ABILITY_CHIP && item->_recNo == UNPRICED_CHIP_RECORD) {
            BoolList_Append(_decideList, false);
        } else {
            BoolList_Append(_decideList, true);
        }
    }
    return rows;
}

/* Whether `player` can use `item`: a weapon needs the digimon's equip bit and enough points in
 * its skill, armour enough level; kind 3 always can. */
static inline bool PlayerCanUse(beNDMWShopCtrlSales *self, beNDMWItemBase *item, beDataObjList *player)
{
    beNDMWStatus *status;
    if (item == 0) return false;
    if (item->_kindNo == 3) return true;
    status = (beNDMWStatus *)self->_insight->getManagerByType(beNDMWStatus::getClassMeta());
    if (item->_kindNo == 0) {
        int digimonNo = PlayerInt(player, "DIGIMONNO")->_data;
        int equippable = (1 << digimonNo) & item->getRecordInt(status, "SOUBI");
        igIntList *skills = player->searchIntList("SKILL")->_data;
        int skill = item->getRecordInt(status, "SKILL");
        int required = item->getRecordInt(status, "SKILLPOINT");
        if (equippable != 0 && skills->get(skill) >= required) return true;
        return false;
    } else if (item->_kindNo == 1 || item->_kindNo == 2) {
        int level = PlayerInt(player, "LEVEL")->_data;
        if (level >= item->getRecordInt(status, "LVPOINT")) return true;
        return false;
    }
    return false;
}

bool beNDMWShopCtrlSales::canPlayerUse(beNDMWItemBase *item) {
    return PlayerCanUse(this, item, GetPlayer(this));
}

/* Previews the selected item: equips it with the slot's current equipment stashed, has GAMERAM
 * recalculate the player for SUBWND's preview, then puts the equipment back. */
void beNDMWShopCtrlSales::previewSelected(int preview) {
    beDataObjList *player;
    beNDMWItemBase *item;
    igObjectList *weaponSockets, *mainSlots, *subSlots;
    igObjectList *weaponPockets, *mainPockets;
    int kind;
    int base;
    int show;
    player = GetPlayer(this);
    show = (unsigned char)preview;
    item = 0;
    if (show == 1) {
        base = _nowPage * SALES_PAGE_ROWS;
        item = ((beNDMWItemBase **)SALES_ITEMS(this)->_data)[base + _retCode];
    }
    if (show == 1 && item != 0) {
        weaponSockets = PlayerFolder(player, "POWERSOCKET");
        weaponPockets = PlayerFolder(player, "POWERPOCKET");
        mainSlots = PlayerFolder(player, "MAINSLOT");
        mainPockets = PlayerFolder(player, "MAINPOCKET");
        subSlots = PlayerFolder(player, "SUBSLOT");
        igSmartPointer<beNDMWItemBaseList> stashedSlots = beNDMWItemBaseList::_instantiateRefFromPool(OwnerAllocator(this));
        igSmartPointer<beNDMWItemBaseList> stashedPockets = beNDMWItemBaseList::_instantiateRefFromPool(OwnerAllocator(this));
        kind = item->_kindNo;
        if (kind == ITEM_WEAPON) {
            stashEquipment(weaponSockets, stashedSlots, weaponPockets, stashedPockets);
            EQUIP_FIRST_SLOT(weaponSockets, item)
        } else if (kind == ITEM_BLUE_ARMOR) {
            stashEquipment(mainSlots, stashedSlots, mainPockets, stashedPockets);
            EQUIP_FIRST_SLOT(mainSlots, item)
        } else if (kind == ITEM_YELLOW_ARMOR) {
            stashEquipment(subSlots, stashedSlots, 0, 0);
            EQUIP_FIRST_SLOT(subSlots, item)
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
    for (int slot = 0; slot < slots->_count; slot++) {
        beNDMWItemBase *item = (beNDMWItemBase *)slots->get(slot);
        stashedSlots->append(item);
        if (item != 0) item->_isEquip = 0;
        slots->set(slot, 0);
    }
    if (pockets != 0 && stashedPockets != 0) {
        for (int pocket = 0; pocket < pockets->_count; pocket++) {
            beNDMWItemBase *item = (beNDMWItemBase *)pockets->get(pocket);
            stashedPockets->append(item);
            if (item != 0) item->_isEquip = 0;
            pockets->set(pocket, 0);
        }
    }
}

/* Puts the stashed items back into their slots (and pockets), equipped, and empties the stash. */
void beNDMWShopCtrlSales::restoreEquipment(igObjectList *slots, igObjectList *stashedSlots, igObjectList *pockets, igObjectList *stashedPockets) {
    for (int slot = 0; slot < stashedSlots->_count; slot++) {
        beNDMWItemBase *item = (beNDMWItemBase *)stashedSlots->get(slot);
        slots->set(slot, item);
        if (item != 0) item->_isEquip = 1;
        stashedSlots->set(slot, 0);
    }
    if (pockets != 0 && stashedPockets != 0) {
        for (int pocket = 0; pocket < stashedPockets->_count; pocket++) {
            beNDMWItemBase *item = (beNDMWItemBase *)stashedPockets->get(pocket);
            pockets->set(pocket, item);
            if (item != 0) item->_isEquip = 1;
            stashedPockets->set(pocket, 0);
        }
    }
}

/* Moves the row cursor model to `row` (opening it at the list's origin first), or closes it for -1. */
void beNDMWShopCtrlSales::moveRowCursor(int row) {
    RowCursorSequences rowSequences;
    if (row > -1) {
        rowSequences = g_salesRowCursorSequences;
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

#define RECALC_PLAYER_SELECTED(window) { \
    (window)->_messenger->selectReceivers("GAMERAM", 0, 0); \
    (window)->_messenger->appendInt((window)->_playerNo); \
    (window)->_messenger->dispatchSelected("RECALCPLAYER"); }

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
    ChipStatPrompts statPrompts;
    igMemoryPool *allocator;
    int row;
    int count;
    const char **font;
    igObjectList *deviceFolder;
    igObjectList *chips;
    beDataObjObjectList *folderRecord;
    int rowsOnPage;
    int nextCost;
    int balance;
    int remaining;
    bool pageTurned;
    void *statusManager;
    int index;
    int result;
    beNDMWWindowList *subWindows;
    beNDMWWindowSelect *selector;
    int slot;
    int statIndex;
    int statValue;
    int folderIndex;

    switch (_st0) {
    case SHOP_STATE_OPEN:
        APPEND_INTERNED(_textCloseTypeList, "STWINFONT13");
        APPEND_INTERNED(_textCloseNameList, "font000");
        APPEND_INTERNED(_textCloseTypeList, "STWINFONT35");
        APPEND_INTERNED(_textCloseNameList, "font000");
        for (row = 0, font = g_fontNames; row < CHIPS_PER_PAGE; row++, font++) {
            queueText("STWINFONT14", *font, " ", "LEFT");
            queueText("STWINFONT17", *font, " ", "RIGHT");
        }
        queueText("STWINFONT29", g_fontNames[0], " ", "LEFT");
        queueText("STWINFONT29", "font100", " ", "LEFT");
        queueText("STWINFONT30", g_fontNames[0], " ", "CENTER");
        queueText("STWINFONT30", g_fontNames[1], " ", "CENTER");
        NEXT_STATE(this)
    case SHOP_STATE_RUN:
        switch (_st1) {
        case CHIP_STEP_LIST:
            SEND_PLAYER_MESSAGE(this, "GAMERAM", "GETPLAYER")
            folderRecord = ((beDataObjList *)_messenger->getObject(0))->searchObjectList("DEVICEFOLDER");
            chips = _itemBaseList;
            deviceFolder = folderRecord->_data;
            count = chips->_count;
            for (slot = 0; slot < count; slot++) {
                igObject *held = ((igObject **)chips->_data)[slot];
                RELEASE(held)
            }
            {
                int clearCount = chips->_count;
                int clearSlot;
                for (clearSlot = 0; clearSlot < clearCount; clearSlot++) {
                    ((igObject **)chips->_data)[clearSlot] = 0;
                }
            }
            chips->_count = 0;
            for (folderIndex = 0; folderIndex < deviceFolder->_count; folderIndex++) {
                beNDMWItemBase *device = ((beNDMWItemBase **)deviceFolder->_data)[folderIndex];
                if (device != 0) {
                    int isChip = device->_kindNo == CHIP_KIND;
                    if (isChip) _itemBaseList->append(device);
                }
            }
            if (_itemBaseList->_count <= 0) {
                ENTER_STEP(this, CHIP_STEP_NO_CHIPS)
                _st3 = CHIP_MSG_NO_CHIPS;
                return;
            }
            rowsOnPage = updatePageCount();
            if (_st2 == LIST_OPEN) {
                presentModelAtOrigin("j_shwin", 0, "SQ_XDATAITEMOPEN", "SQ_CLOSE");
                runMessageScript("txt_shop.lua", CHIP_MSG_GUIDE_SCRIPT);
                presentPageArrows(igVec3f(-146.0f, 25.0f, 0.0f), igVec3f(236.0f, 25.0f, 0.0f));
            }
            {
                igSmartPointer<beNDMWStatusSelectE1> pageWin(beNDMWStatusSelectE1::_instantiateRefFromPool(OwnerAllocator(this)));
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
            NEXT_STEP(this)
            return;
        case CHIP_STEP_REFRESH_PAGE:
            if (_retCode != -1) {
                refreshText(1, 1);
            }
            NEXT_STEP(this)
        case CHIP_STEP_SELECT:
            subWindows = _subWindow;
            if (subWindows->_count == _nowProcKazu) {
                result = _retCode;
                if (result != -1) {
                    /* _st3 remembers the row whose description is shown. */
                    if (_st3 != result) {
                        refreshText(0, 1);
                        _st3 = _retCode;
                        return;
                    }
                    selector = AsPageSelector(((igObject **)subWindows->_data)[0]);
                    if (selector != 0 && selector->canRequestFO2TOP()) {
                        pageTurned = false;
                        if (prevPage()) {
                            pageTurned = true;
                        } else if (nextPage()) {
                            pageTurned = true;
                        }
                        if (pageTurned) {
                            ENTER_STATE(selector, SELECT_STATE_RELOAD_TO_TOP)
                            ENTER_STEP(this, CHIP_STEP_REFRESH_PAGE)
                            selector->_selectMax = updatePageCount();
                            return;
                        }
                    }
                }
            } else {
                result = _retCode;
                switch (result) {
                case -1:
                    NEXT_STATE(this)
                    return;
                default:
                    _cursor = result;
                    NEXT_STEP(this)
                    return;
                }
            }
            break;
        case CHIP_STEP_CHECK_COST:
            SEND_PLAYER_MESSAGE(this, "GAMERAM", "GETPLAYER")
            balance = ((beDataObjList *)_messenger->getObject(0))->searchInt("XDATA")->_data;
            index = _cursor + _nowPage * CHIPS_PER_PAGE;
            nextCost = (CHIP_AT(this, index))->getRecordInt((beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()), "NEXTX");
            if (nextCost == -1) {
                ENTER_STEP(this, CHIP_STEP_REFUSED)
                _st3 = CHIP_MSG_MAX_LEVEL;
                return;
            }
            if (balance < nextCost) {
                ENTER_STEP(this, CHIP_STEP_REFUSED)
                _st3 = CHIP_MSG_SHORT_OF_XDATA;
                return;
            }
            NEXT_STEP(this)
            return;
        case CHIP_STEP_UPGRADE:
            switch (_st2) {
            case UPGRADE_SHOW_INFO: {
                beNDMWItemBase *chip;
                void *chipStatusManager;
                int level;
                {
                    igSmartPointer<beNDMWShopSelect00> infoWin(beNDMWShopSelect00::_instantiateRefFromPool(OwnerAllocator(this)));
                    infoWin->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(infoWin.p);
                    int chipIndex = _cursor + _nowPage * CHIPS_PER_PAGE;
                    chipStatusManager = _insight->getManagerByType(beNDMWStatus::getClassMeta());
                    chip = CHIP_AT(this, chipIndex);
                    level = chip->_recNo;
                    if (chip->_isEquip != 0) {
                        /* Preview the equipped chip one level up, then restore it. */
                        chip->_recNo = level + 1;
                        RECALC_PLAYER_SELECTED(this)
                        SEND_PLAYER_MESSAGE(this, "SUBWND", "ONPREVIEW")
                        chip->_recNo = level;
                        RECALC_PLAYER_SELECTED(this)
                    }
                    igSmartPointer<beNDMWItemAbilityChip> nextLevel(beNDMWItemAbilityChip::_instantiateRefFromPool(OwnerAllocator(this)));
                    nextLevel.p->set(level + 1);
                    infoWin.p->queueText("STWINFONT29", g_fontNames[0], nextLevel.p->getRecordString((beNDMWStatus *)chipStatusManager, "NAME"), "LEFT");
                    infoWin->queueText("STWINFONT41", g_fontNames[1], " ", "LEFT");
                    infoWin->queueText("STWINFONT41", g_fontNames[2], " ", "LEFT");
                    infoWin->queueText("STWINFONT41", g_fontNames[3], " ", "LEFT");
                    infoWin->queueText("STWINFONT29", g_fontNames[2], " ", "LEFT");
                    {
                        allocator = OwnerAllocator(this);
                        igSmartPointer<igStringRefList> statKeys(igStringRefList::_instantiateRefFromPool(allocator));
                        APPEND_INTERNED(statKeys.p, "TSUYOSA");
                        APPEND_INTERNED(statKeys.p, "KASHIKOSA");
                        APPEND_INTERNED(statKeys.p, "SEISHIN");
                        APPEND_INTERNED(statKeys.p, "SUBAYASA");
                        APPEND_INTERNED(statKeys.p, "RES_FIRE");
                        APPEND_INTERNED(statKeys.p, "RES_ICE");
                        APPEND_INTERNED(statKeys.p, "RES_THUNDER");
                        APPEND_INTERNED(statKeys.p, "RES_DARK");
                        APPEND_INTERNED(statKeys.p, "CHIMEIRITSU");
                        APPEND_INTERNED(statKeys.p, "HPDRAIN");
                        APPEND_INTERNED(statKeys.p, "MPDRAIN");
                        APPEND_INTERNED(statKeys.p, "CHOHATURITSU");
                        statusManager = _insight->getManagerByType(beNDMWStatus::getClassMeta());
                        igSmartPointer<igIntList> unusedValues = igIntList::_instantiateRefFromPool(OwnerAllocator(this));
                        /* Show the first stat the next level raises, with its explanation. */
                        for (statIndex = 0; statIndex < statKeys->_count; statIndex++) {
                            statValue = nextLevel.p->getRecordInt((beNDMWStatus *)statusManager, statKeys->get(statIndex).p);
                            if (statValue > 0) {
                                sprintf(numberText, "%d", statValue);
                                infoWin->queueText("STWINFONT41", "font011", numberText, "RIGHT");
                                if (statIndex >= CHIP_STAT_PROMPTS) statIndex = CHIP_STAT_PROMPTS - 1;
                                statPrompts = *(const ChipStatPrompts *)g_xdataChipStatPromptCodes;
                                infoWin->_entCode = statPrompts.code[statIndex];
                                break;
                            }
                        }
                    }
                    SEND_PLAYER_MESSAGE(this, "GAMERAM", "GETPLAYER")
                    remaining = ((beDataObjList *)_messenger->getObject(0))->searchInt("XDATA")->_data;
                    sprintf(numberText, "%d", remaining - chip->getRecordInt((beNDMWStatus *)chipStatusManager, "NEXTX"));
                    infoWin->queueText("STWINFONT41", "font012", numberText, "RIGHT");
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            }
            case UPGRADE_CONFIRM:
                if (CHILD_COUNT(this) == _nowProcKazu) break;
                {
                    igSmartPointer<beNDMWShopSelect01> confirmWin(beNDMWShopSelect01::_instantiateRefFromPool(OwnerAllocator(this)));
                    confirmWin->bindContext(this, _insight, _playerNo, CHIP_MSG_CONFIRM);
                    _subWindow->append(confirmWin.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case UPGRADE_COMMIT:
                if (CHILD_COUNT(this) == _nowProcKazu) break;
                SEND_PLAYER_MESSAGE(this, "SUBWND", "OFPREVIEW")
                switch (_retCode) {
                case ANSWER_YES: {
                    beNDMWItemBase *upgraded;
                    void *upgradeStatusManager;
                    int cost;
                    beDataObjList *player;
                    int held;
                    int chipIndex = _cursor + _nowPage * CHIPS_PER_PAGE;
                    upgradeStatusManager = _insight->getManagerByType(beNDMWStatus::getClassMeta());
                    upgraded = CHIP_AT(this, chipIndex);
                    SEND_PLAYER_MESSAGE(this, "GAMERAM", "GETPLAYER")
                    player = (beDataObjList *)_messenger->getObject(0);
                    held = player->searchInt("XDATA")->_data;
                    cost = upgraded->getRecordInt((beNDMWStatus *)upgradeStatusManager, "NEXTX");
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
                ENTER_STEP(this, CHIP_STEP_LIST)
                ENTER_PHASE(this, LIST_REBUILD)
                return;
            }
            break;
        case CHIP_STEP_NO_CHIPS:
            switch (_st2) {
            case NOTICE_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect00> noticeWin(beNDMWShopSelect00::_instantiateRefFromPool(OwnerAllocator(this)));
                    noticeWin->bindContext(this, _insight, _playerNo, _st3);
                    _subWindow->append(noticeWin.p);
                    noticeWin->setPanelName("font100");
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case NOTICE_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    NEXT_STATE(this)
                    return;
                }
                break;
            }
            break;
        case CHIP_STEP_REFUSED:
            switch (_st2) {
            case NOTICE_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect00> noticeWin(beNDMWShopSelect00::_instantiateRefFromPool(OwnerAllocator(this)));
                    noticeWin->bindContext(this, _insight, _playerNo, _st3);
                    _subWindow->append(noticeWin.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case NOTICE_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    ENTER_STEP(this, CHIP_STEP_LIST)
                    ENTER_PHASE(this, LIST_REBUILD)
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
        NEXT_STATE(this)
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
    int count = _itemBaseList->_count;
    int pages;
    int remaining;
    int rows;

    if (count % CHIPS_PER_PAGE) {
        pages = count / CHIPS_PER_PAGE + 1;
    } else {
        pages = count / CHIPS_PER_PAGE;
    }
    _maxPage = pages;
    remaining = _itemBaseList->_count - _nowPage * CHIPS_PER_PAGE;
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

/* Sends `value` to the text cell (`textType`, `cell`) through TEXTCTL: TEXTSET sets the text,
 * SWITCH shows (DISPON) or hides (DISPOFF) it. */
#define SEND_TEXT(window, textType, cell, value, selector) { \
    (window)->_messenger->selectGroup("TEXTCTL"); \
    (window)->_messenger->appendString(textType); \
    (window)->_messenger->appendString(cell); \
    (window)->_messenger->appendString(value); \
    (window)->_messenger->dispatchSelected(selector); }

/* Rewrites the chip names and next-level XDATA costs of the current page with the page counter
 * ("n" of "max"), and the description of the highlighted chip. */
void beNDMWShopCtrlXdataChip::refreshText(int refreshRows, int refreshDescription) {
    char pageDigit[4];
    ChipPriceText priceText;
    void *statusManager;
    int row;
    int index;
    char *name;
    beNDMWItemBase *item;
    int nextCost;
    char *visibility;
    const char **font;
    int selectedIndex;
    beNDMWItemBase *selectedItem;
    char *description;

    statusManager = _insight->getManagerByType(beNDMWStatus::getClassMeta());
    if (refreshRows != 0) {
        font = g_fontNames;
        for (row = 0; row < CHIPS_PER_PAGE; row++, font++) {
            index = row + _nowPage * CHIPS_PER_PAGE;
            if (index < _itemBaseList->_count) {
                item = CHIP_AT(this, index);
                if (item == 0) {
                    continue;
                }
                name = item->getRecordString((beNDMWStatus *)statusManager, "NAME");
                nextCost = item->getRecordInt((beNDMWStatus *)statusManager, "NEXTX");
                SEND_TEXT(this, "STWINFONT14", *font, name, "TEXTSET")
                if (nextCost > 0) {
                    sprintf(priceText.text, "%d", nextCost);
                } else {
                    priceText = dashdashdashdash_2;
                }
                SEND_TEXT(this, "STWINFONT17", *font, priceText.text, "TEXTSET")
                visibility = "DISPON";
            } else {
                visibility = "DISPOFF";
            }
            SEND_TEXT(this, "STWINFONT14", *font, visibility, "SWITCH")
            SEND_TEXT(this, "STWINFONT17", *font, visibility, "SWITCH")
        }
        pageDigit[1] = 0;
        pageDigit[0] = _nowPage + '1';
        SEND_TEXT(this, "STWINFONT30", g_fontNames[0], pageDigit, "TEXTSET")
        pageDigit[0] = _maxPage + '0';
        SEND_TEXT(this, "STWINFONT30", g_fontNames[1], pageDigit, "TEXTSET")
    }
    if (refreshDescription != 0) {
        selectedIndex = _nowPage * CHIPS_PER_PAGE + SelectedRow(this);
        if (selectedIndex < _itemBaseList->_count) {
            selectedItem = CHIP_AT(this, selectedIndex);
            if (selectedItem != 0) {
                description = selectedItem->getRecordString((beNDMWStatus *)statusManager, "TXT");
                SEND_TEXT(this, "STWINFONT29", g_fontNames[0], description, "TEXTSET")
                SEND_TEXT(this, "STWINFONT29", g_fontNames[0], "DISPON", "SWITCH")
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
        _st0 = CurrentState(this) + 1;
        _st3 = 0;
        _st2 = 0;
        _st1 = 0;
        ENTER_STEP(this, DEVICE_STEP_MENU)
    case SHOP_STATE_RUN:
        switch (_st1) {
        case DEVICE_STEP_MENU:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect01> menuWin = beNDMWShopSelect01::_instantiateRefFromPool(OwnerAllocator(this));
                    menuWin->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(menuWin.p);
                    switch (_entCode) {
                    case DEVICE_SHOP_WPU: menuWin->_entCode = WPU_MENU_MESSAGE; break;
                    case DEVICE_SHOP_APU: menuWin->_entCode = APU_MENU_MESSAGE; break;
                    case DEVICE_SHOP_CHIP: menuWin->_entCode = CHIP_MENU_MESSAGE; break;
                    }
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    switch (_retCode) {
                    case DEVICE_CHOICE_BUY:
                        ENTER_STEP(this, DEVICE_STEP_BUY)
                        return;
                    case DEVICE_CHOICE_SELL:
                        ENTER_STEP(this, DEVICE_STEP_SELL)
                        return;
                    default:
                    case DEVICE_CHOICE_LEAVE:
                        NEXT_STATE(this)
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
                    igSmartPointer<beNDMWShopCtrlSales> salesWin = beNDMWShopCtrlSales::_instantiateRefFromPool(OwnerAllocator(this));
                    salesWin->bindContext(this, _insight, _playerNo, _entCode);
                    _subWindow->append(salesWin.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    ENTER_STEP(this, DEVICE_STEP_MENU)
                    return;
                }
                break;
            }
            break;
        case DEVICE_STEP_SELL:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopCtrlSell> sellWin = beNDMWShopCtrlSell::_instantiateRefFromPool(OwnerAllocator(this));
                    sellWin->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(sellWin.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    ENTER_STEP(this, DEVICE_STEP_MENU)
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
        NEXT_STATE(this)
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
