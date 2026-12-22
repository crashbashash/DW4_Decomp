#include "dw4/support/reflected.h"
#include "dw4/game/ndmw/beNDMWStatusCtrlD0.h"
#include "dw4/game/ndmw/beNDMWWindowSelect.h"
#define STICK_UP 1
#define STICK_RIGHT 2
#define STICK_DOWN 4
#define STICK_LEFT 8
#define BUTTON_RIGHT 0x20
#define BUTTON_LEFT 0x80
/* matching construct: cxx_sweep — the item is read inside its retain test */
#define SET_ITEM(index, holder) { \
    beNDMWItemBase *item; \
    int at = (index); \
    igObjectList *list = _powerSocket; \
    igObject::ref(item = (holder).p); \
    igObject::release(list->get(at)); \
    if (list->_count != 0 && at >= 0 && at < list->_count) ((beNDMWItemBase **)list->_data)[at] = item; }
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igTDataList.h"
#include "dw4/core/igResult.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/core/igobject_release.h"
#include "dw4/core/StringPool.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beDBManager.h"
#include "dw4/game/beDataBase.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/ndmw/beNDMWGameRam.h"
#include "dw4/game/ndmw/beNDMWItemBaseList.h"
#include "dw4/game/ndmw/beNDMWItemBase.h"
#include "dw4/game/ndmw/beNDMWListCtrl.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2.h"
#include "dw4/game/ndmw/beNDMWShinkaCtrl.h"
#include "dw4/game/ndmw/beNDMWShopSelect00.h"
#include "dw4/game/ndmw/beNDMWShopSelect34.h"
#include "dw4/game/ndmw/beNDMWShopSelect52.h"
#include "dw4/game/ndmw/beNDMWStatus.h"
#include "dw4/game/ndmw/beNDMWStatusCtrl00.h"
#include "dw4/game/ndmw/beNDMWStatusCtrlBaseEquip.h"
#include "dw4/game/ndmw/beNDMWStatusCtrlBit.h"
#include "dw4/game/ndmw/beNDMWStatusCtrlDisk.h"
#include "dw4/game/ndmw/beNDMWStatusCtrlEquip.h"
#include "dw4/game/ndmw/beNDMWStatusCtrlFlag.h"
#include "dw4/game/ndmw/beNDMWStatusCtrlFolder.h"
#include "dw4/game/ndmw/beNDMWStatusCtrlSendBit.h"
#include "dw4/game/ndmw/beNDMWStatusCtrlSkill.h"
#include "dw4/game/ndmw/beNDMWStatusMainSlot.h"
#include "dw4/game/ndmw/beNDMWStatusPowerSocket.h"
#include "dw4/game/ndmw/beNDMWStatusSelect00.h"
#include "dw4/game/ndmw/beNDMWStatusSelect01.h"
#include "dw4/game/ndmw/beNDMWStatusSelectE0.h"
#include "dw4/game/ndmw/beNDMWStatusSelectE1.h"
#include "dw4/game/ndmw/beNDMWStatusSubMenu.h"
#include "dw4/game/ndmw/beNDMWStatusSubSlot.h"
#include "dw4/game/ndmw/beNDMWStatusTitle00.h"
#include "dw4/game/ndmw/beNDMWStatusTitle01.h"
#include "dw4/game/ndmw/beNDMWStatusTitle02.h"
#include "dw4/game/ndmw/beNDMWStatusTitle03.h"
#include "dw4/game/ndmw/beNDMWStatusTitle04.h"
#include "dw4/game/ndmw/beNDMWWindow.h"
#include "dw4/game/bePadManager.h"
#include "dw4/game/beSystem.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igStringObj.h"
#include <stdio.h>
#include <string.h>
#include "dw4/core/igBoolList.h"

extern "C" char i_stcursorleft[];
extern "C" char SQ_HIDE[];
extern "C" char SQ_CLOSE_3[];
extern "C" char i_stcursorright[];
extern "C" char SQ_SELECT[];
extern "C" char MODELCTRL_3[];
extern "C" char SQ_MOVEEND[];
extern "C" char SQ_MOVENEXT[];
extern "C" char *g_statusFontNames[12];
extern "C" char i_stback[];
extern "C" char SQ_OPEN_5[];
extern "C" char ISSEQNAME_4[];
extern "C" char LAYERCTL[];
extern "C" char BG01[];
extern "C" char DISPOFF_2[];
extern "C" char SWITCH_4[];
extern "C" char BG02[];
extern "C" char BG03[];
extern "C" char GM01[];
extern "C" char GM03[];
extern "C" char i_messwn[];
extern "C" char SQ_STOPEN[];
extern "C" char STWINFONT29_3[];
extern "C" char space[];
extern "C" char LEFT_3[];
extern "C" char ISRUN_5[];
extern "C" char DISPON_2[];
extern "C" char i_sttitle[];
extern "C" char txt_status_lua_2[];
extern "C" char font000_2[];
extern "C" char font001_2[];
extern "C" char GAMERAM_9[];
extern "C" char GETPLAYER_6[];
extern "C" char POWERSOCKET_3[];
extern "C" char MAINSLOT_3[];
extern "C" char SUBSLOT_3[];
extern "C" char POWERPOCKET_3[];
extern "C" char MAINPOCKET_3[];
extern "C" char DEVICEFOLDER_3[];
extern "C" char SUBWND_2[];
extern "C" char OFPREVIEW[];
extern "C" char TEXTCTL_5[];
extern "C" char DEFAULTCOLOR_2[];
extern "C" char RECALCPLAYER_4[];
extern "C" char UPDATE[];
extern "C" char POWERSOCKETNAME_3[];
extern "C" char PLAYERARMS_2[];
extern "C" char GENERATE_7[];
extern "C" char ONPREVIEW[];
extern "C" char i_stcursor04[];
extern "C" char font002_2[];
extern "C" char font100_2[];
extern "C" char STWINFONT10[];
extern "C" char STWINFONT11[];
extern "C" char font101[];
extern "C" char font102[];
extern "C" char font103[];
extern "C" char font104[];
extern "C" char TSUYOSA_2[];
extern "C" char KASHIKOSA_2[];
extern "C" char SEISHIN_2[];
extern "C" char SUBAYASA_2[];
extern "C" char RES_FIRE_2[];
extern "C" char RES_ICE_2[];
extern "C" char RES_THUNDER_2[];
extern "C" char RES_DARK_2[];
extern "C" char CHIMEIRITSU_2[];
extern "C" char HPDRAIN_2[];
extern "C" char MPDRAIN_2[];
extern "C" char CHOHATURITSU_2[];
extern "C" char i_stpocket[];
extern "C" char SQ_0LINEOPEN[];
extern "C" char SQ_1LINEOPEN[];
extern "C" char SQ_2LINEOPEN[];
extern "C" char SQ_3LINEOPEN[];
extern "C" char SQ_4LINEOPEN_2[];
extern "C" char SQ_5LINEOPEN[];
extern "C" char NAME_3[];
extern "C" char TEXTSET_3[];
extern "C" char i_stsoubi[];
extern "C" char SQ_POWEROPEN[];
extern "C" char COLOR[];
extern "C" char TXT_2[];
extern "C" char CANCELCOLOR_2[];
extern "C" char DIGIMONNO_3[];
extern "C" char SOUBI_2[];
extern "C" char SKILL_2[];
extern "C" char SKILLPOINT_2[];
extern "C" char SQ_MAINOPEN[];
extern "C" char LEVEL_3[];
extern "C" char LVPOINT[];
extern "C" char SQ_SUBOPEN[];
extern "C" char font200[];
extern "C" char font201[];
extern "C" char font202[];
extern "C" char font203[];
extern "C" char font204[];
extern "C" char STWINFONT13[];
extern "C" char txt_shop_lua[];
extern "C" char STWINFONT14_2[];
extern "C" char STWINFONT16[];
extern "C" char RIGHT_2[];
extern "C" char STWINFONT40[];
extern "C" char STWINFONT23[];
extern "C" char i_stfolder[];
extern "C" char SQ_AWINONOPEN[];
extern "C" char BANKDEVICE_2[];
extern "C" int equippedMark[4];
extern "C" int unequippedMark[4];
extern "C" char WU[];
extern "C" char BLUEAB[];
extern "C" char GETCOMMON_6[];
extern "C" char FLAGFOLDER_2[];
extern "C" char SQ_FLAGOPEN[];
extern "C" char DATABASE_7[];
extern "C" char impItem_2[];
extern "C" char GETDATABASE_7[];
extern "C" char SQ_OPEN00[];
extern "C" char SQ_OPEN01[];
extern "C" char SQ_OPEN02[];
extern "C" char SQ_OPEN03[];
extern "C" char SQ_OPEN04[];
extern "C" char SQ_OPEN05[];
extern "C" char SQ_OPEN06[];
extern "C" char SQ_OPEN07[];
extern "C" char SQ_OPEN08[];
extern "C" char SQ_OPEN09[];
extern "C" char SQ_OPEN10[];
extern "C" char SQ_OPEN11[];
extern "C" char DISKFOLDER_3[];
extern "C" char SQ_AWINOFFOPEN[];
extern "C" char STWINFONT15[];
extern "C" char i_stmenu02[];
extern "C" char STWINFONT26[];
extern "C" char ISUSE_7[];
extern "C" char SQ_1ITEMOPEN[];
extern "C" char SQ_2ITEMOPEN[];
extern "C" char SQ_3ITEMOPEN[];
extern "C" char STWINFONT39[];
extern "C" char PLAYERNAME_3[];
extern "C" char CENTER_2[];
extern "C" char STWINFONT38[];
extern "C" char text_0[];
extern "C" char font003_2[];
extern "C" char NINZU_4[];
extern "C" char SQ_1BITOPEN[];
extern "C" char SQ_2BITOPEN[];
extern "C" char SQ_3BITOPEN[];
extern "C" char STWINFONT28[];
extern "C" char STWINFONT27[];
extern "C" char BIT_5[];
extern "C" char percent_d_3[];
extern "C" char font_03d[];
extern "C" char ALIGN_2[];
extern "C" char SELECTCTRL_2[];
extern "C" char i_stcursor03[];
extern "C" char ISSELECTNOW[];
extern "C" char SOUND_4[];
extern "C" char CURSOR_MOVE[];
extern "C" char PLAY_3[];
extern "C" char SQ_BWINONOPEN[];
extern "C" char SQ_BWINOFFOPEN[];
extern "C" char SQ_WAZAOPEN[];
extern "C" char STWINFONT24[];
extern "C" char STWINFONT42[];
extern "C" char STWINFONT18[];
extern "C" char WAZALIST_2[];
extern "C" char STWINFONT12[];
extern "C" char Lv[];
extern "C" char shinka_3[];
extern "C" char EXPLANATION[];
extern "C" char ISHAKAI[];
extern "C" char ISJYOUDO[];
extern "C" char SQ_1CHIPOPEN[];
extern "C" char SQ_2CHIPOPEN[];
extern "C" char SQ_3CHIPOPEN[];
namespace Gap {
namespace Bec {

extern "C" void **ObjectRef_AssignRetained(void **slot, ::igObject *object);

/* The element count of a list, read through a const view. */
template <class List> static inline int ListCount(const List *list) { return list->_count; }
/* The list index of a row shown on a page: the index of the page's first entry plus the row. */
static inline int RowIndex(int pageBase, int row) { return pageBase + row; }
#define SEND_CLOSE() _messenger->sendNamed(MODELCTRL_3, i_stcursor04, 0, SQ_CLOSE_3)
/* matching construct: inline budget — in retail beNDMWStatusSubMenu::update passes inline_max_total_size, so its
 * list->remove(index) leaves the three calls inside it out of line; this unit's spelling of that function counts fewer
 * nodes, so it makes them itself. */
#define LIST_REMOVE(from, at) { \
    igObjectList *list = (from); \
    int index = (at); \
    beNDMWLoadIntf2_igObject_Release((::igObject *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)list, index)); \
    beNDMWGameRam_igObjectList_Remove((::igObjectList *)list, index); \
    ((igObject **)list->_data)[list->_count] = 0; }

struct CellNameRow { const char *v[3]; };
struct ModelNameTable { const char *v[12]; };

/* The skill cap for a character level: the cap rises in four bands of levels. */
static inline int SkillLimitForLevel(int level)
{
    int limit = level < 37 ? level * 30 : level < 108 ? level * 20 + 360 : level < 228 ? level * 10 + 1430 : level * 8 + 1884;
    return limit;
}
/* Appends the items of the first list; the second list's follow its first item. */
static inline void AppendBoth(const igSmartPointer<beNDMWItemBaseList> &items, beNDMWItemBaseList *first, beNDMWItemBaseList *second)
{
    for (int i = 0; i < first->_count; i++) {
        beNDMWItemBase *item = first->get(i);
        if (item != 0) items->append(item);
        if (i == 0) {
            for (int j = 0; j < second->_count; j++) {
                beNDMWItemBase *item = second->get(j);
                if (item != 0) items->append(item);
            }
        }
    }
}
/* Window step state: _st0 is the phase (0 open, 1 run, 2 close, 3 wait for the close), _st1/_st2 the
 * nested steps and _st3 a per-step scratch value; entering a step clears the levels below it. */
template <class Window> static inline void SetStep0(Window *window, int step)
{
    window->_st0 = step;
    window->_st3 = 0;
    window->_st2 = 0;
    window->_st1 = 0;
}

template <class Window> static inline void SetStep1(Window *window, int step)
{
    window->_st1 = step;
    window->_st3 = 0;
    window->_st2 = 0;
}

template <class Window> static inline void SetStep2(Window *window, int step)
{
    window->_st2 = step;
    window->_st3 = 0;
}

/* The allocator new child windows come from. */
static inline igMemoryPoolView *WindowAllocator(const igObject *owner)
{
    igMemoryPoolView *allocator = owner->getMemoryPool();
    return g_useOwnerAllocator ? allocator : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
}

/* Number of child windows; a child that finished has removed itself from the list. */
#define CHILD_COUNT(window) ((window)->_subWindow.p->_count)

/* The first child window of a class, or null. */
template <class T> static inline T *findChild(const beNDMWWindow &window)
{
    T *child = 0;
    for (int i = 0; i < subWindows(window)->_count; i++) {
        child = T::dynamicCast(subWindows(window)->get(i));
        if (child != 0) break;
    }
    return child;
}

/* Asks MODELCTRL whether `model` is playing `sequence`; the answer is read with beMessenger_GetBool. */
template <class Window> static inline void QueryModelSequence(Window *window, const char *model, const char *sequence)
{
    window->_messenger->selectReceivers(MODELCTRL_3, model, 0);
    window->_messenger->appendString(sequence);
    window->_messenger->dispatchSelected(ISSEQNAME_4);
}

/* Shows or hides a background layer through LAYERCTL. */
template <class Window> static inline void SwitchLayer(Window *window, const char *layer, const char *onOff)
{
    window->_messenger->selectGroup(LAYERCTL);
    window->_messenger->appendString(layer);
    window->_messenger->appendString(onOff);
    window->_messenger->dispatchSelected(SWITCH_4);
}

/* SUBWND_2 messages carry the player number: OFPREVIEW and ONPREVIEW end and show the stat preview
 * of a device, UPDATE redraws the status sub-windows. */
template <class Window> static inline void SendSubWindowCommand(Window *window, const char *command)
{
    window->_messenger->selectGroup(SUBWND_2);
    window->_messenger->appendInt(window->_playerNo);
    window->_messenger->dispatchSelected(command);
}

/* GAMERAM: recompute the player's stats from the equipment. */
template <class Window> static inline void RecalcPlayer(Window *window)
{
    window->_messenger->selectReceivers(GAMERAM_9, 0, 0);
    window->_messenger->appendInt(window->_playerNo);
    window->_messenger->dispatchSelected(RECALCPLAYER_4);
}

/* GAMERAM: select a player's data object, read back with beMessenger_GetObject. */
template <class Window> static inline void SelectPlayer(Window *window, int playerNo)
{
    window->_messenger->selectGroup(GAMERAM_9);
    window->_messenger->appendInt(playerNo);
    window->_messenger->dispatchSelected(GETPLAYER_6);
}

/* The data object of the window's player, or of another player. */
template <class Window> static inline ::igObject *GetPlayer(Window *window)
{
    window->_messenger->selectGroup(GAMERAM_9);
    window->_messenger->appendInt(window->_playerNo);
    window->_messenger->dispatchSelected(GETPLAYER_6);
    return (::igObject *)window->_messenger->getObject(0);
}

template <class Window> static inline ::igObject *GetPlayer(Window *window, int playerNo)
{
    SelectPlayer(window, playerNo);
    return (::igObject *)window->_messenger->getObject(0);
}

static inline void BoolList_Append(igBoolList *list, const bool &value)
{
    int count = list->_count;
    if (count < list->_capacity) {
        list->_count = count + 1;
    } else {
        ((Gap::Core::igDataList *)list)->resizeAndSetCount(count + 1, 1);
    }
    ((bool *)list->_data)[count] = value;
}

/* Generates the PLAYERARMS_2 model for the name of the power chip in socket 0. */
static inline void SendPowerSocketName(beNDMWStatusCtrlBaseEquip *self)
{
    igStringRef name = ((Gap::Core::igStringRefList *)(igProperty_GetRecordStringList((::igObject *)self->_playerList.p, POWERSOCKETNAME_3)->_data))->get(0);
    self->_messenger->sendNamed(PLAYERARMS_2, name.p, self->_playerNo, GENERATE_7);
}

/* The player's status record service (the insight's beNDMWStatus). */
static inline int FindStatus(int insight)
{
    return (int)((Gap::Insight::igInsightCore *)insight)->getManagerByType(beNDMWStatus::getClassMeta());
}

/* TEXTCTL messages to a window's text cell (text type, cell name). */
template <class Window> static inline void SetCellText(Window *window, const char *textType, const char *cell, const char *text)
{
    window->_messenger->selectGroup(TEXTCTL_5);
    window->_messenger->appendString(textType);
    window->_messenger->appendString(cell);
    window->_messenger->appendString(text);
    window->_messenger->dispatchSelected(TEXTSET_3);
}

template <class Window> static inline void SwitchCell(Window *window, const char *textType, const char *cell, const char *onOff)
{
    window->_messenger->selectGroup(TEXTCTL_5);
    window->_messenger->appendString(textType);
    window->_messenger->appendString(cell);
    window->_messenger->appendString(onOff);
    window->_messenger->dispatchSelected(SWITCH_4);
}

/* Create the previous/next page arrow models. The left arrow starts hidden; the right arrow is
 * shown when the list spans more than one page (_maxPage) and hidden otherwise. */
void beNDMWListCtrl::presentPageArrows(igVec3f leftArrowPos, igVec3f rightArrowPos) {
    presentModel(i_stcursorleft, 0, SQ_HIDE, SQ_CLOSE_3, leftArrowPos);
    if (_maxPage > 1) {
        presentModel(i_stcursorright, 0, SQ_SELECT, SQ_CLOSE_3, rightArrowPos);
    } else {
        presentModel(i_stcursorright, 0, SQ_HIDE, SQ_CLOSE_3, rightArrowPos);
    }
}

/* Previous page. */
bool beNDMWListCtrl::prevPage() {
    bool changed;
    bool upDownHeld;
    unsigned stickRepeat;
    unsigned stickTrigger;
    unsigned trigger;
    unsigned repeat;
    unsigned stickHeld;
    bool leftPressed;
    bePadData *pad;
    pad=_padManager->getPadForPlayer(_playerNo);
    trigger=pad->_trigger;repeat=pad->_repeat;stickHeld=pad->_lStk;stickTrigger=pad->_lTrg;stickRepeat=pad->_lRpt;
    leftPressed=true;
    if(!((stickTrigger|stickRepeat)&STICK_LEFT)){
        if(!((trigger|repeat)&BUTTON_LEFT)){
            leftPressed=false;
        }
    }
    upDownHeld=true;if(!(stickHeld&STICK_UP)&&!(stickHeld&STICK_DOWN)){upDownHeld=false;}
    changed=false;
    if(_nowPage>0&&leftPressed&&!upDownHeld){
        _nowPage--;changed=true;
        if(_nowPage==0){
            _messenger->sendNamed(MODELCTRL_3, i_stcursorleft, 0, SQ_MOVEEND);
        }else{
            _messenger->sendNamed(MODELCTRL_3, i_stcursorleft, 0, SQ_MOVENEXT);
        }
        _messenger->sendNamed(MODELCTRL_3, i_stcursorright, 0, SQ_SELECT);
    }
    return changed;
}

/* Next page. */
bool beNDMWListCtrl::nextPage() {
    bool changed;
    bool upDownHeld;
    unsigned stickRepeat;
    unsigned stickTrigger;
    unsigned trigger;
    unsigned stickHeld;
    bool rightPressed;
    unsigned repeat;
    int page;
    bePadData *pad;
    pad=_padManager->getPadForPlayer(_playerNo);
    trigger=pad->_trigger;repeat=pad->_repeat;stickHeld=pad->_lStk;stickTrigger=pad->_lTrg;stickRepeat=pad->_lRpt;
    rightPressed=true;
    if(!((stickTrigger|stickRepeat)&STICK_RIGHT)){
        if(!((trigger|repeat)&BUTTON_RIGHT)){
            rightPressed=false;
        }
    }
    upDownHeld=true;if(!(stickHeld&STICK_UP)&&!(stickHeld&STICK_DOWN)){upDownHeld=false;}
    changed=false;
    page=_nowPage;
    if(page<(_maxPage-1)&&rightPressed&&!upDownHeld){
        _nowPage=(page+1);changed=true;
        if(_nowPage==(_maxPage-1)){
            _messenger->sendNamed(MODELCTRL_3, i_stcursorright, 0, SQ_MOVEEND);
        }else{
            _messenger->sendNamed(MODELCTRL_3, i_stcursorright, 0, SQ_MOVENEXT);
        }
        _messenger->sendNamed(MODELCTRL_3, i_stcursorleft, 0, SQ_SELECT);
    }
    return changed;
}

/* The status screen root: opens the title windows over the hidden field layers, runs the status menu
 * (equipment, folder, skill) and restores the layers when the menu closes. */
void beNDMWStatusCtrl00::update() {
    if (_st0 != 3) {
        switch (_st0) {
        case 0:
            switch (_st1) {
            case 0:
                {
                    igSmartPointer<beNDMWStatusTitle00> title(beNDMWStatusTitle00::_instantiateFromPool(WindowAllocator(this)));
                    title->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(title.p);
                }
                SetStep1(this, _st1 + 1);
                return;
            case 1:
                QueryModelSequence(this, i_stback, SQ_OPEN_5);
                if (_messenger->getBool(0) != 1) {
                    SwitchLayer(this, BG01, DISPOFF_2);
                    SwitchLayer(this, BG02, DISPOFF_2);
                    SwitchLayer(this, BG03, DISPOFF_2);
                    SwitchLayer(this, GM01, DISPOFF_2);
                    SwitchLayer(this, GM03, DISPOFF_2);
                    {
                        igSmartPointer<beNDMWStatusTitle01> title(beNDMWStatusTitle01::_instantiateFromPool(WindowAllocator(this)));
                        title->bindContext(this, _insight, _playerNo, 0);
                        _subWindow->append(title.p);
                    }
                    {
                        igSmartPointer<beNDMWStatusTitle02> title(beNDMWStatusTitle02::_instantiateFromPool(WindowAllocator(this)));
                        title->bindContext(this, _insight, _playerNo, 0);
                        _subWindow->append(title.p);
                    }
                    {
                        igSmartPointer<beNDMWStatusTitle03> title(beNDMWStatusTitle03::_instantiateFromPool(WindowAllocator(this)));
                        title->bindContext(this, _insight, _playerNo, 0);
                        _subWindow->append(title.p);
                    }
                    _statusMenu = 0;
                    SetStep1(this, _st1 + 1);
                    return;
                }
                break;
            case 2:
                QueryModelSequence(this, i_messwn, SQ_STOPEN);
                if (_messenger->getBool(0) != 1) {
                    SetStep0(this, _st0 + 1);
                    return;
                }
                break;
            }
            break;
        case 1:
            switch (_st1) {
            case 0:
                switch (_st2) {
                case 0: {
                    {
                        igSmartPointer<beNDMWStatusSelect00> menu(beNDMWStatusSelect00::_instantiateFromPool(WindowAllocator(this)));
                        menu->bindContext(this, _insight, _playerNo, 0);
                        _subWindow->append(menu.p);
                        menu->_startPoint = _statusMenu;
                        menu->queueText(STWINFONT29_3, g_statusFontNames[0], space, LEFT_3);
                    }
                    _nowProcKazu = CHILD_COUNT(this);
                    SetStep2(this, _st2 + 1);
                }
                case 1:
                    SetStep2(this, _st2 + 1);
                case 2:
                    if (CHILD_COUNT(this) != _nowProcKazu) {
                        if (_retCode != -1) _statusMenu = _retCode;
                        switch (_retCode) {
                        case 0: SetStep1(this, 1); return;
                        case 1: SetStep1(this, 2); return;
                        case 2: SetStep1(this, 3); return;
                        default: SetStep1(this, 4); return;
                        }
                    }
                    break;
                }
                break;
            case 1:
                switch (_st2) {
                case 0: {
                    {
                        igSmartPointer<beNDMWStatusCtrlEquip> equip(beNDMWStatusCtrlEquip::_instantiateFromPool(WindowAllocator(this)));
                        equip->bindContext(this, _insight, _playerNo, 0);
                        _subWindow->append(equip.p);
                    }
                    _nowProcKazu = CHILD_COUNT(this);
                    SetStep2(this, _st2 + 1);
                }
                case 1:
                    if (CHILD_COUNT(this) != _nowProcKazu) {
                        SetStep1(this, 0);
                        return;
                    }
                    break;
                }
                break;
            case 2:
                switch (_st2) {
                case 0: {
                    {
                        igSmartPointer<beNDMWStatusCtrlFolder> folder(beNDMWStatusCtrlFolder::_instantiateFromPool(WindowAllocator(this)));
                        folder->bindContext(this, _insight, _playerNo, 0);
                        _subWindow->append(folder.p);
                    }
                    _nowProcKazu = CHILD_COUNT(this);
                    SetStep2(this, _st2 + 1);
                }
                case 1:
                    if (CHILD_COUNT(this) != _nowProcKazu) {
                        SetStep1(this, 0);
                        return;
                    }
                    break;
                }
                break;
            case 3:
                switch (_st2) {
                case 0: {
                    {
                        igSmartPointer<beNDMWStatusCtrlSkill> skill(beNDMWStatusCtrlSkill::_instantiateFromPool(WindowAllocator(this)));
                        skill->bindContext(this, _insight, _playerNo, 0);
                        _subWindow->append(skill.p);
                    }
                    _nowProcKazu = CHILD_COUNT(this);
                    SetStep2(this, _st2 + 1);
                }
                case 1:
                    if (CHILD_COUNT(this) != _nowProcKazu) {
                        SetStep1(this, 0);
                        return;
                    }
                    break;
                }
                break;
            case 4:
                switch (_st2) {
                case 0: {
                    int count = CHILD_COUNT(this);
                    int i;
                    for (i = 1; i < count; i++) {
                        beNDMWWindow *child = ((beNDMWWindow **)_subWindow->_data)[i];
                        if (child->_st0 < 2) SetStep0(child, 2);
                    }
                    SetStep2(this, _st2 + 1);
                    return;
                }
                case 1:
                    _messenger->sendNamed(MODELCTRL_3, i_messwn, 0, ISRUN_5);
                    if (_messenger->getBool(0) != 1) {
                        SwitchLayer(this, BG01, DISPON_2);
                        SwitchLayer(this, BG02, DISPON_2);
                        SwitchLayer(this, BG03, DISPON_2);
                        SwitchLayer(this, GM01, DISPON_2);
                        SwitchLayer(this, GM03, DISPON_2);
                        SetStep0(this, _st0 + 1);
                        return;
                    }
                    break;
                }
                break;
            }
            break;
        case 2:
            playQueuedModelClose();
            clearQueuedText();
            requestChildrenClose();
            SetStep0(this, _st0 + 1);
            return;
        }
    } else if (pollCloseComplete()) {
        _isRun = 0;
    }
}

/* Equipment menu: power socket, main slot and sub slot panels. Opened from the status menu
 * (_entCode 0) or from a shop (_entCode 1), which picks the title window and the model the menu
 * waits for. */
void beNDMWStatusCtrlEquip::update() {
    switch (_st0) {
    case 0:
        switch (_entCode) {
        case 0:
        default: {
            igSmartPointer<beNDMWStatusTitle04> title(beNDMWStatusTitle04::_instantiateFromPool(WindowAllocator(this)));
            title->bindContext(this, _insight, _playerNo, 30);
            _subWindow->append(title.p);
            break;
        }
        case 1: {
            igSmartPointer<beNDMWStatusTitle02> title(beNDMWStatusTitle02::_instantiateFromPool(WindowAllocator(this)));
            title->bindContext(this, _insight, _playerNo, 0);
            _subWindow->append(title.p);
            break;
        }
        }
        _equipMenu = 0;
        SetStep0(this, _st0 + 1);
        return;
    case 1:
        switch (_st1) {
        case 0:
            switch (_st2) {
            case 0: {
                const char *model;
                const char *sequence;
                switch (_entCode) {
                default:
                    model = i_sttitle;
                    sequence = SQ_OPEN_5;
                    break;
                case 1:
                    model = i_messwn;
                    sequence = SQ_STOPEN;
                    break;
                }
                QueryModelSequence(this, model, sequence);
                if (_messenger->getBool(0) == 1) return;
                {
                    igSmartPointer<beNDMWStatusSelect01> menu(beNDMWStatusSelect01::_instantiateFromPool(WindowAllocator(this)));
                    menu->bindContext(this, _insight, _playerNo, 31);
                    _subWindow->append(menu.p);
                    menu->_startPoint = _equipMenu;
                    menu->queueText(STWINFONT29_3, g_statusFontNames[0], space, LEFT_3);
                }
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
            }
            case 1:
                if (_retCode != -1)
                    runMessageScript(txt_status_lua_2, _retCode + 35);
                SetStep2(this, _st2 + 1);
                _st3 = _retCode;
            case 2:
                if (CHILD_COUNT(this) == _nowProcKazu) {
                    if (_retCode == -1) return;
                    if (_st3 == _retCode) return;
                    SetStep2(this, 1);
                    return;
                }
                if (_retCode != -1) _equipMenu = _retCode;
                switch (_retCode) {
                case 0:
                    SetStep1(this, 1);
                    return;
                case 1:
                    SetStep1(this, 2);
                    return;
                case 2:
                    SetStep1(this, 3);
                    return;
                default:
                    SetStep0(this, _st0 + 1);
                    return;
                }
            }
            break;
        case 1:
        case 2:
        case 3:
            switch (_st2) {
            case 0: {
                {
                    igSmartPointer<beNDMWStatusCtrlBaseEquip> panel(0);
                    switch (_st1) {
                    case 1: {
                        igMemoryPoolView *allocator = WindowAllocator(this);
                        panel = beNDMWStatusPowerSocket::_instantiateRefFromPool(allocator);
                        panel->_kindListMax = 3;
                        break;
                    }
                    case 2: {
                        igMemoryPoolView *allocator = WindowAllocator(this);
                        panel = beNDMWStatusMainSlot::_instantiateRefFromPool(allocator);
                        break;
                    }
                    case 3: {
                        igMemoryPoolView *allocator = WindowAllocator(this);
                        panel = beNDMWStatusSubSlot::_instantiateRefFromPool(allocator);
                        break;
                    }
                    }
                    panel->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(panel.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
            }
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    _retCode = _equipMenu;
                    SetStep1(this, 0);
                    return;
                }
                break;
            }
            break;
        }
        break;
    case 2:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        SetStep0(this, _st0 + 1);
        return;
    case 3:
        if (pollCloseComplete()) _isRun = 0;
        break;
    }
}

void beNDMWStatusCtrlBaseEquip::update() {
    switch (_st0) {
    default: return;
    case 0: {
        _playerList = (beDataObjList *)GetPlayer(this);
        _powerSocket = (beNDMWItemBaseList *)igProperty_GetRecordFolder((::igObject *)_playerList.p, POWERSOCKET_3)->_data;
        _mainSlot = (beNDMWItemBaseList *)igProperty_GetRecordFolder((::igObject *)_playerList.p, MAINSLOT_3)->_data;
        _subSlot = (beNDMWItemBaseList *)igProperty_GetRecordFolder((::igObject *)_playerList.p, SUBSLOT_3)->_data;
        _wpuPocket = (beNDMWItemBaseList *)igProperty_GetRecordFolder((::igObject *)_playerList.p, POWERPOCKET_3)->_data;
        _apuPocket = (beNDMWItemBaseList *)igProperty_GetRecordFolder((::igObject *)_playerList.p, MAINPOCKET_3)->_data;
        _deviceFolder = (beNDMWItemBaseList *)igProperty_GetRecordFolder((::igObject *)_playerList.p, DEVICEFOLDER_3)->_data;
        switch (_st1) { case 0: presentPanel(1); queuePanelText(); break; default: showKindCursor(-1); break; }
        {
            igSmartPointer<beNDMWStatusSelectE1> h(beNDMWStatusSelectE1::_instantiateFromPool(WindowAllocator(this)));
            h->bindContext(this, _insight, _playerNo, 0);
            _subWindow->append(h.p);
            h->_selectMax = _kindListMax;
            h->_offsetPos.set(-83.0f, 148.0f, 0.0f);
            h->_startPoint = _kindListPos;
        }
        _nowProcKazu = CHILD_COUNT(this);
        SetStep0(this, _st0 + 1);
        SetStep1(this, 0);
        return;
    }
    case 1:
        switch (_st1) {
        case 0:
            switch (_st2) {
            case 0:
                refreshSlotList();
                SetStep2(this, _st2 + 1);
            case 1:
                showSlotDescription();
                SetStep2(this, _st2 + 1);
                _st3 = _retCode;
            case 2:
                if (CHILD_COUNT(this) == _nowProcKazu) {
                    if (_retCode != -1 && _st3 != _retCode) { SetStep2(this, 1); return; }
                } else {
                    if (_retCode == -1) { SetStep0(this, _st0 + 1); return; }
                    openSlotList();
                    _kindListPos = _retCode;
                    showKindCursor(_retCode);
                    return;
                }
                break;
            }
            break;
        case 1:
            switch (_st2) {
            case 0:
                openSlotMenu();
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
            case 1:
                if (CHILD_COUNT(this) == _nowProcKazu) {
                    if (_retCode != -1 && _st3 != _retCode) {
                        if (_retCode == 2) { previewSlotDevice(-1); } else { SendSubWindowCommand(this, OFPREVIEW); }
                        _st3 = _retCode;
                        return;
                    }
                } else {
                    int i;
                    SendSubWindowCommand(this, OFPREVIEW);
                    for (i = 0; i < 3; i++) {
                        _messenger->selectGroup(TEXTCTL_5);
                        _messenger->appendString(STWINFONT29_3);
                        _messenger->appendString(g_statusFontNames[i]);
                        _messenger->dispatchSelected(DEFAULTCOLOR_2);
                    }
                    if (_retCode == -1) { SetStep0(this, 0);
                        SetStep1(this, 1); return; }
                    onSlotMenuDecided();
                    return;
                }
                break;
            }
            break;
        case 2:
            switch (_st2) {
            case 0:
                openPocketList();
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
                return;
            case 1:
                showPocketDescription();
                SetStep2(this, _st2 + 1);
                _st3 = _retCode;
            case 2:
                if (CHILD_COUNT(this) == _nowProcKazu) {
                    if (_retCode != -1 && _retCode != _st3) { SetStep2(this, 1); return; }
                } else {
                    if (_retCode != -1) { _pocketPos = _retCode; SetStep2(this, _st2 + 1); return; }
                    _pocketPos = 0;
                    SetStep0(this, 0);
                    SetStep1(this, 1);
                    return;
                }
                break;
            case 3:
                openPocketMenu();
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
                return;
            case 4:
                runMessageScript(txt_status_lua_2, 0x7F);
                SetStep2(this, _st2 + 1);
                _st3 = 0x3E7;
                return;
            case 5:
                if (CHILD_COUNT(this) == _nowProcKazu) {
                    if (_retCode != -1 && _st3 != _retCode) {
                        if (_retCode == 1) { previewPocketDevice(-1); } else { SendSubWindowCommand(this, OFPREVIEW); }
                        _st3 = _retCode;
                        return;
                    }
                } else {
                    SendSubWindowCommand(this, OFPREVIEW);
                    _messenger->selectGroup(TEXTCTL_5);
                    _messenger->appendString(STWINFONT29_3);
                    _messenger->appendString(font001_2);
                    _messenger->dispatchSelected(DEFAULTCOLOR_2);
                    switch (_retCode) {
                    case 0:
                        SetStep2(this, _st2 + 1);
                        presentPanel(0);
                        showKindCursor(-1);
                        return;
                    case 1:
                        _retCode = -1;
                        equipPocket();
                        _retCode = _pocketPos;
                        refreshSlotList();
                        RecalcPlayer(this);
                        SendSubWindowCommand(this, UPDATE);
                    default:
                        SetStep1(this, 2);
                        return;
                    }
                }
                break;
            case 6:
                openPocketFolder();
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
                _st3 = 0x3E7;
            case 7:
                if (CHILD_COUNT(this) == _nowProcKazu) { previewPocketDevice(0); return; }
                SendSubWindowCommand(this, OFPREVIEW);
                if (_retCode != -1) { equipPocket(); RecalcPlayer(this);
                    SendSubWindowCommand(this, UPDATE); }
                presentPanel(1);
                queuePanelText();
                SetStep2(this, _st2 + 1);
                return;
            case 8:
                refreshSlotList();
                showKindCursor(_kindListPos);
                SetStep1(this, 2);
                return;
            }
            break;
        case 3:
            switch (_st2) {
            case 0: {
                int i;
                igSmartPointer<beNDMWStatusSelectE1> hw(beNDMWStatusSelectE1::_instantiateFromPool(WindowAllocator(this)));
                hw->bindContext(this, _insight, _playerNo, 0);
                _subWindow->append(hw.p);
                hw->_selectMax = _kindListMax;
                hw->_offsetPos.set(-83.0f, 148.0f, 0.0f);
                hw->_startPoint = _kindListPos;
                igSmartPointer<igBoolList> hl(igBoolList::_instantiateFromPool(WindowAllocator(this)));
                for (i = 0; i < _kindListMax; i++) {
                    if (i == _kindListPos) {
                        BoolList_Append(hl, false);
                    } else {
                        BoolList_Append(hl, true);
                    }
                }
                if (_kindListPos == 0) {
                    if (_powerSocket->get(1) == 0) { hl->set(1, false); }
                    if (_powerSocket->get(2) == 0) { hl->set(2, false); }
                } else if (_powerSocket->get(_kindListPos) == 0) {
                    hl->set(0, false);
                }
                hw->setDecideList(hl);
            }
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
                return;
            case 1:
                refreshSlotList();
                SetStep2(this, _st2 + 1);
                _st3 = _retCode;
            case 2:
                if (CHILD_COUNT(this) == _nowProcKazu) {
                    if (_retCode != -1 && _st3 != _retCode) {
                        previewSocketSwap();
                        SetStep2(this, 1);
                        return;
                    }
                } else {
                    _messenger->selectGroup(TEXTCTL_5);
                    _messenger->appendString(STWINFONT29_3);
                    _messenger->appendString(g_statusFontNames[0]);
                    _messenger->appendString(DISPOFF_2);
                    _messenger->dispatchSelected(SWITCH_4);
                    SendSubWindowCommand(this, OFPREVIEW);
                    switch (_retCode) { case 0: case 1: case 2: {
                            beNDMWItemBase *kindItem = _powerSocket->get(_kindListPos);
                            beNDMWItemBase *retItem = _powerSocket->get(_retCode);
                            _powerSocket->set(_kindListPos, retItem);
                            _powerSocket->set(_retCode, kindItem);
                            if (_retCode == 0 || _kindListPos == 0) { clearPocket(); }
                            RecalcPlayer(this);
                            SendSubWindowCommand(this, UPDATE);
                            if ((_retCode == 0 || _kindListPos == 0) && _mother->_entCode == 0) {
                                SendPowerSocketName(this);
                            }
                            refreshPocket();
                        } break; default: break; }
                    SendSubWindowCommand(this, UPDATE);
                    SetStep0(this, 0);
                    SetStep1(this, 1);
                    return;
                }
                break;
            }
            break;
        case 4:
            switch (_st2) {
            case 0:
                presentPanel(0);
                showKindCursor(-1);
                openDeviceFolder();
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
                _st3 = 0x3E7;
            case 1: {
                beNDMWStatusCtrlD0 *w = findChild<beNDMWStatusCtrlD0>(*this);
                if (_retCode == -1) {
                    SendSubWindowCommand(this, OFPREVIEW);
                    SetStep0(w, 2);
                    SetStep2(this, 10);
                    return;
                }
                if (w->_st0 == 1 && w->_st1 == 2) {
                    SendSubWindowCommand(this, OFPREVIEW);
                    if (canEquip(_retCode) != 0) {
                        SetStep2(this, 9);
                        SetStep0(w, 2);
                        return;
                    }
                    SetStep2(this, 12);
                    return;
                }
                previewSlotDevice(0);
                return;
            }
            case 9:
                equipSelected();
                RecalcPlayer(this);
                SendSubWindowCommand(this, UPDATE);
                SetStep2(this, _st2 + 1);
                return;
            case 10:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    presentPanel(1);
                    queuePanelText();
                    SetStep2(this, _st2 + 1);
                    return;
                }
                break;
            case 11:
                refreshSlotList();
                SetStep0(this, 0);
                SetStep1(this, 1);
                return;
            case 12: {
                igSmartPointer<beNDMWShopSelect00> h(beNDMWShopSelect00::_instantiateFromPool(WindowAllocator(this)));
                h->bindContext(this, _insight, _playerNo, 0);
                _subWindow->append(h.p);
                runMessageScript(txt_status_lua_2, 0x82);
            }
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
                _st3 = _retCode;
            case 13:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    beNDMWStatusCtrlD0 *w;
                    SwitchCell(this, STWINFONT29_3, font000_2, DISPOFF_2);
                    w = findChild<beNDMWStatusCtrlD0>(*this);
                    if (w != 0) {
                        _retCode = _st3;
                        _nowProcKazu = CHILD_COUNT(this);
                        SetStep2(w, 1);
                        SetStep2(this, 1);
                        return;
                    }
                }
                break;
            }
            break;
        }
        break;
    case 2:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        SetStep0(this, _st0 + 1);
        return;
    case 3:
        if (pollCloseComplete()) { _isRun = 0; }
        break;
    }
}

/* Swaps the power-socket items at the kind-list and return positions, publishes, then swaps them back and
 * publishes again. A swap with itself, or one that would leave slot 0 empty, only refreshes. */
void beNDMWStatusCtrlBaseEquip::previewSocketSwap() {
    igSmartPointer<beNDMWItemBase> kindItem(_powerSocket->get(_kindListPos), kRetainReference);
    igSmartPointer<beNDMWItemBase> retItem(_powerSocket->get(_retCode), kRetainReference);
    if (_kindListPos == _retCode || ((_kindListPos == 0 || _retCode == 0) && (kindItem == 0 || retItem == 0))) {
        SendSubWindowCommand(this, OFPREVIEW);
    } else {
        SET_ITEM(_kindListPos, retItem)
        SET_ITEM(_retCode, kindItem)
        RecalcPlayer(this);
        SendSubWindowCommand(this, ONPREVIEW);
        SET_ITEM(_kindListPos, kindItem)
        SET_ITEM(_retCode, retItem)
        RecalcPlayer(this);
    }
}

/* Moves the kind-list cursor (the i_stcursor04 model) to kind `kind`, generating the model at the
 * list position the first time; -1 closes it. */
void beNDMWStatusCtrlBaseEquip::showKindCursor(int kind) {
    if (kind > -1) {
        const char *sequences[12] = {
            SQ_OPEN00, SQ_OPEN01, SQ_OPEN02, SQ_OPEN03, SQ_OPEN04, SQ_OPEN05,
            SQ_OPEN06, SQ_OPEN07, SQ_OPEN08, SQ_OPEN09, SQ_OPEN10, SQ_OPEN11,
        };
        _messenger->sendNamed(MODELCTRL_3, i_stcursor04, 0, ISRUN_5);
        if (_messenger->getBool(0)) {
            _messenger->sendNamed(MODELCTRL_3, i_stcursor04, 0, sequences[kind]);
            return;
        }
        _messenger->selectReceivers(MODELCTRL_3, i_stcursor04, 0);
        _messenger->appendString(sequences[kind]);
        _messenger->appendVec3(igVec3f(-83.0f, 148.0f, 0));
        _messenger->dispatchSelected(GENERATE_7);
        return;
    }
    _messenger->sendNamed(MODELCTRL_3, i_stcursor04, 0, ISRUN_5);
    if (_messenger->getBool(0)) {
        _messenger->sendNamed(MODELCTRL_3, i_stcursor04, 0, SQ_CLOSE_3);
    }
}

/* Queues the panel's text cells: the description line, the kind-list rows and the pocket rows. */
void beNDMWStatusCtrlBaseEquip::queuePanelText() {
    queueText(STWINFONT29_3, font100_2, space, LEFT_3);
    queueText(STWINFONT10, g_statusFontNames[0], space, LEFT_3);
    queueText(STWINFONT10, g_statusFontNames[1], space, LEFT_3);
    queueText(STWINFONT11, font000_2, space, LEFT_3);
    queueText(STWINFONT11, font001_2, space, LEFT_3);
    queueText(STWINFONT11, font002_2, space, LEFT_3);
    queueText(STWINFONT11, font100_2, space, LEFT_3);
    queueText(STWINFONT11, font101, space, LEFT_3);
    queueText(STWINFONT11, font102, space, LEFT_3);
    queueText(STWINFONT11, font103, space, LEFT_3);
    queueText(STWINFONT11, font104, space, LEFT_3);
    queueText(STWINFONT29_3, font100_2, space, LEFT_3);
}

void beNDMWStatusCtrlBaseEquip::assignEquipment(beNDMWItemBaseList *slotList, int slot, int equipIdx) {
    beNDMWItemBase *oldItem = 0;
    beNDMWItemBase *newItem = 0;
    if (slot < slotList->_count) oldItem = slotList->get(slot);
    if (equipIdx >= 0 && equipIdx < _deviceFolder->_count) newItem = _deviceFolder->get(equipIdx);
    if (oldItem == newItem) {
        slotList->set(slot, 0);
        if (oldItem != 0) oldItem->_isEquip = 0;
    } else {
        if (oldItem != 0) {
            oldItem->_isEquip = 0;
            slotList->set(slot, 0);
        }
        if (newItem != 0) {
            for (int i = 0; i < slotList->_count; i++) {
                beNDMWItemBase *item = slotList->get(i);
                if (item != 0 && item == newItem) {
                    item->_isEquip = 0;
                    slotList->set(i, 0);
                }
            }
            if ((newItem->_kindNo == 3) == 1) {
                igSmartPointer<igStringRefList> names(igStringRefList::_instantiateFromPool(WindowAllocator(this)));
                names->append(TSUYOSA_2);
                names->append(KASHIKOSA_2);
                names->append(SEISHIN_2);
                names->append(SUBAYASA_2);
                names->append(RES_FIRE_2);
                names->append(RES_ICE_2);
                names->append(RES_THUNDER_2);
                names->append(RES_DARK_2);
                names->append(CHIMEIRITSU_2);
                names->append(HPDRAIN_2);
                names->append(MPDRAIN_2);
                names->append(CHOHATURITSU_2);
                ::beNDMWStatus *status = (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
                igSmartPointer<igIntList> unused = igIntList::_instantiateFromPool(WindowAllocator(this));
                int kind = -1;
                for (int i = 0; i < names->_count; i++) {
                    bool found = beNDMWItemBase_GetRecordInt((::beNDMWItemBase *)newItem, status, names->get(i)) > 0;
                    if (found) {
                        kind = i;
                        break;
                    }
                }
                for (int i = 0; i < slotList->_count; i++) {
                    beNDMWItemBase *item = slotList->get(i);
                    if (item != 0) {
                        bool found = beNDMWItemBase_GetRecordInt((::beNDMWItemBase *)item, status, names->get(kind)) > 0;
                        if (found) {
                            item->_isEquip = 0;
                            slotList->set(i, 0);
                        }
                    }
                }
            }
            newItem->_isEquip = 1;
        }
        slotList->set(slot, newItem);
    }
}

/* Previews the stats of a device row of the device folder: equips it into `slotList` (slot `slot`)
 * for the stat preview, then puts the slot list back as it was. Index -1 previews the slot empty. */
void beNDMWStatusCtrlBaseEquip::previewEquipment(beNDMWItemBaseList *slotList, int slot, int index) {
    if (index == -1) {
        igSmartPointer<beNDMWItemBase> held(slotList->get(slot), kRetainReference);
        slotList->set(slot, 0);
        RecalcPlayer(this);
        SendSubWindowCommand(this, ONPREVIEW);
        slotList->set(slot, held);
        RecalcPlayer(this);
    } else if (_retCode != -1) {
        beNDMWStatusCtrlD0 *folder = 0;
        for (int i = 0; i < subWindows(*this)->_count; i++) {
            folder = beNDMWStatusCtrlD0::dynamicCast(subWindows(*this)->get(i));
            if (folder != 0) break;
        }
        if (folder->_st0 == 1 && folder->_st1 == 1) {
            int row = folder->getSelectedIndex();
            if (row != -1 && (row != _st3 || _st3 == 999)) {
                _insight->getManagerByType(beNDMWStatus::getClassMeta());
                beNDMWItemBase *device = _deviceFolder->get(row);
                igSmartPointer<beNDMWItemBaseList> before(beNDMWItemBaseList::_instantiateFromPool(WindowAllocator(this)));
                for (int i = 0; i < slotList->_count; i++) {
                    before->append(slotList->get(i));
                }
                bool equippable = false;
                if (folder->_decideList->get((unsigned int)folder->_retCode)) {
                    if (device->_kindNo == 3) {
                        equippable = true;
                    } else if (canEquip(row) != 0) {
                        equippable = true;
                    }
                }
                if (equippable) {
                    assignEquipment(slotList, slot, row);
                    RecalcPlayer(this);
                    SendSubWindowCommand(this, ONPREVIEW);
                    for (int i = 0; i < slotList->_count; i++) {
                        if (slotList->get(i) != 0) slotList->get(i)->_isEquip = 0;
                        slotList->set(i, 0);
                    }
                    for (int i = 0; i < before->_count; i++) {
                        beNDMWItemBase *item = before->get(i);
                        if (item != 0) item->_isEquip = 1;
                        slotList->set(i, item);
                    }
                    RecalcPlayer(this);
                } else {
                    SendSubWindowCommand(this, OFPREVIEW);
                }
                _st3 = row;
            }
        }
    }
}

/* The pocket under a panel's slots, and the slots themselves. */
static inline beNDMWItemBaseList *pocketOf(const beNDMWStatusPowerSocket &slot) { return slot._wpuPocket; }
static inline beNDMWItemBaseList *pocketOf(const beNDMWStatusMainSlot &slot) { return slot._apuPocket; }
static inline beNDMWItemBaseList *slotsOf(const beNDMWStatusPowerSocket &slot) { return slot._powerSocket; }
static inline beNDMWItemBaseList *slotsOf(const beNDMWStatusMainSlot &slot) { return slot._mainSlot; }
static inline beNDMWItemBaseList *slotsOf(const beNDMWStatusSubSlot &slot) { return slot._subSlot; }

/* The pocket lines the chip in the first slot opens, or -1 without a chip. */
static inline int PocketLines(const igSmartPointer<beNDMWItemBaseList> &items)
{
    beNDMWItemBaseList *slots = items;
    int lines = -1;
    if (slots->_count > 0) {
        ::beNDMWItemRevisionPocketBase *chip = (::beNDMWItemRevisionPocketBase *)slots->get(0);
        if (chip != 0 && chip->_pocket > -1) lines = chip->_pocket;
    }
    return lines;
}

void beNDMWStatusPowerSocket::presentPanel(int open) {
    if (open) {
        presentModelAtOrigin(i_stsoubi, 0, SQ_POWEROPEN, SQ_CLOSE_3);
        int lines = PocketLines(_powerSocket);
        igStringRef sequence;
        switch (lines) {
        case 0:
        default: sequence = SQ_0LINEOPEN; break;
        case 1: sequence = SQ_1LINEOPEN; break;
        case 2: sequence = SQ_2LINEOPEN; break;
        case 3: sequence = SQ_3LINEOPEN; break;
        case 4: sequence = SQ_4LINEOPEN_2; break;
        case 5: sequence = SQ_5LINEOPEN; break;
        }
        presentModelAtOrigin(i_stpocket, 0, sequence.p, SQ_CLOSE_3);
    } else {
        playQueuedModelClose();
        _modelCloseInfoNameList->removeAll();
        _modelCloseRamNoList->removeAll();
        _modelCloseSeqNameList->removeAll();
        clearQueuedText();
    }
}

void beNDMWStatusPowerSocket::refreshSlotList() {
    igVec3f color;
    ::beNDMWStatus *status = (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
    runMessageScript(txt_status_lua_2, 0x88);
    runMessageScript(txt_status_lua_2, 0x26);
    for (int i = 0; i < slotsOf(*this)->_count; i++) {
        beNDMWItemBase *item = ((beNDMWItemBase **)slotsOf(*this)->_data)[i];
        const char *onOff;
        if (item == 0) {
            onOff = DISPOFF_2;
        } else {
            onOff = DISPON_2;
            const char *name = beNDMWItemBase_GetRecordString((::beNDMWItemBase *)item, status, NAME_3);
            _messenger->selectGroup(TEXTCTL_5);
            _messenger->appendString(STWINFONT11);
            _messenger->appendString(g_statusFontNames[i]);
            _messenger->appendString(name);
            _messenger->dispatchSelected(TEXTSET_3);
            beNDMWItemBase_GetRevisionColor(&color, (::beNDMWItemBase *)item);
            _messenger->selectGroup(TEXTCTL_5);
            _messenger->appendString(STWINFONT11);
            _messenger->appendString(g_statusFontNames[i]);
            _messenger->appendVec3(igVec3f(color));
            _messenger->dispatchSelected(COLOR);
        }
        _messenger->selectGroup(TEXTCTL_5);
        _messenger->appendString(STWINFONT11);
        _messenger->appendString(g_statusFontNames[i]);
        _messenger->appendString(onOff);
        _messenger->dispatchSelected(SWITCH_4);
    }
    refreshPocket();
    if (_st1 == 3) showSlotDescription();
}

void beNDMWStatusPowerSocket::showSlotDescription() {
    beNDMWItemBase *item = 0;
    if (_retCode != -1) item = _powerSocket->get(_retCode);
    const char *onOff;
    if (item != 0) {
        const char *description = beNDMWItemBase_GetRecordString((::beNDMWItemBase *)item, (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()), TXT_2);
        char digit[2];
        digit[1] = 0;
        digit[0] = ((::beNDMWItemRevisionPocketBase *)item)->_pocket + '0';
        const char *text;
        {
            igSmartPointer<Gap::Core::igStringObj> line((Gap::Core::igStringObj *)((beSystem *)_insight->getManagerByType(beSystem::getClassMeta()))->_globalStrObj, kRetainReference);
            line->set(description);
            line->append(digit);
            text = line->getBuffer();
        }
        SetCellText(this, STWINFONT29_3, font000_2, text);
        onOff = DISPON_2;
    } else {
        onOff = DISPOFF_2;
    }
    SwitchCell(this, STWINFONT29_3, font000_2, onOff);
}

void beNDMWStatusPowerSocket::openSlotList() {
    switch (_retCode) {
    case 0:
        SetStep1(this, 1);
        break;
    case 1:
    case 2:
        SetStep1(this, 1);
        _st3 = 1;
        break;
    }
}

void beNDMWStatusPowerSocket::refreshPocket() {
    int lines = PocketLines(_powerSocket);
    {
        igStringRef sequence;
        switch (lines) {
        case 0:
        default: sequence = SQ_0LINEOPEN; break;
        case 1: sequence = SQ_1LINEOPEN; break;
        case 2: sequence = SQ_2LINEOPEN; break;
        case 3: sequence = SQ_3LINEOPEN; break;
        case 4: sequence = SQ_4LINEOPEN_2; break;
        case 5: sequence = SQ_5LINEOPEN; break;
        }
        _messenger->sendNamed(MODELCTRL_3, i_stpocket, 0, sequence.p);
    }
    for (int i = 0; i < pocketOf(*this)->_count; i++) {
        const char *cell;
        switch (i) {
        default: cell = font100_2; break;
        case 1: cell = font101; break;
        case 2: cell = font102; break;
        case 3: cell = font103; break;
        case 4: cell = font104; break;
        }
        beNDMWItemBase *item = pocketOf(*this)->get(i);
        const char *onOff;
        if (item == 0) {
            onOff = DISPOFF_2;
        } else {
            onOff = DISPON_2;
            SetCellText(this, STWINFONT11, cell, beNDMWItemBase_GetRecordString((::beNDMWItemBase *)item, (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()), NAME_3));
        }
        SwitchCell(this, STWINFONT11, cell, onOff);
    }
}

void beNDMWStatusPowerSocket::openSlotMenu() {
    igSmartPointer<beNDMWStatusSelectE0> menuWin(beNDMWStatusSelectE0::_instantiateFromPool(WindowAllocator(this)));
    menuWin->bindContext(this, _insight, _playerNo, 0);
    _subWindow->append(menuWin.p);
    switch (_mother->_entCode) {
    case 0:
        menuWin->_entCode = 124;
        menuWin->_selectMax = 2;
        break;
    case 1:
        menuWin->_entCode = 46;
        menuWin->_selectMax = 3;
        break;
    }
    igSmartPointer<igBoolList> decided(igBoolList::_instantiateFromPool(WindowAllocator(this)));
    BoolList_Append(decided, true);
    beNDMWItemBaseList *slots = _powerSocket;
    bool hasPocket = false;
    bool removable = false;
    if (slots->_count > 0) {
        if (_st3 == 0) {
            ::beNDMWItemRevisionPocketBase *chip = (::beNDMWItemRevisionPocketBase *)slots->get(0);
            if (chip != 0 && chip->_pocket > 0) hasPocket = true;
        }
        if (slots->get(_kindListPos) != 0 && _kindListPos != 0) removable = true;
    }
    BoolList_Append(decided, hasPocket);
    if (_mother->_entCode == 1) BoolList_Append(decided, removable);
    menuWin->setDecideList(decided);
    for (int i = 0; i < decided->_count; i++) {
        const char *color = decided->get(i) ? DEFAULTCOLOR_2 : CANCELCOLOR_2;
        _messenger->selectGroup(TEXTCTL_5);
        _messenger->appendString(STWINFONT29_3);
        _messenger->appendString(g_statusFontNames[i]);
        _messenger->dispatchSelected(color);
    }
}

void beNDMWStatusPowerSocket::onSlotMenuDecided() {
    switch (_retCode) {
    case 0:
        switch (_mother->_entCode) {
        case 0: SetStep1(this, 3); break;
        default: SetStep1(this, 4); break;
        }
        break;
    case 1:
        SetStep1(this, 2);
        break;
    case 2:
        _retCode = -1;
        equipSelected();
        _retCode = _kindListPos;
        refreshSlotList();
        RecalcPlayer(this);
        SendSubWindowCommand(this, UPDATE);
        SetStep0(this, 0);
        SetStep1(this, 1);
        break;
    }
}

void beNDMWStatusPowerSocket::openDeviceFolder() {
    igSmartPointer<beNDMWStatusCtrlD0> folderWin(beNDMWStatusCtrlD0::_instantiateFromPool(WindowAllocator(this)));
    folderWin->bindContext(this, _insight, _playerNo, 0);
    _subWindow->append(folderWin.p);
    folderWin->_textCloseTypeList->append(STWINFONT29_3);
    folderWin->_textCloseNameList->append(font100_2);
    folderWin->runMessageScript(txt_status_lua_2, 0x8B);
    folderWin->_kindList->append(0);
    folderWin->_isEquipDisable = 1;
    folderWin->_isUnknownDisable = 1;
    folderWin->_isAutoClose = 0;
}

int beNDMWStatusPowerSocket::canEquip(int index) {
    int skill;
    ::beNDMWStatus *status;
    int usable;
    igIntList *skills;
    int item;
    int needed;
    int digimonNo;
    item = (int)_deviceFolder->get(index);
    status = (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
    digimonNo = igProperty_GetRecord((::igObject *)_playerList.p, DIGIMONNO_3)->_data;
    usable = (1 << digimonNo) & beNDMWItemBase_GetRecordInt((::beNDMWItemBase *)item, status, SOUBI_2);
    skills = (igIntList *)igProperty_GetRecordIntList((::igObject *)_playerList.p, SKILL_2)->_data;
    skill = beNDMWItemBase_GetRecordInt((::beNDMWItemBase *)item, status, SKILL_2);
    needed = beNDMWItemBase_GetRecordInt((::beNDMWItemBase *)item, status, SKILLPOINT_2);
    if (usable != 0 && skills->get(skill) >= needed) return 1;
    return 0;
}

void beNDMWStatusPowerSocket::equipSelected() {
    assignEquipment(_powerSocket, _kindListPos, _retCode);
    if (_kindListPos == 0) clearPocket();
    _mother->_mother->_retCode = 100;
}

/* Runs the shared helper beNDMWStatus_PreviewEquipment (the DEVICE row selection step; -1 is its "no row" case)
 * over the power socket's WPU pocket list at the current pocket position, passing the first
 * argument through as the row index. The MainSlot sibling does the same with its APU pocket. The
 * other two arguments are unused. */
void beNDMWStatusPowerSocket::previewPocketDevice(int index) {
    previewEquipment(_wpuPocket, _pocketPos, index);
}

void beNDMWStatusPowerSocket::previewSlotDevice(int index) {
    if (index != -1) {
        previewEquipment(_powerSocket, 0, index);
    }
}

void beNDMWStatusPowerSocket::openPocketList() {
    igSmartPointer<beNDMWStatusSelectE1> pocketWin(beNDMWStatusSelectE1::_instantiateFromPool(WindowAllocator(this)));
    pocketWin->bindContext(this, _insight, _playerNo, 0);
    _subWindow->append(pocketWin.p);
    pocketWin->_textCloseTypeList->append(STWINFONT29_3);
    pocketWin->_textCloseNameList->append(font100_2);
    pocketWin->runMessageScript(txt_status_lua_2, 0x8A);
    int pocketCount = 1;
    beNDMWItemBaseList *slots = _powerSocket;
    if (slots->_count > 0) {
        ::beNDMWItemRevisionPocketBase *chip = (::beNDMWItemRevisionPocketBase *)slots->get(_kindListPos);
        if (chip != 0) pocketCount = chip->_pocket;
    }
    pocketWin->_selectMax = pocketCount;
    pocketWin->_offsetPos.set(-83.0f, 55.0f, 0.0f);
    pocketWin->_startPoint = _pocketPos;
}

void beNDMWStatusPowerSocket::showPocketDescription() {
    beNDMWItemBase *item = 0;
    if (_retCode != -1) item = _wpuPocket->get(_retCode);
    const char *onOff;
    if (item != 0) {
        SetCellText(this, STWINFONT29_3, font000_2, beNDMWItemBase_GetRecordString((::beNDMWItemBase *)item, (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()), TXT_2));
        onOff = DISPON_2;
    } else {
        onOff = DISPOFF_2;
    }
    SwitchCell(this, STWINFONT29_3, font000_2, onOff);
}

static inline void append(const igSmartPointer<igBoolList> &list, const unsigned char &value) {
    igBoolList *l = list.p;
    int n = l->_count;
    if (n < l->_capacity) {
        l->_count = n + 1;
    } else {
        ((Gap::Core::igDataList *)l)->resizeAndSetCount(n + 1, 1);
    }
    ((unsigned char *)l->_data)[n] = value;
}

void beNDMWStatusPowerSocket::openPocketMenu() {
    igSmartPointer<beNDMWStatusSelectE0> menuWin(beNDMWStatusSelectE0::_instantiateFromPool(WindowAllocator(this)));
    menuWin->bindContext(this, _insight, _playerNo, 0);
    _subWindow->append(menuWin.p);
    menuWin->_selectMax = 2;
    menuWin->queueText(STWINFONT29_3, font000_2, space, LEFT_3);
    menuWin->queueText(STWINFONT29_3, font001_2, space, LEFT_3);

    igSmartPointer<igBoolList> decided(igBoolList::_instantiateFromPool(WindowAllocator(this)));
    menuWin->setDecideList(decided);
    BoolList_Append(decided, true);
    if (_wpuPocket->get(_pocketPos) != 0) {
        BoolList_Append(decided, true);
    } else {
        BoolList_Append(decided, false);
        _messenger->selectGroup(TEXTCTL_5);
        _messenger->appendString(STWINFONT29_3);
        _messenger->appendString(font001_2);
        _messenger->dispatchSelected(CANCELCOLOR_2);
    }
}

void beNDMWStatusPowerSocket::openPocketFolder() {
    igSmartPointer<beNDMWStatusCtrlD0> folderWin(beNDMWStatusCtrlD0::_instantiateFromPool(WindowAllocator(this)));
    folderWin->bindContext(this, _insight, _playerNo, 0);
    _subWindow->append(folderWin.p);
    folderWin->_kindList->append(3);
    folderWin->_isAbType = 0;
    folderWin->_isEquipDisable = 1;
    folderWin->_isUnknownDisable = 1;
}

/* Equipment assignment for the power socket's WPU pocket list: the shared helper
 * beNDMWStatus_AssignEquipment gets the pocket list, the pocket position and the device-folder
 * index chosen in _retCode. The MainSlot sibling does the same with its APU pocket. The three
 * arguments are unused. */
void beNDMWStatusPowerSocket::equipPocket() {
    assignEquipment(_wpuPocket, _pocketPos, _retCode);
}

void beNDMWStatusPowerSocket::clearPocket() {
    for (int i = 0; i < pocketOf(*this)->_count; i++) {
        beNDMWItemBase *item = pocketOf(*this)->get(i);
        if (item != 0) item->_isEquip = 0;
    }
    _wpuPocket->setAll(0);
}

void beNDMWStatusMainSlot::presentPanel(int open) {
    if (open) {
        presentModelAtOrigin(i_stsoubi, 0, SQ_MAINOPEN, SQ_CLOSE_3);
        int lines = PocketLines(_mainSlot);
        igStringRef sequence;
        switch (lines) {
        case 0:
        default: sequence = SQ_0LINEOPEN; break;
        case 1: sequence = SQ_1LINEOPEN; break;
        case 2: sequence = SQ_2LINEOPEN; break;
        case 3: sequence = SQ_3LINEOPEN; break;
        case 4: sequence = SQ_4LINEOPEN_2; break;
        case 5: sequence = SQ_5LINEOPEN; break;
        }
        presentModelAtOrigin(i_stpocket, 0, sequence.p, SQ_CLOSE_3);
    } else {
        playQueuedModelClose();
        _modelCloseInfoNameList->removeAll();
        _modelCloseRamNoList->removeAll();
        _modelCloseSeqNameList->removeAll();
        clearQueuedText();
    }
}

void beNDMWStatusMainSlot::refreshSlotList() {
    igVec3f color;
    runMessageScript(txt_status_lua_2, 0x89);
    runMessageScript(txt_status_lua_2, 0x28);
    for (int i = 0; i < slotsOf(*this)->_count; i++) {
        beNDMWItemBase *item = ((beNDMWItemBase **)slotsOf(*this)->_data)[i];
        const char *onOff;
        if (item == 0) {
            onOff = DISPOFF_2;
        } else {
            onOff = DISPON_2;
            const char *name = beNDMWItemBase_GetRecordString((::beNDMWItemBase *)item, (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()), NAME_3);
            _messenger->selectGroup(TEXTCTL_5);
            _messenger->appendString(STWINFONT11);
            _messenger->appendString(g_statusFontNames[i]);
            _messenger->appendString(name);
            _messenger->dispatchSelected(TEXTSET_3);
            beNDMWItemBase_GetRevisionColor(&color, (::beNDMWItemBase *)item);
            _messenger->selectGroup(TEXTCTL_5);
            _messenger->appendString(STWINFONT11);
            _messenger->appendString(g_statusFontNames[i]);
            _messenger->appendVec3(igVec3f(color));
            _messenger->dispatchSelected(COLOR);
        }
        _messenger->selectGroup(TEXTCTL_5);
        _messenger->appendString(STWINFONT11);
        _messenger->appendString(g_statusFontNames[i]);
        _messenger->appendString(onOff);
        _messenger->dispatchSelected(SWITCH_4);
    }
    refreshPocket();
}

void beNDMWStatusMainSlot::showSlotDescription() {
    ::beNDMWItemRevisionPocketBase *item = 0;
    const char *recordString;
    char buf[2];
    char *str;
    const char *var;
    if (_retCode != -1) {
        item = ((::beNDMWItemRevisionPocketBase **)_mainSlot->_data)[_retCode];
    }
    if (item != 0) {
        recordString = (const char *)beNDMWItemBase_GetRecordString((::beNDMWItemBase *)item, (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()), TXT_2);
        buf[1] = 0;
        buf[0] = item->_pocket + 0x30;
        {
            igSmartPointer<Gap::Core::igStringObj> description((Gap::Core::igStringObj *)(((beSystem *)_insight->getManagerByType(beSystem::getClassMeta()))->_globalStrObj), kRetainReference);
            description->set(recordString);
            description->append(buf);
            str = (char *)description->getBuffer();
        }
        SetCellText(this, STWINFONT29_3, font000_2, str);
        var = DISPON_2;
    } else {
        var = DISPOFF_2;
    }
    SwitchCell(this, STWINFONT29_3, font000_2, var);
}

/* Enter state 1; the later state levels restart at 0 */
void beNDMWStatusMainSlot::openSlotList() {
    SetStep1(this, 1);
}

void beNDMWStatusMainSlot::refreshPocket() {
    int lines = PocketLines(_mainSlot);
    {
        igStringRef sequence;
        switch (lines) {
        case 0:
        default: sequence = SQ_0LINEOPEN; break;
        case 1: sequence = SQ_1LINEOPEN; break;
        case 2: sequence = SQ_2LINEOPEN; break;
        case 3: sequence = SQ_3LINEOPEN; break;
        case 4: sequence = SQ_4LINEOPEN_2; break;
        case 5: sequence = SQ_5LINEOPEN; break;
        }
        _messenger->sendNamed(MODELCTRL_3, i_stpocket, 0, sequence.p);
    }
    for (int i = 0; i < pocketOf(*this)->_count; i++) {
        const char *cell;
        switch (i) {
        default: cell = font100_2; break;
        case 1: cell = font101; break;
        case 2: cell = font102; break;
        case 3: cell = font103; break;
        case 4: cell = font104; break;
        }
        beNDMWItemBase *item = pocketOf(*this)->get(i);
        const char *onOff;
        if (item == 0) {
            onOff = DISPOFF_2;
        } else {
            onOff = DISPON_2;
            SetCellText(this, STWINFONT11, cell, beNDMWItemBase_GetRecordString((::beNDMWItemBase *)item, (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()), NAME_3));
        }
        SwitchCell(this, STWINFONT11, cell, onOff);
    }
}

void beNDMWStatusMainSlot::openSlotMenu() {
    igSmartPointer<beNDMWStatusSelectE0> menuWin(beNDMWStatusSelectE0::_instantiateFromPool(WindowAllocator(this)));
    menuWin->bindContext(this, _insight, _playerNo, 0);
    _subWindow->append(menuWin.p);
    menuWin->_selectMax = 3;
    menuWin->_entCode = 0x78;
    igSmartPointer<igBoolList> decided(igBoolList::_instantiateFromPool(WindowAllocator(this)));
    BoolList_Append(decided, true);
    beNDMWItemBaseList *slots = _mainSlot;
    bool hasPocket = false;
    bool removable = false;
    if (slots->_count > 0) {
        if (_st3 == 0) {
            ::beNDMWItemRevisionPocketBase *chip = (::beNDMWItemRevisionPocketBase *)slots->get(0);
            if (chip != 0 && chip->_pocket > 0) hasPocket = true;
        }
        if (slots->get(_kindListPos) != 0) removable = true;
    }
    BoolList_Append(decided, hasPocket);
    BoolList_Append(decided, removable);
    menuWin->setDecideList(decided);
    for (int i = 0; i < decided->_count; i++) {
        const char *color = decided->get(i) ? DEFAULTCOLOR_2 : CANCELCOLOR_2;
        _messenger->selectGroup(TEXTCTL_5);
        _messenger->appendString(STWINFONT29_3);
        _messenger->appendString(g_statusFontNames[i]);
        _messenger->dispatchSelected(color);
    }
}

void beNDMWStatusMainSlot::onSlotMenuDecided() {
    int entry;

    entry = _retCode;
    switch (entry) {
    case 0:
        SetStep1(this, 4);
        break;
    case 1:
        SetStep1(this, 2);
        break;
    case 2:
        _retCode = -1;
        equipSelected();
        _retCode = _kindListPos;
        refreshSlotList();
        RecalcPlayer(this);
        SendSubWindowCommand(this, UPDATE);
        SetStep0(this, 0);
        SetStep1(this, 1);
        break;
    }
}

void beNDMWStatusMainSlot::openDeviceFolder() {
    igSmartPointer<beNDMWStatusCtrlD0> folderWin(beNDMWStatusCtrlD0::_instantiateFromPool(WindowAllocator(this)));
    folderWin->bindContext(this, _insight, _playerNo, 0);
    _subWindow->append(folderWin.p);
    folderWin->_textCloseTypeList->append(STWINFONT29_3);
    folderWin->_textCloseNameList->append(font100_2);
    folderWin->runMessageScript(txt_status_lua_2, 0x8B);
    folderWin->_kindList->append(1);
    folderWin->_isEquipDisable = 1;
    folderWin->_isUnknownDisable = 1;
    folderWin->_isAutoClose = 0;
}

/* The equipment eligibility test: the item at a list index may be equipped when the player's LEVEL
 * property is at least the item's LVPOINT record. */
int beNDMWStatusMainSlot::canEquip(int index) {
    beNDMWItemBase *item = _deviceFolder->get(index);
    ::beNDMWStatus *status = (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
    int level = igProperty_GetRecord((::igObject *)_playerList.p, LEVEL_3)->_data;
    return level >= beNDMWItemBase_GetRecordInt((::beNDMWItemBase *)item, status, LVPOINT);
}

void beNDMWStatusMainSlot::equipSelected() {
    assignEquipment(_mainSlot, _kindListPos, _retCode);
    if (_kindListPos == 0) {
        clearPocket();
    }
}

/* Only the first argument is used. */
void beNDMWStatusMainSlot::previewPocketDevice(int index) {
    previewEquipment(_apuPocket, _pocketPos, index);
}

/* Previews a device row for the main slot. Index -1 previews the slot empty, with the APU pocket's
 * devices put aside for the preview and put back afterwards. */
void beNDMWStatusMainSlot::previewSlotDevice(int index) {
    if (index == -1) {
        igSmartPointer<beNDMWItemBaseList> pocketDevices(beNDMWItemBaseList::_instantiateFromPool(WindowAllocator(this)));
        for (int i = 0; i < pocketOf(*this)->_count; i++) {
            pocketDevices->append(pocketOf(*this)->get(i));
        }
        _apuPocket->setAll(0);
        previewEquipment(_mainSlot, _kindListPos, index);
        for (int i = 0; i < pocketDevices->_count; i++) {
            _apuPocket->set(i, pocketDevices->get(i));
        }
        pocketDevices->removeAll();
    } else {
        previewEquipment(_mainSlot, _kindListPos, index);
    }
}

void beNDMWStatusMainSlot::openPocketList() {
    igSmartPointer<beNDMWStatusSelectE1> pocketWin(beNDMWStatusSelectE1::_instantiateFromPool(WindowAllocator(this)));
    pocketWin->bindContext(this, _insight, _playerNo, 0);
    _subWindow->append(pocketWin.p);
    pocketWin->_textCloseTypeList->append(STWINFONT29_3);
    pocketWin->_textCloseNameList->append(font100_2);
    pocketWin->runMessageScript(txt_status_lua_2, 0x8A);
    int pocketCount = 1;
    beNDMWItemBaseList *slots = _mainSlot;
    if (slots->_count > 0) {
        ::beNDMWItemRevisionPocketBase *chip = (::beNDMWItemRevisionPocketBase *)slots->get(_kindListPos);
        if (chip != 0) pocketCount = chip->_pocket;
    }
    pocketWin->_selectMax = pocketCount;
    pocketWin->_offsetPos.set(-83.0f, 55.0f, 0.0f);
    pocketWin->_startPoint = _pocketPos;
}

void beNDMWStatusMainSlot::showPocketDescription() {
    beNDMWItemBase *item = 0;
    if (_retCode != -1) item = _apuPocket->get(_retCode);
    const char *onOff;
    if (item != 0) {
        SetCellText(this, STWINFONT29_3, font000_2, beNDMWItemBase_GetRecordString((::beNDMWItemBase *)item, (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()), TXT_2));
        onOff = DISPON_2;
    } else {
        onOff = DISPOFF_2;
    }
    SwitchCell(this, STWINFONT29_3, font000_2, onOff);
}

void beNDMWStatusMainSlot::openPocketMenu() {
    igSmartPointer<beNDMWStatusSelectE0> menuWin(beNDMWStatusSelectE0::_instantiateFromPool(WindowAllocator(this)));
    menuWin->bindContext(this, _insight, _playerNo, 0);
    _subWindow->append(menuWin.p);
    menuWin->_selectMax = 2;
    menuWin->queueText(STWINFONT29_3, font000_2, space, LEFT_3);
    menuWin->queueText(STWINFONT29_3, font001_2, space, LEFT_3);

    igSmartPointer<igBoolList> decided(igBoolList::_instantiateFromPool(WindowAllocator(this)));
    menuWin->setDecideList(decided);
    BoolList_Append(decided, true);
    if (_apuPocket->get(_pocketPos) != 0) {
        BoolList_Append(decided, true);
    } else {
        BoolList_Append(decided, false);
        _messenger->selectGroup(TEXTCTL_5);
        _messenger->appendString(STWINFONT29_3);
        _messenger->appendString(font001_2);
        _messenger->dispatchSelected(CANCELCOLOR_2);
    }
}

/* BeNDMWStatusMainSlot vfunc 36: creates the D0 status sub-window (held across its binding, the
 * sub-window append and the kind-list push) and marks it as the ability-type variant with
 * equipment and unknown entries disabled. */

void beNDMWStatusMainSlot::openPocketFolder() {
    igSmartPointer<beNDMWStatusCtrlD0> folderWin(beNDMWStatusCtrlD0::_instantiateFromPool(WindowAllocator(this)));
    folderWin->bindContext(this, _insight, _playerNo, 0);
    _subWindow->append(folderWin.p);
    folderWin->_kindList->append(3);
    folderWin->_isAbType = 1;
    folderWin->_isEquipDisable = 1;
    folderWin->_isUnknownDisable = 1;
}

/* All three arguments are unused. */
void beNDMWStatusMainSlot::equipPocket() {
    assignEquipment(_apuPocket, _pocketPos, _retCode);
}

void beNDMWStatusMainSlot::clearPocket() {
    for (int i = 0; i < pocketOf(*this)->_count; i++) {
        beNDMWItemBase *item = pocketOf(*this)->get(i);
        if (item != 0) item->_isEquip = 0;
    }
    _apuPocket->setAll(0);
}

void beNDMWStatusSubSlot::presentPanel(int open) {
    if (open) {
        presentModelAtOrigin(i_stsoubi, 0, SQ_SUBOPEN, SQ_CLOSE_3);
    } else {
        playQueuedModelClose();
        _modelCloseInfoNameList->removeAll();
        _modelCloseRamNoList->removeAll();
        _modelCloseSeqNameList->removeAll();
        clearQueuedText();
    }
}

void beNDMWStatusSubSlot::refreshSlotList() {
    igVec3f color;
    runMessageScript(txt_status_lua_2, 0x89);
    runMessageScript(txt_status_lua_2, 0x2A);
    for (int i = 0; i < slotsOf(*this)->_count; i++) {
        beNDMWItemBase *item = ((beNDMWItemBase **)slotsOf(*this)->_data)[i];
        const char *onOff;
        if (item == 0) {
            onOff = DISPOFF_2;
        } else {
            onOff = DISPON_2;
            const char *name = beNDMWItemBase_GetRecordString((::beNDMWItemBase *)item, (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()), NAME_3);
            _messenger->selectGroup(TEXTCTL_5);
            _messenger->appendString(STWINFONT11);
            _messenger->appendString(g_statusFontNames[i]);
            _messenger->appendString(name);
            _messenger->dispatchSelected(TEXTSET_3);
            beNDMWItemBase_GetRevisionColor(&color, (::beNDMWItemBase *)item);
            _messenger->selectGroup(TEXTCTL_5);
            _messenger->appendString(STWINFONT11);
            _messenger->appendString(g_statusFontNames[i]);
            _messenger->appendVec3(igVec3f(color));
            _messenger->dispatchSelected(COLOR);
        }
        _messenger->selectGroup(TEXTCTL_5);
        _messenger->appendString(STWINFONT11);
        _messenger->appendString(g_statusFontNames[i]);
        _messenger->appendString(onOff);
        _messenger->dispatchSelected(SWITCH_4);
    }
}

void beNDMWStatusSubSlot::showSlotDescription() {
    beNDMWItemBase *item = 0;
    if (_retCode != -1) item = _subSlot->get(_retCode);
    const char *onOff;
    if (item != 0) {
        SetCellText(this, STWINFONT29_3, font000_2, beNDMWItemBase_GetRecordString((::beNDMWItemBase *)item, (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()), TXT_2));
        onOff = DISPON_2;
    } else {
        onOff = DISPOFF_2;
    }
    SwitchCell(this, STWINFONT29_3, font000_2, onOff);
}

/* Resets the slot's state counters; st1 and st3 end up 1, st2 0 (the _st3 = 0 store is dead but
 * kept). */
void beNDMWStatusSubSlot::openSlotList() {
    SetStep1(this, 1);
    _st3 = 1;
}

void beNDMWStatusSubSlot::refreshPocket() {
    int i;
    for (i = 0; i < 5; i++) {
        const char *off = (DISPOFF_2);
        const char *upper;
        const char *lower;
        switch (i) {
        default: upper = (font100_2); lower = font200; break;
        case 1: upper = font101; lower = font201; break;
        case 2: upper = font102; lower = font202; break;
        case 3: upper = font103; lower = font203; break;
        case 4: upper = font104; lower = font204; break;
        }
        SwitchCell(this, STWINFONT11, upper, off);
        SwitchCell(this, STWINFONT11, lower, off);
    }
}

void beNDMWStatusSubSlot::openSlotMenu() {
    igSmartPointer<beNDMWStatusSelectE0> menuWin(beNDMWStatusSelectE0::_instantiateFromPool(WindowAllocator(this)));
    menuWin->bindContext(this, _insight, _playerNo, 0);
    _subWindow->append(menuWin.p);
    menuWin->_selectMax = 3;
    menuWin->_entCode = 0x78;
    igSmartPointer<igBoolList> decided(igBoolList::_instantiateFromPool(WindowAllocator(this)));
    BoolList_Append(decided, true);
    beNDMWItemBaseList *slots = _subSlot;
    bool hasPocket = false;
    bool removable = false;
    if (slots->_count > 0 && slots->get(_kindListPos) != 0) removable = true;
    BoolList_Append(decided, hasPocket);
    BoolList_Append(decided, removable);
    menuWin->setDecideList(decided);
    for (int i = 0; i < decided->_count; i++) {
        const char *color = decided->get(i) ? DEFAULTCOLOR_2 : CANCELCOLOR_2;
        _messenger->selectGroup(TEXTCTL_5);
        _messenger->appendString(STWINFONT29_3);
        _messenger->appendString(g_statusFontNames[i]);
        _messenger->dispatchSelected(color);
    }
}

void beNDMWStatusSubSlot::onSlotMenuDecided() {
    int entry;

    entry = _retCode;
    switch (entry) {
    case 0:
        SetStep1(this, 4);
        break;
    case 1:
        SetStep1(this, 2);
        break;
    case 2:
        _retCode = -1;
        equipSelected();
        _retCode = _kindListPos;
        refreshSlotList();
        RecalcPlayer(this);
        SendSubWindowCommand(this, UPDATE);
        SetStep0(this, 0);
        SetStep1(this, 1);
        break;
    }
}

void beNDMWStatusSubSlot::openDeviceFolder() {

    igSmartPointer<beNDMWStatusCtrlD0> win(beNDMWStatusCtrlD0::_instantiateFromPool(WindowAllocator(this)));
    win->bindContext(this, _insight, _playerNo, 0);
    _subWindow->append(win.p);
    win->_textCloseTypeList->append(STWINFONT29_3);
    win->_textCloseNameList->append(font100_2);
    win->runMessageScript(txt_status_lua_2, 139);
    win->_kindList->append(2);
    win->_isEquipDisable = 1;
    win->_isUnknownDisable = 1;
    win->_isAutoClose = 0;
}

/* True when the player's LEVEL is at least the LVPOINT record of device folder entry `entryIndex`;
 * the same check is in beNDMWStatusMainSlot. */
int beNDMWStatusSubSlot::canEquip(int index) {
    beNDMWItemBase *item = _deviceFolder->get(index);
    ::beNDMWStatus *status = (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
    int level = igProperty_GetRecord((::igObject *)_playerList.p, LEVEL_3)->_data;
    return level >= beNDMWItemBase_GetRecordInt((::beNDMWItemBase *)item, status, LVPOINT);
}

/* Equipment assignment for the sub slot. beNDMWStatus_AssignEquipment (equip by shared item
 * identity, toggle-off, chip-family exclusion) takes the slot list (_subSlot), the entry position
 * in it (_kindListPos) and the index chosen in the device folder (_retCode, bounds-checked against
 * the list at +120, _deviceFolder). The PowerSocket and MainSlot siblings have the same body. The
 * three arguments are unused. */
void beNDMWStatusSubSlot::equipSelected() {
    assignEquipment(_subSlot, _kindListPos, _retCode);
}

void beNDMWStatusSubSlot::previewPocketDevice(int index) {
}

/* Runs the shared helper beNDMWStatus_PreviewEquipment (the DEVICE row selection step; -1 is its "no row" case)
 * over the sub slot's list at the current list position, passing the first argument through as the
 * row index. The other two arguments are unused. */
void beNDMWStatusSubSlot::previewSlotDevice(int index) {
    previewEquipment(_subSlot, _kindListPos, index);
}

void beNDMWStatusSubSlot::openPocketList() {
}

void beNDMWStatusSubSlot::showPocketDescription() {
}

void beNDMWStatusSubSlot::openPocketMenu() {
}

void beNDMWStatusSubSlot::openPocketFolder() {
}

void beNDMWStatusSubSlot::equipPocket() {
}

void beNDMWStatusSubSlot::clearPocket() {
}

void beNDMWStatusCtrlD0::update() {
    int i;
    char **fp;
    beNDMWWindowSelect *mother;
    igObjectList *list;
    int rec;

    switch (_st0) {
    case 0:
        _textCloseTypeList->append(STWINFONT13);
        _textCloseNameList->append(g_statusFontNames[0]);
        if (_isBankFolder != 0) {
            runMessageScript(txt_shop_lua, 0x517);
        } else {
            runMessageScript(txt_status_lua_2, 0x46);
        }
        i = 0;
        fp = &g_statusFontNames[0];
        do {
            queueText(STWINFONT14_2, *fp, space, LEFT_3);
            i += 1;
            fp += 1;
        } while (i < 12);
        i = 0;
        fp = &g_statusFontNames[0];
        do {
            queueText(STWINFONT16, *fp, space, RIGHT_2);
            i += 1;
            fp += 1;
        } while (i < 12);
        if (_isBankFolder != 0) {
            queueText(STWINFONT40, g_statusFontNames[0], space, RIGHT_2);
            queueText(STWINFONT40, g_statusFontNames[1], space, RIGHT_2);
        } else {
            queueText(STWINFONT23, g_statusFontNames[0], space, RIGHT_2);
            queueText(STWINFONT23, g_statusFontNames[1], space, RIGHT_2);
        }
        queueText(STWINFONT29_3, g_statusFontNames[0], space, LEFT_3);

        {
            igSmartPointer<beNDMWStatusSelectE1> win(beNDMWStatusSelectE1::_instantiateFromPool(WindowAllocator(this)));
            win->bindContext(this, _insight, _playerNo, 0);
            _subWindow->append(win.p);
            ((beNDMWWindowSelect *)win.p)->_selectMax = updatePageCount();
            win->setDecideList(_decideList);
            win->_offsetPos.set(-121.0f, 128.0f, 0.0f);
            win->_startPoint = 0;
        }
        _nowProcKazu = CHILD_COUNT(this);
        presentModelAtOrigin(i_stfolder, 0, SQ_AWINONOPEN, SQ_CLOSE_3);
        presentPageArrows(igVec3f(-146.0f, 25.0f, 0.0f), igVec3f(85.0f, 25.0f, 0.0f));
        SetStep0(this, _st0 + 1);
    case 1:
        switch (_st1) {
        case 0:
            refreshText(1, 1);
            SetStep1(this, _st1 + 1);
        case 1:
            if (CHILD_COUNT(this) == _nowProcKazu) {
                if (_retCode != -1) {
                    if (_retCode != _st3) {
                        refreshText(0, 1);
                        _st3 = _retCode;
                        return;
                    }
                    mother = (beNDMWWindowSelect *)_subWindow->get(0);
                    if (mother->canRequestFO2TOP()) {
                        bool ready = false;
                        if (prevPage()) {
                            ready = true;
                        } else if (nextPage()) {
                            ready = true;
                        }
                        if (ready) {
                            SetStep0(mother, 4);
                            mother->_selectMax = updatePageCount();
                            mother->setDecideList(_decideList);
                            SetStep1(this, 0);
                            return;
                        }
                    }
                }
            } else {
                if (_retCode != -1) {
                    _mother->_retCode = RowIndex(_nowPage * 12, _retCode);
                    _cursor = _retCode;
                } else {
                    _mother->_retCode = -1;
                }
                if (_isAutoClose != 0) {
                    SetStep0(this, _st0 + 1);
                    return;
                }
                SetStep1(this, _st1 + 1);
                return;
            }
            break;
        case 2:
            switch (_st2) {
            case 1:

                {
                    igSmartPointer<beNDMWStatusSelectE1> win(beNDMWStatusSelectE1::_instantiateFromPool(WindowAllocator(this)));
                    win->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(win.p);
                    rec = (int)GetPlayer(this);
                    if (_isBankFolder != 0) {
                        list = (igObjectList *)igProperty_GetRecordFolder((::igObject *)rec, BANKDEVICE_2)->_data;
                    } else {
                        ::beDataObjObjectList *folder = igProperty_GetRecordFolder((::igObject *)rec, DEVICEFOLDER_3);
                        list = (igObjectList *)folder->_data;
                    }
                    if (_cursor + _nowPage * 12 >= list->_count) {
                        if (_cursor == 0) {
                            if (_nowPage > 0) {
                                _nowPage = _nowPage - 1;
                            }
                        } else {
                            _cursor = _cursor - 1;
                        }
                    }
                    if (_nowPage == 0) {
                        _messenger->sendNamed(MODELCTRL_3, i_stcursorleft, 0, SQ_HIDE);
                    }
                    if (list->_count <= (_nowPage + 1) * 12) {
                        _messenger->sendNamed(MODELCTRL_3, i_stcursorright, 0, SQ_HIDE);
                    }
                    ((beNDMWWindowSelect *)win.p)->_selectMax = updatePageCount();
                    win->setDecideList(_decideList);
                    win->_offsetPos.set(-121.0f, 128.0f, 0.0f);
                    win->_startPoint = _cursor;
                }
                SetStep0(this, 1);
                return;
            }
            break;
        }
        break;
    case 2:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        i = 0;
        fp = &g_statusFontNames[0];
        SetStep0(this, _st0 + 1);
        do {
            _messenger->selectGroup(TEXTCTL_5);
            _messenger->appendString(STWINFONT14_2);
            _messenger->appendString(*fp);
            _messenger->dispatchSelected(DEFAULTCOLOR_2);
            _messenger->selectGroup(TEXTCTL_5);
            _messenger->appendString(STWINFONT16);
            _messenger->appendString(*fp);
            _messenger->dispatchSelected(DEFAULTCOLOR_2);
            i += 1;
            fp += 1;
        } while (i < 12);
        return;
    case 3:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* The most bits a player can carry. */
#define BIT_LIMIT 9999999

void beNDMWStatusCtrlD0::refreshText(int refreshRows, int refreshDescription) {
    ::igObject *player = GetPlayer(this);
    beNDMWItemBaseList *folder;
    if (_isBankFolder != 0) {
        ::beDataObjObjectList *record = igProperty_GetRecordFolder(player, BANKDEVICE_2);
        folder = (beNDMWItemBaseList *)record->_data;
    } else {
        ::beDataObjObjectList *record = igProperty_GetRecordFolder(player, DEVICEFOLDER_3);
        folder = (beNDMWItemBaseList *)record->_data;
    }
    ::beNDMWStatus *status = (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
    igSmartPointer<Gap::Core::igStringObj> line((Gap::Core::igStringObj *)((beSystem *)_insight->getManagerByType(beSystem::getClassMeta()))->_globalStrObj);
    /* matching construct: the text buffers are declared after the holder so they lie below it in the frame as retail. */
    char page[2];
    char chipDigit[2];
    char armorDigit[2];
    igVec3f color;
    igObject::ref((const igObject *)line.p);
    if (refreshRows != 0) {
        for (int i = 0; i < 12; i++) {
            const char *onOff;
            int index = _nowPage * 12 + i;
            if (index < folder->_count) {
                ::beNDMWItemBase *item = (::beNDMWItemBase *)folder->get(index);
                const char *name = beNDMWItemBase_GetRecordString(item, status, NAME_3);
                line->set(name);
                if (item->_isEquip != 0) {
                    line->prepend((const char *)equippedMark);
                } else {
                    line->prepend((const char *)unequippedMark);
                }
                _messenger->selectGroup(TEXTCTL_5);
                _messenger->appendString(STWINFONT14_2);
                _messenger->appendString(g_statusFontNames[i]);
                beMessenger *messenger = _messenger;
                messenger->appendString(line->getBuffer());
                _messenger->dispatchSelected(TEXTSET_3);
                _messenger->selectGroup(TEXTCTL_5);
                _messenger->appendString(STWINFONT14_2);
                _messenger->appendString(g_statusFontNames[i]);
                if (_decideList->get(i)) {
                    beMessenger *messenger = _messenger;
                    beNDMWItemBase_GetRevisionColor(&color, item);
                    messenger->appendVec3(color);
                    _messenger->dispatchSelected(COLOR);
                } else {
                    _messenger->dispatchSelected(CANCELCOLOR_2);
                }
                _messenger->selectGroup(TEXTCTL_5);
                _messenger->appendString(STWINFONT16);
                _messenger->appendString(g_statusFontNames[i]);
                _messenger->appendString(space);
                _messenger->dispatchSelected(TEXTSET_3);
                onOff = DISPON_2;
            } else {
                onOff = DISPOFF_2;
            }
            _messenger->selectGroup(TEXTCTL_5);
            _messenger->appendString(STWINFONT14_2);
            _messenger->appendString(g_statusFontNames[i]);
            _messenger->appendString(onOff);
            _messenger->dispatchSelected(SWITCH_4);
            _messenger->selectGroup(TEXTCTL_5);
            _messenger->appendString(STWINFONT16);
            _messenger->appendString(g_statusFontNames[i]);
            _messenger->appendString(onOff);
            _messenger->dispatchSelected(SWITCH_4);
        }
        page[0] = _nowPage + '1';
        page[1] = 0;
        _messenger->selectGroup(TEXTCTL_5);
        if (_isBankFolder != 0) {
            _messenger->appendString(STWINFONT40);
        } else {
            _messenger->appendString(STWINFONT23);
        }
        _messenger->appendString(g_statusFontNames[0]);
        _messenger->appendString(page);
        _messenger->dispatchSelected(TEXTSET_3);
        page[0] = _maxPage + '0';
        page[1] = 0;
        _messenger->selectGroup(TEXTCTL_5);
        if (_isBankFolder != 0) {
            _messenger->appendString(STWINFONT40);
        } else {
            _messenger->appendString(STWINFONT23);
        }
        _messenger->appendString(g_statusFontNames[1]);
        _messenger->appendString(page);
        _messenger->dispatchSelected(TEXTSET_3);
    }
    if (refreshDescription != 0) {
        const char *onOff;
        int index = RowIndex(_nowPage * 12, _retCode);
        if (index < folder->_count) {
            const char *text;
            ::beNDMWItemBase *item = (::beNDMWItemBase *)folder->get(index);
            text = beNDMWItemBase_GetRecordString(item, status, TXT_2);
            if (item->_kindNo == 0) {
                if (item->_recNo != 0x114) {
                    chipDigit[1] = 0;
                    chipDigit[0] = ((::beNDMWItemBlueArmor *)item)->_pocket + '0';
                    line->set(text);
                    line->append(chipDigit);
                    text = line->getBuffer();
                }
            } else if (item->_kindNo == 1 && item->_recNo != 0x1f) {
                armorDigit[1] = 0;
                armorDigit[0] = ((::beNDMWItemBlueArmor *)item)->_pocket + '0';
                line->set(text);
                line->append(armorDigit);
                text = line->getBuffer();
            }
            _messenger->selectGroup(TEXTCTL_5);
            _messenger->appendString(STWINFONT29_3);
            _messenger->appendString(g_statusFontNames[0]);
            if (text != 0) {
                _messenger->appendString(text);
            } else {
                _messenger->appendString(space);
            }
            _messenger->dispatchSelected(TEXTSET_3);
            onOff = DISPON_2;
        } else {
            onOff = DISPOFF_2;
        }
        _messenger->selectGroup(TEXTCTL_5);
        _messenger->appendString(STWINFONT29_3);
        _messenger->appendString(g_statusFontNames[0]);
        _messenger->appendString(onOff);
        _messenger->dispatchSelected(SWITCH_4);
    }
}

int beNDMWStatusCtrlD0::updatePageCount() {
    ::igObject *player = GetPlayer(this);
    beNDMWItemBaseList *folder;
    if (_isBankFolder != 0) {
        ::beDataObjObjectList *record = igProperty_GetRecordFolder(player, BANKDEVICE_2);
        folder = (beNDMWItemBaseList *)record->_data;
    } else {
        ::beDataObjObjectList *record = igProperty_GetRecordFolder(player, DEVICEFOLDER_3);
        folder = (beNDMWItemBaseList *)record->_data;
    }
    int pages;
    if (folder->_count % 12 != 0) {
        pages = folder->_count / 12 + 1;
    } else {
        pages = folder->_count / 12;
    }
    _maxPage = pages;
    int left = folder->_count - _nowPage * 12;
    int shown;
    if (left >= 12) {
        shown = 12;
    } else {
        shown = left % 12;
    }
    _decideList->_count = 0;
    for (int row = 0; row < shown; row++) {
        beNDMWItemBase *item = folder->get(_nowPage * 12 + row);
        bool enabled = true;
        if (_kindList->_count > 0) {
            enabled = false;
            for (int k = 0; k < _kindList->_count; k++) {
                int kind = _kindList->get(k);
                if (kind == 3) {
                    if (item->_kindNo == 3) {
                        ::beNDMWStatus *status = (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
                        unsigned char isWU = beNDMWItemBase_GetRecordBool((::beNDMWItemBase *)item, status, WU);
                        unsigned char isBlueAB = beNDMWItemBase_GetRecordBool((::beNDMWItemBase *)item, status, BLUEAB);
                        unsigned char fits;
                        switch (_isAbType) {
                        default: fits = 1; break;
                        case 0: fits = isWU; break;
                        case 1: fits = isBlueAB; break;
                        }
                        if (fits == 1) { enabled = true; break; }
                    }
                } else if ((kind == 0 && item->_kindNo == 0) || (kind == 1 && item->_kindNo == 1) || (kind == 2 && item->_kindNo == 2)) {
                    enabled = true;
                    break;
                }
            }
        }
        if (_isEquipDisable != 0 && item->_isEquip != 0) enabled = false;
        if (_isUnknownDisable != 0) {
            if ((item->_kindNo == 0 && item->_recNo == 276) || (item->_kindNo == 1 && item->_recNo == 31) || (item->_kindNo == 2 && item->_recNo == 44)) enabled = false;
        }
        if (_isUnknownEnable != 0) {
            if ((item->_kindNo == 0 && item->_recNo == 276) || (item->_kindNo == 1 && item->_recNo == 31) || (item->_kindNo == 2 && item->_recNo == 44)) enabled = true;
            else enabled = false;
        }
        BoolList_Append(_decideList, enabled);
    }
    if (_maxPage == 0) _maxPage = 1;
    if (shown == 0) shown = 1;
    return shown;
}

int beNDMWStatusCtrlD0::getSelectedIndex() {
    int row = _retCode;
    if (row == -1) {
        return -1;
    }
    return RowIndex(_nowPage * 12, row);
}

void beNDMWStatusCtrlFolder::update() {
    void *alloc;
    beNDMWStatusCtrlD0 *found;
    switch (_st0) {
    case 0:

        {
            igSmartPointer<beNDMWStatusTitle04> title(beNDMWStatusTitle04::_instantiateFromPool(WindowAllocator(this)));
            title->bindContext(this, _insight, _playerNo, 0x3C);
            _subWindow->append(title.p);
        }
        _folderMenu = 0;
        SetStep0(this, _st0 + 1);
        SetStep1(this, 0);
    case 1:
        switch (_st1) {
        case 0:
            switch (_st2) {
            case 0:

                {
                    igSmartPointer<beNDMWStatusSelect01> menu(beNDMWStatusSelect01::_instantiateFromPool(WindowAllocator(this)));
                    menu->bindContext(this, _insight, _playerNo, 0x3D);
                    _subWindow->append(menu.p);
                    menu->_startPoint = _folderMenu;
                    menu->queueText(STWINFONT29_3, g_statusFontNames[0], space, LEFT_3);
                }
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
            case 1:
                if (_retCode != -1) {
                    runMessageScript(txt_status_lua_2, _retCode + 0x51);
                }
                SetStep2(this, _st2 + 1);
                _st3 = _retCode;
            case 2:
                if (CHILD_COUNT(this) == _nowProcKazu) {
                    if (_retCode == -1) { return; }
                    if (_st3 == _retCode) { return; }
                    SetStep2(this, 1);
                    return;
                }
                if (_retCode != -1) {
                    _folderMenu = _retCode;
                }
                switch (_retCode) {
                case 0:
                    SetStep1(this, 1);
                    return;
                case 1:
                    SetStep1(this, 2);
                    return;
                case 2:
                    SetStep1(this, 3);
                    return;
                case 3:
                    SetStep1(this, 4);
                    return;
                default:
                    SetStep0(this, _st0 + 1);
                    return;
                }
            }
            break;
        case 1:
            switch (_st2) {
            case 0:

                {
                    igSmartPointer<beNDMWStatusCtrlD0> deviceList(beNDMWStatusCtrlD0::_instantiateFromPool(WindowAllocator(this)));
                    deviceList->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(deviceList.p);
                    deviceList->_isAutoClose = 0;
                }
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
            case 1:
                if (_st3 == 0) {
                    runMessageScript(txt_status_lua_2, 0x2B);
                    _st3 = 1;
                }
                found = findChild<beNDMWStatusCtrlD0>(*this);
                if (found != 0) {
                    if (_retCode == -1) {
                        SwitchCell(this, STWINFONT29_3, font100_2, DISPOFF_2);
                        SetStep0(found, 2);
                        SetStep2(this, 3);
                        return;
                    }
                    if (found->_st0 == 1 && found->_st1 == 2) {
                        SwitchCell(this, STWINFONT29_3, font100_2, DISPOFF_2);

                        {
                            igSmartPointer<beNDMWStatusSubMenu> subMenu(beNDMWStatusSubMenu::_instantiateFromPool(WindowAllocator(this)));
                            subMenu->bindContext(this, _insight, _playerNo, _retCode);
                            _subWindow->append(subMenu.p);
                            subMenu->_selectDevice = _retCode;
                            subMenu->setDeviceFolderList(found);
                        }
                        _nowProcKazu = CHILD_COUNT(this);
                        SetStep2(this, _st2 + 1);
                        return;
                    }
                }
                break;
            case 2:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    _nowProcKazu = CHILD_COUNT(this);
                    _retCode = 0;
                    playQueuedModelClose();
                    _modelCloseInfoNameList->removeAll();
                    _modelCloseRamNoList->removeAll();
                    _modelCloseSeqNameList->removeAll();
                    clearQueuedText();
                    found = findChild<beNDMWStatusCtrlD0>(*this);
                    if (found != 0) {
                        SetStep2(found, 1);
                        SetStep2(this, 1);
                        return;
                    }
                    SetStep2(this, 4);
                    return;
                }
                break;
            case 3:
                found = findChild<beNDMWStatusCtrlD0>(*this);
                if (found == 0) {
                    _retCode = _folderMenu;
                    SetStep1(this, 0);
                    return;
                }
                break;
            case 4:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    SetStep2(this, 0);
                    return;
                }
                break;
            }
            break;
        case 2:
        case 3:
        case 4:
            switch (_st2) {
            case 0:
                {
                    igSmartPointer<beNDMWWindow> child(0);
                    switch (_st1) {
                    case 2:
                        alloc = WindowAllocator(this);
                        { ::igObject *t = (::igObject *)child.p; IG_OBJECT_RELEASE(t); }
                        child.p = (beNDMWWindow *)beNDMWStatusCtrlFlag::_instantiateFromPool((igMemoryPoolView *)alloc);
                        break;
                    case 3:
                        alloc = WindowAllocator(this);
                        { ::igObject *t = (::igObject *)child.p; IG_OBJECT_RELEASE(t); }
                        child.p = (beNDMWWindow *)beNDMWStatusCtrlDisk::_instantiateFromPool((igMemoryPoolView *)alloc);
                        break;
                    case 4:
                        alloc = WindowAllocator(this);
                        { ::igObject *t = (::igObject *)child.p; IG_OBJECT_RELEASE(t); }
                        child.p = (beNDMWWindow *)beNDMWStatusCtrlBit::_instantiateFromPool((igMemoryPoolView *)alloc);
                        break;
                    }
                    child->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(child.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    _retCode = _folderMenu;
                    SetStep1(this, 0);
                    return;
                }
                break;
            }
            break;
        }
        break;
    case 2:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        SetStep0(this, _st0 + 1);
        return;
    case 3:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

void beNDMWStatusCtrlFlag::update() {
    switch (_st0) {
    case 0: {
        _messenger->sendGroup(GAMERAM_9, GETCOMMON_6);
        igUnsignedCharList *flags = (igUnsignedCharList *)igProperty_GetRecordArray((::igObject *)_messenger->getObject(0), FLAGFOLDER_2)->_data;
        for (int i = 0; i < flags->_count; i++) {
            if (flags->get(i) != 0) _impItems->append(i);
        }
        _textCloseTypeList->append(STWINFONT13);
        _textCloseNameList->append(g_statusFontNames[0]);
        runMessageScript(txt_status_lua_2, 0x47);
        for (int i = 0; i < 12; i++) {
            queueText(STWINFONT14_2, g_statusFontNames[i], space, LEFT_3);
        }
        queueText(STWINFONT23, g_statusFontNames[0], space, RIGHT_2);
        queueText(STWINFONT23, g_statusFontNames[1], space, RIGHT_2);
        queueText(STWINFONT29_3, g_statusFontNames[0], space, LEFT_3);
        {
            /* the list window is owned by the stack reference while it is bound, listed and set up; its
             * share is released at the block end */
            igSmartPointer<beNDMWStatusSelectE1> win(beNDMWStatusSelectE1::_instantiateFromPool(WindowAllocator(this)));
            win->bindContext(this, _insight, _playerNo, 0);
            _subWindow->append(win.p);
            int itemCount = _impItems->_count;
            if (itemCount == 0) {
                win->_selectMax = 1;
            } else {
                win->_selectMax = itemCount;
            }
            win->_offsetPos.set(-121.0f, 128.0f, 0.0f);
            win->_startPoint = 0;
            win->_textCloseTypeList->append(STWINFONT29_3);
            win->_textCloseNameList->append(font100_2);
            win->runMessageScript(txt_status_lua_2, 0x87);
        }
        _nowProcKazu = CHILD_COUNT(this);
        presentModelAtOrigin(i_stfolder, 0, SQ_FLAGOPEN, SQ_CLOSE_3);
        SetStep0(this, _st0 + 1);
    }
    case 1:
        switch (_st1) {
        case 0:
            refreshText(1, 1);
            SetStep1(this, _st1 + 1);
        case 1:
            if (CHILD_COUNT(this) == _nowProcKazu) {
                if (_retCode != -1 && _st2 != _retCode) {
                    refreshText(0, 1);
                    SetStep2(this, _retCode);
                }
            } else {
                SetStep0(this, _st0 + 1);
            }
            break;
        }
        break;
    case 2:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        SetStep0(this, _st0 + 1);
        return;
    case 3:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

void beNDMWStatusCtrlFlag::refreshText(int refreshRows, int refreshDescription) {
    _messenger->sendNamed(DATABASE_7, impItem_2, 0, GETDATABASE_7);
    ::beDataBase *database = (::beDataBase *)_messenger->getObject(0);
    if (refreshRows != 0) {
        for (int i = 0; i < _impItems->_count; i++) {
            _messenger->selectGroup(TEXTCTL_5);
            _messenger->appendString(STWINFONT14_2);
            _messenger->appendString(g_statusFontNames[i]);
            beMessenger *messenger = _messenger;
            messenger->appendString(beDataBase_GetRecordString(database, _impItems->get(i), NAME_3));
            _messenger->dispatchSelected(TEXTSET_3);
        }
        for (int i = ListCount(_impItems.p); i < 12; i++) {
            _messenger->selectGroup(TEXTCTL_5);
            _messenger->appendString(STWINFONT14_2);
            _messenger->appendString(g_statusFontNames[i]);
            _messenger->appendString(DISPOFF_2);
            _messenger->dispatchSelected(SWITCH_4);
        }
    }
    if (refreshDescription != 0 && _impItems->_count > 0) {
        _messenger->selectGroup(TEXTCTL_5);
        _messenger->appendString(STWINFONT29_3);
        _messenger->appendString(g_statusFontNames[0]);
        beMessenger *messenger = _messenger;
        messenger->appendString(beDataBase_GetRecordString(database, _impItems->get(_retCode), TXT_2));
        _messenger->dispatchSelected(TEXTSET_3);
    }
}

static inline int st1Of(const beNDMWStatusCtrlDisk *w) { return w->_st1; }

void beNDMWStatusCtrlDisk::update() {
    CellNameRow names;
    char bufC[8];
    ModelNameTable tq;
    switch (_st0) {
    case 0: {
        int i, j;
        if (_st1 == 0) _cursor = 0;
        igProperty_GetRecordFolder(GetPlayer(this), DISKFOLDER_3);
        presentModelAtOrigin(i_stfolder, 0, SQ_AWINOFFOPEN, SQ_CLOSE_3);
        _textCloseTypeList->append(STWINFONT13);
        _textCloseNameList->append(g_statusFontNames[0]);
        runMessageScript(txt_status_lua_2, 0x48);
        for (i = 0; i < 12; i++)
            queueText(STWINFONT14_2, g_statusFontNames[i], space, LEFT_3);
        for (j = 0; j < 12; j++)
            queueText(STWINFONT15, g_statusFontNames[j], space, RIGHT_2);
        queueText(STWINFONT29_3, g_statusFontNames[0], space, LEFT_3);
        SetStep0(this, _st0 + 1);
    }
    case 1:
        switch (st1Of(this)) {
        case 0: {

            { igSmartPointer<beNDMWStatusSelectE1> diskWin(beNDMWStatusSelectE1::_instantiateFromPool(WindowAllocator(this)));
                diskWin->bindContext(this, _insight, _playerNo, 0);
                _subWindow->append(diskWin.p);
                igProperty_GetRecordFolder(GetPlayer(this), DISKFOLDER_3);
                diskWin->_selectMax = 10;
                diskWin->_offsetPos.set(-121.0f, 128.0f, 0.0f);
                diskWin->_startPoint = _cursor;
                diskWin->_textCloseTypeList->append(STWINFONT29_3);
                diskWin->_textCloseNameList->append(font100_2);
                diskWin->runMessageScript(txt_status_lua_2, 0x2B);
            }
            _nowProcKazu = CHILD_COUNT(this);
            SetStep1(this, 2);
            SetStep2(this, _cursor);
            _st3 = 0x3E7;
            refreshText(1, 0);
            return;
        }
        case 2:
            if (CHILD_COUNT(this) == _nowProcKazu) {
                if (_retCode != -1 && (_st2 != _retCode || _st3 == 0x3E7)) {
                    refreshText(0, 1);
                    SetStep2(this, _retCode);
                    return;
                }
                break;
            }
            switch (_retCode) {
            case -1:
                SetStep0(this, _st0 + 1);
                return;
            default:
                SetStep1(this, _st1 + 1);
                _cursor = _retCode;
                return;
            }
        case 3:
            switch (_st2) {
            case 0: {
                static const ModelNameTable models = {{SQ_OPEN00, SQ_OPEN01, SQ_OPEN02, SQ_OPEN03, SQ_OPEN04, SQ_OPEN05, SQ_OPEN06, SQ_OPEN07, SQ_OPEN08, SQ_OPEN09, SQ_OPEN10, SQ_OPEN11}};
                tq = models;
                presentModel(i_stcursor04, 0, (const char *)tq.v[_cursor], (const char *)0, igVec3f(-121.0f, 128.0f, 0.0f));

                { igSmartPointer<beNDMWStatusSelectE1> actionWin(beNDMWStatusSelectE1::_instantiateFromPool(WindowAllocator(this)));
                    actionWin->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(actionWin.p);
                    actionWin->_selectMax = 2;
                    actionWin->_offsetPos.set(115.0f, 145.0f, 0.0f);
                    actionWin->_startPoint = 0;
                    actionWin->presentModelAtOrigin(i_stmenu02, 0, SQ_2LINEOPEN, SQ_CLOSE_3);
                    actionWin->queueText(STWINFONT26, g_statusFontNames[0], space, LEFT_3);
                    actionWin->queueText(STWINFONT26, g_statusFontNames[1], space, LEFT_3);
                }
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
            }
            case 1:
                runMessageScript(txt_status_lua_2, 0x41);
                SetStep2(this, _st2 + 1);
            case 2:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    switch (_retCode) {
                    case 0: SetStep1(this, 4); return;
                    case 1: SetStep1(this, 5); return;
                    default:
                        SEND_CLOSE();
                        SetStep1(this, 0);
                        return;
                    }
                }
                break;
            }
            break;
        case 4:
            switch (_st2) {
            case 0: {
                int i;

                { igSmartPointer<beNDMWStatusSelectE1> orderWin(beNDMWStatusSelectE1::_instantiateFromPool(WindowAllocator(this)));
                    orderWin->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(orderWin.p);
                    igProperty_GetRecordFolder(GetPlayer(this), DISKFOLDER_3);
                    orderWin->_selectMax = 10;
                    orderWin->_offsetPos.set(-121.0f, 128.0f, 0.0f);
                    orderWin->_startPoint = _cursor;

                    igSmartPointer<igBoolList> decided(igBoolList::_instantiateFromPool(WindowAllocator(this)));
                    for (i = 0; i < 10; i++) {
                        if (i == _cursor) { BoolList_Append(decided, false); } else { BoolList_Append(decided, true); }
                    }
                    /* matching construct: inline budget — in retail this function passes inline_max_total_size, so the setter leaves the
                     * assignment as a call; this spelling counts fewer nodes and makes the call itself */
                    ObjectRef_AssignRetained((void **)&orderWin->_decideList.p, (::igObject *)decided.p);
                }
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
            }
            case 1:
                SetStep2(this, _st2 + 1);
                _st3 = _cursor;
                return;
            case 2:
                if (CHILD_COUNT(this) == _nowProcKazu) {
                    if (_retCode != -1 && _st3 != _retCode) {
                        refreshText(0, 1);
                        _st3 = _retCode;
                        return;
                    }
                } else {
                    if (_retCode != -1) {
                        beNDMWItemBaseList *disks = (beNDMWItemBaseList *)igProperty_GetRecordFolder(GetPlayer(this), DISKFOLDER_3)->_data;
                        igSmartPointer<beNDMWItemDisk> cursorDisk((beNDMWItemDisk *)disks->get(_cursor), kRetainReference);
                        igSmartPointer<beNDMWItemDisk> targetDisk((beNDMWItemDisk *)disks->get(_retCode), kRetainReference);
                        disks->set(_cursor, targetDisk);
                        disks->set(_retCode, cursorDisk);
                    }
                    SEND_CLOSE();
                    SetStep1(this, 0);
                    return;
                }
                break;
            }
            break;
        case 5:
            switch (_st2) {
            case 0: {
                int i;
                beNDMWItemBaseList *ownDisks = (beNDMWItemBaseList *)igProperty_GetRecordFolder(GetPlayer(this), DISKFOLDER_3)->_data;
                beNDMWItemDisk *item = (beNDMWItemDisk *)ownDisks->get(_cursor);
                if (item->_kazu <= 0) {

                    { igSmartPointer<beNDMWShopSelect00> emptyWin(beNDMWShopSelect00::_instantiateFromPool(WindowAllocator(this)));
                        emptyWin->bindContext(this, _insight, _playerNo, 0);
                        _subWindow->append(emptyWin.p);
                        SetStep2(this, _st2 + 1);
                        emptyWin->_textCloseTypeList->append(STWINFONT29_3);
                        emptyWin->_textCloseNameList->append(g_statusFontNames[0]);
                        emptyWin->runMessageScript(txt_status_lua_2, 0x8D);
                    }
                } else {
                    _playerNoList->removeAll();
                    _diskList->removeAll();
                    for (i = 0; i < 4; i++) {
                        int player = (int)GetPlayer(this, i);
                        if (igProperty_GetRecordByte((::igObject *)player, ISUSE_7)->_data != 0 && i != _playerNo) {
                            _playerNoList->append(i);
                            beNDMWItemBaseList *disks = (beNDMWItemBaseList *)igProperty_GetRecordFolder((::igObject *)player, DISKFOLDER_3)->_data;
                            beNDMWItemDisk *found = 0;
                            for (int k = 0; k < disks->_count; k++) {
                                beNDMWItemDisk *disk = (beNDMWItemDisk *)disks->get(k);
                                if (disk->_recNo == item->_recNo) {
                                    found = disk;
                                    break;
                                }
                            }
                            if (found != 0) {
                                _diskList->append(found);
                            } else {
                                _diskList->append(0);
                            }
                        }
                    }
                    if (_playerNoList->_count <= 0) {

                        { igSmartPointer<beNDMWShopSelect00> noPlayerWin(beNDMWShopSelect00::_instantiateFromPool(WindowAllocator(this)));
                            noPlayerWin->bindContext(this, _insight, _playerNo, 0);
                            _subWindow->append(noPlayerWin.p);
                            SetStep2(this, _st2 + 1);
                            noPlayerWin->_textCloseTypeList->append(STWINFONT29_3);
                            noPlayerWin->_textCloseNameList->append(g_statusFontNames[0]);
                            noPlayerWin->runMessageScript(txt_status_lua_2, 0x8E);
                        }
                    } else {
                        SetStep1(this, 6);
                        _receipt = 0;
                        return;
                    }
                }
                break;
            }
            case 1:
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
            case 2:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    SEND_CLOSE();
                    SetStep1(this, 0);
                    return;
                }
                break;
            }
            break;
        case 6:
            switch (_st2) {
            case 0:
                SEND_CLOSE();
                playQueuedModelClose();
                _modelCloseInfoNameList->removeAll();
                _modelCloseRamNoList->removeAll();
                _modelCloseSeqNameList->removeAll();
                clearQueuedText();
            case 1:
                SetStep2(this, _st2 + 1);
                return;
            case 2: {
                int i;
                switch (_playerNoList->_count) {
                case 1:
                default:
                    presentModelAtOrigin(i_stmenu02, 0, SQ_1ITEMOPEN, SQ_CLOSE_3);
                    break;
                case 2:
                    presentModelAtOrigin(i_stmenu02, 0, SQ_2ITEMOPEN, SQ_CLOSE_3);
                    break;
                case 3:
                    presentModelAtOrigin(i_stmenu02, 0, SQ_3ITEMOPEN, SQ_CLOSE_3);
                    break;
                }
                _textCloseTypeList->append(STWINFONT39);
                _textCloseNameList->append(font000_2);
                _textCloseTypeList->append(STWINFONT39);
                _textCloseNameList->append(font001_2);
                runMessageScript(txt_status_lua_2, 0x4A);
                beNDMWItemBaseList *disks = (beNDMWItemBaseList *)igProperty_GetRecordFolder(GetPlayer(this), DISKFOLDER_3)->_data;
                ::beNDMWStatus *status = (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
                beNDMWItemBase *disk = disks->get(_cursor);
                queueText(STWINFONT14_2, font000_2, beNDMWItemBase_GetRecordString((::beNDMWItemBase *)disk, status, NAME_3), LEFT_3);
                /* matching construct: inline budget, as for the order window's decide list below */
                beNDMWLoadIntf2_igObject_Retain((ObjectRefTarget *)disk);
                beNDMWLoadIntf2_igObject_Release((::igObject *)_sendDisk.p);
                _sendDisk.p = (beNDMWItemDisk *)disk;
                static const CellNameRow playerCells = {{font001_2, font002_2, font003_2}};
                names = playerCells;
                for (i = 0; i < _playerNoList->_count; i++) {
                    igObjectList *playerNames = (igObjectList *)igProperty_GetRecordFolder(GetPlayer(this, _playerNoList->get(i)), PLAYERNAME_3)->_data;
                    if (playerNames->_count > 0) {
                        igSmartPointer<igObject> playerName(playerNames->get(0), kRetainReference);
                        queueObjectText(STWINFONT14_2, names.v[i], playerName, LEFT_3);
                    }
                    bufC[0] = ((beNDMWItemDisk *)_diskList->get(i))->_kazu + 0x30;
                    bufC[1] = 0;
                    queueText(STWINFONT15, names.v[i], bufC, CENTER_2);
                }
                {
                    char bufA[2];
                    bufA[0] = _sendDisk->_kazu + 0x30;
                    bufA[1] = 0;
                    queueText(STWINFONT38, font000_2, bufA, CENTER_2);
                }
                queueText(STWINFONT38, font001_2, text_0, CENTER_2);
                SetStep2(this, _st2 + 1);
            }
            case 3: {

                { igSmartPointer<beNDMWStatusSelectE1> playerWin(beNDMWStatusSelectE1::_instantiateFromPool(WindowAllocator(this)));
                    playerWin->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(playerWin.p);
                    playerWin->_offsetPos.set(-121.0f, 109.0f, 0.0f);
                    playerWin->_selectMax = _playerNoList->_count;
                    playerWin->_startPoint = _receipt;
                }
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
            }
            case 4:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    if (_retCode == -1) {
                        SetStep1(this, 7);
                        return;
                    }
                    _receipt = _retCode;
                    if (((beNDMWItemDisk *)_diskList->get(_receipt))->_kazu >= 9) {
                        SetStep2(this, 10);
                        return;
                    }
                    switch (_receipt) {
                    case 0:
                        presentModel(i_stcursor04, 0, SQ_OPEN00, (const char *)0, igVec3f(-121.0f, 109.0f, 0.0f));
                        break;
                    case 1:
                        presentModel(i_stcursor04, 0, SQ_OPEN01, (const char *)0, igVec3f(-121.0f, 109.0f, 0.0f));
                        break;
                    case 2:
                        presentModel(i_stcursor04, 0, SQ_OPEN02, (const char *)0, igVec3f(-121.0f, 109.0f, 0.0f));
                        break;
                    }
                    SetStep2(this, _st2 + 1);
                    return;
                }
                break;
            case 5: {
                int a1, v0;

                { igSmartPointer<beNDMWShopSelect52> quantityWin(beNDMWShopSelect52::_instantiateFromPool(WindowAllocator(this)));
                    a1 = _sendDisk->_kazu;
                    v0 = 9 - ((beNDMWItemDisk *)_diskList->get(_receipt))->_kazu;
                    _sendMax = (a1 < v0) ? a1 : v0;
                    quantityWin->bindContext(this, _insight, _playerNo, _sendMax);
                    _subWindow->append(quantityWin.p);
                    quantityWin->_offsetPos.set(68.0f, -3.0f, 0.0f);
                }
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
                return;
            }
            case 6: {
                char bufB[2];
                bufB[0] = (_sendMax + 0x30) - _retCode;
                bufB[1] = 0;
                SetCellText(this, STWINFONT38, font001_2, bufB);
            }
                SetStep2(this, _st2 + 1);
                _st3 = _retCode;
            case 7:
                if (CHILD_COUNT(this) == _nowProcKazu) {
                    if (_retCode != -1 && _retCode != _st3) {
                        SetStep2(this, 6);
                        return;
                    }
                } else {
                    int rc = _retCode;
                    if (rc == -1) {
                        SetCellText(this, STWINFONT38, font001_2, text_0);
                        SEND_CLOSE();
                        SetStep2(this, 3);
                        return;
                    }
                    {
                        rc = _sendMax - rc;
                        beNDMWItemDisk *sent = _sendDisk;
                        beNDMWItemDisk *received = (beNDMWItemDisk *)_diskList->get(_receipt);
                        { unsigned held = sent->_kazu; sent->_kazu = held - rc; }
                        { unsigned held = received->_kazu; received->_kazu = rc + held; }

                        { igSmartPointer<beNDMWShopSelect00> sentWin(beNDMWShopSelect00::_instantiateFromPool(WindowAllocator(this)));
                            sentWin->bindContext(this, _insight, _playerNo, 0);
                            _subWindow->append(sentWin.p);
                            runMessageScript(txt_status_lua_2, 0x84);
                        }
                        _nowProcKazu = CHILD_COUNT(this);
                        SetStep2(this, _st2 + 1);
                        return;
                    }
                }
                break;
            case 8:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    SwitchCell(this, STWINFONT29_3, font000_2, DISPOFF_2);
                    SetCellText(this, STWINFONT38, font001_2, text_0);
                    SEND_CLOSE();
                    SetStep1(this, 7);
                    return;
                }
                break;
            case 10: {

                { igSmartPointer<beNDMWShopSelect00> fullWin(beNDMWShopSelect00::_instantiateFromPool(WindowAllocator(this)));
                    fullWin->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(fullWin.p);
                    fullWin->_textCloseTypeList->append(STWINFONT29_3);
                    fullWin->_textCloseNameList->append(g_statusFontNames[0]);
                    fullWin->runMessageScript(txt_status_lua_2, 0x8F);
                }
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
            }
            case 11:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    SetCellText(this, STWINFONT38, font001_2, text_0);
                    SEND_CLOSE();
                    SetStep2(this, 3);
                    return;
                }
                break;
            }
            break;
        case 7:
            switch (_st2) {
            case 0:
                playQueuedModelClose();
                _modelCloseInfoNameList->removeAll();
                _modelCloseRamNoList->removeAll();
                _modelCloseSeqNameList->removeAll();
                clearQueuedText();
                SetStep2(this, _st2 + 1);
            case 1:
                SetStep0(this, 0);
                SetStep1(this, 1);
                return;
            }
            break;
        }
        break;
    case 2:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        SetStep0(this, _st0 + 1);
        return;
    case 3:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* Holds a new reference to `object` in the slot in place of the one it held. */
void **ObjectRef_AssignRetained(void **slot, ::igObject *object) {
    igObject::ref((const igObject *)object);
    igObject::release((const igObject *)*slot);
    *slot = object;
    return slot;
}

void beNDMWStatusCtrlDisk::refreshText(int refreshRows, int refreshDescription) {
    char digit[2];
    beNDMWItemBaseList *disks = (beNDMWItemBaseList *)igProperty_GetRecordFolder(GetPlayer(this), DISKFOLDER_3)->_data;
    ::beNDMWStatus *status = (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
    if (refreshRows != 0) {
        digit[1] = 0;
        for (int i = 0; i < disks->_count; i++) {
            beNDMWItemDisk *disk = (beNDMWItemDisk *)disks->get(i);
            if (disk != 0) {
                const char *name = beNDMWItemBase_GetRecordString((::beNDMWItemBase *)disk, status, NAME_3);
                _messenger->selectGroup(TEXTCTL_5);
                _messenger->appendString(STWINFONT14_2);
                _messenger->appendString(g_statusFontNames[i]);
                _messenger->appendString(name);
                _messenger->dispatchSelected(TEXTSET_3);
                digit[0] = disk->_kazu + '0';
                _messenger->selectGroup(TEXTCTL_5);
                _messenger->appendString(STWINFONT15);
                _messenger->appendString(g_statusFontNames[i]);
                _messenger->appendString(digit);
                _messenger->dispatchSelected(TEXTSET_3);
            }
        }
    }
    if (refreshDescription != 0) {
        int row = _retCode;
        if (row != -1) {
            const char *description = beNDMWItemBase_GetRecordString((::beNDMWItemBase *)disks->get(row), status, TXT_2);
            _messenger->selectGroup(TEXTCTL_5);
            _messenger->appendString(STWINFONT29_3);
            _messenger->appendString(g_statusFontNames[0]);
            _messenger->appendString(description);
            _messenger->dispatchSelected(TEXTSET_3);
            _messenger->selectGroup(TEXTCTL_5);
            _messenger->appendString(STWINFONT29_3);
            _messenger->appendString(g_statusFontNames[0]);
            _messenger->appendString(DISPON_2);
            _messenger->dispatchSelected(SWITCH_4);
        } else {
            _messenger->selectGroup(TEXTCTL_5);
            _messenger->appendString(STWINFONT29_3);
            _messenger->appendString(g_statusFontNames[0]);
            _messenger->appendString(DISPOFF_2);
            _messenger->dispatchSelected(SWITCH_4);
        }
    }
}

void beNDMWStatusCtrlBit::update() {
    switch (_st0) {
    case 0:
        _messenger->sendGroup(GAMERAM_9, GETCOMMON_6);
        igProperty_GetRecord((::igObject *)_messenger->getObject(0), NINZU_4);
        for (int i = 0; i < 4; i++) {
            if (igProperty_GetRecordByte(GetPlayer(this, i), ISUSE_7)->_data != 0 && i != _playerNo) {
                _playerNoList->append(i);
            }
        }
        SetStep0(this, _st0 + 1);
        if (_playerNoList->_count == 0) {
            SetStep1(this, 0);
        } else {
            SetStep1(this, 1);
        }
    case 1:
        switch (_st1) {
        case 0:
            switch (_st2) {
            case 0:
                {
                    igSmartPointer<beNDMWShopSelect00> win(beNDMWShopSelect00::_instantiateFromPool(WindowAllocator(this)));
                    win->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(win.p);
                    win->_textCloseTypeList->append(STWINFONT29_3);
                    win->_textCloseNameList->append(g_statusFontNames[0]);
                    runMessageScript(txt_status_lua_2, 0x58);
                }
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
                return;
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    SetStep0(this, _st0 + 1);
                }
                break;
            }
            break;
        case 1:
            switch (_st2) {
            case 0:
                {
                    igSmartPointer<beNDMWStatusCtrlSendBit> win(beNDMWStatusCtrlSendBit::_instantiateFromPool(WindowAllocator(this)));
                    win->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(win.p);
                    win->setPlayerNoList(_playerNoList);
                }
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    SetStep0(this, _st0 + 1);
                    return;
                }
                break;
            }
            break;
        }
        break;
    case 2:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        SetStep0(this, _st0 + 1);
        return;
    case 3:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

void beNDMWStatusCtrlSendBit::update() {
    CellNameRow cellNames;
    CellNameRow cellNamesInRow;
    char bitsText[16];
    char cellText[16];
    char playerBitsText[16];
    char rowBitsText[16];
    char clearCellText[16];

    switch (_st0) {
    case 0: {
        switch (_playerNoList->_count) {
        case 1:
        default: presentModelAtOrigin(i_stmenu02, 0, SQ_1BITOPEN, SQ_CLOSE_3); break;
        case 2: presentModelAtOrigin(i_stmenu02, 0, SQ_2BITOPEN, SQ_CLOSE_3); break;
        case 3: presentModelAtOrigin(i_stmenu02, 0, SQ_3BITOPEN, SQ_CLOSE_3); break;
        }
        _textCloseTypeList->append(STWINFONT39);
        _textCloseNameList->append(font000_2);
        _textCloseTypeList->append(STWINFONT39);
        _textCloseNameList->append(font001_2);
        runMessageScript(txt_status_lua_2, 0x4C);
        queueText(STWINFONT28, font000_2, space, CENTER_2);
        queueText(STWINFONT27, font000_2, space, RIGHT_2);
        static const CellNameRow playerCells = {{font001_2, font002_2, font003_2}};
        cellNames = playerCells;
        for (int i = 0; i < _playerNoList->_count; i++) {
            ::igObject *player = GetPlayer(this, _playerNoList->get(i));
            queueText(STWINFONT14_2, cellNames.v[i], space, LEFT_3);
            sprintf(bitsText, percent_d_3, igProperty_GetRecord(player, BIT_5)->_data);
            queueText(STWINFONT27, cellNames.v[i], space, RIGHT_2);
        }
        _receipt = 0;
        SetStep0(this, _st0 + 1);
    }
    case 1:
        switch (_st2) {
        case 0: {
            for (int i = 0; i < 7; i++) {
                sprintf(cellText, font_03d, i);
                SwitchCell(this, STWINFONT28, cellText, DISPOFF_2);
            }
            _editBit = 0;
            _messenger->selectGroup(TEXTCTL_5);
            _messenger->appendString(STWINFONT28);
            _messenger->appendString(font000_2);
            _messenger->appendString(CENTER_2);
            _messenger->dispatchSelected(ALIGN_2);
            SetCellText(this, STWINFONT28, font000_2, text_0);
            SwitchCell(this, STWINFONT28, font000_2, DISPON_2);
            sprintf(playerBitsText, percent_d_3, igProperty_GetRecord(GetPlayer(this), BIT_5)->_data);
            SetCellText(this, STWINFONT27, font000_2, playerBitsText);
            static const CellNameRow playerCells = {{font001_2, font002_2, font003_2}};
            cellNamesInRow = playerCells;
            for (int i = 0; i < _playerNoList->_count; i++) {
                ::igObject *player = GetPlayer(this, _playerNoList->get(i));
                igSmartPointer<igObject> playerName(((igObjectList *)igProperty_GetRecordFolder(player, PLAYERNAME_3)->_data)->get(0), kRetainReference);
                _messenger->selectGroup(TEXTCTL_5);
                _messenger->appendString(STWINFONT14_2);
                _messenger->appendString(cellNamesInRow.v[i]);
                _messenger->appendObject(playerName.p);
                _messenger->dispatchSelected(TEXTSET_3);
                sprintf(rowBitsText, percent_d_3, igProperty_GetRecord(player, BIT_5)->_data);
                SetCellText(this, STWINFONT27, cellNamesInRow.v[i], rowBitsText);
            }
            {
                igSmartPointer<beNDMWStatusSelectE1> playerWin(beNDMWStatusSelectE1::_instantiateFromPool(WindowAllocator(this)));
                playerWin->bindContext(this, _insight, _playerNo, 0);
                _subWindow->append(playerWin.p);
                playerWin->_offsetPos.set(-121.0f, 109.0f, 0.0f);
                playerWin->_selectMax = _playerNoList->_count;
                playerWin->_startPoint = _receipt;
            }
            _nowProcKazu = CHILD_COUNT(this);
            SetStep2(this, _st2 + 1);
        }
        case 1:
            if (CHILD_COUNT(this) != _nowProcKazu) {
                if (_retCode == -1) {
                    SetStep0(this, _st0 + 1);
                    return;
                }
                _receipt = _retCode;
                switch (_receipt) {
                case 0:
                    presentModel(i_stcursor04, 0, SQ_OPEN00, (const char *)0, igVec3f(-121.0f, 109.0f, 0.0f));
                    break;
                case 1:
                    presentModel(i_stcursor04, 0, SQ_OPEN01, (const char *)0, igVec3f(-121.0f, 109.0f, 0.0f));
                    break;
                case 2:
                    presentModel(i_stcursor04, 0, SQ_OPEN02, (const char *)0, igVec3f(-121.0f, 109.0f, 0.0f));
                    break;
                }
                {
                    igSmartPointer<beNDMWShopSelect34> digitWin(beNDMWShopSelect34::_instantiateFromPool(WindowAllocator(this)));
                    digitWin->bindContext(this, _insight, _playerNo, 3);
                    _subWindow->append(digitWin.p);
                    digitWin->showPaddedDigits(_editBit, 1, font_03d);
                }
                _nowProcKazu = CHILD_COUNT(this);
                int held = igProperty_GetRecord(GetPlayer(this), BIT_5)->_data;
                if (held >= BIT_LIMIT) held = BIT_LIMIT;
                int room = BIT_LIMIT - igProperty_GetRecord(GetPlayer(this, _playerNoList->get(_receipt)), BIT_5)->_data;
                _editMax = held < room ? held : room;
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
                return;
            }
            break;
        case 2:
            if (CHILD_COUNT(this) == _nowProcKazu) {
                if (_retCode != -1) {
                    if (_st3 == _retCode) {
                        _messenger->sendNamed(SELECTCTRL_2, i_stcursor03, _playerNo, ISSELECTNOW);
                        if (_messenger->getBool(0) != 0) {
                            bePadData *pad = _padManager->getPadForPlayer(_playerNo);
                            int trigger = pad->_trigger;
                            int repeat = pad->_repeat;
                            int stick = pad->_lTrg | pad->_lRpt;
                            bool up = (stick & STICK_UP) || ((trigger | repeat) & 0x10);
                            bool down = (stick & STICK_DOWN) || ((trigger | repeat) & 0x40);
                            if (up || down) {
                                int step = 1;
                                int before = _editBit;
                                int digits = 7 - _retCode;
                                for (int i = digits; i > 1; i--) step *= 10;
                                if (up) {
                                    _editBit = _editBit + step;
                                    if (_editBit >= _editMax) _editBit = _editMax;
                                } else if (down) {
                                    _editBit = _editBit - step;
                                    if (_editBit <= 0) _editBit = 0;
                                }
                                if (_editBit != before) {
                                    ((beNDMWShopSelect34 *)_subWindow->get(0))->showPaddedDigits(_editBit, digits, font_03d);
                                    _messenger->selectGroup(SOUND_4);
                                    _messenger->appendString(CURSOR_MOVE);
                                    _messenger->dispatchSelected(PLAY_3);
                                    return;
                                }
                            }
                        }
                    } else {
                        ((beNDMWShopSelect34 *)_subWindow->get(0))->showPaddedDigits(_editBit, 7 - _retCode, font_03d);
                        _st3 = _retCode;
                        return;
                    }
                }
            } else {
                if (_retCode == -1 || _editBit <= 0) {
                    _messenger->sendNamed(MODELCTRL_3, i_stcursor04, 0, SQ_CLOSE_3);
                    SetStep2(this, 0);
                    return;
                }
                SwitchCell(this, STWINFONT29_3, font100_2, DISPOFF_2);
                ::igObject *sender = GetPlayer(this);
                int left = igProperty_GetRecord(sender, BIT_5)->_data - _editBit;
                igProperty_GetRecord(sender, BIT_5)->_data = left;
                ::igObject *receiver = GetPlayer(this, _playerNoList->get(_receipt));
                int carried = igProperty_GetRecord(receiver, BIT_5)->_data;
                int sum = carried + _editBit;
                igProperty_GetRecord(receiver, BIT_5)->_data = sum;
                SetStep2(this, _st2 + 1);
                return;
            }
            break;
        case 3: {
            {
                igSmartPointer<beNDMWShopSelect00> doneWin(beNDMWShopSelect00::_instantiateFromPool(WindowAllocator(this)));
                doneWin->bindContext(this, _insight, _playerNo, 0);
                _subWindow->append(doneWin.p);
                runMessageScript(txt_status_lua_2, 0x85);
            }
            _nowProcKazu = CHILD_COUNT(this);
            SetStep2(this, _st2 + 1);
            return;
        }
        case 4:
            if (CHILD_COUNT(this) != _nowProcKazu) {
                SwitchCell(this, STWINFONT29_3, font000_2, DISPOFF_2);
                SendSubWindowCommand(this, UPDATE);
                _messenger->sendNamed(MODELCTRL_3, i_stcursor04, 0, SQ_CLOSE_3);
                SetStep2(this, 0);
                return;
            }
            break;
        }
        break;
    case 2: {
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        int i = 0;
        SetStep0(this, _st0 + 1);
        for (; i < 7; i++) {
            sprintf(clearCellText, font_03d, i);
            SwitchCell(this, STWINFONT28, clearCellText, DISPOFF_2);
        }
        return;
    }
    case 3:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

void beNDMWStatusCtrlSkill::update() {
    switch (_st0) {
    case 0:
        presentModelAtOrigin(i_sttitle, 0, SQ_OPEN_5, 0);
        runMessageScript(txt_status_lua_2, 90);
        _skillMenu = 0;
        SetStep0(this, _st0 + 1);
    case 1:
        switch (_st1) {
        case 0: {
            igSmartPointer<beNDMWStatusSelect01> wr(beNDMWStatusSelect01::_instantiateFromPool(WindowAllocator(this)));
            wr->bindContext(this, _insight, _playerNo, 91);
            _subWindow->append(wr.p);
            wr->_startPoint = _skillMenu;
            wr->queueText(STWINFONT29_3, g_statusFontNames[0], space, LEFT_3);

        }
            _nowProcKazu = CHILD_COUNT(this);
            SetStep1(this, _st1 + 1);
        case 1:
            if (_retCode != -1)
                runMessageScript(txt_status_lua_2, _retCode + 98);
            SetStep1(this, _st1 + 1);
            _st3 = _retCode;
        case 2:
            if (CHILD_COUNT(this) == _nowProcKazu) {
                if (_retCode != -1 && _st3 != _retCode) {
                    SetStep1(this, 1);
                }
            } else
            switch (_retCode) {
            case 0:
                _shinkaCtrl->setup(_insight, _playerNo);
                if (_shinkaCtrl->_list->_count > 8)
                    _maxPage = 2;
                else
                    _maxPage = 1;
                _nowPage = 0;
                _cursor = 0;
            case 1:
            case 2:
                _skillMenu = _retCode;
                SetStep1(this, 3);
                break;
            default:
                SetStep0(this, _st0 + 1);
                break;
            }
            break;
        case 3:
            switch (_st2) {
            case 0: {
                void *model;
                switch (_skillMenu) {
                default: {
                    if (_maxPage > 1)
                        model = SQ_BWINONOPEN;
                    else
                        model = SQ_BWINOFFOPEN;
                    presentPageArrows(igVec3f(-146.0f, 65.0f, 0.0f), igVec3f(127.0f, 65.0f, 0.0f));
                    break;
                }
                case 1:
                    model = SQ_BWINOFFOPEN;
                    break;
                case 2:
                    model = SQ_WAZAOPEN;
                    break;
                }
                presentModelAtOrigin(i_stfolder, 0, (const char *)model, SQ_CLOSE_3);
                igSmartPointer<beNDMWStatusSelectE1> wr(beNDMWStatusSelectE1::_instantiateFromPool(WindowAllocator(this)));
                wr->bindContext(this, _insight, _playerNo, 0);
                _subWindow->append(wr.p);
                wr->_offsetPos.set(-121.0f, 128.0f, 0.0f);
                wr->_startPoint = 0;
                _textCloseTypeList->append(STWINFONT13);
                _textCloseNameList->append(g_statusFontNames[0]);
                runMessageScript(txt_status_lua_2, _skillMenu + 95);
                switch (_skillMenu) {
                case 0: {
                    int n;
                    int i;
                    igObjectList *sl = (igObjectList *)_shinkaCtrl->_list;
                    if (_maxPage > 1) {
                        n = 8;
                        queueText(STWINFONT24, g_statusFontNames[0], space, CENTER_2);
                        queueText(STWINFONT24, g_statusFontNames[1], space, CENTER_2);
                    } else {
                        if (sl->_count == 0) n = 2; else n = sl->_count;
                    }
                    for (i = 0; i < n; i++) {
                        queueText(STWINFONT14_2, g_statusFontNames[i], space, LEFT_3);
                        queueText(STWINFONT42, g_statusFontNames[i], space, LEFT_3);
                        queueText(STWINFONT18, g_statusFontNames[i], space, RIGHT_2);
                    }
                    refreshText(1, 0);
                    wr->_selectMax = n;
                    break;
                }
                case 1: {
                    ::igObject *player;
                    igIntList *recs;
                    int level;
                    int limit;
                    int i;
                    char buf[24];
                    player = GetPlayer(this);
                    recs = (igIntList *)igProperty_GetRecordIntList(player, SKILL_2)->_data;
                    level = igProperty_GetRecord(player, LEVEL_3)->_data;
                    limit = SkillLimitForLevel(level);
                    for (i = 0; i < recs->_count; i++) {
                        _textCloseTypeList->append(STWINFONT14_2);
                        _textCloseNameList->append(g_statusFontNames[i]);
                        sprintf(buf, percent_d_3, recs->get(i));
                        queueText(STWINFONT18, g_statusFontNames[i], buf, RIGHT_2);
                        _messenger->selectGroup(TEXTCTL_5);
                        _messenger->appendString(STWINFONT14_2);
                        _messenger->appendString(g_statusFontNames[i]);
                        if (recs->get(i) >= limit) {
                            _messenger->appendVec3(igVec3f(0.9f, 0.4f, 0.2f));
                            _messenger->dispatchSelected(COLOR);
                        } else {
                            _messenger->dispatchSelected(DEFAULTCOLOR_2);
                        }
                    }
                    runMessageScript(txt_status_lua_2, 101);
                    wr->_selectMax = recs->_count;
                    break;
                }
                case 2: {
                    igObjectList *recs;
                    int ctx;
                    int i;
                    int n;
                    recs = (igObjectList *)igProperty_GetRecordFolder(GetPlayer(this), WAZALIST_2)->_data;
                    ctx = (int)_insight->getManagerByType(beNDMWStatus::getClassMeta());
                    for (i = 0; i < recs->_count; i++) {
                        queueText(STWINFONT14_2, g_statusFontNames[i], beNDMWItemBase_GetRecordString((::beNDMWItemBase *)recs->get(i), (::beNDMWStatus *)ctx, NAME_3), LEFT_3);
                    }
                    n = *(unsigned *)&recs->_count;
                    if (n == 0)
                        wr->_selectMax = 1;
                    else
                        wr->_selectMax = n;
                    break;
                }
                }
                queueText(STWINFONT29_3, g_statusFontNames[0], space, LEFT_3);

            }
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
                _retCode = 0;
            case 1:
                if (_retCode != -1)
                    refreshText(0, 1);
                SetStep2(this, _st2 + 1);
                _st3 = _retCode;
            case 2: {
                int n = _subWindow->_count;
                if (n == _nowProcKazu) {
                    if (_retCode != -1) {
                        if (_st3 != _retCode) {
                            SetStep2(this, 1);
                        } else
                        if (_skillMenu == 0) {
                            beNDMWStatusSelectE1 *found;
                            found = findChild<beNDMWStatusSelectE1>(*this);
                            if (found) {
                                bool ok = false;
                                if (found->canRequestFO2TOP()) {
                                    if (prevPage())
                                        ok = true;
                                    else if (nextPage())
                                        ok = true;
                                }
                                if (ok) {
                                    SetStep0(found, 4);
                                    switch (_nowPage) {
                                    default:
                                        found->_selectMax = 8;
                                        break;
                                    case 1:
                                        found->_selectMax = _shinkaCtrl->_list->_count - 8;
                                        break;
                                    }
                                    SetStep2(this, 1);
                                    _retCode = 0;
                                    refreshText(1, 0);
                                }
                            }
                        }
                    }
                } else {
                    if (_skillMenu == 1) {
                        int i;
                        for (i = 0; i < 9; i++) {
                            _messenger->selectGroup(TEXTCTL_5);
                            _messenger->appendString(STWINFONT14_2);
                            _messenger->appendString(g_statusFontNames[i]);
                            _messenger->dispatchSelected(DEFAULTCOLOR_2);
                        }
                    }
                    playQueuedModelClose();
                    _modelCloseInfoNameList->removeAll();
                    _modelCloseRamNoList->removeAll();
                    _modelCloseSeqNameList->removeAll();
                    clearQueuedText();
                    _retCode = _skillMenu;
                    SetStep1(this, 0);
                }
                break;
            }
            }
            break;
        }
        break;
    case 2:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        SetStep0(this, _st0 + 1);
        sendModelSequence(i_sttitle, 0, SQ_CLOSE_3);
        _messenger->selectGroup(TEXTCTL_5);
        _messenger->appendString(STWINFONT12);
        _messenger->appendString(g_statusFontNames[0]);
        _messenger->appendString(DISPOFF_2);
        _messenger->dispatchSelected(SWITCH_4);
        return;
    case 3:
        if (pollCloseComplete())
            _isRun = 0;
        break;
    }
}

void beNDMWStatusCtrlSkill::refreshText(int refreshRows, int refreshDescription) {
    char level[28];
    char page[4];
    if (_retCode != -1) {
        if (refreshRows != 0) {
            igObjectList *evolutions = (igObjectList *)_shinkaCtrl->_list;
            for (int row = 0; row < 8; row++) {
                int index = row + _nowPage * 8;
                const char *onOff;
                if (evolutions->_count > 0 && index < evolutions->_count) {
                    const char *name = (const char *)((::beNDMWShinkaObject *)evolutions->get(index))->_name;
                    _messenger->selectGroup(TEXTCTL_5);
                    _messenger->appendString(STWINFONT14_2);
                    _messenger->appendString(g_statusFontNames[row]);
                    _messenger->appendString(name);
                    _messenger->dispatchSelected(TEXTSET_3);
                    _messenger->selectGroup(TEXTCTL_5);
                    _messenger->appendString(STWINFONT42);
                    _messenger->appendString(g_statusFontNames[row]);
                    _messenger->appendString(Lv);
                    _messenger->dispatchSelected(TEXTSET_3);
                    sprintf(level, percent_d_3, ((::beNDMWShinkaObject *)evolutions->get(index))->_level);
                    _messenger->selectGroup(TEXTCTL_5);
                    _messenger->appendString(STWINFONT18);
                    _messenger->appendString(g_statusFontNames[row]);
                    _messenger->appendString(level);
                    _messenger->dispatchSelected(TEXTSET_3);
                    onOff = DISPON_2;
                } else {
                    onOff = DISPOFF_2;
                }
                _messenger->selectGroup(TEXTCTL_5);
                _messenger->appendString(STWINFONT14_2);
                _messenger->appendString(g_statusFontNames[row]);
                _messenger->appendString(onOff);
                _messenger->dispatchSelected(SWITCH_4);
                _messenger->selectGroup(TEXTCTL_5);
                _messenger->appendString(STWINFONT42);
                _messenger->appendString(g_statusFontNames[row]);
                _messenger->appendString(onOff);
                _messenger->dispatchSelected(SWITCH_4);
                _messenger->selectGroup(TEXTCTL_5);
                _messenger->appendString(STWINFONT18);
                _messenger->appendString(g_statusFontNames[row]);
                _messenger->appendString(onOff);
                _messenger->dispatchSelected(SWITCH_4);
            }
            if (_maxPage > 1) {
                page[1] = 0;
                page[0] = _nowPage + '1';
                _messenger->selectGroup(TEXTCTL_5);
                _messenger->appendString(STWINFONT24);
                _messenger->appendString(g_statusFontNames[0]);
                _messenger->appendString(page);
                _messenger->dispatchSelected(TEXTSET_3);
                page[0] = _maxPage + '0';
                _messenger->selectGroup(TEXTCTL_5);
                _messenger->appendString(STWINFONT24);
                _messenger->appendString(g_statusFontNames[1]);
                _messenger->appendString(page);
                _messenger->dispatchSelected(TEXTSET_3);
            }
        }
        if (refreshDescription != 0) {
            switch (_skillMenu) {
            case 0: {
                _messenger->sendNamed(DATABASE_7, shinka_3, 0, GETDATABASE_7);
                ::beDataBase *database = (::beDataBase *)_messenger->getObject(0);
                igObjectList *evolutions = (igObjectList *)_shinkaCtrl->_list;
                int index = RowIndex(_nowPage * 8, _retCode);
                if (evolutions->_count > 0 && index < evolutions->_count) {
                    const char *text = (const char *)beDataBase_GetRecordString(database, ((::beNDMWShinkaObject *)evolutions->get(index))->_id, EXPLANATION);
                    _messenger->selectGroup(TEXTCTL_5);
                    _messenger->appendString(STWINFONT29_3);
                    _messenger->appendString(g_statusFontNames[0]);
                    _messenger->appendString(text);
                    _messenger->dispatchSelected(TEXTSET_3);
                }
                break;
            }
            case 1:
                runMessageScript(txt_status_lua_2, _retCode + 111);
                break;
            case 2: {
                beNDMWItemBaseList *techniques = (beNDMWItemBaseList *)igProperty_GetRecordFolder(GetPlayer(this), WAZALIST_2)->_data;
                const char *text = beNDMWItemBase_GetRecordString(((::beNDMWItemBase **)techniques->_data)[_retCode], (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()), TXT_2);
                _messenger->selectGroup(TEXTCTL_5);
                _messenger->appendString(STWINFONT29_3);
                _messenger->appendString(g_statusFontNames[0]);
                _messenger->appendString(text);
                _messenger->dispatchSelected(TEXTSET_3);
                break;
            }
            }
        }
    }
}

void beNDMWStatusSubMenu::update() {
    ModelNameTable tq;
    igVec3f vec;
    CellNameRow names;
    switch (_st0) {
    case 0: {
        static const ModelNameTable models = {{SQ_OPEN00, SQ_OPEN01, SQ_OPEN02, SQ_OPEN03, SQ_OPEN04, SQ_OPEN05, SQ_OPEN06, SQ_OPEN07, SQ_OPEN08, SQ_OPEN09, SQ_OPEN10, SQ_OPEN11}};
        tq = models;

        presentModel(i_stcursor04, 0, tq.v[_entCode % 12], SQ_CLOSE_3, igVec3f(-121.0f, 128.0f, 0.0f));
        presentModelAtOrigin(i_stmenu02, 0, SQ_3LINEOPEN, SQ_CLOSE_3);
        _textCloseTypeList->append(STWINFONT26);
        _textCloseNameList->append(g_statusFontNames[0]);
        _textCloseTypeList->append(STWINFONT26);
        _textCloseNameList->append(g_statusFontNames[1]);
        _textCloseTypeList->append(STWINFONT26);
        _textCloseNameList->append(g_statusFontNames[2]);
        runMessageScript(txt_status_lua_2, 0x43);

        { igSmartPointer<beNDMWStatusSelectE1> menuWin(beNDMWStatusSelectE1::_instantiateFromPool(WindowAllocator(this)));
            menuWin->bindContext(this, _insight, _playerNo, 0);
            _subWindow->append(menuWin.p);
            menuWin->_selectMax = 3;
            menuWin->_offsetPos.set(115.0f, 145.0f, 0.0f);
            menuWin->_startPoint = 0;
        }
        _nowProcKazu = CHILD_COUNT(this);
        SetStep0(this, _st0 + 1);
        SetStep1(this, 0);
    }
    case 1:
        switch (_st1) {
        case 0:
            if (CHILD_COUNT(this) == _nowProcKazu) break;
            switch (_retCode) {
            case 0: SetStep1(this, 1); return;
            case 1: SetStep1(this, 2); return;
            case 2: SetStep1(this, 3); return;
            default: SetStep0(this, _st0 + 1); return;
            }
            break;
        case 1:
            switch (_st2) {
            case 0: {

                ::beDataObjObjectList *rec;
                ::beNDMWItemBase *item;
                int ctx;

                { igSmartPointer<beNDMWShopSelect00> messageWin(beNDMWShopSelect00::_instantiateFromPool(WindowAllocator(this)));
                    messageWin->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(messageWin.p);
                    messageWin->_textCloseTypeList->append(STWINFONT29_3);
                    messageWin->_textCloseNameList->append(font000_2);
                    rec = igProperty_GetRecordFolder(GetPlayer(this), DEVICEFOLDER_3);
                    item = (::beNDMWItemBase *)((igObjectList *)rec->_data)->get(_selectDevice);
                    ctx = (int)_insight->getManagerByType(beNDMWStatus::getClassMeta());
                    if (item->_isEquip != 0) {
                        messageWin->runMessageScript(txt_status_lua_2, 0x90);
                        SetStep2(this, 0xA);
                    } else if ((item->_kindNo == 0) == 1 && !(beNDMWItemBase_GetRecordBool(item, (::beNDMWStatus *)ctx, ISHAKAI) & 0xFF)) {
                        messageWin->runMessageScript(txt_status_lua_2, 0x91);
                        SetStep2(this, 0xA);
                    } else {
                        messageWin->runMessageScript(txt_status_lua_2, 0x4E);
                        SetStep2(this, _st2 + 1);
                    }
                }
                _nowProcKazu = CHILD_COUNT(this);
            }
            case 1:
                if (CHILD_COUNT(this) != _nowProcKazu) {

                    { igSmartPointer<beNDMWStatusSelectE0> yesNoWin(beNDMWStatusSelectE0::_instantiateFromPool(WindowAllocator(this)));
                        yesNoWin->bindContext(this, _insight, _playerNo, 0x4F);
                        _subWindow->append(yesNoWin.p);
                        yesNoWin->_selectMax = 2;
                    }
                    _nowProcKazu = CHILD_COUNT(this);
                    SetStep2(this, _st2 + 1);
                case 2:
                    if (CHILD_COUNT(this) != _nowProcKazu) {
                        if (_retCode == 0) {
                            ::beDataObjObjectList *rec;
                            rec = igProperty_GetRecordFolder(GetPlayer(this), DEVICEFOLDER_3);
                            LIST_REMOVE((igObjectList *)rec->_data, _selectDevice)
                        }
                    default:
                        if (CHILD_COUNT(this) != _nowProcKazu) {
                            SetStep0(this, _st0 + 1);
                            return;
                        }
                    }
                }
                break;
            }
            break;
        case 2: {
            ::igObject *player = GetPlayer(this);
            beNDMWItemBaseList *folder = (beNDMWItemBaseList *)igProperty_GetRecordFolder(player, DEVICEFOLDER_3)->_data;
            {
                igSmartPointer<beNDMWItemBaseList> keptItems(beNDMWItemBaseList::_instantiateFromPool(WindowAllocator(this)));
                beNDMWItemBaseList *powerSocket = (beNDMWItemBaseList *)igProperty_GetRecordFolder(player, POWERSOCKET_3)->_data;
                beNDMWItemBaseList *mainSlot = (beNDMWItemBaseList *)igProperty_GetRecordFolder(player, MAINSLOT_3)->_data;
                beNDMWItemBaseList *subSlot = (beNDMWItemBaseList *)igProperty_GetRecordFolder(player, SUBSLOT_3)->_data;
                beNDMWItemBaseList *powerPocket = (beNDMWItemBaseList *)igProperty_GetRecordFolder(player, POWERPOCKET_3)->_data;
                beNDMWItemBaseList *mainPocket = (beNDMWItemBaseList *)igProperty_GetRecordFolder(player, MAINPOCKET_3)->_data;
                sortByRecordNo(igSmartPointer<beNDMWItemBaseList>(folder, kRetainReference));
                AppendBoth(keptItems, powerSocket, powerPocket);
                AppendBoth(keptItems, mainSlot, mainPocket);
                for (int i = 0; i < subSlot->_count; i++) {
                    beNDMWItemBase *item = subSlot->get(i);
                    if (item != 0) keptItems->append(item);
                }
                for (int i = 0; i < keptItems->_count; i++) {
                    folder->removeByValue(keptItems->get(i), 0);
                }
                igSmartPointer<beNDMWItemBaseList> kind0Items(beNDMWItemBaseList::_instantiateFromPool(WindowAllocator(this)));
                igSmartPointer<beNDMWItemBaseList> kind1Items(beNDMWItemBaseList::_instantiateFromPool(WindowAllocator(this)));
                igSmartPointer<beNDMWItemBaseList> kind2Items(beNDMWItemBaseList::_instantiateFromPool(WindowAllocator(this)));
                igSmartPointer<beNDMWItemBaseList> kind3Items(beNDMWItemBaseList::_instantiateFromPool(WindowAllocator(this)));
                if (folder->_count > 0) do {
                    beNDMWItemBase *item = folder->get(0);
                    if (item->_kindNo == 0) {
                        kind0Items->append(item);
                    } else if (item->_kindNo == 1) {
                        kind1Items->append(item);
                    } else if (item->_kindNo == 2) {
                        kind2Items->append(item);
                    } else if (item->_kindNo == 3) {
                        kind3Items->append(item);
                    } else {
                        _insight->getManagerByType(beNDMWStatus::getClassMeta());
                    }
                    LIST_REMOVE(folder, 0)
                } while (folder->_count > 0);
                sortByRevision(kind0Items);
                sortByRevision(kind1Items);
                sortByRevision(kind2Items);
                sortByRecordNo(kind3Items);
                while (keptItems->_count > 0) {
                    folder->append(keptItems->get(0));
                    LIST_REMOVE(keptItems, 0)
                }
                while (kind0Items->_count > 0) {
                    folder->append(kind0Items->get(0));
                    LIST_REMOVE(kind0Items, 0)
                }
                while (kind1Items->_count > 0) {
                    folder->append(kind1Items->get(0));
                    LIST_REMOVE(kind1Items, 0)
                }
                while (kind2Items->_count > 0) {
                    folder->append(kind2Items->get(0));
                    LIST_REMOVE(kind2Items, 0)
                }
                while (kind3Items->_count > 0) {
                    folder->append(kind3Items->get(0));
                    LIST_REMOVE(kind3Items, 0)
                }
            }
            SetStep0(this, _st0 + 1);
            return;
        }
        case 3:
            switch (_st2) {
            case 0: {
                int i;
                int index;
                ::beNDMWItemBase *item;
                igDataList *others;
                ::beNDMWStatus *ctx;
                bool flag;
                beNDMWItemBaseList *devices = (beNDMWItemBaseList *)igProperty_GetRecordFolder(GetPlayer(this), DEVICEFOLDER_3)->_data;
                item = (::beNDMWItemBase *)devices->get(_selectDevice);
                ctx = (::beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
                for (i = 0; i < 4; i++) {
                    if (igProperty_GetRecordByte(GetPlayer(this, i), ISUSE_7)->_data != 0 && i != _playerNo) {
                        /* matching construct: register order — the append's index is a local of the function, not of append() */
                        index = _playerNoList->_count;
                        others = (igDataList *)_playerNoList.p;
                        if (index < others->_capacity) others->_count = ListCount(others) + 1;
                        else others->resizeAndSetCount(index + 1, 4);
                        ((int *)others->_data)[index] = i;
                    }
                }
                flag = false;
                if (item->_isEquip != 0) {
                    flag = true;
                    _st3 = 0x92;
                } else if (!(beNDMWItemBase_GetRecordBool(item, ctx, ISJYOUDO) & 0xFF)) {
                    flag = true;
                    _st3 = 0x93;
                } else if (_playerNoList->_count == 0) {
                    flag = true;
                    _st3 = 0x94;
                }
                if (flag) {

                    { igSmartPointer<beNDMWShopSelect00> refusalWin(beNDMWShopSelect00::_instantiateFromPool(WindowAllocator(this)));
                        refusalWin->bindContext(this, _insight, _playerNo, 0);
                        _subWindow->append(refusalWin.p);
                        refusalWin->runMessageScript(txt_status_lua_2, _st3);
                        _nowProcKazu = CHILD_COUNT(this);
                        SetStep2(this, 4);
                    }
                } else {
                    beNDMWWindow *win;
                    win = (beNDMWWindow *)_deviceFolderList.p;
                    if (win != 0) {
                        win->_st0 = 2;
                        win->_st3 = 0;
                        win->_st2 = 0;
                        win->_st1 = 0;
                        sendModelSequence(i_stcursor04, 0, SQ_CLOSE_3);
                        SetStep2(this, _st2 + 1);
                    } else {
                        SetStep0(this, _st0 + 1);
                    }
                    clearQueuedText();
                    return;
                }
                break;
            }
            case 1:
                if (_deviceFolderList->pollCloseComplete()) {
                    int cnt;
                    ::beDataObjObjectList *rec;
                    ::beNDMWItemBase *item;
                    int i;
                    beNDMWLoadIntf2_igObject_Retain(0);
                    beNDMWLoadIntf2_igObject_Release((::igObject *)_deviceFolderList.p);
                    _deviceFolderList.p = 0;
                    cnt = _playerNoList->_count;
                    switch (cnt) {
                    case 1:
                    default:
                        presentModelAtOrigin(i_stmenu02, 0, SQ_1CHIPOPEN, SQ_CLOSE_3);
                        break;
                    case 2:
                        presentModelAtOrigin(i_stmenu02, 0, SQ_2CHIPOPEN, SQ_CLOSE_3);
                        break;
                    case 3:
                        presentModelAtOrigin(i_stmenu02, 0, SQ_3CHIPOPEN, SQ_CLOSE_3);
                        break;
                    }
                    _textCloseTypeList->append(STWINFONT39);
                    _textCloseNameList->append(font000_2);
                    runMessageScript(txt_status_lua_2, 0x49);
                    rec = igProperty_GetRecordFolder(GetPlayer(this), DEVICEFOLDER_3);
                    {
                        igObjectList *dl = (igObjectList *)rec->_data;
                        int cx = (int)_insight->getManagerByType(beNDMWStatus::getClassMeta());
                        item = (::beNDMWItemBase *)dl->get(_selectDevice);
                        queueText(STWINFONT14_2, font000_2, (const char *)beNDMWItemBase_GetRecordString(item, (::beNDMWStatus *)cx, NAME_3), LEFT_3);
                    }
                    beNDMWItemBase_GetRevisionColor(&vec, item);
                    _messenger->selectGroup(TEXTCTL_5);
                    _messenger->appendString(STWINFONT14_2);
                    _messenger->appendString(font000_2);
                    _messenger->appendVec3(igVec3f(vec[0], vec[1], vec[2]));
                    _messenger->dispatchSelected(COLOR);
                    static const CellNameRow playerCells = {{font001_2, font002_2, font003_2}};
                    names = playerCells;
                    for (i = 0; i < _playerNoList->_count; i++) {
                        int pno = _playerNoList->get(i);
                        ::igObject *player;
                        igObjectList *folder;
                        igObjectList *lst;
                        int c;
                        player = GetPlayer(this, pno);
                        folder = (igObjectList *)igProperty_GetRecordFolder(player, DEVICEFOLDER_3)->_data;
                        lst = (igObjectList *)igProperty_GetRecordFolder(player, PLAYERNAME_3)->_data;
                        if (lst->_count > 0) {
                            igSmartPointer<igObject> firstDevice(lst->get(0), kRetainReference);
                            queueObjectText(STWINFONT14_2, names.v[i], firstDevice, LEFT_3);
                        }
                        c = folder->_count;
                        _playerDeviceCnt->append(c);
                    }
                    SetStep2(this, _st2 + 1);
                    return;
                }
                break;
            case 2: {

                { igSmartPointer<beNDMWStatusSelectE1> playerWin(beNDMWStatusSelectE1::_instantiateFromPool(WindowAllocator(this)));
                    playerWin->bindContext(this, _insight, _playerNo, 0);
                    _subWindow->append(playerWin.p);
                    playerWin->_offsetPos.set(-121.0f, 109.0f, 0.0f);
                    playerWin->_selectMax = _playerNoList->_count;
                    playerWin->_startPoint = _receipt;
                }
                _nowProcKazu = CHILD_COUNT(this);
                SetStep2(this, _st2 + 1);
            }
            case 3:
                if (CHILD_COUNT(this) != _nowProcKazu) {

                    if (_retCode == -1) {
                        SetStep0(this, _st0 + 1);
                        return;
                    }

                    { igSmartPointer<beNDMWShopSelect00> resultWin(beNDMWShopSelect00::_instantiateFromPool(WindowAllocator(this)));
                        resultWin->bindContext(this, _insight, _playerNo, 0);
                        _subWindow->append(resultWin.p);
                        _nowProcKazu = CHILD_COUNT(this);
                        SetStep2(this, _st2 + 1);
                        _st3 = -1;
                        resultWin->_textCloseTypeList->append(STWINFONT29_3);
                        resultWin->_textCloseNameList->append(g_statusFontNames[0]);
                        _receipt = _retCode;
                        if (_playerDeviceCnt->get(_receipt) >= 0x24) {
                            resultWin->runMessageScript(txt_status_lua_2, 0x95);
                        } else {
                            ::beDataObjObjectList *rec;
                            igObjectList *l;

                            int idx, val;
                            resultWin->runMessageScript(txt_status_lua_2, 0x83);
                            l = (igObjectList *)igProperty_GetRecordFolder(GetPlayer(this), DEVICEFOLDER_3)->_data;
                            igSmartPointer<beNDMWItemBase> movedItem((beNDMWItemBase *)l->get(_selectDevice), kRetainReference);
                            idx = _selectDevice;
                            LIST_REMOVE(l, idx)
                            val = _playerNoList->get(_receipt);
                            ((Gap::Core::igObjectList *)(igProperty_GetRecordFolder(GetPlayer(this, val), DEVICEFOLDER_3)->_data))->append(movedItem.p);
                        }
                        switch (_retCode) {
                        case 0: {
                            presentModel(i_stcursor04, 0, SQ_OPEN00, (const char *)0, igVec3f(-121.0f, 109.0f, 0.0f));
                            break;
                        }
                        case 1: {
                            presentModel(i_stcursor04, 0, SQ_OPEN01, (const char *)0, igVec3f(-121.0f, 109.0f, 0.0f));
                            break;
                        }
                        case 2: {
                            presentModel(i_stcursor04, 0, SQ_OPEN02, (const char *)0, igVec3f(-121.0f, 109.0f, 0.0f));
                            break;
                        }
                        }
                    }
                }
                break;
            case 4:
            default:
                if (CHILD_COUNT(this) != _nowProcKazu) {
                    int keep;
                    _messenger->sendNamed(MODELCTRL_3, i_stcursor04, 0, SQ_CLOSE_3);
                    keep = _st3;
                    SetStep0(this, _st0 + 1);
                    _st3 = keep;
                    return;
                }
                break;
            }
            break;
        default:
            break;
        }
        break;
    case 2:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        if (_st3 == -1) {
            _messenger->selectGroup(TEXTCTL_5);
            _messenger->appendString(STWINFONT14_2);
            _messenger->appendString(font000_2);
            _messenger->dispatchSelected(DEFAULTCOLOR_2);
        }
        SetStep0(this, _st0 + 1);
        return;
    case 3:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* Sorts the items by revision, highest first: the best remaining one moves to a scratch list until none
 * is left, and the scratch list moves back. The placeholder records (kind 0 record 276, kind 1 record 31,
 * kind 2 record 44) then go to the end. */
void beNDMWStatusSubMenu::sortByRevision(igSmartPointer<beNDMWItemBaseList> items) {
    igSmartPointer<beNDMWItemBaseList> sorted(beNDMWItemBaseList::_instantiateFromPool(WindowAllocator(this)));
    while (items->getCount() > 0) {
        beNDMWItemRevisionBase *best = (beNDMWItemRevisionBase *)items->get(0);
        for (int i = 1; i < items->getCount(); i++) {
            beNDMWItemRevisionBase *item = (beNDMWItemRevisionBase *)items->get(i);
            if (item->_revision > best->_revision) best = item;
        }
        sorted->append(best);
        items->removeByValue(best, 0);
    }
    items->removeAll();
    while (sorted->getCount() > 0) {
        items->append(sorted->get(0));
        sorted->remove(0);
    }
    for (int i = items->getCount() - 1; i > -1; i--) {
        beNDMWItemBase *item = items->get(i);
        if ((item->_kindNo == 0 && item->_recNo == 276) || (item->_kindNo == 1 && item->_recNo == 31) || (item->_kindNo == 2 && item->_recNo == 44)) {
            items->append(item);
            items->remove(i);
        }
    }
}

/* Sorts the items by record number, lowest first, the same way. */
void beNDMWStatusSubMenu::sortByRecordNo(igSmartPointer<beNDMWItemBaseList> items) {
    igSmartPointer<beNDMWItemBaseList> sorted(beNDMWItemBaseList::_instantiateFromPool(WindowAllocator(this)));
    while (items->getCount() > 0) {
        beNDMWItemBase *best = (beNDMWItemBase *)items->get(0);
        for (int i = 1; i < items->getCount(); i++) {
            beNDMWItemBase *item = (beNDMWItemBase *)items->get(i);
            if (item->_recNo < best->_recNo) best = item;
        }
        sorted->append(best);
        items->removeByValue(best, 0);
    }
    items->removeAll();
    while (sorted->getCount() > 0) {
        items->append(sorted->get(0));
        sorted->remove(0);
    }
}

}
}
