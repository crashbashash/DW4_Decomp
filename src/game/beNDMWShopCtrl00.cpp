#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igTDataList.h"
#include "dw4/datapump/igRandomNumberDispatchView.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/core/igobject_release.h"
#define RELEASE(p) IG_OBJECT_RELEASE((::igObject *)(p));
#define CHIPS_PER_PAGE 12

/* kept local: no include/dw4 home (only CoreLibrary.h declares these). */
#include "dw4/game/ndmw/beNDMWWindowSelect.h"
#include "dw4/core/StringPool.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beDBManager.h"
#include "dw4/game/beDataBase.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/ndmw/beNDMWItemAbilityChip.h"
#include "dw4/game/ndmw/beNDMWItemBase.h"
#include "dw4/game/ndmw/beNDMWItemBaseList.h"
#include "dw4/game/ndmw/beNDMWItemRevisionPocketBase.h"
#include "dw4/game/ndmw/beNDMWShinkaCtrl.h"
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
#include "dw4/game/ndmw/beNDMWStatusTitle03.h"
#include "dw4/game/ndmw/beNDMWWindow.h"
#include "dw4/game/bePadManager.h"
#include "dw4/game/beSystem.h"
#include "dw4/core/igDataLists.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igStringObj.h"
#include <stdio.h>
#include <string.h>
#include "dw4/core/igBoolList.h"

extern "C" char MODELCTRL_16[];
extern "C" char i_messwn_3[];
extern "C" char SQ_STOPEN_3[];
extern "C" char ISSEQNAME_6[];
extern "C" char i_bgclear_2[];
extern "C" char OFFREEZE_3[];
extern "C" char font011_3[];
extern "C" char font012[];
extern "C" char GAMERAM_14[];
extern "C" char RECALCPLAYER_5[];
extern "C" char txt_shop_lua_2[];
extern "C" char TEXTCTL_3[];
extern "C" char STWINFONT14[];
extern "C" char DEFAULTCOLOR_5[];
extern "C" char GETPLAYER_10[];
extern "C" char TSUYOSA_4[];
extern "C" char MAMORI_3[];
extern "C" char KASHIKOSA_4[];
extern "C" char SEISHIN_4[];
extern "C" char SUBAYASA_4[];
extern "C" char MHP_5[];
extern "C" char MMP_6[];
extern "C" char XDATA_4[];
extern "C" char STWINFONT41[];
extern "C" char plus1[];
extern "C" char RIGHT_3[];
extern "C" char percent_d[];
extern "C" char STWINFONT29[];
extern "C" char UPCNT_3[];
extern "C" char HP_6[];
extern "C" char MP_6[];
extern "C" char SUBWND_8[];
extern "C" char UPDATE_3[];
extern "C" char DEVICEFOLDER_4[];
extern "C" char BANKDEVICE_3[];
extern "C" char font100_3[];
extern "C" char DISPOFF[];
extern "C" char SWITCH_2[];
extern "C" char BIT_7[];
extern "C" char BANKBIT_2[];
extern "C" char space_2[];
extern "C" char LEFT_4[];
extern "C" char LEVEL_8[];
extern "C" char coweapon[];
extern "C" char coarmor1[];
extern "C" char coarmor2[];
extern "C" char DATABASE_11[];
extern "C" char GETDATABASE_10[];
extern "C" char ID[];
extern "C" char RATE[];
extern "C" char RANK[];
extern "C" const char *g_fontNames[];
extern "C" char j_shwin[];
extern "C" char SQ_WAIT_5[];
extern "C" char SQ_CLOSE_10[];
extern "C" char i_stcursorleft_2[];
extern "C" char SQ_HIDE_2[];
extern "C" char i_stcursorright_2[];
extern "C" char conItem_2[];
extern "C" char STWINFONT13_2[];
extern "C" char NAME_2[];
extern "C" char STWINFONT17[];
extern "C" char HANBAI_2[];
extern "C" char SQ_CWINOPEN[];
extern "C" char TXT[];
extern "C" char TEXTSET[];
extern "C" char DISPON[];
extern "C" char DISKFOLDER_5[];
extern "C" char SQ_DWINOPEN[];
extern "C" char font010_3[];
extern "C" char font021[];
extern "C" char STWINFONT32[];
extern "C" char font020[];
extern "C" char i_stcursor04_2[];
extern "C" char ISRUN_10[];
extern "C" char GENERATE_13[];
extern "C" char GETSHOPDATA[];
extern "C" char CANCELCOLOR_4[];
extern "C" char GETCOMMON_10[];
extern "C" char COUNTER_4[];
extern "C" char junkexit_lua[];
extern "C" char stagML13_lua[];
extern "C" char j_shback[];
extern "C" char SQ_OPENCARD[];
extern "C" char SQ_OPEN_8[];
extern "C" char ISUSE_9[];
extern "C" char font000_5[];
extern "C" char font001_5[];
extern "C" char j_shbase_2[];
extern "C" char SOUND_8[];
extern "C" char CURSOR_NG_4[];
extern "C" char PLAY_6[];
extern "C" char i_staccount_2[];
extern "C" char STWINFONT34_2[];
extern "C" char j_shcardwin[];
extern "C" char STWINFONT33[];
extern "C" char text_1[];
extern "C" char text_9[];
extern "C" char txt_status_lua_4[];
extern "C" char CARDLIST_3[];
extern "C" char card[];
extern "C" char CARDINFO[];
extern "C" char SQALBUM[];
extern "C" char j_shcard00[];
extern "C" char blank[];
extern "C" char SQ_OPEN00_2[];
extern "C" char SQ_OPEN01_3[];
extern "C" char SQ_OPEN02_3[];
extern "C" char SQ_OPEN03_2[];
extern "C" char SQ_OPEN04_2[];
extern "C" char SQ_OPEN05_2[];
extern "C" char SQ_OPEN06_2[];
extern "C" char SQ_OPEN07_2[];
extern "C" char SQ_OPEN08_2[];
extern "C" char j_shbooster[];
extern "C" char KAKURITSU[];
extern "C" char RARE[];
extern "C" char TALKFONT01[];
extern "C" char COLOR_4[];
extern "C" char *g_fontName1[];
extern "C" char *g_evolveStatRowTexts[];
extern "C" char SQ_STCLOSE_2[];
extern "C" char SQ_SINKAONOPEN[];
extern "C" char STWINFONT31[];
extern "C" char SQ_SINKAOFFOPEN[];
extern "C" char STWINFONT37[];
extern "C" char STWINFONT20[];
extern "C" char STWINFONT43[];
extern "C" char STWINFONT21[];
extern "C" char STWINFONT22[];
extern "C" char DIGIMONNO_6[];
extern "C" char WEAPONEQUIPCHECK[];
extern "C" char shinka_5[];
extern "C" char EXPLANATION_2[];
extern "C" char Lv_2[];
extern "C" char CURRENT2BASE_2[];
extern "C" char MODEL_NAME_2[];
extern "C" char BASE2CURRENT_2[];
extern "C" char WEAPONEQUIPSTRONG[];
extern "C" char MAINSLOT_4[];
extern "C" char SUBSLOT_4[];
extern "C" char POWERPOCKET_4[];
extern "C" char MAINPOCKET_4[];
extern "C" char POWERSOCKETNAME_5[];
extern "C" char PLAYERARMS_4[];
extern "C" char demo_digilab_lua[];
extern "C" char stagML12_lua[];
extern "C" char NINZU_5[];
extern "C" char POWERSOCKET_4[];
extern "C" char font002_4[];
extern "C" char SQ_BITPUTINOPEN[];
extern "C" char STWINFONT36[];
extern "C" char SQ_BITDRAWOUTOPEN[];
extern "C" char SQ_JUNKOPEN[];
extern "C" char font_03d_2[];
extern "C" char font01_d[];
extern "C" char font02_d[];
extern "C" char SELECTCTRL_4[];
extern "C" char i_stcursor03_2[];
extern "C" char ISSELECTNOW_2[];
extern "C" char CURSOR_MOVE_3[];
extern "C" char STWINFONT25[];
extern "C" char SQ_AWINOPEN[];
extern "C" char STWINFONT30[];
extern "C" char KAITORI_2[];
extern "C" char equippedMark_2[];
extern "C" char unequippedMark_2[];
extern "C" char STWINFONT15_2[];
extern "C" char CENTER_4[];
extern "C" char SQ_EWINOPEN[];
extern "C" char SQ_BWINOPEN[];
extern "C" char SOUBI_3[];
extern "C" char SKILL_3[];
extern "C" char SKILLPOINT_3[];
extern "C" char LVPOINT_2[];
extern "C" char ONPREVIEW_2[];
extern "C" char OFPREVIEW_2[];
extern "C" int g_xdataChipStatPromptCodes[8];
extern "C" char STWINFONT35[];
extern "C" char SQ_XDATAITEMOPEN[];
extern "C" char NEXTX[];
extern "C" char RES_FIRE_3[];
extern "C" char RES_ICE_3[];
extern "C" char RES_THUNDER_3[];
extern "C" char RES_DARK_3[];
extern "C" char CHIMEIRITSU_3[];
extern "C" char HPDRAIN_3[];
extern "C" char MPDRAIN_3[];
extern "C" char CHOHATURITSU_3[];

namespace Gap {
namespace Bec {

/* The seven stat rows of the X-data quote: their text fonts and their message prompt numbers. */
struct XdataStatFonts { const char *font[7]; };
struct XdataStatPrompts { int prompt[7]; };
extern "C" XdataStatFonts g_xdataStatFontNames;
extern "C" XdataStatPrompts g_xdataStatPromptIds;

/* The model sequence that places a list's row cursor on each of its rows. */
struct RowCursorSequences { const char *row[12]; } __attribute__((aligned(16)));
extern "C" RowCursorSequences g_diskListCursorSequences;
/* One text (font or model sequence name) per card of a booster pack. */
struct BoosterCardTexts { const char *text[3]; };
extern "C" BoosterCardTexts g_boosterCardNameTexts;
extern "C" BoosterCardTexts g_boosterCardOpenSequences;
extern "C" BoosterCardTexts g_boosterCardNameTextsReset;

extern "C" RowCursorSequences g_sellCursorOpenSequences;

struct ChipPriceText { char text[5]; } __attribute__((aligned(16)));
extern "C" ChipPriceText dashdashdashdash_2;
/* The window's own allocator, or the default selector's when owner allocation is off. */
static inline igMemoryPoolView *OwnerAllocator(const igObject *owner)
{
    igMemoryPoolView *allocator = owner->getMemoryPool();
    if (g_useOwnerAllocator != 0) return allocator;
    return Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
}
extern "C" RowCursorSequences g_salesRowCursorSequences;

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
#define REQUEST_PLAYER(window) SEND_PLAYER_MESSAGE(window, GAMERAM_14, GETPLAYER_10)
/* GAMERAM: recompute the player's derived stats. */
#define RECALC_PLAYER(window) SEND_PLAYER_MESSAGE(window, GAMERAM_14, RECALCPLAYER_5)
/* SUBWND: redraw the player's status windows. */
#define UPDATE_SUBWINDOW(window) SEND_PLAYER_MESSAGE(window, SUBWND_8, UPDATE_3)

/* The window player's data object. */
template <class Window> static inline int GetPlayer(Window *window)
{
    window->_messenger->selectGroup(GAMERAM_14);
    window->_messenger->appendInt(window->_playerNo);
    window->_messenger->dispatchSelected(GETPLAYER_10);
    return (int)window->_messenger->getObject(0);
}

/* A player's integer record (BIT, LEVEL, MHP...). */
static inline ::beDataObjInt *PlayerInt(int player, const char *record)
{
    return igProperty_GetRecord((::igObject *)player, record);
}

/* The item list of a player's folder record (DEVICEFOLDER, DISKFOLDER...). */
static inline igObjectList *PlayerFolder(int player, const char *record)
{
    return (igObjectList *)igProperty_GetRecordFolder((::igObject *)player, record)->_data;
}

/* Drops one reference to a pooled string (reference count at text[-4], chunk header at text[-8]). */
static inline void ReleaseString(const char *text)
{
    if (text != 0) {
        int *header = (int *)text - 2;
        int references = header[1] - 1;
        header[1] = references;
        if (references == 0) StringChunk_ReleaseHeader((StringChunk *)header[0], (StringTokenHeader *)header);
    }
}

/* Appends the pooled copy of `text` to a string list. */
#define APPEND_INTERNED(list, text) { ((Gap::Core::igStringRefList *)(list))->append((const char *)(text)); }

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

static inline void FillHpMp(int player)
{
    int value = PlayerInt(player, MHP_5)->_data;
    PlayerInt(player, HP_6)->_data = value;
    value = PlayerInt(player, MMP_6)->_data;
    PlayerInt(player, MP_6)->_data = value;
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
    igMemoryPoolView *allocator;

    switch (_st0) {
    case SHOP_STATE_OPEN:
        {
            igSmartPointer<beNDMWShopTitle00> shopTitle(beNDMWShopTitle00::_instantiateFromPool(OwnerAllocator(this)));
            shopTitle->bindContext(this, _insight, _playerNo, 0);
            _subWindow->append(shopTitle.p);
        }
        {
            igSmartPointer<beNDMWStatusTitle01> statusTitle1(beNDMWStatusTitle01::_instantiateFromPool(OwnerAllocator(this)));
            statusTitle1->bindContext(this, _insight, _playerNo, 0);
            _subWindow->append(statusTitle1.p);
        }
        {
            igSmartPointer<beNDMWStatusTitle02> statusTitle2(beNDMWStatusTitle02::_instantiateFromPool(OwnerAllocator(this)));
            statusTitle2->bindContext(this, _insight, _playerNo, 0);
            _subWindow->append(statusTitle2.p);
        }
        {
            igSmartPointer<beNDMWStatusTitle03> statusTitle3(beNDMWStatusTitle03::_instantiateFromPool(OwnerAllocator(this)));
            statusTitle3->bindContext(this, _insight, _playerNo, 0);
            _subWindow->append(statusTitle3.p);
        }
        {
            igSmartPointer<beNDMWShopTitle01> serviceTitle(beNDMWShopTitle01::_instantiateFromPool(OwnerAllocator(this)));
            serviceTitle->bindContext(this, _insight, _playerNo, _entCode);
            _subWindow->append(serviceTitle.p);
        }
        NEXT_STATE(this);
        return;
    case SHOP_STATE_RUN:
        switch (_st1) {
        case SHOP_ROOT_OPEN_SERVICE:
            _messenger->selectReceivers(MODELCTRL_16, i_messwn_3, 0);
            _messenger->appendString(SQ_STOPEN_3);
            _messenger->dispatchSelected(ISSEQNAME_6);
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
        _messenger->sendNamed(MODELCTRL_16, i_bgclear_2, 0, OFFREEZE_3);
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
                    igSmartPointer<beNDMWShopSelect01> menu(beNDMWShopSelect01::_instantiateFromPool(OwnerAllocator(this)));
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
                _messenger->selectGroup(GAMERAM_14);
                _messenger->appendInt(_playerNo);
                _messenger->appendBool(0);
                _messenger->dispatchSelected(RECALCPLAYER_5);
                {
                    igSmartPointer<beNDMWShopSelect11> statList(beNDMWShopSelect11::_instantiateFromPool(OwnerAllocator(this)));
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
                        runMessageScript(txt_shop_lua_2, highlighted + XDATA_MSG_STAT_HELP);
                        _st3 = _retCode;
                    }
                    break;
                }
                {
                    int player;
                    int statCap;
                    int cost;
                    int xdata;
                    int statValue;
                    const char *statKey;
                    int i;
                    statFonts = g_xdataStatFontNames;
                    for (i = 0; i < XDATA_STAT_COUNT; i++) {
                        _messenger->selectGroup(TEXTCTL_3);
                        _messenger->appendString(STWINFONT14);
                        _messenger->appendString(statFonts.font[i]);
                        _messenger->dispatchSelected(DEFAULTCOLOR_5);
                    }
                    REQUEST_PLAYER(this);
                    player = (int)_messenger->getObject(0);
                    statCap = XDATA_STAT_CAP;
                    switch (_retCode) {
                    default:
                        ENTER_STEP(this, XDATA_STEP_MAIN_MENU);
                        return;
                    case XDATA_STAT_STRENGTH: statKey = TSUYOSA_4; break;
                    case XDATA_STAT_DEFENSE: statKey = MAMORI_3; break;
                    case XDATA_STAT_WISDOM: statKey = KASHIKOSA_4; break;
                    case XDATA_STAT_SPIRIT: statKey = SEISHIN_4; break;
                    case XDATA_STAT_SPEED: statKey = SUBAYASA_4; break;
                    case XDATA_STAT_MAX_HP: statKey = MHP_5; statCap = XDATA_HP_MP_CAP; break;
                    case XDATA_STAT_MAX_MP: statKey = MMP_6; statCap = XDATA_HP_MP_CAP; break;
                    }
                    statValue = PlayerInt(player, statKey)->_data;
                    ComputeXdataCost(cost, statValue);
                    _parameter = _retCode;
                    {
                        igSmartPointer<beNDMWShopSelect00> quote(beNDMWShopSelect00::_instantiateFromPool(OwnerAllocator(this)));
                        quote->bindContext(this, _insight, _playerNo, 0);
                        _subWindow->append(quote.p);
                        NEXT_PHASE(this);
                        xdata = PlayerInt(player, XDATA_4)->_data;
                        /* _st3: whether the quote offers the upgrade */
                        if (statValue >= statCap) {
                            quote->_entCode = XDATA_MSG_STAT_AT_LIMIT;
                            _st3 = 0;
                        } else if (xdata < cost) {
                            quote->_entCode = XDATA_MSG_NOT_ENOUGH_XDATA;
                            _st3 = 0;
                        } else {
                            int j;
                            quote->queueText(STWINFONT41, font011_3, plus1, RIGHT_3);
                            sprintf(remainingText, percent_d, xdata - cost);
                            quote->queueText(STWINFONT41, font012, remainingText, RIGHT_3);
                            for (j = 0; j < QUOTE_PROMPT_ROWS; j++) {
                                quote->_textCloseTypeList->append(STWINFONT41);
                                quote->_textCloseNameList->append(statFonts.font[j]);
                            }
                            quote->_textCloseTypeList->append(STWINFONT41);
                            quote->_textCloseNameList->append(font011_3);
                            quote->_textCloseTypeList->append(STWINFONT41);
                            quote->_textCloseNameList->append(font012);
                            quote->_textCloseTypeList->append(STWINFONT29);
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
                        igSmartPointer<beNDMWShopSelect01> confirm(beNDMWShopSelect01::_instantiateFromPool(OwnerAllocator(this)));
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
                        int player;
                        const char *statKey;
                        int cost;
                        int xdata;
                        igIntList *upgradeCounts;
                        REQUEST_PLAYER(this);
                        player = (int)_messenger->getObject(0);
                        switch (_parameter) {
                        case XDATA_STAT_STRENGTH: statKey = TSUYOSA_4; break;
                        case XDATA_STAT_DEFENSE: statKey = MAMORI_3; break;
                        case XDATA_STAT_WISDOM: statKey = KASHIKOSA_4; break;
                        case XDATA_STAT_SPIRIT: statKey = SEISHIN_4; break;
                        case XDATA_STAT_SPEED: statKey = SUBAYASA_4; break;
                        case XDATA_STAT_MAX_HP: statKey = MHP_5; break;
                        case XDATA_STAT_MAX_MP: statKey = MMP_6; break;
                        }
                        ComputeXdataCost(cost, PlayerInt(player, statKey)->_data);
                        xdata = PlayerInt(player, XDATA_4)->_data;
                        PlayerInt(player, XDATA_4)->_data = xdata - cost;
                        upgradeCounts = (igIntList *)igProperty_GetRecordIntList((::igObject *)player, UPCNT_3)->_data;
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
                        player = (int)_messenger->getObject(0);
                        FillHpMp(player);
                        UPDATE_SUBWINDOW(this);
                        {
                            igSmartPointer<beNDMWShopSelect00> notice(beNDMWShopSelect00::_instantiateFromPool(OwnerAllocator(this)));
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
                        igSmartPointer<beNDMWShopSelect01> question(beNDMWShopSelect01::_instantiateFromPool(OwnerAllocator(this)));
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
                    igSmartPointer<beNDMWShopCtrlXdataChip> chips(beNDMWShopCtrlXdataChip::_instantiateFromPool(OwnerAllocator(this)));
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
        int player;
        RECALC_PLAYER(this);
        REQUEST_PLAYER(this);
        player = (int)_messenger->getObject(0);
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
    window->_messenger->selectGroup(TEXTCTL_3);
    window->_messenger->appendString(STWINFONT29);
    window->_messenger->appendString(font100_3);
    window->_messenger->appendString(DISPOFF);
    window->_messenger->dispatchSelected(SWITCH_2);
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
                    igSmartPointer<beNDMWShopSelect01> menu(beNDMWShopSelect01::_instantiateFromPool(OwnerAllocator(this)));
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
                    igSmartPointer<beNDMWShopSelect01> menu(beNDMWShopSelect01::_instantiateFromPool(OwnerAllocator(this)));
                    menu->bindContext(this, _insight, _playerNo, BANK_MSG_KIND_MENU);
                    _subWindow->append(menu.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    switch (_retCode) {
                    case BANK_KIND_DEVICES: {
                        int player;
                        igObjectList *bank;
                        REQUEST_PLAYER(this);
                        player = (int)_messenger->getObject(0);
                        igProperty_GetRecordFolder((::igObject *)player, DEVICEFOLDER_4);
                        bank = (igObjectList *)igProperty_GetRecordFolder((::igObject *)player, BANKDEVICE_3)->_data;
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
                    igSmartPointer<beNDMWStatusCtrlD0> list(beNDMWStatusCtrlD0::_instantiateFromPool(OwnerAllocator(this)));
                    list->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(list.p);
                    list->_isAutoClose = 0;
                    list->_isEquipDisable = 1;
                    if (_st1 == BANK_STEP_WITHDRAW_DEVICES) list->_isBankFolder = 1;
                }
                switch (_st1) {
                case BANK_STEP_DEPOSIT_DEVICES:
                    runMessageScript(txt_shop_lua_2, BANK_MSG_DEPOSIT_DEVICE);
                    break;
                case BANK_STEP_WITHDRAW_DEVICES:
                    runMessageScript(txt_shop_lua_2, BANK_MSG_WITHDRAW_DEVICE);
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
                        int player;
                        igObjectList *folder;
                        igObjectList *bank;
                        ::beNDMWItemBase *device;
                        int picked;
                        REQUEST_PLAYER(this);
                        player = (int)_messenger->getObject(0);
                        folder = (igObjectList *)igProperty_GetRecordFolder((::igObject *)player, DEVICEFOLDER_4)->_data;
                        bank = (igObjectList *)igProperty_GetRecordFolder((::igObject *)player, BANKDEVICE_3)->_data;
                        picked = _retCode;
                        switch (_st1) {
                        case BANK_STEP_DEPOSIT_DEVICES:
                            device = (::beNDMWItemBase *)folder->get(picked);
                            if (bank->_count >= BANK_DEVICE_CAPACITY) {
                                ENTER_PHASE(this, BANK_DEVICES_OPEN_NOTICE);
                                _st3 = BANK_MSG_BANK_FULL;
                                return;
                            }
                            if (device->_isEquip == 0) {
                                bank->append((igObject *)device);
                                ((Gap::Core::igObjectList *)((igTDataList< ::igObject *> *)folder))->removeByValue((Gap::Core::igObject *)device, 0);
                            }
                            ENTER_PHASE(list, DEVICE_LIST_REOPEN);
                            return;
                        case BANK_STEP_WITHDRAW_DEVICES:
                            device = (::beNDMWItemBase *)bank->get(picked);
                            if (folder->_count >= DEVICE_FOLDER_CAPACITY) {
                                ENTER_PHASE(this, BANK_DEVICES_OPEN_NOTICE);
                                _st3 = BANK_MSG_DEVICE_FOLDER_FULL;
                                return;
                            }
                            folder->append((igObject *)device);
                            ((Gap::Core::igObjectList *)((igTDataList< ::igObject *> *)bank))->removeByValue((Gap::Core::igObject *)device, 0);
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
                    igSmartPointer<beNDMWShopSelect00> notice(beNDMWShopSelect00::_instantiateFromPool(OwnerAllocator(this)));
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
                    igSmartPointer<beNDMWShopCtrlEditBit> editor(beNDMWShopCtrlEditBit::_instantiateFromPool(OwnerAllocator(this)));
                    editor->bindContext(this, _insight, _playerNo, _bankMenu);
                    _subWindow->append(editor.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    if (_retCode != SELECT_NONE) {
                        int amount;
                        int player;
                        int bits;
                        int bankBits;
                        REQUEST_PLAYER(this);
                        player = (int)_messenger->getObject(0);
                        amount = _retCode;
                        if (_bankMenu == BANK_MENU_DEPOSIT) {
                            bits = PlayerInt(player, BIT_7)->_data;
                            bankBits = PlayerInt(player, BANKBIT_2)->_data;
                            bits = bits - amount;
                            bankBits = bankBits + amount;
                            PlayerInt(player, BIT_7)->_data = bits;
                            PlayerInt(player, BANKBIT_2)->_data = bankBits;
                        } else {
                            bits = PlayerInt(player, BIT_7)->_data;
                            bankBits = PlayerInt(player, BANKBIT_2)->_data;
                            bits = bits + amount;
                            bankBits = bankBits - amount;
                            PlayerInt(player, BIT_7)->_data = bits;
                            PlayerInt(player, BANKBIT_2)->_data = bankBits;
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
                    igSmartPointer<beNDMWShopSelect00> notice(beNDMWShopSelect00::_instantiateFromPool(OwnerAllocator(this)));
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
    (window)->_messenger->selectGroup(TEXTCTL_3); \
    (window)->_messenger->appendString(font); \
    (window)->_messenger->appendString(label); \
    (window)->_messenger->appendString(DISPOFF); \
    (window)->_messenger->dispatchSelected(SWITCH_2); }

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
        queueText(STWINFONT29, font100_3, space_2, LEFT_4);
        NEXT_STATE(this)
    case SHOP_STATE_RUN:
        switch (_st1) {
        case CNOS_SELECT_DEVICE:
            switch (_st2) {
            case SELECT_OPEN_LIST:
                {
                    igSmartPointer<beNDMWStatusCtrlD0> list(beNDMWStatusCtrlD0::_instantiateFromPool(OwnerAllocator(this)));
                    list->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(list.p);
                    list->_isAutoClose = 0;
                    list->_isUnknownEnable = 1;
                }
                runMessageScript(txt_shop_lua_2, 0x5AA);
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
                        if (PlayerInt((int)_messenger->getObject(0), BIT_7)->_data < CNOS_PRICE) {
                            ENTER_STEP(this, CNOS_SHORT_OF_BITS)
                        } else {
                            ENTER_STEP(this, CNOS_CONVERT)
                        }
                        HIDE_TEXT(this, STWINFONT29, font100_3)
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
                    igSmartPointer<beNDMWShopSelect00> message(beNDMWShopSelect00::_instantiateFromPool(OwnerAllocator(this)));
                    message->bindContext(this, _insight, _playerNo, 0x5AC);
                    _subWindow->append(message.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case 1:
                if (CHILD_COUNT(this) == _nowProcKazu) break;
                {
                    igSmartPointer<beNDMWShopSelect01> yesNo(beNDMWShopSelect01::_instantiateFromPool(OwnerAllocator(this)));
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
                    int player;
                    ::beNDMWItemBase *device;
                    int row;
                    REQUEST_PLAYER(this)
                    player = (int)_messenger->getObject(0);
                    {
                        int bits = PlayerInt(player, BIT_7)->_data;
                        ::beDataObjInt *money = PlayerInt(player, BIT_7);
                        money->_data = bits - CNOS_PRICE;
                    }
                    UPDATE_SUBWINDOW(this)
                    device = ((::beNDMWItemBase **)PlayerFolder(player, DEVICEFOLDER_4)->_data)[_selectCursor];
                    level = PlayerInt(player, LEVEL_8)->_data;
                    if (level <= 40) band = 1;
                    else if (level <= 100) band = 2;
                    else if (level <= 200) band = 3;
                    else if (level <= 300) band = 4;
                    else if (level <= 400) band = 5;
                    else band = 6;
                    igStringRef tableName;
                    if (device->_kindNo == DEVICE_WEAPON) {
                        tableName = coweapon;
                    } else if (device->_kindNo == DEVICE_BLUE_ARMOR) {
                        tableName = coarmor1;
                    } else if (device->_kindNo == DEVICE_YELLOW_ARMOR) {
                        tableName = coarmor2;
                    }
                    _messenger->sendNamed(DATABASE_11, tableName.p, 0, GETDATABASE_10);
                    table = (int)_messenger->getObject(0);
                    /* Row band*100 holds the band's entry count; its entries follow it. */
                    bandRow = band * 100;
                    entryCount = beDataBase_GetRecordInt((::beDataBase *)table, bandRow, ID);
                    roll = ((igRandomNumberDispatchView *)((beSystem *)((::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()))->_system)->_random.p)->genrand() % RATE_TOTAL;
                    rateSum = 0;
                    entry = 1;
                    if (entryCount > 0) {
                        do {
                            row = bandRow + entry;
                            rateSum += beDataBase_GetRecordInt((::beDataBase *)table, row, RATE);
                            if (rateSum >= (int)roll) {
                                int id = beDataBase_GetRecordInt((::beDataBase *)table, row, ID);
                                beDataBase_GetRecordInt((::beDataBase *)table, row, RANK);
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
                    HIDE_TEXT(this, STWINFONT29, font100_3)
                    return;
                }
                break;
            }
            break;
        case CNOS_SHORT_OF_BITS:
            switch (_st2) {
            case 0:
                {
                    igSmartPointer<beNDMWShopSelect00> message(beNDMWShopSelect00::_instantiateFromPool(OwnerAllocator(this)));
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
    messenger->appendString(beDataBase_GetRecordString((::beDataBase *)database, record, key));
}

/* How many of a disk item the player holds. */
static inline int DiskCount(const ::beNDMWItemDisk *disk) { return disk->_kazu; }

void beNDMWShopCtrl50::update() {
    const igObjectList *heldDisks;
    int conItems;
    int row;
    int cost;
    int totalPrice;
    int player;
    int heldCount;
    int slot;
    int bits;
    ::beDataObjInt *money;
    const igObjectList *ownedDisks;
    int ownedSlot;
    ::beNDMWItemDisk *disk;
    ::beNDMWItemDisk *ownedDisk;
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
                    igSmartPointer<beNDMWShopSelect01> menu(beNDMWShopSelect01::_instantiateFromPool(OwnerAllocator(this)));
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
                presentModelAtOrigin(j_shwin, 0, SQ_WAIT_5, SQ_CLOSE_10);
                presentModel(i_stcursorleft_2, 0, SQ_HIDE_2, SQ_CLOSE_10, igVec3f(-146.0f, 25.0f, 0.0f));
                presentModel(i_stcursorright_2, 0, SQ_HIDE_2, SQ_CLOSE_10, igVec3f(236.0f, 25.0f, 0.0f));
                _messenger->sendNamed(DATABASE_11, conItem_2, 0, GETDATABASE_10);
                conItems = (int)_messenger->getObject(0);
                _textCloseTypeList->append(STWINFONT13_2);
                _textCloseNameList->append(g_fontNames[0]);
                runMessageScript(txt_shop_lua_2, 0x5DD);
                row = 0;
                font = g_fontNames;
                do {
                    queueText(STWINFONT14, *font, beDataBase_GetRecordString((::beDataBase *)conItems, row, NAME_2), LEFT_4);
                    queueNumberText(STWINFONT17, *font, beDataBase_GetRecordInt((::beDataBase *)conItems, row, HANBAI_2), RIGHT_3);
                    row += 1;
                    font += 1;
                } while (row < DISK_ROWS);
                queueText(STWINFONT29, g_fontNames[0], space_2, LEFT_4);
                NEXT_PHASE(this)
            case LIST_SELECT:
                moveRowCursor(-1);
                _messenger->sendNamed(MODELCTRL_16, j_shwin, 0, SQ_CWINOPEN);
                {
                    igSmartPointer<beNDMWStatusSelectE1> select(beNDMWStatusSelectE1::_instantiateFromPool(OwnerAllocator(this)));
                    select->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(select.p);
                    select->_offsetPos.set(-121.0f, 128.0f, 0.0f);
                    select->_startPoint = _cursor;
                    select->_selectMax = DISK_ROWS;
                    select->_textCloseTypeList->append(STWINFONT29);
                    select->_textCloseNameList->append(font100_3);
                    select->runMessageScript(txt_shop_lua_2, 0x611);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
                _retCode = _cursor;
            case LIST_DESCRIBE:
                if (_retCode != -1) {
                    _messenger->sendNamed(DATABASE_11, conItem_2, 0, GETDATABASE_10);
                    conItems = (int)_messenger->getObject(0);
                    _messenger->selectGroup(TEXTCTL_3);
                    _messenger->appendString(STWINFONT29);
                    _messenger->appendString(g_fontNames[0]);
                    AppendRecordString(_messenger, conItems, _retCode, TXT);
                    _messenger->dispatchSelected(TEXTSET);
                    _messenger->selectGroup(TEXTCTL_3);
                    _messenger->appendString(STWINFONT29);
                    _messenger->appendString(g_fontNames[0]);
                    _messenger->appendString(DISPON);
                    _messenger->dispatchSelected(SWITCH_2);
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
                        heldDisks = PlayerFolder((int)_messenger->getObject(0), DISKFOLDER_5);
                        heldCount = 0;
                        slot = 0;
                        if (0 < heldDisks->_count) {
                            do {
                                disk = ((::beNDMWItemDisk **)heldDisks->_data)[slot];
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
                _messenger->sendNamed(MODELCTRL_16, j_shwin, 0, SQ_DWINOPEN);
                {
                    igSmartPointer<beNDMWShopSelect52> quantity(beNDMWShopSelect52::_instantiateFromPool(OwnerAllocator(this)));
                    quantity->bindContext(this, _insight, _playerNo, DISK_STACK_MAX - _diskCnt);
                    _subWindow->append(quantity.p);
                    quantity->_offsetPos.set(52.0f, -69.0f, 0.0f);
                    quantity->_textCloseTypeList->append(STWINFONT29);
                    quantity->_textCloseNameList->append(font100_3);
                    runMessageScript(txt_shop_lua_2, 0x624);
                    runMessageScript(txt_shop_lua_2, 0x5DE);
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
                _messenger->sendNamed(DATABASE_11, conItem_2, 0, GETDATABASE_10);
                _tanka = beDataBase_GetRecordInt((::beDataBase *)_messenger->getObject(0), _conItemNo, HANBAI_2);
                _kazu = _st3;
                cost = _tanka * _kazu;
                REQUEST_PLAYER(this)
                if (cost <= PlayerInt((int)_messenger->getObject(0), BIT_7)->_data) {
                    NEXT_PHASE(this)
                    return;
                }
                ENTER_STEP(this, DISK_NOTICE)
                _st3 = 0x622;
                return;
            case PURCHASE_ANNOUNCE:
                {
                    igSmartPointer<beNDMWShopSelect00> message(beNDMWShopSelect00::_instantiateFromPool(OwnerAllocator(this)));
                    message->bindContext(this, _insight, _playerNo, 0x613);
                    _subWindow->append(message.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case PURCHASE_CONFIRM:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    {
                        igSmartPointer<beNDMWShopSelect01> yesNo(beNDMWShopSelect01::_instantiateFromPool(OwnerAllocator(this)));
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
                        player = (int)_messenger->getObject(0);
                        bits = PlayerInt(player, BIT_7)->_data;
                        money = PlayerInt(player, BIT_7);
                        money->_data = bits - totalPrice;
                        UPDATE_SUBWINDOW(this)
                        ownedDisks = PlayerFolder(player, DISKFOLDER_5);
                        ownedSlot = 0;
                        if (0 < ownedDisks->_count) {
                            do {
                                ownedDisk = ((::beNDMWItemDisk **)ownedDisks->_data)[ownedSlot];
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
                    igSmartPointer<beNDMWShopSelect00> message(beNDMWShopSelect00::_instantiateFromPool(OwnerAllocator(this)));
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
                    igSmartPointer<beNDMWShopCtrlSell> sell(beNDMWShopCtrlSell::_instantiateFromPool(OwnerAllocator(this)));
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

    _messenger->sendNamed(DATABASE_11, conItem_2, 0, GETDATABASE_10);
    conItems = (int)_messenger->getObject(0);
    quantity = (DISK_STACK_MAX - _diskCnt) - _retCode;
    unitPrice = beDataBase_GetRecordInt((::beDataBase *)conItems, _conItemNo, HANBAI_2);
    sprintf(text, percent_d, quantity);
    _messenger->selectGroup(TEXTCTL_3);
    _messenger->appendString(STWINFONT32);
    _messenger->appendString(font010_3);
    _messenger->appendString(text);
    _messenger->dispatchSelected(TEXTSET);
    sprintf(text, percent_d, quantity * unitPrice);
    _messenger->selectGroup(TEXTCTL_3);
    _messenger->appendString(STWINFONT32);
    _messenger->appendString(font021);
    _messenger->appendString(text);
    _messenger->dispatchSelected(TEXTSET);
}

/* Hides the quantity window's labels: the caption (font020), the quantity and the total price. */
void beNDMWShopCtrl50::hideQuantity() {
    HIDE_TEXT(this, STWINFONT32, font020)
    HIDE_TEXT(this, STWINFONT32, font010_3)
    HIDE_TEXT(this, STWINFONT32, font021)
}

/* Moves the disk list's row cursor model to `row` (generating it on first use), or closes it
 * for a negative row. */
void beNDMWShopCtrl50::moveRowCursor(int row) {
    RowCursorSequences rowSequences;
    if (row > -1) {
        rowSequences = g_diskListCursorSequences;
        _messenger->sendNamed(MODELCTRL_16, i_stcursor04_2, 0, ISRUN_10);
        if (_messenger->getBool(0)) {
            _messenger->sendNamed(MODELCTRL_16, i_stcursor04_2, 0, rowSequences.row[row]);
            return;
        }
        _messenger->selectReceivers(MODELCTRL_16, i_stcursor04_2, 0);
        _messenger->appendString(rowSequences.row[row]);
        _messenger->appendVec3(igVec3f(-121.0f, 128.0f, 0));
        _messenger->dispatchSelected(GENERATE_13);
        return;
    }
    _messenger->sendNamed(MODELCTRL_16, i_stcursor04_2, 0, ISRUN_10);
    if (_messenger->getBool(0)) {
        _messenger->sendNamed(MODELCTRL_16, i_stcursor04_2, 0, SQ_CLOSE_10);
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
        _messenger->selectGroup(SUBWND_8);
        _messenger->appendInt(SUBWND_MODE_JUNK);
        _messenger->dispatchSelected(GETSHOPDATA);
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
                    igSmartPointer<beNDMWShopSelect01> menu(beNDMWShopSelect01::_instantiateFromPool(OwnerAllocator(this)));
                    menu->bindContext(this, _insight, _playerNo, 0x79e);
                    _subWindow->append(menu.p);
                    menu->_startPoint = _junkMenu;
                    igSmartPointer<igBoolList> enabled(igBoolList::_instantiateFromPool(OwnerAllocator(this)));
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
                        _messenger->selectGroup(TEXTCTL_3);
                        _messenger->appendString(STWINFONT29);
                        _messenger->appendString(g_fontNames[i]);
                        if (enabled->get(i)) {
                            _messenger->dispatchSelected(DEFAULTCOLOR_5);
                        } else {
                            _messenger->dispatchSelected(CANCELCOLOR_4);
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
                            _messenger->selectGroup(TEXTCTL_3);
                            _messenger->appendString(STWINFONT29);
                            _messenger->appendString(g_fontNames[i]);
                            _messenger->dispatchSelected(DEFAULTCOLOR_5);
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
                    igSmartPointer<beNDMWShopCtrlEditBit> amount(beNDMWShopCtrlEditBit::_instantiateFromPool(OwnerAllocator(this)));
                    amount->bindContext(this, _insight, _playerNo, EDITBIT_MODE_DONATE);
                    _subWindow->append(amount.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
            case CHILD_WAIT:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    if (_retCode != RET_CANCEL) {
                        igIntList *counters;
                        _messenger->sendGroup(GAMERAM_14, GETCOMMON_10);
                        counters = (igIntList *)igProperty_GetRecordIntList((::igObject *)_messenger->getObject(0), COUNTER_4)->_data;
                        {
                            int count = counters->_count;
                            int *giftTotal = &counters->get(COUNTER_JUNK_GIFT);
                            int newTotal = *giftTotal + (int)_retCode;
                            if (count != 0 && count > COUNTER_JUNK_GIFT) *giftTotal = newTotal;
                        }
                        _messenger->selectGroup(GAMERAM_14);
                        _messenger->appendInt(_playerNo);
                        _messenger->dispatchSelected(GETPLAYER_10);
                        {
                            int player = (int)_messenger->getObject(0);
                            int bitsLeft = igProperty_GetRecord((::igObject *)player, BIT_7)->_data - _retCode;
                            igProperty_GetRecord((::igObject *)player, BIT_7)->_data = bitsLeft;
                        }
                        _messenger->selectGroup(SUBWND_8);
                        _messenger->appendInt(_playerNo);
                        _messenger->dispatchSelected(UPDATE_3);
                        ENTER_STEP(this, JUNK_STEP_MENU);
                        {
                            int thresholds[] = { 1000, 6000, 26000, 86000, 206000, 456000, 956000, 1956000, 3956000, -1 };
                            int *threshold = thresholds;
                            if (*threshold != -1) {
                                do {
                                    if (_totalGift < *threshold && counters->get(COUNTER_JUNK_GIFT) >= *threshold) {
                                        beLua__RunNamedChunk((beLua *)_insight->getManagerByType(g_beLua_metaObject), junkexit_lua, stagML13_lua);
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
                    igSmartPointer<beNDMWShopCtrlSales> sales(beNDMWShopCtrlSales::_instantiateFromPool(OwnerAllocator(this)));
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
                    igSmartPointer<beNDMWShopSelect00> message(beNDMWShopSelect00::_instantiateFromPool(OwnerAllocator(this)));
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
            presentModelAtOrigin(j_shback, 0, SQ_OPENCARD, SQ_CLOSE_10);
            presentModelAtOrigin(i_bgclear_2, 0, SQ_OPEN_8, SQ_CLOSE_10);
            NEXT_STEP(this);
            return;
        case CARD_SETUP_TITLES:
            _messenger->selectReceivers(MODELCTRL_16, j_shback, 0);
            _messenger->appendString(SQ_OPENCARD);
            _messenger->dispatchSelected(ISSEQNAME_6);
            if (_messenger->getBool(0) != 1) {
                {
                    igSmartPointer<beNDMWShopTitle03> shopTitle(beNDMWShopTitle03::_instantiateFromPool(OwnerAllocator(this)));
                    shopTitle->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(shopTitle.p);
                }
                {
                    igSmartPointer<beNDMWStatusTitle03> account(beNDMWStatusTitle03::_instantiateFromPool(OwnerAllocator(this)));
                    account->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(account.p);
                    _account = account;
                    _account->setCancelPromptEnabled(0);
                }
                {
                    igSmartPointer<beNDMWShopTitle01> serviceTitle(beNDMWShopTitle01::_instantiateFromPool(OwnerAllocator(this)));
                    serviceTitle->bindContext(this, _insight, _playerNo, _entCode);
                    _subWindow->append(serviceTitle.p);
                }
                for (i = 0; i < MAX_PLAYERS; i++) {
                    _messenger->selectGroup(GAMERAM_14);
                    _messenger->appendInt(i);
                    _messenger->dispatchSelected(GETPLAYER_10);
                    if (igProperty_GetRecordByte((::igObject *)_messenger->getObject(0), ISUSE_9)->_data != 0) {
                        _playerNoList->append(i);
                    }
                }
                {
                    igSmartPointer<beNDMWStatusTitle01> playerTitle(beNDMWStatusTitle01::_instantiateFromPool(OwnerAllocator(this)));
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
            _messenger->selectReceivers(MODELCTRL_16, i_messwn_3, 0);
            _messenger->appendString(SQ_OPEN_8);
            _messenger->dispatchSelected(ISSEQNAME_6);
            if ((_messenger->getBool(0) != 1) && (_entCode == SUBWND_MODE_CARD)) {
                ENTER_STEP(this, CARD_STEP_MENU);
                return;
            }
            break;
        case CARD_STEP_MENU:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect02> menu(beNDMWShopSelect02::_instantiateFromPool(OwnerAllocator(this)));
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
                    igSmartPointer<beNDMWShopSelect02> picker(beNDMWShopSelect02::_instantiateFromPool(OwnerAllocator(this)));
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
                            igSmartPointer<beNDMWShopCtrlA1> playerMenu(beNDMWShopCtrlA1::_instantiateFromPool(OwnerAllocator(this)));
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
    ::beNDMWItemDisk *disk;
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
                _messenger->selectReceivers(MODELCTRL_16, j_shbase_2, _playerNo);
                _messenger->appendString(SQ_OPEN_8);
                _messenger->dispatchSelected(ISSEQNAME_6);
                if (_messenger->getBool(0) == 1) {
                    return;
                }
                {
                    igSmartPointer<beNDMWShopSelect02> menu(beNDMWShopSelect02::_instantiateFromPool(OwnerAllocator(this)));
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
                _messenger->selectGroup(GAMERAM_14);
                _messenger->appendInt(_playerNo);
                _messenger->dispatchSelected(GETPLAYER_10);
                disks = (igObjectList *)igProperty_GetRecordFolder((::igObject *)_messenger->getObject(0), DISKFOLDER_5)->_data;
                boosters = 0;
                i = 0;
                while (i < disks->_count) {
                    disk = ((::beNDMWItemDisk **)disks->_data)[i];
                    if (disk != 0 && disk->_recNo == CARD_BOOSTER_REC_NO) {
                        boosters = DiskCount(disk);
                        break;
                    }
                    i++;
                }
                if (boosters > 0) {
                    igSmartPointer<beNDMWShopCtrlA2> opener(beNDMWShopCtrlA2::_instantiateFromPool(OwnerAllocator(this)));
                    opener->bindContext(this, _insight, _playerNo, boosters);
                    _subWindow->append(opener.p);
                } else {
                    igSmartPointer<beNDMWShopSelect03> message(beNDMWShopSelect03::_instantiateFromPool(OwnerAllocator(this)));
                    message->bindContext(this, _insight, _playerNo, 0x7D7);
                    _subWindow->append(message.p);
                    _messenger->selectGroup(SOUND_8);
                    _messenger->appendString(CURSOR_NG_4);
                    _messenger->dispatchSelected(PLAY_6);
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
                _messenger->sendNamed(MODELCTRL_16, i_staccount_2, 0, SQ_CLOSE_10);
                _messenger->sendNamed(MODELCTRL_16, i_messwn_3, 0, SQ_CLOSE_10);
                _messenger->selectGroup(TEXTCTL_3);
                _messenger->appendString(STWINFONT34_2);
                _messenger->appendString(g_fontNames[2]);
                _messenger->appendString(DISPOFF);
                _messenger->dispatchSelected(SWITCH_2);
                {
                    igSmartPointer<beNDMWShopSelectA0> pager(beNDMWShopSelectA0::_instantiateFromPool(OwnerAllocator(this)));
                    pager->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(pager.p);
                }
                showFirstAlbumPage();
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this);
                return;
            case ALBUM_SHOW_PAGE_COUNT:
                _messenger->selectReceivers(MODELCTRL_16, j_shcardwin, 0);
                _messenger->appendString(SQ_OPEN_8);
                _messenger->dispatchSelected(ISSEQNAME_6);
                if (_messenger->getBool(0) == 1) {
                    return;
                }
                _messenger->selectGroup(TEXTCTL_3);
                _messenger->appendString(STWINFONT33);
                _messenger->appendString(font000_5);
                _messenger->appendString(text_1);
                _messenger->dispatchSelected(TEXTSET);
                _messenger->selectGroup(TEXTCTL_3);
                _messenger->appendString(STWINFONT33);
                _messenger->appendString(font001_5);
                _messenger->appendString(text_9);
                _messenger->dispatchSelected(TEXTSET);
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
                    runMessageScript(txt_status_lua_4, 0);
                    _messenger->selectGroup(TEXTCTL_3);
                    _messenger->appendString(STWINFONT34_2);
                    _messenger->appendString(g_fontNames[2]);
                    _messenger->appendString(DISPON);
                    _messenger->dispatchSelected(SWITCH_2);
                    _messenger->selectReceivers(MODELCTRL_16, i_staccount_2, 0);
                    _messenger->appendString(SQ_OPEN_8);
                    _messenger->appendVec3(igVec3f(g_vec3Zero[0], g_vec3Zero[1], g_vec3Zero[2]));
                    _messenger->dispatchSelected(GENERATE_13);
                    _messenger->selectReceivers(MODELCTRL_16, i_messwn_3, 0);
                    _messenger->appendString(SQ_OPEN_8);
                    _messenger->appendVec3(igVec3f(g_vec3Zero[0], g_vec3Zero[1], g_vec3Zero[2]));
                    _messenger->dispatchSelected(GENERATE_13);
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
    if (g_stringPool == 0) {
        int pool = (int)StringPool_Allocate(0x10);
        if (pool != 0) {
            pool = (int)StringPool_Construct((StringPool *)pool);
        }
        g_stringPool = (StringPool *)pool;
    }
    return StringPool_Intern(g_stringPool, 0);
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
    _messenger->selectGroup(GAMERAM_14);
    _messenger->appendInt(_playerNo);
    _messenger->dispatchSelected(GETPLAYER_10);
    owned = (igBoolList *)igProperty_GetRecordArray((::igObject *)_messenger->getObject(0), CARDLIST_3)->_data;
    _messenger->sendNamed(DATABASE_11, card, 0, GETDATABASE_10);
    if (_messenger->getObjectCount() > 0) {
        database = (int)_messenger->getObject(0);
    } else {
        return;
    }
    for (slot = 0; slot < CARDS_PER_PAGE; slot++) {
        /* Both lookups are repeated below; these results are unused. */
        beDataBase_GetRecordString((::beDataBase *)database, slot, CARDINFO);
        beDataBase_GetRecordString((::beDataBase *)database, slot, SQALBUM);
        if (*(unsigned char *)(owned->_data + slot) != 0) {
            igStringRef name(beDataBase_GetRecordString((::beDataBase *)database, slot, CARDINFO));
            presentModelAtOrigin(name.p, 0, beDataBase_GetRecordString((::beDataBase *)database, slot, SQALBUM), 0);
            _cardInfoList->append(name);
            _cardRamNoList->append(0);
        } else {
            presentModelAtOrigin(j_shcard00, slot, beDataBase_GetRecordString((::beDataBase *)database, slot, SQALBUM), 0);
            _cardInfoList->append(j_shcard00);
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
    _messenger->selectGroup(GAMERAM_14);
    _messenger->appendInt(_playerNo);
    _messenger->dispatchSelected(GETPLAYER_10);
    owned = (igBoolList *)igProperty_GetRecordArray((::igObject *)_messenger->getObject(0), CARDLIST_3)->_data;
    page = _retCode;
    _messenger->sendNamed(DATABASE_11, card, 0, GETDATABASE_10);
    if (_messenger->getObjectCount() > 0) {
        database = (int)_messenger->getObject(0);
    } else {
        return;
    }
    pageText[1] = 0;
    pageText[0] = page + '1';
    _messenger->selectGroup(TEXTCTL_3);
    _messenger->appendString(STWINFONT33);
    _messenger->appendString(font000_5);
    _messenger->appendString(pageText);
    _messenger->dispatchSelected(TEXTSET);
    switch (page) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
        for (slot = 0; slot < CARDS_PER_PAGE; slot++) {
            igStringRef shown = _cardInfoList->get(slot);
            int cardNo = page * CARDS_PER_PAGE + slot;
            int ramNo = _cardRamNoList->get(slot);
            if (cardNo > LAST_CARD_NO) {
                sendModelSequence(shown.p, ramNo, SQ_CLOSE_10);
                StringList_SetRetained((int)_cardInfoList.p, slot, igStringRef(blank));
                IntList_SetAt((int)_cardRamNoList.p, slot, NO_MODEL);
            } else if (*(unsigned char *)(owned->_data + cardNo) != 0) {
                if (ramNo != NO_MODEL) sendModelSequence(shown.p, ramNo, SQ_CLOSE_10);
                igStringRef name(beDataBase_GetRecordString((::beDataBase *)database, cardNo, CARDINFO));
                presentModelAtOrigin(name.p, 0, beDataBase_GetRecordString((::beDataBase *)database, cardNo, SQALBUM), 0);
                StringList_SetRetained((int)_cardInfoList.p, slot, name);
                IntList_SetAt((int)_cardRamNoList.p, slot, 0);
            } else {
                if (ramNo != NO_MODEL) {
                    if (strcmp(shown.p, j_shcard00) == 0)
                        continue;
                    sendModelSequence(shown.p, ramNo, SQ_CLOSE_10);
                }
                presentModelAtOrigin(j_shcard00, slot, beDataBase_GetRecordString((::beDataBase *)database, slot, SQALBUM), 0);
                StringList_SetRetained((int)_cardInfoList.p, slot, igStringRef(j_shcard00));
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
                sendModelSequence(name.p, ramNo, SQ_CLOSE_10);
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
    (window)->_messenger->selectGroup(SOUND_8); \
    (window)->_messenger->appendString(CURSOR_NG_4); \
    (window)->_messenger->dispatchSelected(PLAY_6); }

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

static inline ::beNDMWShinkaObjectList *EvolutionList(const beNDMWShopCtrlEvolve *self)
{
    return (::beNDMWShinkaObjectList *)self->_shinkaCtrl->_list.p;
}

/* Sends TEXTCTL `command` with `value` to text element `name` of text type `type`. */
#define TEXT_CONTROL(window, type, name, value, command) { \
    (window)->_messenger->selectGroup(TEXTCTL_3); \
    (window)->_messenger->appendString(type); \
    (window)->_messenger->appendString(name); \
    (window)->_messenger->appendString(value); \
    (window)->_messenger->dispatchSelected(command); }
#define EVOLUTION_AT(list, index) (((::beNDMWShinkaObject **)(list)->_data)[index])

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
    int player;
    ::beNDMWStatus *status;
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
                case 1: packSequence = SQ_OPEN00_2; break;
                case 2: packSequence = SQ_OPEN01_3; break;
                case 3: packSequence = SQ_OPEN02_3; break;
                case 4: packSequence = SQ_OPEN03_2; break;
                case 5: packSequence = SQ_OPEN04_2; break;
                case 6: packSequence = SQ_OPEN05_2; break;
                case 7: packSequence = SQ_OPEN06_2; break;
                case 8: packSequence = SQ_OPEN07_2; break;
                case 9: packSequence = SQ_OPEN08_2; break;
                }
                presentModelAtOrigin(j_shbooster, 0, packSequence, SQ_CLOSE_10);
                {
                    igSmartPointer<beNDMWShopSelect03> description(beNDMWShopSelect03::_instantiateFromPool(OwnerAllocator(this)));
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
                    igSmartPointer<beNDMWShopSelect02> question(beNDMWShopSelect02::_instantiateFromPool(OwnerAllocator(this)));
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
                    igSmartPointer<beNDMWShopSelect03> result(beNDMWShopSelect03::_instantiateFromPool(OwnerAllocator(this)));
                    result->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(result.p);
                    SEND_PLAYER_MESSAGE(this, GAMERAM_14, GETPLAYER_10);
                    player = (int)_messenger->getObject(0);
                    {
                        const igObjectList *disks = (igObjectList *)igProperty_GetRecordFolder((::igObject *)player, DISKFOLDER_5)->_data;
                        int slot;
                        for (slot = 0; slot < disks->_count; slot++) {
                            ::beNDMWItemDisk *disk = ((::beNDMWItemDisk **)disks->_data)[slot];
                            if (disk != 0 && disk->_recNo == BOOSTER_PACK_REC_NO) {
                                if (DiskCount(disk) > 0) disk->_kazu = DiskCount(disk) - 1;
                                break;
                            }
                        }
                    }
                    _messenger->sendNamed(DATABASE_11, card, 0, GETDATABASE_10);
                    {
                        int cards = (int)_messenger->getObject(0);
                        status = (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
                        bestRarity = 0;
                        cardTextNames = g_boosterCardNameTexts;
                        cardModelSequences = g_boosterCardOpenSequences;
                        for (i = 0; i < BOOSTER_PACK_CARDS; i++) {
                            unsigned char drawn;
                            int chance;
                            int card;
                            int cardCount;
                            cardRolls[i] = (((igRandomNumberDispatchView *)((beSystem *)status->_system)->_random.p)->genrand() % CARD_CHANCE_SCALE) * CARD_CHANCE_SCALE;
                            drawn = 0;
                            chance = 0;
                            card = 0;
                            cardCount = beDataBase_GetRecordCount((::beDataBase *)cards);
                            for (; card < cardCount; card++) {
                                chance += beDataBase_GetRecordInt((::beDataBase *)cards, card, KAKURITSU) * CARD_CHANCE_SCALE;
                                if (cardRolls[i] < (unsigned)chance) { drawn = 1; break; }
                            }
                            if (drawn == 0) card = cardCount - 1;
                            {
                                igBoolList *obtainedCards = (igBoolList *)igProperty_GetRecordArray((::igObject *)player, CARDLIST_3)->_data;
                                BoolList_Set(obtainedCards, card, true);
                            }
                            if (bestRarity < beDataBase_GetRecordInt((::beDataBase *)cards, card, RARE)) bestRarity = beDataBase_GetRecordInt((::beDataBase *)cards, card, RARE);
                            ((beNDMWWindow *)result.get())->queueText(TALKFONT01, cardTextNames.text[i], beDataBase_GetRecordString((::beDataBase *)cards, card, NAME_2), LEFT_4);
                            result.p->presentModelAtOrigin(beDataBase_GetRecordString((::beDataBase *)cards, card, CARDINFO), i, cardModelSequences.text[i], SQ_CLOSE_10);
                            {
                                float red, green, blue;
                                switch (beDataBase_GetRecordInt((::beDataBase *)cards, card, RARE)) {
                                case CARD_RARITY_SUPER_RARE: red = 0.0f; green = 1.0f; blue = 0.0f; break;
                                case CARD_RARITY_RARE: red = 1.0f; green = 1.0f; blue = 0.0f; break;
                                default: red = 1.0f; green = 1.0f; blue = 1.0f; break;
                                }
                                _messenger->selectGroup(TEXTCTL_3);
                                _messenger->appendString(TALKFONT01);
                                _messenger->appendString(cardTextNames.text[i]);
                                _messenger->appendVec3(igVec3f(red, green, blue));
                                _messenger->dispatchSelected(COLOR_4);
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
                        _messenger->selectGroup(TEXTCTL_3);
                        _messenger->appendString(TALKFONT01);
                        _messenger->appendString(cardTextNamesToReset.text[k]);
                        _messenger->dispatchSelected(DEFAULTCOLOR_5);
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
    ::beNDMWShinkaObject *evolution;
    int currentSpecies;

    switch (_st0) {
    case SHOP_STATE_OPEN:
        switch (_st1) {
        case EVOLVE_OPEN_MESSAGE_WINDOW:
            presentModelAtOrigin(i_messwn_3, 0, SQ_STOPEN_3, SQ_STCLOSE_2);
            NEXT_STEP(this);
        case EVOLVE_SET_UP_LIST:
            _messenger->selectReceivers(MODELCTRL_16, i_messwn_3, 0);
            _messenger->appendString(SQ_STOPEN_3);
            _messenger->dispatchSelected(ISSEQNAME_6);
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
                    presentModelAtOrigin(j_shwin, 0, SQ_SINKAONOPEN, SQ_CLOSE_10);
                    presentPageArrows(igVec3f(-308.0f, 25.0f, 0.0f), igVec3f(-51.0f, 25.0f, 0.0f));
                    queueText(STWINFONT31, g_fontNames[0], space_2, RIGHT_3);
                    queueText(STWINFONT31, g_fontName1[0], space_2, RIGHT_3);
                } else {
                    presentModelAtOrigin(j_shwin, 0, SQ_SINKAOFFOPEN, SQ_CLOSE_10);
                }
                APPEND_INTERNED(_textCloseTypeList, STWINFONT29);
                APPEND_INTERNED(_textCloseNameList, font100_3);
                runMessageScript(txt_shop_lua_2, 0x4E6);
                APPEND_INTERNED(_textCloseTypeList, STWINFONT37);
                APPEND_INTERNED(_textCloseNameList, g_fontNames[0]);
                APPEND_INTERNED(_textCloseTypeList, STWINFONT37);
                APPEND_INTERNED(_textCloseNameList, g_fontName1[0]);
                runMessageScript(txt_shop_lua_2, 0x4C2);
                {
                    int row;
                    const char **rowName;
                    for (row = 0, rowName = g_fontNames; row < EVOLVE_PAGE_ROWS; row++, rowName++) {
                        queueText(STWINFONT20, *rowName, space_2, LEFT_4);
                        queueText(STWINFONT43, *rowName, space_2, LEFT_4);
                        queueText(STWINFONT21, *rowName, space_2, RIGHT_3);
                    }
                }
                {
                    int stat;
                    const StatRowNames *statRow;
                    for (stat = 0, statRow = (const StatRowNames *)g_evolveStatRowTexts; stat < EVOLVE_STAT_ROWS; stat++, statRow++) {
                        queueText(STWINFONT22, (const char *)statRow->label, space_2, LEFT_4);
                        queueText(STWINFONT22, (const char *)statRow->value, space_2, RIGHT_3);
                    }
                }
                runMessageScript(txt_shop_lua_2, 0x4B2);
                queueText(STWINFONT29, g_fontNames[0], space_2, LEFT_4);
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
                igSmartPointer<beNDMWStatusSelectE1> selector(beNDMWStatusSelectE1::_instantiateFromPool(OwnerAllocator(this)));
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
                    currentSpecies = igProperty_GetRecord((::igObject *)GetPlayer(this), DIGIMONNO_6)->_data;
                    _messenger->selectGroup(GAMERAM_14);
                    _messenger->appendInt(_playerNo);
                    _messenger->appendInt(evolution->_id);
                    _messenger->dispatchSelected(WEAPONEQUIPCHECK);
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
                    igSmartPointer<beNDMWShopSelect01> question(beNDMWShopSelect01::_instantiateFromPool(OwnerAllocator(this)));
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
                    igSmartPointer<beNDMWShopSelect00> notice(beNDMWShopSelect00::_instantiateFromPool(OwnerAllocator(this)));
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
                    igSmartPointer<beNDMWShopSelect01> question(beNDMWShopSelect01::_instantiateFromPool(OwnerAllocator(this)));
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
                ::beNDMWShinkaObjectList *evolutions;
                int evolutionCount;
                int index;
                {
                    igSmartPointer<beNDMWShopSelect00> message(beNDMWShopSelect00::_instantiateFromPool(OwnerAllocator(this)));
                    message->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(message.p);
                    APPEND_INTERNED(message->_textCloseTypeList, STWINFONT29);
                    APPEND_INTERNED(message->_textCloseNameList, font100_3);
                    runMessageScript(txt_shop_lua_2, 0x4EC);
                }
                evolutions = EvolutionList(this);
                index = _cursor + _nowPage * EVOLVE_PAGE_ROWS;
                evolutionCount = evolutions->_count;
                if (evolutionCount > 0 && index < evolutionCount) {
                    ::beNDMWShinkaObject *chosen = EVOLUTION_AT(evolutions, index);
                    char *explanation;
                    _messenger->sendNamed(DATABASE_11, shinka_5, 0, GETDATABASE_10);
                    explanation = beDataBase_GetRecordString((::beDataBase *)_messenger->getObject(0), chosen->_id, EXPLANATION_2);
                    TEXT_CONTROL(this, STWINFONT29, g_fontNames[0], explanation, TEXTSET);
                    TEXT_CONTROL(this, STWINFONT29, g_fontNames[0], DISPON, SWITCH_2);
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
                    igSmartPointer<beNDMWShopSelect00> message(beNDMWShopSelect00::_instantiateFromPool(OwnerAllocator(this)));
                    message->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(message.p);
                    APPEND_INTERNED(message->_textCloseTypeList, STWINFONT29);
                    APPEND_INTERNED(message->_textCloseNameList, font000_5);
                    if (_st2 == REFUSE_CURRENT_SPECIES) {
                        message->runMessageScript(txt_shop_lua_2, 0x7E4);
                    } else {
                        message->runMessageScript(txt_shop_lua_2, 0x7E5);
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
    ::beNDMWShinkaObjectList *evolutions;
    int row;
    char *name;
    const char **rowName;
    int stat;
    int pageStart;
    int cursor;
    int selected;
    ::beNDMWShinkaObjectList *selectionList;
    int index;
    ::beNDMWShinkaObject *evolution;
    ::beNDMWShinkaObject *selection;
    char *explanation;
    int *statValue;
    const StatRowNames *statRow;
    if (refreshRows != 0) {
        evolutions = EvolutionList(this);
        for (row = 0, rowName = g_fontNames; row < EVOLVE_PAGE_ROWS; row++, rowName++) {
            index = row + _nowPage * EVOLVE_PAGE_ROWS;
            if (evolutions->_count - 1 < index) {
                TEXT_CONTROL(this, STWINFONT20, *rowName, DISPOFF, SWITCH_2);
                TEXT_CONTROL(this, STWINFONT43, *rowName, DISPOFF, SWITCH_2);
                TEXT_CONTROL(this, STWINFONT21, *rowName, DISPOFF, SWITCH_2);
            } else {
                evolution = EVOLUTION_AT(evolutions, index);
                name = (char *)evolution->_name;
                TEXT_CONTROL(this, STWINFONT20, *rowName, name, TEXTSET);
                TEXT_CONTROL(this, STWINFONT20, *rowName, DISPON, SWITCH_2);
                TEXT_CONTROL(this, STWINFONT43, *rowName, Lv_2, TEXTSET);
                TEXT_CONTROL(this, STWINFONT43, *rowName, DISPON, SWITCH_2);
                sprintf(levelText, percent_d, EVOLUTION_AT(evolutions, index)->_level);
                TEXT_CONTROL(this, STWINFONT21, *rowName, levelText, TEXTSET);
                TEXT_CONTROL(this, STWINFONT21, *rowName, DISPON, SWITCH_2);
            }
        }
        if (_maxPage > 1) {
            pageText[1] = 0;
            pageText[0] = '1' + _nowPage;
            TEXT_CONTROL(this, STWINFONT31, g_fontNames[0], pageText, TEXTSET);
            pageText[0] = '0' + _maxPage;
            TEXT_CONTROL(this, STWINFONT31, g_fontNames[1], pageText, TEXTSET);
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
                    sprintf(statText, percent_d, *statValue);
                    TEXT_CONTROL(this, STWINFONT22, statRow->value, statText, TEXTSET);
                }
                _messenger->sendNamed(DATABASE_11, shinka_5, 0, GETDATABASE_10);
                explanation = beDataBase_GetRecordString((::beDataBase *)_messenger->getObject(0), selection->_id, EXPLANATION_2);
                TEXT_CONTROL(this, STWINFONT29, g_fontNames[0], explanation, TEXTSET);
                TEXT_CONTROL(this, STWINFONT29, g_fontNames[0], DISPON, SWITCH_2);
            }
        }
    }
}

/* Evolves the player's Digimon into the evolution under the cursor: keeps the current stats as the
 * base, switches the model to the evolution's MODEL_NAME, re-equips the strongest weapons, empties
 * the four item slot lists and refreshes the status windows. */
void beNDMWShopCtrlEvolve::applyEvolution() {
    int player;
    int shinkaDataBase;
    ::beNDMWShinkaObject *evolution;

    player = GetPlayer(this);
    evolution = EVOLUTION_AT(EvolutionList(this), _cursor + _nowPage * EVOLVE_PAGE_ROWS);
    _messenger->sendNamed(DATABASE_11, shinka_5, 0, GETDATABASE_10);
    shinkaDataBase = (int)_messenger->getObject(0);
    SEND_PLAYER_MESSAGE(this, GAMERAM_14, CURRENT2BASE_2);
    _messenger->selectGroup(GAMERAM_14);
    _messenger->appendInt(_playerNo);
    AppendRecordString(_messenger, shinkaDataBase, evolution->_id, MODEL_NAME_2);
    _messenger->dispatchSelected(BASE2CURRENT_2);
    _messenger->selectReceivers(GAMERAM_14, 0, 0);
    _messenger->appendInt(_playerNo);
    _messenger->dispatchSelected(RECALCPLAYER_5);
    SEND_PLAYER_MESSAGE(this, GAMERAM_14, GETPLAYER_10);
    SEND_PLAYER_MESSAGE(this, GAMERAM_14, WEAPONEQUIPSTRONG);
    clearItemSlots(PlayerFolder(player, MAINSLOT_4));
    clearItemSlots(PlayerFolder(player, SUBSLOT_4));
    clearItemSlots(PlayerFolder(player, POWERPOCKET_4));
    clearItemSlots(PlayerFolder(player, MAINPOCKET_4));
    _messenger->selectReceivers(GAMERAM_14, 0, 0);
    _messenger->appendInt(_playerNo);
    _messenger->dispatchSelected(RECALCPLAYER_5);
    SEND_PLAYER_MESSAGE(this, SUBWND_8, UPDATE_3);
    ((beNDMWShopCtrlDigilabo *)_mother.p)->showPlayerTitle(_playerNo, 1);
}

/* Unequips every item of an item slot list, drops the list's reference to it and empties the slot.
 * The entry test sits after the loop, as in the retail block order. */
void beNDMWShopCtrlEvolve::clearItemSlots(igObjectList *slots) {
    int i;
    ::beNDMWItemBase *item;
    ::beNDMWItemBase *held;
    i = 0;
    goto check_first;
clear_slot:
    item = ((::beNDMWItemBase **)slots->_data)[i];
    if (item != 0) item->_isEquip = 0;
    held = ((::beNDMWItemBase **)slots->_data)[i];
    IG_OBJECT_RELEASE(held);
    if (slots->_count != 0 && i >= 0 && i < slots->_count) ((::beNDMWItemBase **)slots->_data)[i] = 0;
    i++;
check_next:
    if (i < slots->_count) goto clear_slot;
done:
    return;
check_first:
    if (0 < slots->_count) goto check_next;
    goto done;
}

#define PLAYER_COUNT(self) ((self)->_playerNoList->_count)
#define PLAYER_NO(self, index) (((int *)(self)->_playerNoList->_data)[index])

/* Creates a child window of `Type` for this window's player and adds it to the sub-windows. */
#define OPEN_CHILD(Type, entCode) { \
    igSmartPointer<Type> child(Type::_instantiateFromPool(OwnerAllocator(this))); \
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
                _messenger->selectReceivers(MODELCTRL_16, i_messwn_3, 0);
                _messenger->appendString(SQ_OPEN_8);
                _messenger->dispatchSelected(ISSEQNAME_6);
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
                    igMemoryPoolView *allocator;
                    igSmartPointer<beNDMWStatusCtrlEquip> equip(beNDMWStatusCtrlEquip::_instantiateFromPool(OwnerAllocator(this)));
                    equip->bindContext(this, _insight, _playerNo, 1);
                    _subWindow->append(equip.p);
                    equip->presentModelAtOrigin(i_messwn_3, 0, SQ_STOPEN_3, SQ_STCLOSE_2);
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
                _messenger->selectReceivers(MODELCTRL_16, i_messwn_3, 0);
                _messenger->appendString(SQ_OPEN_8);
                _messenger->dispatchSelected(ISSEQNAME_6);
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
                    igMemoryPoolView *allocator;
                    igSmartPointer<beNDMWShopSelect02> chooser(beNDMWShopSelect02::_instantiateFromPool(OwnerAllocator(this)));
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
                if (hasPartyChanged() != 0) {
                    ENTER_PHASE(this, 2)
                    return;
                }
                OPEN_CHILD(beNDMWShopSelect03, 0x4FB)
                AWAIT_CHILD(this)
                recalcPlayers();
                p = 0;
                if (0 < PLAYER_COUNT(this)) {
                    do {
                        _messenger->selectGroup(GAMERAM_14);
                        _messenger->appendInt(PLAYER_NO(this, p));
                        _messenger->dispatchSelected(GETPLAYER_10);
                        igStringRefList *socketNames = (igStringRefList *)igProperty_GetRecordStringList((::igObject *)_messenger->getObject(0), POWERSOCKETNAME_5)->_data;
                        _messenger->sendNamed(PLAYERARMS_4, socketNames->get(0).p, PLAYER_NO(this, p), GENERATE_13);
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
        _messenger->sendNamed(MODELCTRL_16, i_bgclear_2, 0, OFFREEZE_3);
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        NEXT_STATE(this)
        if (_isDemoRun != 0) {
            beLua__RunNamedChunk((beLua *)_insight->getManagerByType(g_beLua_metaObject), demo_digilab_lua, stagML12_lua);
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
    int player;
    igObjectList *sockets;
    int i;
    int digimonNo;
    int weaponNo;

    _messenger->sendGroup(GAMERAM_14, GETCOMMON_10);
    igProperty_GetRecord((::igObject *)_messenger->getObject(0), NINZU_5);
    playerNo = 0;
    do {
        _messenger->selectGroup(GAMERAM_14);
        _messenger->appendInt(playerNo);
        _messenger->dispatchSelected(GETPLAYER_10);
        player = (int)_messenger->getObject(0);
        if (igProperty_GetRecordByte((::igObject *)player, ISUSE_9)->_data != 0) {
            _playerNoList->append(playerNo);
            digimonNo = igProperty_GetRecord((::igObject *)player, DIGIMONNO_6)->_data;
            _digimonNoList->append(digimonNo);
            sockets = (igObjectList *)igProperty_GetRecordFolder((::igObject *)player, POWERSOCKET_4)->_data;
            igSmartPointer<igIntList> weaponNos(igIntList::_instantiateFromPool(OwnerAllocator(this)));
            for (i = 0; i < sockets->_count; i++) {
                ::beNDMWItemBase *weapon = ((::beNDMWItemBase **)sockets->_data)[i];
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
        _messenger->selectReceivers(GAMERAM_14, 0, 0);
        _messenger->appendInt(PLAYER_NO(this, i));
        _messenger->dispatchSelected(RECALCPLAYER_5);
    }
}

/* Whether the party differs from the snapshot taken on entry: another digimon, or another set of
 * power-socket weapons. Only checked after an evolution or an equipment change was confirmed. */
int beNDMWShopCtrlDigilabo::hasPartyChanged() {
    int p;
    int player;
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
            _messenger->selectGroup(GAMERAM_14);
            _messenger->appendInt(playerNo);
            _messenger->dispatchSelected(GETPLAYER_10);
            player = (int)_messenger->getObject(0);
            ::beDataObjInt *digimon = igProperty_GetRecord((::igObject *)player, DIGIMONNO_6);
            if (digimon->_data != _digimonNoList->get(p)) return 1;
            sockets = (igObjectList *)igProperty_GetRecordFolder((::igObject *)player, POWERSOCKET_4)->_data;
            savedWeaponNos = ((igIntList **)_wpuNoListList->_data)[p];
            igSmartPointer<igIntList> unmatched(igIntList::_instantiateFromPool(OwnerAllocator(this)));
            for (i = 0; i < savedWeaponNos->_count; i++) {
                unmatched->append(savedWeaponNos->get(i));
            }
            /* Strike every equipped weapon off the saved list. */
            weaponCount = 0;
            for (s = 0; s < sockets->_count; s++) {
                ::beNDMWItemBase *weapon = ((::beNDMWItemBase **)sockets->_data)[s];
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
        igSmartPointer<beNDMWStatusTitle01> created(beNDMWStatusTitle01::_instantiateFromPool(OwnerAllocator(this)));
        created->bindContext(this, _insight, playerNo, 1);
        _subWindow->append(created.p);
    } else {
        title->_playerNo = playerNo;
        title->showShopLayout();
    }
}

void beNDMWShopCtrlDigilabo::presentMessageWindow() {
    presentModelAtOrigin(i_messwn_3, 0, SQ_OPEN_8, SQ_CLOSE_10);
}

void beNDMWShopCtrlEditBit::update() {
    char slotName[20];
    int player;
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
            presentModelAtOrigin(j_shwin, 0, SQ_BITPUTINOPEN, SQ_CLOSE_10);
            QUEUE_TEXT_CLOSE(this, STWINFONT36, font000_5)
            QUEUE_TEXT_CLOSE(this, STWINFONT36, font001_5)
            runMessageScript(txt_shop_lua_2, 0x515);
            QUEUE_TEXT_CLOSE(this, STWINFONT29, font100_3)
            runMessageScript(txt_shop_lua_2, 0x550);
            break;
        case EDITBIT_WITHDRAW:
            presentModelAtOrigin(j_shwin, 0, SQ_BITDRAWOUTOPEN, SQ_CLOSE_10);
            QUEUE_TEXT_CLOSE(this, STWINFONT36, font000_5)
            QUEUE_TEXT_CLOSE(this, STWINFONT36, font001_5)
            QUEUE_TEXT_CLOSE(this, STWINFONT36, font002_4)
            runMessageScript(txt_shop_lua_2, 0x55F);
            QUEUE_TEXT_CLOSE(this, STWINFONT29, font100_3)
            runMessageScript(txt_shop_lua_2, 0x557);
            break;
        case EDITBIT_JUNK:
            presentModelAtOrigin(j_shwin, 0, SQ_JUNKOPEN, SQ_CLOSE_10);
            QUEUE_TEXT_CLOSE(this, STWINFONT36, font000_5)
            runMessageScript(txt_shop_lua_2, 0x562);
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
            _messenger->selectGroup(GAMERAM_14);
            _messenger->appendInt(_playerNo);
            _messenger->dispatchSelected(GETPLAYER_10);
            player = (int)_messenger->getObject(0);
            _editBit = 0;
            input = (beNDMWShopSelect34 *)_subWindow->get(0);
            carried = igProperty_GetRecord((::igObject *)player, BIT_7)->_data;
            banked = igProperty_GetRecord((::igObject *)player, BANKBIT_2)->_data;
            switch (_entCode) {
            case EDITBIT_DEPOSIT:
                input->showPaddedDigits(_editBit, 1, font_03d_2);
                room = MAX_BANK_BIT - banked;
                carried = carried < room ? carried : room;
                _editMax = carried;
                input->showValueDigits(_entCode, banked);
                break;
            case EDITBIT_WITHDRAW:
                input->showPaddedDigits(_editBit, 1, font01_d);
                room = MAX_BANK_BIT - carried;
                _editMax = banked < room ? banked : room;
                input->showValueDigits(_entCode, carried);
                input->showPaddedDigits(banked, 1, font02_d);
                break;
            case EDITBIT_JUNK:
                input->showPaddedDigits(_editBit, 1, font_03d_2);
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
                        _messenger->sendNamed(SELECTCTRL_4, i_stcursor03_2, _playerNo, ISSELECTNOW_2);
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
                                        input->showPaddedDigits(_editBit, digits, font_03d_2);
                                        break;
                                    case EDITBIT_WITHDRAW:
                                        input->showPaddedDigits(_editBit, digits, font01_d);
                                        break;
                                    }
                                    _messenger->selectGroup(SOUND_8);
                                    _messenger->appendString(CURSOR_MOVE_3);
                                    _messenger->dispatchSelected(PLAY_6);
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
                            input->showPaddedDigits(_editBit, digits, font_03d_2);
                            break;
                        case EDITBIT_WITHDRAW:
                            input->showPaddedDigits(_editBit, digits, font01_d);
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
                    _messenger->selectGroup(TEXTCTL_3);
                    _messenger->appendString(STWINFONT29);
                    _messenger->appendString(font100_3);
                    _messenger->appendString(DISPOFF);
                    _messenger->dispatchSelected(SWITCH_2);
                    return;
                }
            }
            break;
        case EDITBIT_OPEN_CONFIRM:
            {
                igSmartPointer<beNDMWShopSelect00> confirm(beNDMWShopSelect00::_instantiateFromPool(OwnerAllocator(this)));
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
            sprintf(slotName, font_03d_2, i);
            _messenger->selectGroup(TEXTCTL_3);
            _messenger->appendString(STWINFONT25);
            _messenger->appendString(slotName);
            _messenger->appendString(DISPOFF);
            _messenger->dispatchSelected(SWITCH_2);
            sprintf(slotName, font01_d, i);
            _messenger->selectGroup(TEXTCTL_3);
            _messenger->appendString(STWINFONT25);
            _messenger->appendString(slotName);
            _messenger->appendString(DISPOFF);
            _messenger->dispatchSelected(SWITCH_2);
            sprintf(slotName, font02_d, i);
            _messenger->selectGroup(TEXTCTL_3);
            _messenger->appendString(STWINFONT25);
            _messenger->appendString(slotName);
            _messenger->appendString(DISPOFF);
            _messenger->dispatchSelected(SWITCH_2);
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
#define PlayerFolder(player, name) ((igObjectList *)igProperty_GetRecordFolder((::igObject *)player, name)->_data)

void beNDMWShopCtrlSell::update() {
    igObjectList *devices;
    const igObjectList *disks;
    ::beNDMWItemDisk *disk;
    bool hasDevice;
    bool hasDisk;
    int i;
    int player;

    switch (CurrentState(this)) {
    case SHOP_STATE_OPEN:
        NEXT_STATE(this)
        _messenger->selectGroup(GAMERAM_14);
        _messenger->appendInt(_playerNo);
        _messenger->dispatchSelected(GETPLAYER_10);
        player = (int)_messenger->getObject(0);
        devices = PlayerFolder(player, DEVICEFOLDER_4);
        disks = PlayerFolder(player, DISKFOLDER_5);
        hasDevice = false;
        if (devices->_count > 0) {
            hasDevice = true;
        }
        hasDisk = false;
        for (i = 0; i < disks->_count; i++) {
            disk = ((::beNDMWItemDisk **)disks->_data)[i];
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
                igSmartPointer<beNDMWShopSelectB0> choice(beNDMWShopSelectB0::_instantiateFromPool(OwnerAllocator(this)));
                choice->bindContext(this, _insight, _playerNo, 0);
                _subWindow->append(choice.p);
                switch (_st3) {
                case SELL_CHOICE_NO_DEVICES: {
                    igSmartPointer<igBoolList> enabled(igBoolList::_instantiateFromPool(OwnerAllocator(this)));
                    BoolList_Append(enabled, false);
                    BoolList_Append(enabled, true);
                    choice->setDecideList(enabled);
                    break;
                }
                case SELL_CHOICE_NO_DISKS: {
                    igSmartPointer<igBoolList> enabled(igBoolList::_instantiateFromPool(OwnerAllocator(this)));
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
                    _messenger->selectGroup(TEXTCTL_3);
                    _messenger->appendString(STWINFONT29);
                    _messenger->appendString(g_fontNames[0]);
                    _messenger->dispatchSelected(DEFAULTCOLOR_5);
                    _messenger->selectGroup(TEXTCTL_3);
                    _messenger->appendString(STWINFONT29);
                    _messenger->appendString(g_fontName1[0]);
                    _messenger->dispatchSelected(DEFAULTCOLOR_5);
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
                    igSmartPointer<beNDMWShopCtrlDeviceSell> list(beNDMWShopCtrlDeviceSell::_instantiateFromPool(OwnerAllocator(this)));
                    list->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(list.p);
                } else {
                    igSmartPointer<beNDMWShopCtrlDiskSell> list(beNDMWShopCtrlDiskSell::_instantiateFromPool(OwnerAllocator(this)));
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
                igSmartPointer<beNDMWShopSelect00> notice(beNDMWShopSelect00::_instantiateFromPool(OwnerAllocator(this)));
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
        _messenger->sendNamed(MODELCTRL_16, i_stcursor04_2, 0, ISRUN_10);
        if (_messenger->getBool(0)) {
            _messenger->sendNamed(MODELCTRL_16, i_stcursor04_2, 0, rowSequences.row[row]);
            return;
        }
        _messenger->selectReceivers(MODELCTRL_16, i_stcursor04_2, 0);
        _messenger->appendString(rowSequences.row[row]);
        _messenger->appendVec3(igVec3f(-121.0f, 128.0f, 0));
        _messenger->dispatchSelected(GENERATE_13);
        return;
    }
    _messenger->sendNamed(MODELCTRL_16, i_stcursor04_2, 0, ISRUN_10);
    if (_messenger->getBool(0)) {
        _messenger->sendNamed(MODELCTRL_16, i_stcursor04_2, 0, SQ_CLOSE_10);
    }
}

void beNDMWShopCtrlDeviceSell::update() {
    switch (_st0) {
    case SHOP_STATE_OPEN: {
        int row;
        presentModelAtOrigin(j_shwin, 0, SQ_AWINOPEN, SQ_CLOSE_10);
        updatePageCount();
        presentPageArrows(igVec3f(-146.0f, 25.0f, 0.0f), igVec3f(236.0f, 25.0f, 0.0f));
        APPEND_INTERNED(_textCloseTypeList, STWINFONT29)
        APPEND_INTERNED(_textCloseNameList, font100_3)
        runMessageScript(txt_shop_lua_2, 0x676);
        APPEND_INTERNED(_textCloseTypeList, STWINFONT13_2)
        APPEND_INTERNED(_textCloseNameList, g_fontNames[0])
        runMessageScript(txt_shop_lua_2, 0x3E8);
        row = 0;
        {
            const char **rowFont = g_fontNames;
            do {
                queueText(STWINFONT14, *rowFont, space_2, LEFT_4);
                queueText(STWINFONT17, *rowFont, space_2, RIGHT_3);
                row++;
                rowFont++;
            } while (row < SELL_PAGE_ROWS);
        }
        queueText(STWINFONT30, g_fontNames[0], space_2, RIGHT_3);
        queueText(STWINFONT30, g_fontName1[0], space_2, RIGHT_3);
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
                igMemoryPoolView *allocator;
                {
                    igSmartPointer<beNDMWStatusSelectE1> selectWin(beNDMWStatusSelectE1::_instantiateFromPool(OwnerAllocator(this)));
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
                    selectWin->queueText(STWINFONT29, g_fontNames[0], space_2, LEFT_4);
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
                igMemoryPoolView *allocator;
                {
                    igSmartPointer<beNDMWShopSelect00> priceWin(beNDMWShopSelect00::_instantiateFromPool(OwnerAllocator(this)));
                    priceWin->bindContext(this, _insight, _playerNo, 0x619);
                    _subWindow->append(priceWin.p);
                }
            }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    igMemoryPoolView *allocator;
                    {
                        igSmartPointer<beNDMWShopSelect01> yesNoWin(beNDMWShopSelect01::_instantiateFromPool(OwnerAllocator(this)));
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
                        int player;
                        igObjectList *devices;
                        int remaining;
                        int index;
                        int money;
                        int price;
                        ::beNDMWStatus *status;
                        ::beNDMWItemBase *device;
                        _messenger->selectGroup(GAMERAM_14);
                        _messenger->appendInt(_playerNo);
                        _messenger->dispatchSelected(GETPLAYER_10);
                        player = (int)_messenger->getObject(0);
                        devices = PlayerFolder(player, DEVICEFOLDER_4);
                        index = _cursor + _nowPage * SELL_PAGE_ROWS;
                        if (index < devices->_count) {
                            status = (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
                            device = ((::beNDMWItemBase **)devices->_data)[index];
                            price = beNDMWItemRevisionPocketBase_GetPrice((::beNDMWItemRevisionPocketBase *)device, status, KAITORI_2);
                            money = igProperty_GetRecord((::igObject *)player, BIT_7)->_data;
                            money = money + price;
                            if (money > MONEY_MAX) money = MONEY_MAX;
                            igProperty_GetRecord((::igObject *)player, BIT_7)->_data = money;
                            ((Gap::Core::igObjectList *)((igTDataList< ::igObject *> *)devices))->removeByValue((Gap::Core::igObject *)device, 0);
                            _messenger->selectGroup(SUBWND_8);
                            _messenger->appendInt(_playerNo);
                            _messenger->dispatchSelected(UPDATE_3);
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
                                    _messenger->sendNamed(MODELCTRL_16, i_stcursorleft_2, 0, SQ_HIDE_2);
                                if (devices->_count <= (_nowPage + 1) * SELL_PAGE_ROWS)
                                    _messenger->sendNamed(MODELCTRL_16, i_stcursorright_2, 0, SQ_HIDE_2);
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
    _messenger->selectGroup(GAMERAM_14);
    _messenger->appendInt(_playerNo);
    _messenger->dispatchSelected(GETPLAYER_10);
    igObjectList *devices = PlayerFolder((::igObject *)_messenger->getObject(0), DEVICEFOLDER_4);
    igSmartPointer<Gap::Core::igStringObj> text((Gap::Core::igStringObj *)((beSystem *)_insight->getManagerByType(beSystem::getClassMeta()))->_globalStrObj, kRetainReference);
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
                ::beNDMWStatus *status = (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
                ::beNDMWItemBase *device = ((::beNDMWItemBase **)devices->_data)[index];
                const char *deviceName = beNDMWItemBase_GetRecordString(device, status, NAME_2);
                text->set(deviceName);
                if (device->_isEquip != 0) { Gap::Core::igStringObj *name = text.p; name->prepend(equippedMark_2); }
                else { Gap::Core::igStringObj *name = text.p; name->prepend(unequippedMark_2); }
                _messenger->selectGroup(TEXTCTL_3);
                _messenger->appendString(STWINFONT14);
                _messenger->appendString(g_fontNames[row]);
                {
                    beMessenger *messenger = _messenger;
                    messenger->appendString(text->getBuffer());
                }
                _messenger->dispatchSelected(TEXTSET);
                sprintf(priceText, percent_d, beNDMWItemRevisionPocketBase_GetPrice((::beNDMWItemRevisionPocketBase *)device, status, KAITORI_2));
                _messenger->selectGroup(TEXTCTL_3);
                _messenger->appendString(STWINFONT17);
                _messenger->appendString(g_fontNames[row]);
                _messenger->appendString(priceText);
                _messenger->dispatchSelected(TEXTSET);
                igVec3f revisionColor;
                beNDMWItemBase_GetRevisionColor(&revisionColor, device);
                _messenger->selectGroup(TEXTCTL_3);
                _messenger->appendString(STWINFONT14);
                _messenger->appendString(g_fontNames[row]);
                igVec3f colorArgument(revisionColor);
                _messenger->appendVec3(colorArgument);
                _messenger->dispatchSelected(COLOR_4);
                if (*(unsigned char *)(_decideList->_data + row) != 0) {
                    _messenger->selectGroup(TEXTCTL_3);
                    _messenger->appendString(STWINFONT17);
                    _messenger->appendString(g_fontNames[row]);
                    _messenger->dispatchSelected(DEFAULTCOLOR_5);
                } else {
                    _messenger->selectGroup(TEXTCTL_3);
                    _messenger->appendString(STWINFONT17);
                    _messenger->appendString(g_fontNames[row]);
                    _messenger->dispatchSelected(CANCELCOLOR_4);
                }
                visibility = DISPON;
            } else {
                visibility = DISPOFF;
            }
            _messenger->selectGroup(TEXTCTL_3);
            _messenger->appendString(STWINFONT14);
            _messenger->appendString(g_fontNames[row]);
            _messenger->appendString(visibility);
            _messenger->dispatchSelected(SWITCH_2);
            _messenger->selectGroup(TEXTCTL_3);
            _messenger->appendString(STWINFONT17);
            _messenger->appendString(g_fontNames[row]);
            _messenger->appendString(visibility);
            _messenger->dispatchSelected(SWITCH_2);
            row++;
        } while (row < SELL_PAGE_ROWS);
        pageText[1] = 0;
        pageText[0] = _nowPage + '1';
        _messenger->selectGroup(TEXTCTL_3);
        _messenger->appendString(STWINFONT30);
        _messenger->appendString(g_fontNames[0]);
        _messenger->appendString(pageText);
        _messenger->dispatchSelected(TEXTSET);
        pageText[0] = _maxPage + '0';
        _messenger->selectGroup(TEXTCTL_3);
        _messenger->appendString(STWINFONT30);
        _messenger->appendString(g_fontName1[0]);
        _messenger->appendString(pageText);
        _messenger->dispatchSelected(TEXTSET);
    }
    if (refreshDescription) {
        int selected = _retCode;
        int pageStart = _nowPage * SELL_PAGE_ROWS;
        int index = pageStart + selected;
        const char *visibility;
        if (index < devices->_count) {
            char *description;
            ::beNDMWStatus *status = (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
            ::beNDMWItemBase *device = ((::beNDMWItemBase **)devices->_data)[index];
            int kind;
            description = beNDMWItemBase_GetRecordString(device, status, TXT);
            kind = device->_kindNo;
            if (kind == 0) {
                if (device->_recNo != 0x114) {
                    pocketText[1] = 0;
                    pocketText[0] = ((::beNDMWItemRevisionPocketBase *)device)->_pocket + '0';
                    text->set(description);
                    text->append(pocketText);
                    description = (char *)text->getBuffer();
                }
            } else if (kind == 1 && device->_recNo != 0x1f) {
                chipPocketText[1] = 0;
                chipPocketText[0] = ((::beNDMWItemRevisionPocketBase *)device)->_pocket + '0';
                text->set(description);
                text->append(chipPocketText);
                description = (char *)text->getBuffer();
            }
            _messenger->selectGroup(TEXTCTL_3);
            _messenger->appendString(STWINFONT29);
            _messenger->appendString(g_fontNames[0]);
            _messenger->appendString(description);
            _messenger->dispatchSelected(TEXTSET);
            visibility = DISPON;
        } else {
            visibility = DISPOFF;
        }
        _messenger->selectGroup(TEXTCTL_3);
        _messenger->appendString(STWINFONT29);
        _messenger->appendString(g_fontNames[0]);
        _messenger->appendString(visibility);
        _messenger->dispatchSelected(SWITCH_2);
    }
}

int beNDMWShopCtrlDeviceSell::updatePageCount() {
    igObjectList *devices; int count; int pages; int remaining; int rows; int row; int index; ::beNDMWStatus *status;
    ::beNDMWItemBase *device; bool sellable; int slot; igBoolList *decide;
    _messenger->selectGroup(GAMERAM_14);
    _messenger->appendInt(_playerNo);
    _messenger->dispatchSelected(GETPLAYER_10);
    devices = PlayerFolder((::igObject *)_messenger->getObject(0), DEVICEFOLDER_4);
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
            status = (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
            device = ((::beNDMWItemBase **)devices->_data)[index];
            sellable = true;
            if (device->_isEquip != 0) sellable = false;
            else if (beNDMWItemRevisionPocketBase_GetPrice((::beNDMWItemRevisionPocketBase *)device, status, KAITORI_2) <= 0) sellable = false;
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
        _messenger->selectGroup(TEXTCTL_3);
        _messenger->appendString(STWINFONT14);
        _messenger->appendString(*rowFont);
        _messenger->dispatchSelected(DEFAULTCOLOR_5);
        _messenger->selectGroup(TEXTCTL_3);
        _messenger->appendString(STWINFONT17);
        _messenger->appendString(*rowFont);
        _messenger->dispatchSelected(DEFAULTCOLOR_5);
        rowFont++;
    }
}

#define SET_TEXT(window, font, label, text) { \
    (window)->_messenger->selectGroup(TEXTCTL_3); \
    (window)->_messenger->appendString(font); \
    (window)->_messenger->appendString(label); \
    (window)->_messenger->appendString(text); \
    (window)->_messenger->dispatchSelected(TEXTSET); }
#define SWITCH_TEXT(window, font, label, display) { \
    (window)->_messenger->selectGroup(TEXTCTL_3); \
    (window)->_messenger->appendString(font); \
    (window)->_messenger->appendString(label); \
    (window)->_messenger->appendString(display); \
    (window)->_messenger->dispatchSelected(SWITCH_2); }

enum { MAX_BITS = 9999999 };

static inline void ReleaseObject(::igObject *o)
{
    if (o) {
        --o->_refCount;
        if (!(o->_refCount & 0x7fffff)) igObject_Destroy(o);
    }
}

enum DiskSellStep { DISKSELL_PICK_DISK = 6, DISKSELL_PICK_QUANTITY, DISKSELL_CONFIRM };

void beNDMWShopCtrlDiskSell::update() {
    igObjectList *disks;
    igObjectList *offered;
    ::beNDMWItemDisk *disk;
    int i;
    int j;
    int player;
    igObjectList *stock;
    int sale;
    int bits;

    switch (_st0) {
    default:
        return;
    case SHOP_STATE_OPEN:
        presentModelAtOrigin(j_shwin, 0, SQ_WAIT_5, SQ_CLOSE_10);
        presentModel(i_stcursorleft_2, 0, SQ_HIDE_2, SQ_CLOSE_10, igVec3f(-146.0f, 25.0f, 0.0f));
        presentModel(i_stcursorright_2, 0, SQ_HIDE_2, SQ_CLOSE_10, igVec3f(236.0f, 25.0f, 0.0f));
        _textCloseTypeList->append(STWINFONT29);
        _textCloseNameList->append(font100_3);
        _textCloseTypeList->append(STWINFONT13_2);
        _textCloseNameList->append(g_fontNames[0]);
        runMessageScript(txt_shop_lua_2, 1001);
        disks = PlayerFolder(GetPlayer(this), DISKFOLDER_5);
        for (i = 0; i < disks->_count; i++) {
            queueText(STWINFONT14, g_fontNames[i], space_2, LEFT_4);
            queueText(STWINFONT15_2, g_fontNames[i], space_2, CENTER_4);
            queueText(STWINFONT17, g_fontNames[i], space_2, RIGHT_3);
        }
        _cursor = 0;
        NEXT_STATE(this)
        ENTER_STEP(this, DISKSELL_PICK_DISK)
    case SHOP_STATE_RUN:
        switch (_st1) {
        case DISKSELL_PICK_DISK:
            switch (_st2) {
            case 0:
                _messenger->sendNamed(MODELCTRL_16, j_shwin, 0, SQ_EWINOPEN);
                ((beNDMWShopCtrlSell *)_mother.p)->moveRowCursor(-1);
                {
                igSmartPointer<beNDMWStatusSelectE1> selector(beNDMWStatusSelectE1::_instantiateFromPool(OwnerAllocator(this)));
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
                selector->queueText(STWINFONT29, g_fontNames[0], space_2, LEFT_4);
                offered = PlayerFolder(GetPlayer(this), DISKFOLDER_5);
                selector->_selectMax = offered->_count;
                igSmartPointer<igBoolList> sellable(igBoolList::_instantiateFromPool(OwnerAllocator(this)));
                for (j = 0; j < offered->_count; j++) {
                    if (DiskCount(((::beNDMWItemDisk **)offered->_data)[j]) > 0) {
                        BoolList_Append(sellable, true);
                    } else {
                        BoolList_Append(sellable, false);
                    }
                }
                selector->setDecideList(sellable);
                runMessageScript(txt_shop_lua_2, 1654);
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
                        _maxSell = DiskCount(((::beNDMWItemDisk **)PlayerFolder(GetPlayer(this), DISKFOLDER_5)->_data)[_cursor]);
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
                _messenger->sendNamed(MODELCTRL_16, j_shwin, 0, SQ_BWINOPEN);
                {
                igSmartPointer<beNDMWShopSelect52> quantity(beNDMWShopSelect52::_instantiateFromPool(OwnerAllocator(this)));
                quantity->bindContext(this, _insight, _playerNo, _maxSell);
                _subWindow->append(quantity.p);
                {
                    beNDMWShopSelect52 *window = quantity.p;
                    window->_offsetPos[0] = 52.0f;
                    window->_offsetPos[1] = -104.0f;
                    window->_offsetPos[2] = 0.0f;
                }
                quantity->_textCloseTypeList->append(STWINFONT29);
                quantity->_textCloseNameList->append(font100_3);
                runMessageScript(txt_shop_lua_2, 1572);
                runMessageScript(txt_shop_lua_2, 1505);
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
                igSmartPointer<beNDMWShopSelect00> question(beNDMWShopSelect00::_instantiateFromPool(OwnerAllocator(this)));
                question->bindContext(this, _insight, _playerNo, 1561);
                _subWindow->append(question.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    {
                    igSmartPointer<beNDMWShopSelect01> answer(beNDMWShopSelect01::_instantiateFromPool(OwnerAllocator(this)));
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
                        stock = PlayerFolder(player, DISKFOLDER_5);
                        sale = _tanka * _kazu;
                        bits = PlayerInt(player, BIT_7)->_data;
                        bits += sale;
                        if (bits > MAX_BITS) {
                            bits = MAX_BITS;
                        }
                        PlayerInt(player, BIT_7)->_data = bits;
                        _messenger->selectGroup(SUBWND_8);
                        _messenger->appendInt(_playerNo);
                        _messenger->dispatchSelected(UPDATE_3);
                        disk = ((::beNDMWItemDisk **)stock->_data)[_cursor];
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
    ::beNDMWStatus *status;
    int i;
    ::beNDMWItemDisk *disk;
    char *text;

    disks = PlayerFolder(GetPlayer(this), DISKFOLDER_5);
    status = (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
    if (refreshRows != 0) {
        for (i = 0; i < disks->_count; i++) {
            disk = ((::beNDMWItemDisk **)disks->_data)[i];
            text = beNDMWItemBase_GetRecordString((::beNDMWItemBase *)disk, status, NAME_2);
            SET_TEXT(this, STWINFONT14, g_fontNames[i], text)
            count[0] = '0' + DiskCount(disk);
            count[1] = 0;
            SET_TEXT(this, STWINFONT15_2, g_fontNames[i], count)
            sprintf(price, percent_d, beNDMWItemRevisionPocketBase_GetPrice((::beNDMWItemRevisionPocketBase *)disk, status, KAITORI_2));
            SET_TEXT(this, STWINFONT17, g_fontNames[i], price)
            SWITCH_TEXT(this, STWINFONT14, g_fontNames[i], DISPON)
            SWITCH_TEXT(this, STWINFONT15_2, g_fontNames[i], DISPON)
            SWITCH_TEXT(this, STWINFONT17, g_fontNames[i], DISPON)
        }
    }
    if (refreshDescription != 0) {
        int row = _retCode;
        disk = 0;
        if (row != -1) {
            disk = ((::beNDMWItemDisk **)disks->_data)[row];
        }
        if (disk != 0) {
            text = beNDMWItemBase_GetRecordString((::beNDMWItemBase *)disk, status, TXT);
            SET_TEXT(this, STWINFONT29, g_fontNames[0], text)
            SWITCH_TEXT(this, STWINFONT29, g_fontNames[0], DISPON)
            _tanka = beNDMWItemRevisionPocketBase_GetPrice((::beNDMWItemRevisionPocketBase *)disk, status, KAITORI_2);
            return;
        }
        SWITCH_TEXT(this, STWINFONT29, g_fontNames[0], DISPOFF)
    }
}

/* Shows how many disks the quantity window sells and what they fetch. */
void beNDMWShopCtrlDiskSell::showQuantity() {
    char text[16];
    int quantity;

    quantity = _maxSell - _retCode;
    sprintf(text, percent_d, quantity);
    SET_TEXT(this, STWINFONT30, font010_3, text)
    sprintf(text, percent_d, quantity * _tanka);
    SET_TEXT(this, STWINFONT30, font021, text)
}

void beNDMWShopCtrlDiskSell::hideQuantity() {
    SWITCH_TEXT(this, STWINFONT30, font020, DISPOFF)
    SWITCH_TEXT(this, STWINFONT30, font010_3, DISPOFF)
    SWITCH_TEXT(this, STWINFONT30, font021, DISPOFF)
}

enum { SALES_PAGE_ROWS = 12 };
enum ItemKind { ITEM_WEAPON, ITEM_BLUE_ARMOR, ITEM_YELLOW_ARMOR, ITEM_ABILITY_CHIP };
/* This ability chip is listed without a price and cannot be chosen. */
enum { UNPRICED_CHIP_RECORD = 185 };
/* Puts `item` (retained) into slot 0, releasing what was there. */
#define EQUIP_FIRST_SLOT(slots, item) { \
    ::beNDMWItemBase *replaced; \
    if ((item) != 0) (item)->_refCount++; \
    replaced = ((::beNDMWItemBase **)(slots)->_data)[0]; \
    ReleaseObject(replaced); \
    if ((slots)->_count != 0 && 0 < (slots)->_count) ((::beNDMWItemBase **)(slots)->_data)[0] = (item); }
#define SALES_ITEMS(self) ((igObjectList *)(self)->_salesItemList.p)

/* beNDMWShopCtrlSales's steps (_st1) while running. */
enum SalesStep { SALES_STEP_LIST, SALES_STEP_CONFIRM, SALES_STEP_MESSAGE };
/* beNDMWShopCtrlSales_Update's _st3 in SALES_STEP_MESSAGE: the txt_shop code to show. */
enum { SALES_MESSAGE_FOLDER_FULL = 0x686, SALES_MESSAGE_TOO_EXPENSIVE = 0x622 };
/* The device folder holds this many devices. */
enum { DEVICE_FOLDER_MAX = 36 };

/* Stores `object` in slot `index` of the list, retaining it, and releases the object the slot held. */
static inline void ObjectList_SetRetained(igObjectList *list, int index, ::igObject *object)
{
    if (object != 0) object->_refCount = object->_refCount + 1;
    ReleaseObject(((::igObject **)list->_data)[index]);
    if (list->_count != 0 && index >= 0 && index < list->_count) ((::igObject **)list->_data)[index] = object;
}

/* The stock item shown in row `row` of the current page. */
static inline ::beNDMWItemRevisionPocketBase *SalesItemOnPage(beNDMWShopCtrlSales *self, int row)
{
    int pageStart = self->_nowPage * SALES_PAGE_ROWS;
    return ((::beNDMWItemRevisionPocketBase **)SALES_ITEMS(self)->_data)[pageStart + row];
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
        _messenger->selectGroup(SUBWND_8);
        _messenger->appendInt(_entCode);
        _messenger->dispatchSelected(GETSHOPDATA);
        if (_messenger->getObjectCount() <= 0) {
            ENTER_STATE(this, SHOP_STATE_CLOSE)
        } else {
            _salesItemList = (beNDMWItemBaseList *)_messenger->getObject(0);
            presentModelAtOrigin(j_shwin, 0, SQ_AWINOPEN, SQ_CLOSE_10);
            updatePageCount();
            presentPageArrows(igVec3f(-146.0f, 25.0f, 0.0f), igVec3f(236.0f, 25.0f, 0.0f));
            APPEND_INTERNED(_textCloseTypeList, STWINFONT29)
            APPEND_INTERNED(_textCloseNameList, font100_3)
            APPEND_INTERNED(_textCloseTypeList, STWINFONT13_2)
            APPEND_INTERNED(_textCloseNameList, font000_5)
            switch (_entCode) {
            case SHOP_SERVICE_WPU:
                runMessageScript(txt_shop_lua_2, 0x675);
                runMessageScript(txt_shop_lua_2, 0x641);
                break;
            case SHOP_SERVICE_APU:
                runMessageScript(txt_shop_lua_2, 0x6D9);
                runMessageScript(txt_shop_lua_2, 0x6A5);
                break;
            case SHOP_SERVICE_CHIP:
                runMessageScript(txt_shop_lua_2, 0x73D);
                runMessageScript(txt_shop_lua_2, 0x709);
                break;
            case SHOP_SERVICE_JUNK:
                runMessageScript(txt_shop_lua_2, 0x7A1);
                runMessageScript(txt_shop_lua_2, 0x76D);
                break;
            }
            row = 0;
            rowFont = g_fontNames;
            do {
                queueText(STWINFONT14, *rowFont, space_2, LEFT_4);
                queueText(STWINFONT17, *rowFont, space_2, RIGHT_3);
                row++;
                rowFont++;
            } while (row < SALES_PAGE_ROWS);
            queueText(STWINFONT30, g_fontNames[0], space_2, RIGHT_3);
            queueText(STWINFONT30, g_fontName1[0], space_2, RIGHT_3);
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
                    igSmartPointer<beNDMWStatusSelectE1> selectWin(beNDMWStatusSelectE1::_instantiateFromPool(OwnerAllocator(this)));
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
                    selectWin->queueText(STWINFONT29, g_fontNames[0], space_2, LEFT_4);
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
                        ::beNDMWItemRevisionPocketBase *item = SalesItemOnPage(this, _retCode);
                        int price = beNDMWItemRevisionPocketBase_GetPrice(item, (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()), HANBAI_2);
                        int player;
                        int bits;
                        _messenger->selectGroup(GAMERAM_14);
                        _messenger->appendInt(_playerNo);
                        _messenger->dispatchSelected(GETPLAYER_10);
                        player = (int)_messenger->getObject(0);
                        bits = PlayerInt(player, BIT_7)->_data;
                        if (PlayerFolder(player, DEVICEFOLDER_4)->_count >= DEVICE_FOLDER_MAX) {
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
                ::beNDMWItemRevisionPocketBase *item;
                {
                    igSmartPointer<beNDMWShopSelect00> questionWin(beNDMWShopSelect00::_instantiateFromPool(OwnerAllocator(this)));
                    message = 0;
                    item = SalesItemOnPage(this, _retCode);
                    if (canPlayerUse((beNDMWItemBase *)item) == false) {
                        APPEND_INTERNED(questionWin->_textCloseTypeList, STWINFONT29)
                        APPEND_INTERNED(questionWin->_textCloseNameList, font000_5)
                        runMessageScript(txt_shop_lua_2, 0x7F8);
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
                        igSmartPointer<beNDMWShopSelect01> yesNoWin(beNDMWShopSelect01::_instantiateFromPool(OwnerAllocator(this)));
                        kind = ((::beNDMWItemRevisionPocketBase **)SALES_ITEMS(this)->_data)[_cursor + _nowPage * SALES_PAGE_ROWS]->_kindNo;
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
                        int player;
                        ::beNDMWItemRevisionPocketBase *item;
                        int price;
                        int bits;
                        slot = _cursor + _nowPage * SALES_PAGE_ROWS;
                        item = ((::beNDMWItemRevisionPocketBase **)SALES_ITEMS(this)->_data)[slot];
                        price = beNDMWItemRevisionPocketBase_GetPrice(item, (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()), HANBAI_2);
                        _messenger->selectGroup(GAMERAM_14);
                        _messenger->appendInt(_playerNo);
                        _messenger->dispatchSelected(GETPLAYER_10);
                        player = (int)_messenger->getObject(0);
                        bits = PlayerInt(player, BIT_7)->_data;
                        PlayerInt(player, BIT_7)->_data = bits - price;
                        ((Gap::Core::igObjectList *)(PlayerFolder(player, DEVICEFOLDER_4)))->append((igObject *)item);
                        {
                            igSmartPointer< ::beNDMWItemAbilityChip> soldOut((::beNDMWItemAbilityChip *)beNDMWItemAbilityChip::_instantiateFromPool(OwnerAllocator(this)));
                            beNDMWItemAbilityChip_Set(soldOut.p, UNPRICED_CHIP_RECORD);
                            ::igObject *chip = soldOut.p;
                            igObjectList *items = SALES_ITEMS(this);
                            ObjectList_SetRetained(items, slot, chip);
                        }
                        _messenger->selectGroup(SUBWND_8);
                        _messenger->appendInt(_playerNo);
                        _messenger->dispatchSelected(UPDATE_3);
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
                    igSmartPointer<beNDMWShopSelect00> messageWin(beNDMWShopSelect00::_instantiateFromPool(OwnerAllocator(this)));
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
            _messenger->selectGroup(TEXTCTL_3);
            _messenger->appendString(STWINFONT14);
            _messenger->appendString(*rowFont);
            _messenger->dispatchSelected(DEFAULTCOLOR_5);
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
    ::beNDMWStatus *status;
    int row;
    ::beNDMWItemRevisionPocketBase *item;
    char *text;
    status = (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
    if (refreshRows != 0) {
        row = 0;
        do {
            igStringRef display;
            item = 0;
            int index = row + _nowPage * SALES_PAGE_ROWS;
            if (index < SALES_ITEMS(this)->_count) item = ((::beNDMWItemRevisionPocketBase **)SALES_ITEMS(this)->_data)[index];
            if (item != 0) {
                ChipPriceText price;
                text = beNDMWItemBase_GetRecordString((::beNDMWItemBase *)item, status, NAME_2);
                SET_TEXT(this, STWINFONT14, g_fontNames[row], text)
                igVec3f color;
                beNDMWItemBase_GetRevisionColor(&color, (::beNDMWItemBase *)item);
                _messenger->selectGroup(TEXTCTL_3);
                _messenger->appendString(STWINFONT14);
                _messenger->appendString(g_fontNames[row]);
                igVec3f colorArgument(color);
                _messenger->appendVec3(colorArgument);
                _messenger->dispatchSelected(COLOR_4);
                if (item->_kindNo == ITEM_ABILITY_CHIP && item->_recNo == UNPRICED_CHIP_RECORD) {
                    price = dashdashdashdash_2;
                } else {
                    sprintf(price.text, percent_d, beNDMWItemRevisionPocketBase_GetPrice(item, status, HANBAI_2));
                }
                SET_TEXT(this, STWINFONT17, g_fontNames[row], (char *)&price)
                display = DISPON;
            } else {
                display = DISPOFF;
            }
            SWITCH_TEXT(this, STWINFONT14, g_fontNames[row], display.p)
            SWITCH_TEXT(this, STWINFONT17, g_fontNames[row], display.p)
        } while (++row < SALES_PAGE_ROWS);
        char digit[2];
        digit[1] = 0;
        digit[0] = '1' + _nowPage;
        SET_TEXT(this, STWINFONT30, g_fontNames[0], digit)
        digit[0] = '0' + _maxPage;
        SET_TEXT(this, STWINFONT30, g_fontNames[1], digit)
    }
    if (refreshDescription) {
        int base = _nowPage * SALES_PAGE_ROWS;
        item = ((::beNDMWItemRevisionPocketBase **)SALES_ITEMS(this)->_data)[base + _retCode];
        char *shown;
        if (item != 0) {
            text = beNDMWItemBase_GetRecordString((::beNDMWItemBase *)item, status, TXT);
            if (item->_kindNo == ITEM_WEAPON || item->_kindNo == ITEM_BLUE_ARMOR) {
                char pocket[2];
                pocket[1] = 0;
                pocket[0] = '0' + item->_pocket;
                igSmartPointer<Gap::Core::igStringObj> label((Gap::Core::igStringObj *)((beSystem *)_insight->getManagerByType(beSystem::getClassMeta()))->_globalStrObj, kRetainReference);
                label->set(text);
                label->append(pocket);
                text = (char *)label->getBuffer();
            }
            SET_TEXT(this, STWINFONT29, g_fontNames[0], text)
            shown = DISPON;
            previewSelected(1);
        } else {
            shown = DISPOFF;
            previewSelected(0);
        }
        SWITCH_TEXT(this, STWINFONT29, g_fontNames[0], shown)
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
    ::beNDMWItemBase *item;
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
        item = ((::beNDMWItemBase **)SALES_ITEMS(this)->_data)[base + j];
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
static inline bool PlayerCanUse(beNDMWShopCtrlSales *self, beNDMWItemBase *item, int player)
{
    ::beNDMWStatus *status;
    if (item == 0) return false;
    if (item->_kindNo == 3) return true;
    status = (::beNDMWStatus *)self->_insight->getManagerByType(beNDMWStatus::getClassMeta());
    if (item->_kindNo == 0) {
        int digimonNo = PlayerInt(player, DIGIMONNO_6)->_data;
        int equippable = (1 << digimonNo) & beNDMWItemBase_GetRecordInt((::beNDMWItemBase *)item, status, SOUBI_3);
        igIntList *skills = (igIntList *)igProperty_GetRecordIntList((::igObject *)player, SKILL_3)->_data;
        int skill = beNDMWItemBase_GetRecordInt((::beNDMWItemBase *)item, status, SKILL_3);
        int required = beNDMWItemBase_GetRecordInt((::beNDMWItemBase *)item, status, SKILLPOINT_3);
        if (equippable != 0 && skills->get(skill) >= required) return true;
        return false;
    } else if (item->_kindNo == 1 || item->_kindNo == 2) {
        int level = PlayerInt(player, LEVEL_8)->_data;
        if (level >= beNDMWItemBase_GetRecordInt((::beNDMWItemBase *)item, status, LVPOINT_2)) return true;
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
    int player;
    ::beNDMWItemBase *item;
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
        item = ((::beNDMWItemBase **)SALES_ITEMS(this)->_data)[base + _retCode];
    }
    if (show == 1 && item != 0) {
        weaponSockets = PlayerFolder(player, POWERSOCKET_4);
        weaponPockets = PlayerFolder(player, POWERPOCKET_4);
        mainSlots = PlayerFolder(player, MAINSLOT_4);
        mainPockets = PlayerFolder(player, MAINPOCKET_4);
        subSlots = PlayerFolder(player, SUBSLOT_4);
        igSmartPointer<beNDMWItemBaseList> stashedSlots(beNDMWItemBaseList::_instantiateFromPool(OwnerAllocator(this)));
        igSmartPointer<beNDMWItemBaseList> stashedPockets(beNDMWItemBaseList::_instantiateFromPool(OwnerAllocator(this)));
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
        _messenger->selectReceivers(GAMERAM_14, 0, 0);
        _messenger->appendInt(_playerNo);
        _messenger->dispatchSelected(RECALCPLAYER_5);
        _messenger->selectGroup(SUBWND_8);
        _messenger->appendInt(_playerNo);
        _messenger->dispatchSelected(ONPREVIEW_2);
        kind = item->_kindNo;
        if (kind == ITEM_WEAPON) restoreEquipment((igObjectList *)weaponSockets, stashedSlots, (igObjectList *)weaponPockets, stashedPockets);
        else if (kind == ITEM_BLUE_ARMOR) restoreEquipment((igObjectList *)mainSlots, stashedSlots, (igObjectList *)mainPockets, stashedPockets);
        else if (kind == ITEM_YELLOW_ARMOR) restoreEquipment((igObjectList *)subSlots, stashedSlots, 0, 0);
        _messenger->selectReceivers(GAMERAM_14, 0, 0);
        _messenger->appendInt(_playerNo);
        _messenger->dispatchSelected(RECALCPLAYER_5);
    } else {
        _messenger->selectGroup(SUBWND_8);
        _messenger->appendInt(_playerNo);
        _messenger->dispatchSelected(OFPREVIEW_2);
    }
}

/* Moves every item of the slot list (and of the pocket list, when given) into the stash lists,
 * unequipped, and empties the slots. */
void beNDMWShopCtrlSales::stashEquipment(igObjectList *slots, igObjectList *stashedSlots, igObjectList *pockets, igObjectList *stashedPockets) {
    int pocket;
    ::igObject *held;
    int slot;
    ::beNDMWItemBase *item;
    slot = 0;
    goto enterSlots;
nextSlot:
    item = ((::beNDMWItemBase **)slots->_data)[slot];
    stashedSlots->append((igObject *)item);
    if (item != 0) item->_isEquip = 0;
    held = ((::igObject **)slots->_data)[slot];
    ReleaseObject(held);
    if (slots->_count != 0 && slot >= 0 && slot < slots->_count) {
        ((::igObject **)slots->_data)[slot] = 0;
    }
    slot++;
testSlot:
    if (slot < slots->_count) goto nextSlot;
slotsDone:
    if (pockets != 0) {
        if (stashedPockets != 0) {
            pocket = 0;
            goto enterPockets;
nextPocket:
            item = ((::beNDMWItemBase **)pockets->_data)[pocket];
            stashedPockets->append((igObject *)item);
            if (item != 0) item->_isEquip = 0;
            held = ((::igObject **)pockets->_data)[pocket];
            ReleaseObject(held);
            if (pockets->_count != 0 && pocket >= 0 && pocket < pockets->_count) {
                ((::igObject **)pockets->_data)[pocket] = 0;
            }
            pocket++;
testPocket:
            if (pocket < pockets->_count) goto nextPocket;
        }
    }
done:
    return;
enterPockets:
    if (0 < pockets->_count) goto testPocket;
    goto done;
enterSlots:
    if (0 < slots->_count) goto testSlot;
    goto slotsDone;
}

/* Puts the stashed items back into their slots (and pockets), equipped, and empties the stash. */
void beNDMWShopCtrlSales::restoreEquipment(igObjectList *slots, igObjectList *stashedSlots, igObjectList *pockets, igObjectList *stashedPockets) {
    int pocket;
    ::beNDMWItemBase *pocketItem;
    int slot;
    ::igObject *pocketHeld;
    ::igObject *held;
    ::beNDMWItemBase *item;
    slot = 0;
    goto enterSlots;
nextSlot:
    item = ((::beNDMWItemBase **)stashedSlots->_data)[slot];
    if (item != 0) item->_refCount++;
    held = ((::igObject **)slots->_data)[slot];
    ReleaseObject(held);
    if (slots->_count != 0 && slot >= 0 && slot < slots->_count) {
        ((::beNDMWItemBase **)slots->_data)[slot] = item;
    }
    if (item != 0) item->_isEquip = 1;
    held = ((::igObject **)stashedSlots->_data)[slot];
    ReleaseObject(held);
    if (stashedSlots->_count != 0 && slot >= 0 && slot < stashedSlots->_count) {
        ((::igObject **)stashedSlots->_data)[slot] = 0;
    }
    slot++;
testSlot:
    if (slot < stashedSlots->_count) goto nextSlot;
slotsDone:
    if (pockets != 0) {
        if (stashedPockets != 0) {
            pocket = 0;
            goto enterPockets;
nextPocket:
            pocketItem = ((::beNDMWItemBase **)stashedPockets->_data)[pocket];
            if (pocketItem != 0) pocketItem->_refCount++;
            pocketHeld = ((::igObject **)pockets->_data)[pocket];
            ReleaseObject(pocketHeld);
            if (pockets->_count != 0 && pocket >= 0 && pocket < pockets->_count) {
                ((::beNDMWItemBase **)pockets->_data)[pocket] = pocketItem;
            }
            if (pocketItem != 0) pocketItem->_isEquip = 1;
            pocketHeld = ((::igObject **)stashedPockets->_data)[pocket];
            ReleaseObject(pocketHeld);
            if (stashedPockets->_count != 0 && pocket >= 0 && pocket < stashedPockets->_count) {
                ((::igObject **)stashedPockets->_data)[pocket] = 0;
            }
            pocket++;
testPocket:
            if (pocket < stashedPockets->_count) goto nextPocket;
        }
    }
done:
    return;
enterPockets:
    if (0 < stashedPockets->_count) goto testPocket;
    goto done;
enterSlots:
    if (0 < stashedSlots->_count) goto testSlot;
    goto slotsDone;
}

/* Moves the row cursor model to `row` (opening it at the list's origin first), or closes it for -1. */
void beNDMWShopCtrlSales::moveRowCursor(int row) {
    RowCursorSequences rowSequences;
    if (row > -1) {
        rowSequences = g_salesRowCursorSequences;
        _messenger->sendNamed(MODELCTRL_16, i_stcursor04_2, 0, ISRUN_10);
        if (_messenger->getBool(0)) {
            _messenger->sendNamed(MODELCTRL_16, i_stcursor04_2, 0, rowSequences.row[row]);
            return;
        }
        _messenger->selectReceivers(MODELCTRL_16, i_stcursor04_2, 0);
        _messenger->appendString(rowSequences.row[row]);
        _messenger->appendVec3(igVec3f(-121.0f, 128.0f, 0.0f));
        _messenger->dispatchSelected(GENERATE_13);
        return;
    }
    _messenger->sendNamed(MODELCTRL_16, i_stcursor04_2, 0, ISRUN_10);
    if (_messenger->getBool(0)) {
        _messenger->sendNamed(MODELCTRL_16, i_stcursor04_2, 0, SQ_CLOSE_10);
    }
}

#define RECALC_PLAYER_SELECTED(window) { \
    (window)->_messenger->selectReceivers(GAMERAM_14, 0, 0); \
    (window)->_messenger->appendInt((window)->_playerNo); \
    (window)->_messenger->dispatchSelected(RECALCPLAYER_5); }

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

#define CHIP_AT(window, index) (((::beNDMWItemBase **)(window)->_itemBaseList.p->_data)[index])

/* Info-window message codes for the first stat a chip raises, in statKeys order (resistances last);
 * the table is copied by quadwords. */
union ChipStatPrompts { int code[CHIP_STAT_PROMPTS]; unsigned __int128 quad[2]; };

/* XDATA chip upgrade shop: lists the player's ability chips twelve to a page with their next-level
 * XDATA cost, previews the highlighted chip one level up and, on confirmation, spends the XDATA and
 * raises the chip's level. */
void beNDMWShopCtrlXdataChip::update() {
    char numberText[16];
    ChipStatPrompts statPrompts;
    igMemoryPoolView *allocator;
    int row;
    int count;
    const char **font;
    igObjectList *deviceFolder;
    igObjectList *chips;
    ::beDataObjObjectList *folderRecord;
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
        APPEND_INTERNED(_textCloseTypeList, STWINFONT13_2);
        APPEND_INTERNED(_textCloseNameList, font000_5);
        APPEND_INTERNED(_textCloseTypeList, STWINFONT35);
        APPEND_INTERNED(_textCloseNameList, font000_5);
        for (row = 0, font = g_fontNames; row < CHIPS_PER_PAGE; row++, font++) {
            queueText(STWINFONT14, *font, space_2, LEFT_4);
            queueText(STWINFONT17, *font, space_2, RIGHT_3);
        }
        queueText(STWINFONT29, g_fontNames[0], space_2, LEFT_4);
        queueText(STWINFONT29, font100_3, space_2, LEFT_4);
        queueText(STWINFONT30, g_fontNames[0], space_2, CENTER_4);
        queueText(STWINFONT30, g_fontName1[0], space_2, CENTER_4);
        NEXT_STATE(this)
    case SHOP_STATE_RUN:
        switch (_st1) {
        case CHIP_STEP_LIST:
            SEND_PLAYER_MESSAGE(this, GAMERAM_14, GETPLAYER_10)
            folderRecord = igProperty_GetRecordFolder((::igObject *)_messenger->getObject(0), DEVICEFOLDER_4);
            chips = _itemBaseList;
            deviceFolder = (igObjectList *)folderRecord->_data;
            count = chips->_count;
            for (slot = 0; slot < count; slot++) {
                ::igObject *held = ((::igObject **)chips->_data)[slot];
                RELEASE(held)
            }
            {
                int clearCount = chips->_count;
                int clearSlot;
                for (clearSlot = 0; clearSlot < clearCount; clearSlot++) {
                    ((::igObject **)chips->_data)[clearSlot] = 0;
                }
            }
            chips->_count = 0;
            for (folderIndex = 0; folderIndex < deviceFolder->_count; folderIndex++) {
                ::beNDMWItemBase *device = ((::beNDMWItemBase **)deviceFolder->_data)[folderIndex];
                if (device != 0) {
                    int isChip = device->_kindNo == CHIP_KIND;
                    if (isChip) _itemBaseList->append((Gap::Bec::beNDMWItemBase *)device);
                }
            }
            if (_itemBaseList->_count <= 0) {
                ENTER_STEP(this, CHIP_STEP_NO_CHIPS)
                _st3 = CHIP_MSG_NO_CHIPS;
                return;
            }
            rowsOnPage = updatePageCount();
            if (_st2 == LIST_OPEN) {
                presentModelAtOrigin(j_shwin, 0, SQ_XDATAITEMOPEN, SQ_CLOSE_10);
                runMessageScript(txt_shop_lua_2, CHIP_MSG_GUIDE_SCRIPT);
                presentPageArrows(igVec3f(-146.0f, 25.0f, 0.0f), igVec3f(236.0f, 25.0f, 0.0f));
            }
            {
                igSmartPointer<beNDMWStatusSelectE1> pageWin(beNDMWStatusSelectE1::_instantiateFromPool(OwnerAllocator(this)));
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
                    selector = AsPageSelector((igObject *)((::igObject **)subWindows->_data)[0]);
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
            SEND_PLAYER_MESSAGE(this, GAMERAM_14, GETPLAYER_10)
            balance = igProperty_GetRecord((::igObject *)_messenger->getObject(0), XDATA_4)->_data;
            index = _cursor + _nowPage * CHIPS_PER_PAGE;
            nextCost = beNDMWItemBase_GetRecordInt(CHIP_AT(this, index), (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()), NEXTX);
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
                ::beNDMWItemBase *chip;
                void *chipStatusManager;
                int level;
                {
                    igSmartPointer<beNDMWShopSelect00> infoWin(beNDMWShopSelect00::_instantiateFromPool(OwnerAllocator(this)));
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
                        SEND_PLAYER_MESSAGE(this, SUBWND_8, ONPREVIEW_2)
                        chip->_recNo = level;
                        RECALC_PLAYER_SELECTED(this)
                    }
                    igSmartPointer< ::beNDMWItemAbilityChip> nextLevel((::beNDMWItemAbilityChip *)beNDMWItemAbilityChip::_instantiateFromPool(OwnerAllocator(this)));
                    beNDMWItemAbilityChip_Set(nextLevel.p, level + 1);
                    infoWin.p->queueText(STWINFONT29, g_fontNames[0], beNDMWItemBase_GetRecordString((::beNDMWItemBase *)nextLevel.p, (::beNDMWStatus *)chipStatusManager, NAME_2), LEFT_4);
                    infoWin->queueText(STWINFONT41, g_fontName1[0], space_2, LEFT_4);
                    infoWin->queueText(STWINFONT41, g_fontNames[2], space_2, LEFT_4);
                    infoWin->queueText(STWINFONT41, g_fontNames[3], space_2, LEFT_4);
                    infoWin->queueText(STWINFONT29, g_fontNames[2], space_2, LEFT_4);
                    {
                        allocator = OwnerAllocator(this);
                        igSmartPointer<igStringRefList> statKeys((igStringRefList *)Gap::Core::igStringRefList::_instantiateFromPool((igMemoryPoolView *)allocator));
                        APPEND_INTERNED(statKeys.p, TSUYOSA_4);
                        APPEND_INTERNED(statKeys.p, KASHIKOSA_4);
                        APPEND_INTERNED(statKeys.p, SEISHIN_4);
                        APPEND_INTERNED(statKeys.p, SUBAYASA_4);
                        APPEND_INTERNED(statKeys.p, RES_FIRE_3);
                        APPEND_INTERNED(statKeys.p, RES_ICE_3);
                        APPEND_INTERNED(statKeys.p, RES_THUNDER_3);
                        APPEND_INTERNED(statKeys.p, RES_DARK_3);
                        APPEND_INTERNED(statKeys.p, CHIMEIRITSU_3);
                        APPEND_INTERNED(statKeys.p, HPDRAIN_3);
                        APPEND_INTERNED(statKeys.p, MPDRAIN_3);
                        APPEND_INTERNED(statKeys.p, CHOHATURITSU_3);
                        statusManager = _insight->getManagerByType(beNDMWStatus::getClassMeta());
                        igSmartPointer<igIntList> unusedValues = igSmartPointer<igIntList>(igIntList::_instantiateFromPool(OwnerAllocator(this)));
                        /* Show the first stat the next level raises, with its explanation. */
                        for (statIndex = 0; statIndex < statKeys->_count; statIndex++) {
                            statValue = beNDMWItemBase_GetRecordInt((::beNDMWItemBase *)nextLevel.p, (::beNDMWStatus *)statusManager, statKeys->get(statIndex).p);
                            if (statValue > 0) {
                                sprintf(numberText, percent_d, statValue);
                                infoWin->queueText(STWINFONT41, font011_3, numberText, RIGHT_3);
                                if (statIndex >= CHIP_STAT_PROMPTS) statIndex = CHIP_STAT_PROMPTS - 1;
                                statPrompts = *(const ChipStatPrompts *)g_xdataChipStatPromptCodes;
                                infoWin->_entCode = statPrompts.code[statIndex];
                                break;
                            }
                        }
                    }
                    SEND_PLAYER_MESSAGE(this, GAMERAM_14, GETPLAYER_10)
                    remaining = igProperty_GetRecord((::igObject *)_messenger->getObject(0), XDATA_4)->_data;
                    sprintf(numberText, percent_d, remaining - beNDMWItemBase_GetRecordInt(chip, (::beNDMWStatus *)chipStatusManager, NEXTX));
                    infoWin->queueText(STWINFONT41, font012, numberText, RIGHT_3);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            }
            case UPGRADE_CONFIRM:
                if (CHILD_COUNT(this) == _nowProcKazu) break;
                {
                    igSmartPointer<beNDMWShopSelect01> confirmWin(beNDMWShopSelect01::_instantiateFromPool(OwnerAllocator(this)));
                    confirmWin->bindContext(this, _insight, _playerNo, CHIP_MSG_CONFIRM);
                    _subWindow->append(confirmWin.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                NEXT_PHASE(this)
            case UPGRADE_COMMIT:
                if (CHILD_COUNT(this) == _nowProcKazu) break;
                SEND_PLAYER_MESSAGE(this, SUBWND_8, OFPREVIEW_2)
                switch (_retCode) {
                case ANSWER_YES: {
                    ::beNDMWItemBase *upgraded;
                    void *upgradeStatusManager;
                    int cost;
                    int player;
                    int held;
                    int chipIndex = _cursor + _nowPage * CHIPS_PER_PAGE;
                    upgradeStatusManager = _insight->getManagerByType(beNDMWStatus::getClassMeta());
                    upgraded = CHIP_AT(this, chipIndex);
                    SEND_PLAYER_MESSAGE(this, GAMERAM_14, GETPLAYER_10)
                    player = (int)_messenger->getObject(0);
                    held = igProperty_GetRecord((::igObject *)player, XDATA_4)->_data;
                    cost = beNDMWItemBase_GetRecordInt(upgraded, (::beNDMWStatus *)upgradeStatusManager, NEXTX);
                    ::beDataObjInt *xdata = igProperty_GetRecord((::igObject *)player, XDATA_4);
                    xdata->_data = held - cost;
                    upgraded->_recNo = upgraded->_recNo + 1;
                    SEND_PLAYER_MESSAGE(this, GAMERAM_14, RECALCPLAYER_5)
                    SEND_PLAYER_MESSAGE(this, SUBWND_8, UPDATE_3)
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
                    igSmartPointer<beNDMWShopSelect00> noticeWin(beNDMWShopSelect00::_instantiateFromPool(OwnerAllocator(this)));
                    noticeWin->bindContext(this, _insight, _playerNo, _st3);
                    _subWindow->append(noticeWin.p);
                    noticeWin->setPanelName(font100_3);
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
                    igSmartPointer<beNDMWShopSelect00> noticeWin(beNDMWShopSelect00::_instantiateFromPool(OwnerAllocator(this)));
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
    (window)->_messenger->selectGroup(TEXTCTL_3); \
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
    ::beNDMWItemBase *item;
    int nextCost;
    char *visibility;
    const char **font;
    int selectedIndex;
    ::beNDMWItemBase *selectedItem;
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
                name = beNDMWItemBase_GetRecordString(item, (::beNDMWStatus *)statusManager, NAME_2);
                nextCost = beNDMWItemBase_GetRecordInt(item, (::beNDMWStatus *)statusManager, NEXTX);
                SEND_TEXT(this, STWINFONT14, *font, name, TEXTSET)
                if (nextCost > 0) {
                    sprintf(priceText.text, percent_d, nextCost);
                } else {
                    priceText = dashdashdashdash_2;
                }
                SEND_TEXT(this, STWINFONT17, *font, priceText.text, TEXTSET)
                visibility = DISPON;
            } else {
                visibility = DISPOFF;
            }
            SEND_TEXT(this, STWINFONT14, *font, visibility, SWITCH_2)
            SEND_TEXT(this, STWINFONT17, *font, visibility, SWITCH_2)
        }
        pageDigit[1] = 0;
        pageDigit[0] = _nowPage + '1';
        SEND_TEXT(this, STWINFONT30, g_fontNames[0], pageDigit, TEXTSET)
        pageDigit[0] = _maxPage + '0';
        SEND_TEXT(this, STWINFONT30, g_fontName1[0], pageDigit, TEXTSET)
    }
    if (refreshDescription != 0) {
        selectedIndex = _nowPage * CHIPS_PER_PAGE + SelectedRow(this);
        if (selectedIndex < _itemBaseList->_count) {
            selectedItem = CHIP_AT(this, selectedIndex);
            if (selectedItem != 0) {
                description = beNDMWItemBase_GetRecordString(selectedItem, (::beNDMWStatus *)statusManager, TXT);
                SEND_TEXT(this, STWINFONT29, g_fontNames[0], description, TEXTSET)
                SEND_TEXT(this, STWINFONT29, g_fontNames[0], DISPON, SWITCH_2)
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
                    igSmartPointer<beNDMWShopSelect01> menuWin(beNDMWShopSelect01::_instantiateFromPool(OwnerAllocator(this)));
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
                    igSmartPointer<beNDMWShopCtrlSales> salesWin(beNDMWShopCtrlSales::_instantiateFromPool(OwnerAllocator(this)));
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
                    igSmartPointer<beNDMWShopCtrlSell> sellWin(beNDMWShopCtrlSell::_instantiateFromPool(OwnerAllocator(this)));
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
