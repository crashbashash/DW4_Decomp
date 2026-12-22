#include "dw4/core/igUnsignedCharList.h"
#include "dw4/game/beDataObjBool.h"
#include "dw4/game/beDataObjBoolList.h"
#include "dw4/game/beDataObjInt.h"
#include "dw4/game/beDataObjIntList.h"
#include "dw4/game/beDataObjObjectList.h"
#include "dw4/game/beDataObjStringList.h"
#include "dw4/game/ndmw/beNDMWItemBlueArmor.h"
#include "dw4/game/ndmw/beNDMWShopSelect00.h"
#include "dw4/game/ndmw/beNDMWShopSelect34.h"
#include "dw4/game/ndmw/beNDMWShopSelect52.h"
#include "dw4/game/ndmw/beNDMWStatus.h"
#include "dw4/game/ndmw/beNDMWStatusCtrl00.h"
#include "dw4/game/ndmw/beNDMWStatusCtrlBit.h"
#include "dw4/game/ndmw/beNDMWStatusCtrlD0.h"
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
#include "dw4/game/ndmw/itemKind.h"
#include "dw4/game/gameLimits.h"
#include "dw4/game/padBits.h"
/* matching construct: igObjectList::set keeps the item in s3 instead of retail's s4 (previewSocketSwap, words 62 and 94); the
 * item read inside its retain test gives s4 */
#define SET_ITEM(index, holder) { \
    beNDMWItemBase *item; \
    int at = (index); \
    igObjectList *list = _powerSocket; \
    igObject::ref(item = (holder).p); \
    igObject::release(list->get(at)); \
    if (list->getCount() != 0 && at >= 0 && at < list->getCount()) ((beNDMWItemBase **)list->_data)[at] = item; }
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/listAppend.h"
#include "dw4/game/ndmw/beNDMWGameRam.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2.h"
#include "dw4/game/ndmw/beNDMWWindow.h"
#include "dw4/game/ndmw/windowMessages.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igStringObj.h"
#include "dw4/game/stateSteps.h"
#include "dw4/game/ndmw/shopMessages.h"
#include "dw4/game/ndmw/statusMessages.h"
#include "dw4/game/ndmw/textFields.h"
#include <stdio.h>
#include <string.h>

/* The cells of a text field, one for each row. */
static const char *g_statusFontNames[12] = {
    "font000", "font001", "font002", "font003", "font004", "font005",
    "font006", "font007", "font008", "font009", "font010", "font011",
};
namespace Gap {
namespace Bec {

extern "C" void **ObjectRef_AssignRetained(void **slot, igObject *object);

/* _st3 of a list before it has described or previewed a row. */
enum { NO_ROW_SHOWN = 999 };

/* The list index of a row shown on a page: the index of the page's first entry plus the row. */
static inline int RowIndex(int pageBase, int row) { return pageBase + row; }
/* matching construct: list->remove(index) in beNDMWStatusSubMenu::update is 9640 bytes against retail's 9304: retail is past
 * the inline budget of 10000 nodes there and leaves the three calls inside remove() out of line. This function has used about
 * 8000 when it reaches them, 8570 with an accessor for every field, so the calls are written here. */
#define LIST_REMOVE(from, at) { \
    igObjectList *list = (from); \
    int index = (at); \
    beNDMWLoadIntf2_igObject_Release((igObject *)beNDMWLoadIntf2_igObjectList_Get(list, index)); \
    beNDMWGameRam_igObjectList_Remove((igObjectList *)list, index); \
    ((igObject **)list->_data)[list->getCount()] = 0; }

struct CellNameRow { const char *v[3]; };
struct ModelNameTable { const char *v[12]; };

/* How far a skill can rise at a character level; the skill page shows one that has got there in another colour. The game keeps to the same
 * formula where an attack raises a skill (skillLimit in beNDMWGameRam.cpp). */
static inline int SkillLimitForLevel(int level)
{
    int limit = level < 37 ? level * 30 : level < 108 ? level * 20 + 360 : level < 228 ? level * 10 + 1430 : level * 8 + 1884;
    return limit;
}
/* Appends the items of the first list; the second list's follow its first item. */
static inline void AppendBoth(const igSmartPointer<beNDMWItemBaseList> &items, beNDMWItemBaseList *first, beNDMWItemBaseList *second)
{
    for (int i = 0; i < first->getCount(); i++) {
        beNDMWItemBase *item = first->get(i);
        if (item != 0) items->append(item);
        if (i == 0) {
            for (int j = 0; j < second->getCount(); j++) {
                beNDMWItemBase *item = second->get(j);
                if (item != 0) items->append(item);
            }
        }
    }
}
/* Number of child windows; a child that finished has removed itself from the list. */
#define CHILD_COUNT(window) ((window)->_subWindow.p->_count)

/* Shows or hides a background layer through LAYERCTL. */
template <class Window> static inline void SwitchLayer(Window *window, const char *layer, const char *onOff)
{
    window->_messenger->selectGroup("LAYERCTL");
    window->_messenger->appendString(layer);
    window->_messenger->appendString(onOff);
    window->_messenger->dispatchSelected("SWITCH");
}

/* What the menu over an equipment slot offers, in the order of its rows. Over a weapon in the status window, where the weapons only change
 * places, the last one is missing. */
enum SlotMenuEntry { SLOT_MENU_EXCHANGE, SLOT_MENU_POCKETS, SLOT_MENU_REMOVE, SLOT_MENU_ENTRIES };
/* The menu over a pocket. */
enum PocketMenuEntry { POCKET_MENU_EQUIP, POCKET_MENU_REMOVE, POCKET_MENU_ENTRIES };
/* The menu of the folder page and that of the equipment page. */
enum FolderMenuEntry { FOLDER_MENU_DEVICES, FOLDER_MENU_KEYS, FOLDER_MENU_DISKS, FOLDER_MENU_BITS };
enum EquipMenuEntry { EQUIP_MENU_WEAPON, EQUIP_MENU_ARMOR, EQUIP_MENU_SUB };
/* The menu over a device in the folder, and the one over a disk. */
enum DeviceMenuEntry { DEVICE_MENU_BREAK, DEVICE_MENU_SORT, DEVICE_MENU_GIVE, DEVICE_MENU_ENTRIES };
enum DiskMenuEntry { DISK_MENU_SORT, DISK_MENU_GIVE };
/* The lists of the techniques page: the forms the player can digivolve into and the skills, each with their levels, and the techniques that cost MP. */
enum TechniqueMenuEntry { TECHNIQUE_MENU_DIGIVOLVE, TECHNIQUE_MENU_SKILLS, TECHNIQUE_MENU_MP };

/* Whether an item is of a kind. */
static inline bool isKind(const beNDMWItemBase *item, int kind) { return item->_kindNo == kind; }

/* Takes away the second cursor, which marks the row a menu was opened for. */
template <class Window> static inline void closeRowMark(Window *window) {
    window->_messenger->sendNamed("MODELCTRL", "i_stcursor04", 0, "SQ_CLOSE");
}

/* Puts the second cursor on the player who was chosen to receive something, while the amount or the answer is asked for. */
static inline void markReceiver(beNDMWWindow *window, int row) {
    switch (row) {
    case 0:
        window->presentModel("i_stcursor04", 0, "SQ_OPEN00", 0, igVec3f(AT_RECEIVERS));
        break;
    case 1:
        window->presentModel("i_stcursor04", 0, "SQ_OPEN01", 0, igVec3f(AT_RECEIVERS));
        break;
    case 2:
        window->presentModel("i_stcursor04", 0, "SQ_OPEN02", 0, igVec3f(AT_RECEIVERS));
        break;
    }
}

/* Shows the model of the first weapon in the player's hand (PLAYERARMS). */
static inline void SendPowerSocketName(beNDMWStatusCtrlBaseEquip *self)
{
    igStringRef name = self->_playerList->searchStringList("POWERSOCKETNAME")->_data->get(0);
    self->_messenger->sendNamed("PLAYERARMS", name.p, self->_playerNo, "GENERATE");
}

/* Create the previous/next page arrow models. The left arrow starts hidden; the right arrow is
 * shown when the list spans more than one page (_maxPage) and hidden otherwise. */
void beNDMWListCtrl::presentPageArrows(igVec3f leftArrowPos, igVec3f rightArrowPos) {
    presentModel("i_stcursorleft", 0, "SQ_HIDE", "SQ_CLOSE", leftArrowPos);
    if (_maxPage > 1) {
        presentModel("i_stcursorright", 0, "SQ_SELECT", "SQ_CLOSE", rightArrowPos);
    } else {
        presentModel("i_stcursorright", 0, "SQ_HIDE", "SQ_CLOSE", rightArrowPos);
    }
}

/* Previous page. */
bool beNDMWListCtrl::prevPage() {
    bePadData *pad = _padManager->getPadForPlayer(_playerNo);
    unsigned trigger = pad->_trigger;
    unsigned repeat = pad->_repeat;
    unsigned stickHeld = pad->_lStk;
    unsigned stickTrigger = pad->_lTrg;
    unsigned stickRepeat = pad->_lRpt;
    bool leftPressed = ((stickTrigger | stickRepeat) & STICK_LEFT) || ((trigger | repeat) & PAD_LEFT);
    bool upDownHeld = (stickHeld & STICK_UP) || (stickHeld & STICK_DOWN);
    bool changed = false;

    if (_nowPage > 0 && leftPressed && !upDownHeld) {
        _nowPage--;
        changed = true;
        if (_nowPage == 0) {
            _messenger->sendNamed("MODELCTRL", "i_stcursorleft", 0, "SQ_MOVEEND");
        } else {
            _messenger->sendNamed("MODELCTRL", "i_stcursorleft", 0, "SQ_MOVENEXT");
        }
        _messenger->sendNamed("MODELCTRL", "i_stcursorright", 0, "SQ_SELECT");
    }
    return changed;
}

/* Next page. */
bool beNDMWListCtrl::nextPage() {
    bePadData *pad = _padManager->getPadForPlayer(_playerNo);
    unsigned trigger = pad->_trigger;
    unsigned repeat = pad->_repeat;
    unsigned stickHeld = pad->_lStk;
    unsigned stickTrigger = pad->_lTrg;
    unsigned stickRepeat = pad->_lRpt;
    bool rightPressed = true;
    if (!((stickTrigger | stickRepeat) & STICK_RIGHT) && !((trigger | repeat) & PAD_RIGHT)) {
        rightPressed = false;
    }
    bool upDownHeld = true;
    if (!(stickHeld & STICK_UP) && !(stickHeld & STICK_DOWN)) {
        upDownHeld = false;
    }
    bool changed = false;
    int page = _nowPage;
    if (page < _maxPage - 1 && rightPressed && !upDownHeld) {
        _nowPage = page + 1;
        changed = true;
        if (_nowPage == _maxPage - 1) {
            _messenger->sendNamed("MODELCTRL", "i_stcursorright", 0, "SQ_MOVEEND");
        } else {
            _messenger->sendNamed("MODELCTRL", "i_stcursorright", 0, "SQ_MOVENEXT");
        }
        _messenger->sendNamed("MODELCTRL", "i_stcursorleft", 0, "SQ_SELECT");
    }
    return changed;
}

/* The steps while the status menu opens. */
enum StatusOpenStep { STATUS_OPEN_BACK, STATUS_OPEN_TITLES, STATUS_WAIT_TITLES };
enum StatusStep { STATUS_MENU, STATUS_EQUIPMENT, STATUS_FOLDERS, STATUS_TECHNIQUES, STATUS_LEAVE };
enum StatusLeavePhase { LEAVE_CLOSE_CHILDREN, LEAVE_SHOW_FIELD };

/* The status screen root: opens the title windows over the hidden field layers, runs the status menu
 * (equipment, folder, skill) and restores the layers when the menu closes. */
void beNDMWStatusCtrl00::update() {
    if (_st0 != WINDOW_WAIT_CLOSED) {
        switch (_st0) {
        case WINDOW_OPEN:
            switch (_st1) {
            case STATUS_OPEN_BACK:
                OPEN_CHILD(beNDMWStatusTitle00, 0);
                nextStep(this);
                return;
            case STATUS_OPEN_TITLES:
                if (isPlaying(this, "i_stback", "SQ_OPEN") != true) {
                    SwitchLayer(this, "BG01", "DISPOFF");
                    SwitchLayer(this, "BG02", "DISPOFF");
                    SwitchLayer(this, "BG03", "DISPOFF");
                    SwitchLayer(this, "GM01", "DISPOFF");
                    SwitchLayer(this, "GM03", "DISPOFF");
                    OPEN_CHILD(beNDMWStatusTitle01, 0);
                    OPEN_CHILD(beNDMWStatusTitle02, 0);
                    OPEN_CHILD(beNDMWStatusTitle03, 0);
                    _statusMenu = 0;
                    nextStep(this);
                    return;
                }
                break;
            case STATUS_WAIT_TITLES:
                if (isPlaying(this, "i_messwn", "SQ_STOPEN") != true) {
                    nextState(this);
                    return;
                }
                break;
            }
            break;
        case WINDOW_RUN:
            switch (_st1) {
            case STATUS_MENU:
                switch (_st2) {
                case MENU_OPEN: {
                    {
                        igSmartPointer<beNDMWStatusSelect00> menu = beNDMWStatusSelect00::_instantiateRefFromPool(userPool(this));
                        addChild(this, menu, 0);
                        menu->_startPoint = _statusMenu;
                        menu->queueText(FIELD_MESSAGE, g_statusFontNames[0], " ", "LEFT");
                    }
                    countChildren(this);
                    nextSubStep(this);
                }
                case MENU_DESCRIBE:
                    nextSubStep(this);
                case MENU_WAIT:
                    if (childClosed(this)) {
                        if (_retCode != SELECT_NONE) _statusMenu = _retCode;
                        switch (_retCode) {
                        case 0: setStep(this, STATUS_EQUIPMENT); return;
                        case 1: setStep(this, STATUS_FOLDERS); return;
                        case 2: setStep(this, STATUS_TECHNIQUES); return;
                        default: setStep(this, STATUS_LEAVE); return;
                        }
                    }
                    break;
                }
                break;
            case STATUS_EQUIPMENT:
                switch (_st2) {
                case CHILD_OPEN: {
                    OPEN_CHILD(beNDMWStatusCtrlEquip, 0);
                    countChildren(this);
                    nextSubStep(this);
                }
                case CHILD_WAIT:
                    if (childClosed(this)) {
                        setStep(this, STATUS_MENU);
                        return;
                    }
                    break;
                }
                break;
            case STATUS_FOLDERS:
                switch (_st2) {
                case CHILD_OPEN: {
                    OPEN_CHILD(beNDMWStatusCtrlFolder, 0);
                    countChildren(this);
                    nextSubStep(this);
                }
                case CHILD_WAIT:
                    if (childClosed(this)) {
                        setStep(this, STATUS_MENU);
                        return;
                    }
                    break;
                }
                break;
            case STATUS_TECHNIQUES:
                switch (_st2) {
                case CHILD_OPEN: {
                    OPEN_CHILD(beNDMWStatusCtrlSkill, 0);
                    countChildren(this);
                    nextSubStep(this);
                }
                case CHILD_WAIT:
                    if (childClosed(this)) {
                        setStep(this, STATUS_MENU);
                        return;
                    }
                    break;
                }
                break;
            case STATUS_LEAVE:
                switch (_st2) {
                case LEAVE_CLOSE_CHILDREN: {
                    int count = _subWindow.p->_count;
                    for (int i = 1; i < count; i++) {
                        beNDMWWindow *child = _subWindow->get(i);
                        if (child->_st0 < WINDOW_CLOSE) setState(child, WINDOW_CLOSE);
                    }
                    nextSubStep(this);
                    return;
                }
                case LEAVE_SHOW_FIELD:
                    _messenger->sendNamed("MODELCTRL", "i_messwn", 0, "ISRUN");
                    if (_messenger->getBool(0) != true) {
                        SwitchLayer(this, "BG01", "DISPON");
                        SwitchLayer(this, "BG02", "DISPON");
                        SwitchLayer(this, "BG03", "DISPON");
                        SwitchLayer(this, "GM01", "DISPON");
                        SwitchLayer(this, "GM03", "DISPON");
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
        }
    } else if (pollCloseComplete()) {
        _isRun = 0;
    }
}

enum EquipStep { EQUIP_MENU, EQUIP_WEAPON, EQUIP_ARMOR, EQUIP_SUB };

/* Equipment menu: power socket, main slot and sub slot panels. Opened from the status menu
 * (_entCode 0) or from a shop (_entCode 1), which picks the title window and the model the menu
 * waits for. */
void beNDMWStatusCtrlEquip::update() {
    switch (_st0) {
    case WINDOW_OPEN:
        switch (_entCode) {
        case IN_STATUS_WINDOW:
        default: {
            igSmartPointer<beNDMWStatusTitle04> title = beNDMWStatusTitle04::_instantiateRefFromPool(userPool(this));
            addChild(this, title, STATUS_MSG_EQUIPMENT_TITLE);
            break;
        }
        case IN_DIGILABO: {
            igSmartPointer<beNDMWStatusTitle02> title = beNDMWStatusTitle02::_instantiateRefFromPool(userPool(this));
            addChild(this, title, 0);
            break;
        }
        }
        _equipMenu = 0;
        nextState(this);
        return;
    case WINDOW_RUN:
        switch (_st1) {
        case EQUIP_MENU:
            switch (_st2) {
            case MENU_OPEN: {
                const char *model;
                const char *sequence;
                switch (_entCode) {
                default:
                    model = "i_sttitle";
                    sequence = "SQ_OPEN";
                    break;
                case IN_DIGILABO:
                    model = "i_messwn";
                    sequence = "SQ_STOPEN";
                    break;
                }
                if (isPlaying(this, model, sequence) == true) return;
                {
                    igSmartPointer<beNDMWStatusSelect01> menu = beNDMWStatusSelect01::_instantiateRefFromPool(userPool(this));
                    addChild(this, menu, STATUS_MSG_EQUIPMENT_MENU);
                    menu->_startPoint = _equipMenu;
                    menu->queueText(FIELD_MESSAGE, g_statusFontNames[0], " ", "LEFT");
                }
                countChildren(this);
                nextSubStep(this);
            }
            case MENU_DESCRIBE:
                if (_retCode != SELECT_NONE)
                    runMessageScript("txt_status.lua", STATUS_MSG_ABOUT_SLOT + _retCode);
                nextSubStep(this);
                _st3 = _retCode;
            case MENU_WAIT:
                if (!childClosed(this)) {
                    if (_retCode == SELECT_NONE) return;
                    if (_st3 == _retCode) return;
                    setSubStep(this, MENU_DESCRIBE);
                    return;
                }
                if (_retCode != SELECT_NONE) _equipMenu = _retCode;
                switch (_retCode) {
                case EQUIP_MENU_WEAPON:
                    setStep(this, EQUIP_WEAPON);
                    return;
                case EQUIP_MENU_ARMOR:
                    setStep(this, EQUIP_ARMOR);
                    return;
                case EQUIP_MENU_SUB:
                    setStep(this, EQUIP_SUB);
                    return;
                default:
                    nextState(this);
                    return;
                }
            }
            break;
        case EQUIP_WEAPON:
        case EQUIP_ARMOR:
        case EQUIP_SUB:
            switch (_st2) {
            case CHILD_OPEN: {
                {
                    igSmartPointer<beNDMWStatusCtrlBaseEquip> panel;
                    switch (_st1) {
                    case EQUIP_WEAPON: {
                        igMemoryPool *allocator = userPool(this);
                        panel = beNDMWStatusPowerSocket::_instantiateRefFromPool(allocator);
                        panel->_kindListMax = WEAPON_SLOTS;
                        break;
                    }
                    case EQUIP_ARMOR: {
                        igMemoryPool *allocator = userPool(this);
                        panel = beNDMWStatusMainSlot::_instantiateRefFromPool(allocator);
                        break;
                    }
                    case EQUIP_SUB: {
                        igMemoryPool *allocator = userPool(this);
                        panel = beNDMWStatusSubSlot::_instantiateRefFromPool(allocator);
                        break;
                    }
                    }
                    addChild(this, panel, 0);
                }
                countChildren(this);
                nextSubStep(this);
            }
            case CHILD_WAIT:
                if (childClosed(this)) {
                    _retCode = _equipMenu;
                    setStep(this, EQUIP_MENU);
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
        if (pollCloseComplete()) _isRun = 0;
        break;
    }
}

/* How an equipment panel opens: whole, or its list alone after a menu. */
enum SlotsOpenStep { SLOTS_OPEN_PANEL, SLOTS_OPEN_LIST };
enum SlotsStep { SLOTS_LIST, SLOTS_MENU, SLOTS_POCKET, SLOTS_SWAP, SLOTS_CHANGE };
enum SlotListPhase { LIST_REFRESH, LIST_DESCRIBE, LIST_WAIT };
enum PocketPhase {
    POCKET_OPEN_LIST, POCKET_DESCRIBE, POCKET_WAIT_LIST, POCKET_OPEN_MENU, POCKET_SHOW_MENU, POCKET_WAIT_MENU,
    POCKET_OPEN_FOLDER, POCKET_WAIT_FOLDER, POCKET_DONE
};
enum SwapPhase { SWAP_OPEN_LIST, SWAP_PREVIEW, SWAP_WAIT };
enum ChangePhase {
    CHANGE_OPEN_FOLDER, CHANGE_CHOOSE, CHANGE_EQUIP = 9, CHANGE_WAIT_FOLDER, CHANGE_DONE, CHANGE_REFUSE, CHANGE_WAIT_REFUSAL
};

/* An equipment panel. The player chooses a slot, whose number stays in _kindListPos while a menu asks what to do with it: put another device in
 * (SLOTS_CHANGE), exchange two weapons (SLOTS_SWAP), or go to the pockets of what is in it, each with a menu and a folder of chips of its own
 * (SLOTS_POCKET). While a window below is open, _retCode is the row under its cursor and _st3 the row the panel shows already: when they differ,
 * the description and the preview of the values follow. When the window has closed, _retCode is the choice, or SELECT_NONE. */
void beNDMWStatusCtrlBaseEquip::update() {
    switch (_st0) {
    default: return;
    case WINDOW_OPEN: {
        _playerList = getPlayer(this);
        _powerSocket = (beNDMWItemBaseList *)_playerList->searchObjectList("POWERSOCKET")->_data.p;
        _mainSlot = (beNDMWItemBaseList *)_playerList->searchObjectList("MAINSLOT")->_data.p;
        _subSlot = (beNDMWItemBaseList *)_playerList->searchObjectList("SUBSLOT")->_data.p;
        _wpuPocket = (beNDMWItemBaseList *)_playerList->searchObjectList("POWERPOCKET")->_data.p;
        _apuPocket = (beNDMWItemBaseList *)_playerList->searchObjectList("MAINPOCKET")->_data.p;
        _deviceFolder = (beNDMWItemBaseList *)_playerList->searchObjectList("DEVICEFOLDER")->_data.p;
        switch (_st1) { case SLOTS_OPEN_PANEL: presentPanel(1); queuePanelText(); break; default: showKindCursor(-1); break; }
        {
            igSmartPointer<beNDMWStatusSelectE1> slotChooser = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
            addChild(this, slotChooser, 0);
            slotChooser->_selectMax = _kindListMax;
            slotChooser->_offsetPos.set(AT_SLOTS);
            slotChooser->_startPoint = _kindListPos;
        }
        countChildren(this);
        nextState(this);
        setStep(this, SLOTS_LIST);
        return;
    }
    case WINDOW_RUN:
        switch (_st1) {
        case SLOTS_LIST:
            switch (_st2) {
            case LIST_REFRESH:
                refreshSlotList();
                nextSubStep(this);
            case LIST_DESCRIBE:
                showSlotDescription();
                nextSubStep(this);
                _st3 = _retCode;
            case LIST_WAIT:
                if (!childClosed(this)) {
                    if (_retCode != SELECT_NONE && _st3 != _retCode) { setSubStep(this, LIST_DESCRIBE); return; }
                } else {
                    if (_retCode == SELECT_NONE) { nextState(this); return; }
                    onSlotDecided();
                    _kindListPos = _retCode;
                    showKindCursor(_retCode);
                    return;
                }
                break;
            }
            break;
        case SLOTS_MENU:
            switch (_st2) {
            case CHILD_OPEN:
                openSlotMenu();
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (!childClosed(this)) {
                    if (_retCode != SELECT_NONE && _st3 != _retCode) {
                        if (_retCode == SLOT_MENU_REMOVE) { previewSlotDevice(-1); } else { sendSubWindow(this, "OFPREVIEW"); }
                        _st3 = _retCode;
                        return;
                    }
                } else {
                    sendSubWindow(this, "OFPREVIEW");
                    for (int i = 0; i < SLOT_MENU_ENTRIES; i++) {
                        resetCellColor(this, FIELD_MESSAGE, g_statusFontNames[i]);
                    }
                    if (_retCode == SELECT_NONE) { setState(this, WINDOW_OPEN);
                        setStep(this, SLOTS_OPEN_LIST); return; }
                    onSlotMenuDecided();
                    return;
                }
                break;
            }
            break;
        case SLOTS_POCKET:
            switch (_st2) {
            case POCKET_OPEN_LIST:
                openPocketList();
                countChildren(this);
                nextSubStep(this);
                return;
            case POCKET_DESCRIBE:
                showPocketDescription();
                nextSubStep(this);
                _st3 = _retCode;
            case POCKET_WAIT_LIST:
                if (!childClosed(this)) {
                    if (_retCode != SELECT_NONE && _retCode != _st3) { setSubStep(this, POCKET_DESCRIBE); return; }
                } else {
                    if (_retCode != SELECT_NONE) { _pocketPos = _retCode; nextSubStep(this); return; }
                    _pocketPos = 0;
                    setState(this, WINDOW_OPEN);
                    setStep(this, SLOTS_OPEN_LIST);
                    return;
                }
                break;
            case POCKET_OPEN_MENU:
                openPocketMenu();
                countChildren(this);
                nextSubStep(this);
                return;
            case POCKET_SHOW_MENU:
                runMessageScript("txt_status.lua", STATUS_MSG_POCKET_MENU);
                nextSubStep(this);
                _st3 = NO_ROW_SHOWN;
                return;
            case POCKET_WAIT_MENU:
                if (!childClosed(this)) {
                    if (_retCode != SELECT_NONE && _st3 != _retCode) {
                        if (_retCode == POCKET_MENU_REMOVE) { previewPocketDevice(-1); } else { sendSubWindow(this, "OFPREVIEW"); }
                        _st3 = _retCode;
                        return;
                    }
                } else {
                    sendSubWindow(this, "OFPREVIEW");
                    resetCellColor(this, FIELD_MESSAGE, "font001");
                    switch (_retCode) {
                    case POCKET_MENU_EQUIP:
                        nextSubStep(this);
                        presentPanel(0);
                        showKindCursor(-1);
                        return;
                    case POCKET_MENU_REMOVE:
                        _retCode = SELECT_NONE;
                        equipPocket();
                        _retCode = _pocketPos;
                        refreshSlotList();
                        recalcPlayer(this);
                        sendSubWindow(this, "UPDATE");
                    default:
                        setStep(this, SLOTS_POCKET);
                        return;
                    }
                }
                break;
            case POCKET_OPEN_FOLDER:
                openPocketFolder();
                countChildren(this);
                nextSubStep(this);
                _st3 = NO_ROW_SHOWN;
            case POCKET_WAIT_FOLDER:
                if (!childClosed(this)) { previewPocketDevice(0); return; }
                sendSubWindow(this, "OFPREVIEW");
                if (_retCode != SELECT_NONE) { equipPocket(); recalcPlayer(this);
                    sendSubWindow(this, "UPDATE"); }
                presentPanel(1);
                queuePanelText();
                nextSubStep(this);
                return;
            case POCKET_DONE:
                refreshSlotList();
                showKindCursor(_kindListPos);
                setStep(this, SLOTS_POCKET);
                return;
            }
            break;
        case SLOTS_SWAP:
            switch (_st2) {
            case SWAP_OPEN_LIST: {
                igSmartPointer<beNDMWStatusSelectE1> slotChooser = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
                addChild(this, slotChooser, 0);
                slotChooser->_selectMax = _kindListMax;
                slotChooser->_offsetPos.set(AT_SLOTS);
                slotChooser->_startPoint = _kindListPos;
                igSmartPointer<igBoolList> enabled = igBoolList::_instantiateRefFromPool(userPool(this));
                for (int i = 0; i < _kindListMax; i++) {
                    if (i == _kindListPos) {
                        appendTo(enabled.get(), false);
                    } else {
                        appendTo(enabled.get(), true);
                    }
                }
                if (_kindListPos == 0) {
                    if (_powerSocket->get(1) == 0) { enabled->set(1, false); }
                    if (_powerSocket->get(2) == 0) { enabled->set(2, false); }
                } else if (_powerSocket->get(_kindListPos) == 0) {
                    enabled->set(0, false);
                }
                slotChooser->setDecideList(enabled);
            }
                countChildren(this);
                nextSubStep(this);
                return;
            case SWAP_PREVIEW:
                refreshSlotList();
                nextSubStep(this);
                _st3 = _retCode;
            case SWAP_WAIT:
                if (!childClosed(this)) {
                    if (_retCode != SELECT_NONE && _st3 != _retCode) {
                        previewSocketSwap();
                        setSubStep(this, SWAP_PREVIEW);
                        return;
                    }
                } else {
                    switchCell(this, FIELD_MESSAGE, g_statusFontNames[0], "DISPOFF");
                    sendSubWindow(this, "OFPREVIEW");
                    switch (_retCode) { case 0: case 1: case 2: {
                            beNDMWItemBase *openItem = _powerSocket->get(_kindListPos);
                            beNDMWItemBase *chosenItem = _powerSocket->get(_retCode);
                            _powerSocket->set(_kindListPos, chosenItem);
                            _powerSocket->set(_retCode, openItem);
                            if (_retCode == 0 || _kindListPos == 0) { clearPocket(); }
                            recalcPlayer(this);
                            sendSubWindow(this, "UPDATE");
                            if ((_retCode == 0 || _kindListPos == 0) && _mother->_entCode == beNDMWStatusCtrlEquip::IN_STATUS_WINDOW) {
                                SendPowerSocketName(this);
                            }
                            refreshPocket();
                        } break; default: break; }
                    sendSubWindow(this, "UPDATE");
                    setState(this, WINDOW_OPEN);
                    setStep(this, SLOTS_OPEN_LIST);
                    return;
                }
                break;
            }
            break;
        case SLOTS_CHANGE:
            switch (_st2) {
            case CHANGE_OPEN_FOLDER:
                presentPanel(0);
                showKindCursor(-1);
                openDeviceFolder();
                countChildren(this);
                nextSubStep(this);
                _st3 = NO_ROW_SHOWN;
            case CHANGE_CHOOSE: {
                beNDMWStatusCtrlD0 *folderWin = findChild<beNDMWStatusCtrlD0>(*this);
                if (_retCode == SELECT_NONE) {
                    sendSubWindow(this, "OFPREVIEW");
                    setState(folderWin, WINDOW_CLOSE);
                    setSubStep(this, CHANGE_WAIT_FOLDER);
                    return;
                }
                if (folderWin->_st0 == WINDOW_RUN && folderWin->_st1 == DEVICE_LIST_PICKED) {
                    sendSubWindow(this, "OFPREVIEW");
                    if (canEquip(_retCode)) {
                        setSubStep(this, CHANGE_EQUIP);
                        setState(folderWin, WINDOW_CLOSE);
                        return;
                    }
                    setSubStep(this, CHANGE_REFUSE);
                    return;
                }
                previewSlotDevice(0);
                return;
            }
            case CHANGE_EQUIP:
                equipSelected();
                recalcPlayer(this);
                sendSubWindow(this, "UPDATE");
                nextSubStep(this);
                return;
            case CHANGE_WAIT_FOLDER:
                if (childClosed(this)) {
                    presentPanel(1);
                    queuePanelText();
                    nextSubStep(this);
                    return;
                }
                break;
            case CHANGE_DONE:
                refreshSlotList();
                setState(this, WINDOW_OPEN);
                setStep(this, SLOTS_OPEN_LIST);
                return;
            case CHANGE_REFUSE: {
                igSmartPointer<beNDMWShopSelect00> messageWin = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                addChild(this, messageWin, 0);
                runMessageScript("txt_status.lua", STATUS_MSG_CANNOT_EQUIP);
            }
                countChildren(this);
                nextSubStep(this);
                _st3 = _retCode;
            case CHANGE_WAIT_REFUSAL:
                if (childClosed(this)) {
                    switchCell(this, FIELD_MESSAGE, "font000", "DISPOFF");
                    beNDMWStatusCtrlD0 *folderWin = findChild<beNDMWStatusCtrlD0>(*this);
                    if (folderWin != 0) {
                        _retCode = _st3;
                        countChildren(this);
                        setSubStep(folderWin, DEVICE_LIST_REOPEN);
                        setSubStep(this, CHANGE_CHOOSE);
                        return;
                    }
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
        if (pollCloseComplete()) { _isRun = 0; }
        break;
    }
}

/* Shows what exchanging two weapons would do to the values: exchanges the one of the open slot (_kindListPos) and the one under the cursor
 * (_retCode), has the player calculated and sends ONPREVIEW, then puts them back and has him calculated again. An exchange with itself, or one
 * that would leave the first slot empty, only takes the preview away. */
void beNDMWStatusCtrlBaseEquip::previewSocketSwap() {
    igSmartPointer<beNDMWItemBase> openItem(_powerSocket->get(_kindListPos));
    igSmartPointer<beNDMWItemBase> chosenItem(_powerSocket->get(_retCode));
    if (_kindListPos == _retCode || ((_kindListPos == 0 || _retCode == 0) && (openItem == 0 || chosenItem == 0))) {
        sendSubWindow(this, "OFPREVIEW");
    } else {
        SET_ITEM(_kindListPos, chosenItem)
        SET_ITEM(_retCode, openItem)
        recalcPlayer(this);
        sendSubWindow(this, "ONPREVIEW");
        SET_ITEM(_kindListPos, openItem)
        SET_ITEM(_retCode, chosenItem)
        recalcPlayer(this);
    }
}

/* Moves the kind-list cursor (the i_stcursor04 model) to kind `kind`, generating the model at the
 * list position the first time; -1 closes it. */
void beNDMWStatusCtrlBaseEquip::showKindCursor(int kind) {
    if (kind > -1) {
        const char *sequences[12] = {
            "SQ_OPEN00", "SQ_OPEN01", "SQ_OPEN02", "SQ_OPEN03", "SQ_OPEN04", "SQ_OPEN05",
            "SQ_OPEN06", "SQ_OPEN07", "SQ_OPEN08", "SQ_OPEN09", "SQ_OPEN10", "SQ_OPEN11",
        };
        _messenger->sendNamed("MODELCTRL", "i_stcursor04", 0, "ISRUN");
        if (_messenger->getBool(0)) {
            _messenger->sendNamed("MODELCTRL", "i_stcursor04", 0, sequences[kind]);
            return;
        }
        _messenger->selectReceivers("MODELCTRL", "i_stcursor04", 0);
        _messenger->appendString(sequences[kind]);
        _messenger->appendVec3(igVec3f(AT_SLOTS));
        _messenger->dispatchSelected("GENERATE");
        return;
    }
    _messenger->sendNamed("MODELCTRL", "i_stcursor04", 0, "ISRUN");
    if (_messenger->getBool(0)) {
        closeRowMark(this);
    }
}

/* Empties every text of the panel and notes it, so that closing the window clears them: the keys, the two titles, the devices in the slots and the
 * chips in the pockets. */
void beNDMWStatusCtrlBaseEquip::queuePanelText() {
    queueText(FIELD_MESSAGE, "font100", " ", "LEFT");
    queueText(FIELD_EQUIPMENT_TITLE, g_statusFontNames[0], " ", "LEFT");
    queueText(FIELD_EQUIPMENT_TITLE, g_statusFontNames[1], " ", "LEFT");
    queueText(FIELD_EQUIPMENT, "font000", " ", "LEFT");
    queueText(FIELD_EQUIPMENT, "font001", " ", "LEFT");
    queueText(FIELD_EQUIPMENT, "font002", " ", "LEFT");
    queueText(FIELD_EQUIPMENT, "font100", " ", "LEFT");
    queueText(FIELD_EQUIPMENT, "font101", " ", "LEFT");
    queueText(FIELD_EQUIPMENT, "font102", " ", "LEFT");
    queueText(FIELD_EQUIPMENT, "font103", " ", "LEFT");
    queueText(FIELD_EQUIPMENT, "font104", " ", "LEFT");
    queueText(FIELD_MESSAGE, "font100", " ", "LEFT");
}

void beNDMWStatusCtrlBaseEquip::assignEquipment(beNDMWItemBaseList *slotList, int slot, int equipIdx) {
    beNDMWItemBase *oldItem = 0;
    beNDMWItemBase *newItem = 0;
    if (slot < slotList->getCount()) oldItem = slotList->get(slot);
    if (equipIdx >= 0 && equipIdx < _deviceFolder->getCount()) newItem = _deviceFolder->get(equipIdx);
    if (oldItem == newItem) {
        slotList->set(slot, 0);
        if (oldItem != 0) oldItem->_isEquip = 0;
    } else {
        if (oldItem != 0) {
            oldItem->_isEquip = 0;
            slotList->set(slot, 0);
        }
        if (newItem != 0) {
            for (int i = 0; i < slotList->getCount(); i++) {
                beNDMWItemBase *item = slotList->get(i);
                if (item != 0 && item == newItem) {
                    item->_isEquip = 0;
                    slotList->set(i, 0);
                }
            }
            if (isKind(newItem, ITEM_KIND_ABILITY_CHIP) == true) {
                /* A slot list holds one chip of a kind: what goes is the chip that raises the same stat as the new one. */
                igSmartPointer<igStringRefList> names = igStringRefList::_instantiateRefFromPool(userPool(this));
                names->append("TSUYOSA");
                names->append("KASHIKOSA");
                names->append("SEISHIN");
                names->append("SUBAYASA");
                names->append("RES_FIRE");
                names->append("RES_ICE");
                names->append("RES_THUNDER");
                names->append("RES_DARK");
                names->append("CHIMEIRITSU");
                names->append("HPDRAIN");
                names->append("MPDRAIN");
                names->append("CHOHATURITSU");
                beNDMWStatus *status = statusOf(this);
                igSmartPointer<igIntList> unused = igIntList::_instantiateRefFromPool(userPool(this));
                int kind = -1;
                for (int i = 0; i < names->getCount(); i++) {
                    if (newItem->getRecordInt(status, names->get(i)) > 0) {
                        kind = i;
                        break;
                    }
                }
                for (int i = 0; i < slotList->getCount(); i++) {
                    beNDMWItemBase *item = slotList->get(i);
                    if (item != 0) {
                        /* A bug of the original: kind is not tested, and stays -1 for a chip that raises none of these */
                        if (item->getRecordInt(status, names->get(kind)) > 0) {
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

/* Shows what the player's values would be with another device in slot `slot` of `slotList`: puts it in, has the player calculated and sends
 * ONPREVIEW to the window with the values, then puts everything back and has him calculated again. With `index` -1 the slot is shown empty; any
 * other index means the row under the cursor of the open device folder. Called in every frame while that is open, so _st3 keeps the row shown last.
 * A bug of the original: the chips in the old item still count, here and in previewSocketSwap, though a change
 * takes them out; the shop's previewSelected puts them aside. */
void beNDMWStatusCtrlBaseEquip::previewEquipment(beNDMWItemBaseList *slotList, int slot, int index) {
    if (index == -1) {
        igSmartPointer<beNDMWItemBase> held(slotList->get(slot));
        slotList->set(slot, 0);
        recalcPlayer(this);
        sendSubWindow(this, "ONPREVIEW");
        slotList->set(slot, held);
        recalcPlayer(this);
    } else if (_retCode != SELECT_NONE) {
        beNDMWStatusCtrlD0 *folder = 0;
        for (int i = 0; i < subWindows(*this)->getCount(); i++) {
            folder = beNDMWStatusCtrlD0::dynamicCast(subWindows(*this)->get(i));
            if (folder != 0) break;
        }
        if (folder->_st0 == WINDOW_RUN && folder->_st1 == DEVICE_LIST_CHOOSE) {
            int row = folder->getSelectedIndex();
            if (row != -1 && (row != _st3 || _st3 == NO_ROW_SHOWN)) {
                _insight->getManagerByType(beNDMWStatus::getClassMeta()); /* its answer is not used */
                beNDMWItemBase *device = _deviceFolder->get(row);
                igSmartPointer<beNDMWItemBaseList> before = beNDMWItemBaseList::_instantiateRefFromPool(userPool(this));
                for (int i = 0; i < slotList->getCount(); i++) {
                    before->append(slotList->get(i));
                }
                /* the folder lets the row be chosen, and it is a chip or something the player may wear */
                bool equippable = false;
                /* matching construct: the unsigned index; 4 words differ without it */
                if (folder->_decideList->get((unsigned int)folder->_retCode)) {
                    if (device->_kindNo == ITEM_KIND_ABILITY_CHIP) {
                        equippable = true;
                    } else if (canEquip(row)) {
                        equippable = true;
                    }
                }
                if (equippable) {
                    assignEquipment(slotList, slot, row);
                    recalcPlayer(this);
                    sendSubWindow(this, "ONPREVIEW");
                    /* back to what it was: assignEquipment may have emptied other slots too */
                    for (int i = 0; i < slotList->getCount(); i++) {
                        if (slotList->get(i) != 0) slotList->get(i)->_isEquip = 0;
                        slotList->set(i, 0);
                    }
                    for (int i = 0; i < before->getCount(); i++) {
                        beNDMWItemBase *item = before->get(i);
                        if (item != 0) item->_isEquip = 1;
                        slotList->set(i, item);
                    }
                    recalcPlayer(this);
                } else {
                    sendSubWindow(this, "OFPREVIEW");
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

/* How many pockets the weapon or armor in the first slot has, -1 when the slot is empty. */
static inline int PocketLines(const igSmartPointer<beNDMWItemBaseList> &items)
{
    beNDMWItemBaseList *slots = items;
    int lines = -1;
    if (slots->getCount() > 0) {
        beNDMWItemRevisionPocketBase *equipment = (beNDMWItemRevisionPocketBase *)slots->get(0);
        if (equipment != 0 && equipment->_pocket > -1) lines = equipment->_pocket;
    }
    return lines;
}

void beNDMWStatusPowerSocket::presentPanel(int open) {
    if (open) {
        presentModelAtOrigin("i_stsoubi", 0, "SQ_POWEROPEN", "SQ_CLOSE");
        int lines = PocketLines(_powerSocket);
        igStringRef sequence;
        switch (lines) {
        case 0:
        default: sequence = "SQ_0LINEOPEN"; break;
        case 1: sequence = "SQ_1LINEOPEN"; break;
        case 2: sequence = "SQ_2LINEOPEN"; break;
        case 3: sequence = "SQ_3LINEOPEN"; break;
        case 4: sequence = "SQ_4LINEOPEN"; break;
        case 5: sequence = "SQ_5LINEOPEN"; break;
        }
        presentModelAtOrigin("i_stpocket", 0, sequence.p, "SQ_CLOSE");
    } else {
        playQueuedModelClose();
        DROP_MODEL_CLOSES(this)
        clearQueuedText();
    }
}

void beNDMWStatusPowerSocket::refreshSlotList() {
    beNDMWStatus *status = statusOf(this);
    runMessageScript("txt_status.lua", STATUS_MSG_SELECT_SOCKET);
    runMessageScript("txt_status.lua", STATUS_MSG_WEAPON_SLOTS_TITLE);
    for (int i = 0; i < slotsOf(*this)->getCount(); i++) {
        beNDMWItemBase *item = (beNDMWItemBase *)slotsOf(*this)->get(i);
        const char *onOff;
        if (item == 0) {
            onOff = "DISPOFF";
        } else {
            igVec3f color;
            onOff = "DISPON";
            const char *name = item->getRecordString(status, "NAME");
            setCellText(this, FIELD_EQUIPMENT, g_statusFontNames[i], name);
            beNDMWItemBase::getRevisionColor(&color, item);
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString(FIELD_EQUIPMENT);
            _messenger->appendString(g_statusFontNames[i]);
            _messenger->appendVec3(igVec3f(color));
            _messenger->dispatchSelected("COLOR");
        }
        switchCell(this, FIELD_EQUIPMENT, g_statusFontNames[i], onOff);
    }
    refreshPocket();
    if (_st1 == SLOTS_SWAP) showSlotDescription();
}

void beNDMWStatusPowerSocket::showSlotDescription() {
    beNDMWItemBase *item = 0;
    if (_retCode != SELECT_NONE) item = _powerSocket->get(_retCode);
    const char *onOff;
    if (item != 0) {
        const char *description = item->getRecordString(statusOf(this), "TXT");
        char digit[2];
        digit[1] = 0;
        digit[0] = ((beNDMWItemRevisionPocketBase *)item)->_pocket + '0';
        const char *text;
        {
            igSmartPointer<igStringObj> line(((beSystem *)_insight->getManagerByType(beSystem::getClassMeta()))->_globalStrObj);
            line->set(description);
            line->append(digit);
            text = line->getBuffer();
        }
        setCellText(this, FIELD_MESSAGE, "font000", text);
        onOff = "DISPON";
    } else {
        onOff = "DISPOFF";
    }
    switchCell(this, FIELD_MESSAGE, "font000", onOff);
}

/* After a weapon was chosen: opens its menu. Only the first weapon has pockets; _st3 tells openSlotMenu so for the other two. */
void beNDMWStatusPowerSocket::onSlotDecided() {
    switch (_retCode) {
    case 0:
        setStep(this, SLOTS_MENU);
        break;
    case 1:
    case 2:
        setStep(this, SLOTS_MENU);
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
        default: sequence = "SQ_0LINEOPEN"; break;
        case 1: sequence = "SQ_1LINEOPEN"; break;
        case 2: sequence = "SQ_2LINEOPEN"; break;
        case 3: sequence = "SQ_3LINEOPEN"; break;
        case 4: sequence = "SQ_4LINEOPEN"; break;
        case 5: sequence = "SQ_5LINEOPEN"; break;
        }
        _messenger->sendNamed("MODELCTRL", "i_stpocket", 0, sequence.p);
    }
    for (int i = 0; i < pocketOf(*this)->getCount(); i++) {
        const char *cell;
        switch (i) {
        default: cell = "font100"; break;
        case 1: cell = "font101"; break;
        case 2: cell = "font102"; break;
        case 3: cell = "font103"; break;
        case 4: cell = "font104"; break;
        }
        beNDMWItemBase *item = pocketOf(*this)->get(i);
        const char *onOff;
        if (item == 0) {
            onOff = "DISPOFF";
        } else {
            onOff = "DISPON";
            setCellText(this, FIELD_EQUIPMENT, cell, item->getRecordString((beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()), "NAME"));
        }
        switchCell(this, FIELD_EQUIPMENT, cell, onOff);
    }
}

/* Opens the menu over a weapon. Exchanging is always possible, editing the pockets only for the first weapon when it has any, and removing
 * only for the other two when something is there: the first weapon can be exchanged but not taken off. What is not possible is greyed. */
void beNDMWStatusPowerSocket::openSlotMenu() {
    igSmartPointer<beNDMWStatusSelectE0> menuWin = beNDMWStatusSelectE0::_instantiateRefFromPool(userPool(this));
    addChild(this, menuWin, 0);
    switch (_mother->_entCode) {
    case beNDMWStatusCtrlEquip::IN_STATUS_WINDOW:
        menuWin->_entCode = STATUS_MSG_WEAPON_EXCHANGE_MENU;
        menuWin->_selectMax = SLOT_MENU_ENTRIES - 1;
        break;
    case beNDMWStatusCtrlEquip::IN_DIGILABO:
        menuWin->_entCode = STATUS_MSG_WEAPON_SLOT_MENU;
        menuWin->_selectMax = SLOT_MENU_ENTRIES;
        break;
    }
    igSmartPointer<igBoolList> enabled = igBoolList::_instantiateRefFromPool(userPool(this));
    appendTo(enabled.get(), true);
    beNDMWItemBaseList *slots = _powerSocket;
    bool hasPocket = false;
    bool removable = false;
    if (slots->getCount() > 0) {
        if (_st3 == 0) {
            beNDMWItemRevisionPocketBase *weapon = (beNDMWItemRevisionPocketBase *)slots->get(0);
            if (weapon != 0 && weapon->_pocket > 0) hasPocket = true;
        }
        if (slots->get(_kindListPos) != 0 && _kindListPos != 0) removable = true;
    }
    appendTo(enabled.get(), hasPocket);
    if (_mother->_entCode == beNDMWStatusCtrlEquip::IN_DIGILABO) appendTo(enabled.get(), removable);
    menuWin->setDecideList(enabled);
    for (int i = 0; i < enabled->getCount(); i++) {
        const char *color = enabled->get(i) ? "DEFAULTCOLOR" : "CANCELCOLOR";
        _messenger->selectGroup("TEXTCTL");
        _messenger->appendString(FIELD_MESSAGE);
        _messenger->appendString(g_statusFontNames[i]);
        _messenger->dispatchSelected(color);
    }
}

/* Goes on with what was chosen in the menu over the slot. */
void beNDMWStatusPowerSocket::onSlotMenuDecided() {
    switch (_retCode) {
    case SLOT_MENU_EXCHANGE: {
        switch (_mother->_entCode) {
        case beNDMWStatusCtrlEquip::IN_STATUS_WINDOW: setStep(this, SLOTS_SWAP); break;
        default: setStep(this, SLOTS_CHANGE); break;
        }
        break;
    }
    case SLOT_MENU_POCKETS:
        setStep(this, SLOTS_POCKET);
        break;
    case SLOT_MENU_REMOVE: /* equips nothing in the slot, then opens the page afresh */
        _retCode = SELECT_NONE;
        equipSelected();
        _retCode = _kindListPos;
        refreshSlotList();
        recalcPlayer(this);
        sendSubWindow(this, "UPDATE");
        setState(this, WINDOW_OPEN);
        setStep(this, SLOTS_OPEN_LIST);
        break;
    }
}

void beNDMWStatusPowerSocket::openDeviceFolder() {
    igSmartPointer<beNDMWStatusCtrlD0> folderWin = beNDMWStatusCtrlD0::_instantiateRefFromPool(userPool(this));
    addChild(this, folderWin, 0);
    CLOSE_TEXT_LATER(folderWin, FIELD_MESSAGE, "font100");
    folderWin->runMessageScript("txt_status.lua", STATUS_MSG_SELECT_ITEM_TO_EQUIP);
    folderWin->_kindList->append(ITEM_KIND_WEAPON);
    folderWin->_isEquipDisable = 1;
    folderWin->_isUnknownDisable = 1;
    folderWin->_isAutoClose = 0;
}

bool beNDMWStatusPowerSocket::canEquip(int index) {
    beNDMWStatus *status;
    int usable;
    beNDMWItemBase *item = (beNDMWItemBase *)_deviceFolder->get(index);
    status = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
    int digimonNo = _playerList->searchInt("DIGIMONNO")->_data;
    usable = (1 << digimonNo) & item->getRecordInt(status, "SOUBI");
    igIntList *skills = _playerList->searchIntList("SKILL")->_data;
    int skill = item->getRecordInt(status, "SKILL");
    int needed = item->getRecordInt(status, "SKILLPOINT");
    if (usable != 0 && skills->get(skill) >= needed) return 1;
    return 0;
}

void beNDMWStatusPowerSocket::equipSelected() {
    assignEquipment(_powerSocket, _kindListPos, _retCode);
    if (_kindListPos == 0) clearPocket();
    _mother->_mother->_retCode = beNDMWStatusCtrlEquip::WEAPON_CHANGED;
}

/* Previews a row of the device folder in the pocket behind the power socket; -1 previews the place empty. */
void beNDMWStatusPowerSocket::previewPocketDevice(int index) {
    previewEquipment(_wpuPocket, _pocketPos, index);
}

void beNDMWStatusPowerSocket::previewSlotDevice(int index) {
    if (index != -1) {
        previewEquipment(_powerSocket, 0, index);
    }
}

void beNDMWStatusPowerSocket::openPocketList() {
    igSmartPointer<beNDMWStatusSelectE1> pocketWin = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
    addChild(this, pocketWin, 0);
    CLOSE_TEXT_LATER(pocketWin, FIELD_MESSAGE, "font100");
    pocketWin->runMessageScript("txt_status.lua", STATUS_MSG_SELECT_MOD);
    int pocketCount = 1;
    beNDMWItemBaseList *slots = _powerSocket;
    if (slots->getCount() > 0) {
        beNDMWItemRevisionPocketBase *weapon = (beNDMWItemRevisionPocketBase *)slots->get(_kindListPos);
        if (weapon != 0) pocketCount = weapon->_pocket;
    }
    pocketWin->_selectMax = pocketCount;
    pocketWin->_offsetPos.set(AT_POCKETS);
    pocketWin->_startPoint = _pocketPos;
}

void beNDMWStatusPowerSocket::showPocketDescription() {
    beNDMWItemBase *item = 0;
    if (_retCode != SELECT_NONE) item = _wpuPocket->get(_retCode);
    const char *onOff;
    if (item != 0) {
        setCellText(this, FIELD_MESSAGE, "font000", item->getRecordString(statusOf(this), "TXT"));
        onOff = "DISPON";
    } else {
        onOff = "DISPOFF";
    }
    switchCell(this, FIELD_MESSAGE, "font000", onOff);
}

static inline void append(const igSmartPointer<igBoolList> &list, const unsigned char &value) {
    igBoolList *flags = list.p;
    int count = flags->getCount();
    if (count < flags->_capacity) {
        flags->_count = count + 1;
    } else {
        flags->resizeAndSetCount(count + 1, 1);
    }
    flags->_data[count] = value;
}

/* Opens the menu over a pocket: exchange its chip, or remove it, which is greyed for an empty pocket. */
void beNDMWStatusPowerSocket::openPocketMenu() {
    igSmartPointer<beNDMWStatusSelectE0> menuWin = beNDMWStatusSelectE0::_instantiateRefFromPool(userPool(this));
    addChild(this, menuWin, 0);
    menuWin->_selectMax = POCKET_MENU_ENTRIES;
    menuWin->queueText(FIELD_MESSAGE, "font000", " ", "LEFT");
    menuWin->queueText(FIELD_MESSAGE, "font001", " ", "LEFT");

    igSmartPointer<igBoolList> enabled = igBoolList::_instantiateRefFromPool(userPool(this));
    menuWin->setDecideList(enabled);
    appendTo(enabled.get(), true);
    if (_wpuPocket->get(_pocketPos) != 0) {
        appendTo(enabled.get(), true);
    } else {
        appendTo(enabled.get(), false);
        dimCell(this, FIELD_MESSAGE, "font001");
    }
}

/* Opens the device folder with the ability chips that fit a weapon. Chips in use elsewhere and unidentified ones cannot be chosen. */
void beNDMWStatusPowerSocket::openPocketFolder() {
    igSmartPointer<beNDMWStatusCtrlD0> folderWin = beNDMWStatusCtrlD0::_instantiateRefFromPool(userPool(this));
    addChild(this, folderWin, 0);
    folderWin->_kindList->append(ITEM_KIND_ABILITY_CHIP);
    folderWin->_isAbType = 0;
    folderWin->_isEquipDisable = 1;
    folderWin->_isUnknownDisable = 1;
}

/* Equips the device chosen in the folder in the pocket behind the power socket. */
void beNDMWStatusPowerSocket::equipPocket() {
    assignEquipment(_wpuPocket, _pocketPos, _retCode);
}

void beNDMWStatusPowerSocket::clearPocket() {
    for (int i = 0; i < pocketOf(*this)->getCount(); i++) {
        beNDMWItemBase *item = pocketOf(*this)->get(i);
        if (item != 0) item->_isEquip = 0;
    }
    _wpuPocket->setAll(0);
}

void beNDMWStatusMainSlot::presentPanel(int open) {
    if (open) {
        presentModelAtOrigin("i_stsoubi", 0, "SQ_MAINOPEN", "SQ_CLOSE");
        int lines = PocketLines(_mainSlot);
        igStringRef sequence;
        switch (lines) {
        case 0:
        default: sequence = "SQ_0LINEOPEN"; break;
        case 1: sequence = "SQ_1LINEOPEN"; break;
        case 2: sequence = "SQ_2LINEOPEN"; break;
        case 3: sequence = "SQ_3LINEOPEN"; break;
        case 4: sequence = "SQ_4LINEOPEN"; break;
        case 5: sequence = "SQ_5LINEOPEN"; break;
        }
        presentModelAtOrigin("i_stpocket", 0, sequence.p, "SQ_CLOSE");
    } else {
        playQueuedModelClose();
        DROP_MODEL_CLOSES(this)
        clearQueuedText();
    }
}

void beNDMWStatusMainSlot::refreshSlotList() {
    runMessageScript("txt_status.lua", STATUS_MSG_SELECT_SLOT);
    runMessageScript("txt_status.lua", STATUS_MSG_ARMOR_SLOTS_TITLE);
    for (int i = 0; i < slotsOf(*this)->getCount(); i++) {
        beNDMWItemBase *item = (beNDMWItemBase *)slotsOf(*this)->get(i);
        const char *onOff;
        if (item == 0) {
            onOff = "DISPOFF";
        } else {
            igVec3f color;
            onOff = "DISPON";
            const char *name = item->getRecordString((beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()), "NAME");
            setCellText(this, FIELD_EQUIPMENT, g_statusFontNames[i], name);
            beNDMWItemBase::getRevisionColor(&color, item);
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString(FIELD_EQUIPMENT);
            _messenger->appendString(g_statusFontNames[i]);
            _messenger->appendVec3(igVec3f(color));
            _messenger->dispatchSelected("COLOR");
        }
        switchCell(this, FIELD_EQUIPMENT, g_statusFontNames[i], onOff);
    }
    refreshPocket();
}

/* Shows the description of the armor under the cursor in the message line, or nothing for an empty slot. The text ends in front of the number of
 * its pockets, which is added here as one digit. */
void beNDMWStatusMainSlot::showSlotDescription() {
    beNDMWItemRevisionPocketBase *item = 0;
    char buf[2];
    char *str;
    const char *onOff;
    if (_retCode != SELECT_NONE) {
        item = (beNDMWItemRevisionPocketBase *)_mainSlot->get(_retCode);
    }
    if (item != 0) {
        const char *recordString = item->getRecordString(statusOf(this), "TXT");
        buf[1] = 0;
        buf[0] = item->_pocket + '0';
        {
            igSmartPointer<igStringObj> description(((beSystem *)_insight->getManagerByType(beSystem::getClassMeta()))->_globalStrObj);
            description->set(recordString);
            description->append(buf);
            str = (char *)description->getBuffer();
        }
        setCellText(this, FIELD_MESSAGE, "font000", str);
        onOff = "DISPON";
    } else {
        onOff = "DISPOFF";
    }
    switchCell(this, FIELD_MESSAGE, "font000", onOff);
}

void beNDMWStatusMainSlot::onSlotDecided() {
    setStep(this, SLOTS_MENU);
}

void beNDMWStatusMainSlot::refreshPocket() {
    int lines = PocketLines(_mainSlot);
    {
        igStringRef sequence;
        switch (lines) {
        case 0:
        default: sequence = "SQ_0LINEOPEN"; break;
        case 1: sequence = "SQ_1LINEOPEN"; break;
        case 2: sequence = "SQ_2LINEOPEN"; break;
        case 3: sequence = "SQ_3LINEOPEN"; break;
        case 4: sequence = "SQ_4LINEOPEN"; break;
        case 5: sequence = "SQ_5LINEOPEN"; break;
        }
        _messenger->sendNamed("MODELCTRL", "i_stpocket", 0, sequence.p);
    }
    for (int i = 0; i < pocketOf(*this)->getCount(); i++) {
        const char *cell;
        switch (i) {
        default: cell = "font100"; break;
        case 1: cell = "font101"; break;
        case 2: cell = "font102"; break;
        case 3: cell = "font103"; break;
        case 4: cell = "font104"; break;
        }
        beNDMWItemBase *item = pocketOf(*this)->get(i);
        const char *onOff;
        if (item == 0) {
            onOff = "DISPOFF";
        } else {
            onOff = "DISPON";
            setCellText(this, FIELD_EQUIPMENT, cell, item->getRecordString((beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()), "NAME"));
        }
        switchCell(this, FIELD_EQUIPMENT, cell, onOff);
    }
}

/* Opens the menu over an armor slot: put another device in, go to its pockets, or take it off. The pockets are greyed when the armor has none, and
 * taking off when the slot is empty. There is only this one slot, so _st3 is always 0 here; the weapon panel has more. */
void beNDMWStatusMainSlot::openSlotMenu() {
    igSmartPointer<beNDMWStatusSelectE0> menuWin = beNDMWStatusSelectE0::_instantiateRefFromPool(userPool(this));
    addChild(this, menuWin, 0);
    menuWin->_selectMax = SLOT_MENU_ENTRIES;
    menuWin->_entCode = STATUS_MSG_ARMOR_SLOT_MENU;
    igSmartPointer<igBoolList> enabled = igBoolList::_instantiateRefFromPool(userPool(this));
    appendTo(enabled.get(), true);
    beNDMWItemBaseList *slots = _mainSlot;
    bool hasPocket = false;
    bool removable = false;
    if (slots->getCount() > 0) {
        if (_st3 == 0) {
            beNDMWItemRevisionPocketBase *armor = (beNDMWItemRevisionPocketBase *)slots->get(0);
            if (armor != 0 && armor->_pocket > 0) hasPocket = true;
        }
        if (slots->get(_kindListPos) != 0) removable = true;
    }
    appendTo(enabled.get(), hasPocket);
    appendTo(enabled.get(), removable);
    menuWin->setDecideList(enabled);
    for (int i = 0; i < enabled->getCount(); i++) {
        const char *color = enabled->get(i) ? "DEFAULTCOLOR" : "CANCELCOLOR";
        _messenger->selectGroup("TEXTCTL");
        _messenger->appendString(FIELD_MESSAGE);
        _messenger->appendString(g_statusFontNames[i]);
        _messenger->dispatchSelected(color);
    }
}

/* Goes on with what was chosen in the menu over the slot. */
void beNDMWStatusMainSlot::onSlotMenuDecided() {

    int entry = _retCode;
    switch (entry) {
    case SLOT_MENU_EXCHANGE:
        setStep(this, SLOTS_CHANGE);
        break;
    case SLOT_MENU_POCKETS:
        setStep(this, SLOTS_POCKET);
        break;
    case SLOT_MENU_REMOVE: /* equips nothing in the slot, then opens the page afresh */
        _retCode = SELECT_NONE;
        equipSelected();
        _retCode = _kindListPos;
        refreshSlotList();
        recalcPlayer(this);
        sendSubWindow(this, "UPDATE");
        setState(this, WINDOW_OPEN);
        setStep(this, SLOTS_OPEN_LIST);
        break;
    }
}

void beNDMWStatusMainSlot::openDeviceFolder() {
    igSmartPointer<beNDMWStatusCtrlD0> folderWin = beNDMWStatusCtrlD0::_instantiateRefFromPool(userPool(this));
    addChild(this, folderWin, 0);
    CLOSE_TEXT_LATER(folderWin, FIELD_MESSAGE, "font100");
    folderWin->runMessageScript("txt_status.lua", STATUS_MSG_SELECT_ITEM_TO_EQUIP);
    folderWin->_kindList->append(ITEM_KIND_BLUE_ARMOR);
    folderWin->_isEquipDisable = 1;
    folderWin->_isUnknownDisable = 1;
    folderWin->_isAutoClose = 0;
}

/* The equipment eligibility test: the item at a list index may be equipped when the player's LEVEL
 * property is at least the item's LVPOINT record. */
bool beNDMWStatusMainSlot::canEquip(int index) {
    beNDMWItemBase *item = _deviceFolder->get(index);
    beNDMWStatus *status = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
    int level = _playerList->searchInt("LEVEL")->_data;
    return level >= item->getRecordInt(status, "LVPOINT");
}

void beNDMWStatusMainSlot::equipSelected() {
    assignEquipment(_mainSlot, _kindListPos, _retCode);
    if (_kindListPos == 0) {
        clearPocket();
    }
}

void beNDMWStatusMainSlot::previewPocketDevice(int index) {
    previewEquipment(_apuPocket, _pocketPos, index);
}

/* Previews a device row for the main slot. Index -1 previews the slot empty, with the APU pocket's
 * devices put aside for the preview and put back afterwards. */
void beNDMWStatusMainSlot::previewSlotDevice(int index) {
    if (index == -1) {
        igSmartPointer<beNDMWItemBaseList> pocketDevices = beNDMWItemBaseList::_instantiateRefFromPool(userPool(this));
        for (int i = 0; i < pocketOf(*this)->getCount(); i++) {
            pocketDevices->append(pocketOf(*this)->get(i));
        }
        _apuPocket->setAll(0);
        previewEquipment(_mainSlot, _kindListPos, index);
        /* A bug of the original: previewEquipment has recalculated the player for the last time with the pocket empty, so
         * whoever does not take the armour off after all goes without its chips' values until the next recalculation. */
        for (int i = 0; i < pocketDevices->getCount(); i++) {
            _apuPocket->set(i, pocketDevices->get(i));
        }
        pocketDevices->removeAll();
    } else {
        previewEquipment(_mainSlot, _kindListPos, index);
    }
}

void beNDMWStatusMainSlot::openPocketList() {
    igSmartPointer<beNDMWStatusSelectE1> pocketWin = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
    addChild(this, pocketWin, 0);
    CLOSE_TEXT_LATER(pocketWin, FIELD_MESSAGE, "font100");
    pocketWin->runMessageScript("txt_status.lua", STATUS_MSG_SELECT_MOD);
    int pocketCount = 1;
    beNDMWItemBaseList *slots = _mainSlot;
    if (slots->getCount() > 0) {
        beNDMWItemRevisionPocketBase *armor = (beNDMWItemRevisionPocketBase *)slots->get(_kindListPos);
        if (armor != 0) pocketCount = armor->_pocket;
    }
    pocketWin->_selectMax = pocketCount;
    pocketWin->_offsetPos.set(AT_POCKETS);
    pocketWin->_startPoint = _pocketPos;
}

void beNDMWStatusMainSlot::showPocketDescription() {
    beNDMWItemBase *item = 0;
    if (_retCode != SELECT_NONE) item = _apuPocket->get(_retCode);
    const char *onOff;
    if (item != 0) {
        setCellText(this, FIELD_MESSAGE, "font000", item->getRecordString(statusOf(this), "TXT"));
        onOff = "DISPON";
    } else {
        onOff = "DISPOFF";
    }
    switchCell(this, FIELD_MESSAGE, "font000", onOff);
}

/* Opens the menu over a pocket of the armor: put a chip in, or take it out, which is greyed and cannot be chosen when the pocket is empty.
 * The two lines are blank here: update writes their texts one frame later (STATUS_MSG_POCKET_MENU). */
void beNDMWStatusMainSlot::openPocketMenu() {
    igSmartPointer<beNDMWStatusSelectE0> menuWin = beNDMWStatusSelectE0::_instantiateRefFromPool(userPool(this));
    addChild(this, menuWin, 0);
    menuWin->_selectMax = POCKET_MENU_ENTRIES;
    menuWin->queueText(FIELD_MESSAGE, "font000", " ", "LEFT");
    menuWin->queueText(FIELD_MESSAGE, "font001", " ", "LEFT");

    igSmartPointer<igBoolList> enabled = igBoolList::_instantiateRefFromPool(userPool(this));
    menuWin->setDecideList(enabled);
    appendTo(enabled.get(), true);
    if (_apuPocket->get(_pocketPos) != 0) {
        appendTo(enabled.get(), true);
    } else {
        appendTo(enabled.get(), false);
        dimCell(this, FIELD_MESSAGE, "font001");
    }
}

/* Opens the device folder with the ability chips that fit blue armor. */
void beNDMWStatusMainSlot::openPocketFolder() {
    igSmartPointer<beNDMWStatusCtrlD0> folderWin = beNDMWStatusCtrlD0::_instantiateRefFromPool(userPool(this));
    addChild(this, folderWin, 0);
    folderWin->_kindList->append(ITEM_KIND_ABILITY_CHIP);
    folderWin->_isAbType = 1;
    folderWin->_isEquipDisable = 1;
    folderWin->_isUnknownDisable = 1;
}

void beNDMWStatusMainSlot::equipPocket() {
    assignEquipment(_apuPocket, _pocketPos, _retCode);
}

void beNDMWStatusMainSlot::clearPocket() {
    for (int i = 0; i < pocketOf(*this)->getCount(); i++) {
        beNDMWItemBase *item = pocketOf(*this)->get(i);
        if (item != 0) item->_isEquip = 0;
    }
    _apuPocket->setAll(0);
}

void beNDMWStatusSubSlot::presentPanel(int open) {
    if (open) {
        presentModelAtOrigin("i_stsoubi", 0, "SQ_SUBOPEN", "SQ_CLOSE");
    } else {
        playQueuedModelClose();
        DROP_MODEL_CLOSES(this)
        clearQueuedText();
    }
}

void beNDMWStatusSubSlot::refreshSlotList() {
    runMessageScript("txt_status.lua", STATUS_MSG_SELECT_SLOT);
    runMessageScript("txt_status.lua", STATUS_MSG_SUB_SLOTS_TITLE);
    for (int i = 0; i < slotsOf(*this)->getCount(); i++) {
        beNDMWItemBase *item = (beNDMWItemBase *)slotsOf(*this)->get(i);
        const char *onOff;
        if (item == 0) {
            onOff = "DISPOFF";
        } else {
            igVec3f color;
            onOff = "DISPON";
            const char *name = item->getRecordString((beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta()), "NAME");
            setCellText(this, FIELD_EQUIPMENT, g_statusFontNames[i], name);
            beNDMWItemBase::getRevisionColor(&color, item);
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString(FIELD_EQUIPMENT);
            _messenger->appendString(g_statusFontNames[i]);
            _messenger->appendVec3(igVec3f(color));
            _messenger->dispatchSelected("COLOR");
        }
        switchCell(this, FIELD_EQUIPMENT, g_statusFontNames[i], onOff);
    }
}

void beNDMWStatusSubSlot::showSlotDescription() {
    beNDMWItemBase *item = 0;
    if (_retCode != SELECT_NONE) item = _subSlot->get(_retCode);
    const char *onOff;
    if (item != 0) {
        setCellText(this, FIELD_MESSAGE, "font000", item->getRecordString(statusOf(this), "TXT"));
        onOff = "DISPON";
    } else {
        onOff = "DISPOFF";
    }
    switchCell(this, FIELD_MESSAGE, "font000", onOff);
}

/* The only slot was chosen: opens its menu. _st3 is 1 as in the weapon panel for a slot without pockets, but this
 * panel's openSlotMenu does not ask for it. */
void beNDMWStatusSubSlot::onSlotDecided() {
    setStep(this, SLOTS_MENU);
    _st3 = 1;
}

/* A yellow armor has no pockets: hides the cells of all five. */
void beNDMWStatusSubSlot::refreshPocket() {
    for (int i = 0; i < 5; i++) {
        const char *off = "DISPOFF";
        const char *upper;
        const char *lower;
        switch (i) {
        default: upper = "font100"; lower = "font200"; break;
        case 1: upper = "font101"; lower = "font201"; break;
        case 2: upper = "font102"; lower = "font202"; break;
        case 3: upper = "font103"; lower = "font203"; break;
        case 4: upper = "font104"; lower = "font204"; break;
        }
        switchCell(this, FIELD_EQUIPMENT, upper, off);
        switchCell(this, FIELD_EQUIPMENT, lower, off);
    }
}

/* Opens the menu over a yellow armor. It has no pockets, so editing them is always greyed; removing is possible when something is there. */
void beNDMWStatusSubSlot::openSlotMenu() {
    igSmartPointer<beNDMWStatusSelectE0> menuWin = beNDMWStatusSelectE0::_instantiateRefFromPool(userPool(this));
    addChild(this, menuWin, 0);
    menuWin->_selectMax = 3;
    menuWin->_entCode = STATUS_MSG_ARMOR_SLOT_MENU;
    igSmartPointer<igBoolList> enabled = igBoolList::_instantiateRefFromPool(userPool(this));
    appendTo(enabled.get(), true);
    beNDMWItemBaseList *slots = _subSlot;
    bool hasPocket = false;
    bool removable = false;
    if (slots->getCount() > 0 && slots->get(_kindListPos) != 0) removable = true;
    appendTo(enabled.get(), hasPocket);
    appendTo(enabled.get(), removable);
    menuWin->setDecideList(enabled);
    for (int i = 0; i < enabled->getCount(); i++) {
        const char *color = enabled->get(i) ? "DEFAULTCOLOR" : "CANCELCOLOR";
        _messenger->selectGroup("TEXTCTL");
        _messenger->appendString(FIELD_MESSAGE);
        _messenger->appendString(g_statusFontNames[i]);
        _messenger->dispatchSelected(color);
    }
}

/* Goes on with what was chosen in the menu over the slot. */
void beNDMWStatusSubSlot::onSlotMenuDecided() {

    int entry = _retCode;
    switch (entry) {
    case SLOT_MENU_EXCHANGE:
        setStep(this, SLOTS_CHANGE);
        break;
    case SLOT_MENU_POCKETS:
        setStep(this, SLOTS_POCKET);
        break;
    case SLOT_MENU_REMOVE: /* equips nothing in the slot, then opens the page afresh */
        _retCode = SELECT_NONE;
        equipSelected();
        _retCode = _kindListPos;
        refreshSlotList();
        recalcPlayer(this);
        sendSubWindow(this, "UPDATE");
        setState(this, WINDOW_OPEN);
        setStep(this, SLOTS_OPEN_LIST);
        break;
    }
}

void beNDMWStatusSubSlot::openDeviceFolder() {

    igSmartPointer<beNDMWStatusCtrlD0> win = beNDMWStatusCtrlD0::_instantiateRefFromPool(userPool(this));
    addChild(this, win, 0);
    CLOSE_TEXT_LATER(win, FIELD_MESSAGE, "font100");
    win->runMessageScript("txt_status.lua", STATUS_MSG_SELECT_ITEM_TO_EQUIP);
    win->_kindList->append(ITEM_KIND_YELLOW_ARMOR);
    win->_isEquipDisable = 1;
    win->_isUnknownDisable = 1;
    win->_isAutoClose = 0;
}

/* Whether the player has the level that the device at `index` of the folder asks for. */
bool beNDMWStatusSubSlot::canEquip(int index) {
    beNDMWItemBase *item = _deviceFolder->get(index);
    beNDMWStatus *status = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
    int level = _playerList->searchInt("LEVEL")->_data;
    return level >= item->getRecordInt(status, "LVPOINT");
}

/* Equips the device chosen in the folder, or takes it off when it was equipped there. */
void beNDMWStatusSubSlot::equipSelected() {
    assignEquipment(_subSlot, _kindListPos, _retCode);
}

/* Empty like the six functions for pockets below: a yellow armor has none. */
void beNDMWStatusSubSlot::previewPocketDevice(int index) {
}

/* Previews a row of the device folder in the slot; -1 previews the slot empty. */
void beNDMWStatusSubSlot::previewSlotDevice(int index) {
    previewEquipment(_subSlot, _kindListPos, index);
}

/* What an equipment panel does with pockets, and empties when the first weapon changes. The base class asks every panel for these, but a yellow
 * armor has no pockets: its menu greys that entry, so update never gets here. */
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

/* The device folder, or the bank's: a list of pages of twelve with a description. Its owner decides through the lists of kinds what can be
 * chosen, and gets the device's index in the folder as its answer; then the window closes, or waits to be opened again at the same row. */
void beNDMWStatusCtrlD0::update() {
    igObjectList *list;

    switch (_st0) {
    case WINDOW_OPEN:
        CLOSE_TEXT_LATER(this, FIELD_LIST_TITLE, g_statusFontNames[0]);
        if (_isBankFolder) {
            runMessageScript("txt_shop.lua", SHOP_MSG_TITLE_ITEM_BANK);
        } else {
            runMessageScript("txt_status.lua", STATUS_MSG_DEVICE_FOLDER_TITLE);
        }
        for (int i = 0; i < DEVICE_ROWS; i++)
            queueText(FIELD_LIST_NAMES, g_statusFontNames[i], " ", "LEFT");
        for (int i = 0; i < DEVICE_ROWS; i++)
            queueText(FIELD_LIST_REST, g_statusFontNames[i], " ", "RIGHT");
        if (_isBankFolder) {
            queueText(FIELD_BANK_PAGE, g_statusFontNames[0], " ", "RIGHT");
            queueText(FIELD_BANK_PAGE, g_statusFontNames[1], " ", "RIGHT");
        } else {
            queueText(FIELD_DEVICE_PAGE, g_statusFontNames[0], " ", "RIGHT");
            queueText(FIELD_DEVICE_PAGE, g_statusFontNames[1], " ", "RIGHT");
        }
        queueText(FIELD_MESSAGE, g_statusFontNames[0], " ", "LEFT");

        {
            igSmartPointer<beNDMWStatusSelectE1> win = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
            addChild(this, win, 0);
            win.p->_selectMax = updatePageCount();
            win->setDecideList(_decideList);
            win->_offsetPos.set(AT_LIST);
            win->_startPoint = 0;
        }
        countChildren(this);
        presentModelAtOrigin("i_stfolder", 0, "SQ_AWINONOPEN", "SQ_CLOSE");
        presentPageArrows(igVec3f(-146.0f, 25.0f, 0.0f), igVec3f(85.0f, 25.0f, 0.0f));
        nextState(this);
    case WINDOW_RUN:
        switch (_st1) {
        case DEVICE_LIST_REFRESH:
            refreshText(1, 1);
            nextStep(this);
        case DEVICE_LIST_CHOOSE:
            if (!childClosed(this)) {
                if (_retCode != SELECT_NONE) {
                    if (_retCode != _st3) {
                        refreshText(0, 1);
                        _st3 = _retCode;
                        return;
                    }
                    beNDMWWindowSelect *mother = (beNDMWWindowSelect *)_subWindow->get(0);
                    if (mother->canRequestFO2TOP()) {
                        bool ready = false;
                        if (prevPage()) {
                            ready = true;
                        } else if (nextPage()) {
                            ready = true;
                        }
                        if (ready) {
                            setState(mother, WINDOW_RELOAD);
                            mother->_selectMax = updatePageCount();
                            mother->setDecideList(_decideList);
                            setStep(this, DEVICE_LIST_REFRESH);
                            return;
                        }
                    }
                }
            } else {
                if (_retCode != SELECT_NONE) {
                    _mother->_retCode = RowIndex(_nowPage * DEVICE_ROWS, _retCode);
                    _cursor = _retCode;
                } else {
                    _mother->_retCode = SELECT_NONE;
                }
                if (_isAutoClose) {
                    nextState(this);
                    return;
                }
                nextStep(this);
                return;
            }
            break;
        case DEVICE_LIST_PICKED:
            switch (_st2) {
            case DEVICE_LIST_REOPEN:

                {
                    igSmartPointer<beNDMWStatusSelectE1> win = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
                    addChild(this, win, 0);
                    beDataObjList *rec = getPlayer(this);
                    if (_isBankFolder) {
                        list = rec->searchObjectList("BANKDEVICE")->_data;
                    } else {
                        beDataObjObjectList *folder = rec->searchObjectList("DEVICEFOLDER");
                        list = folder->_data;
                    }
                    if (_cursor + _nowPage * DEVICE_ROWS >= list->getCount()) {
                        if (_cursor == 0) {
                            if (_nowPage > 0) {
                                _nowPage = _nowPage - 1;
                            }
                        } else {
                            _cursor = _cursor - 1;
                        }
                    }
                    if (_nowPage == 0) {
                        _messenger->sendNamed("MODELCTRL", "i_stcursorleft", 0, "SQ_HIDE");
                    }
                    if (list->getCount() <= (_nowPage + 1) * DEVICE_ROWS) {
                        _messenger->sendNamed("MODELCTRL", "i_stcursorright", 0, "SQ_HIDE");
                    }
                    win.p->_selectMax = updatePageCount();
                    win->setDecideList(_decideList);
                    win->_offsetPos.set(AT_LIST);
                    win->_startPoint = _cursor;
                }
                setState(this, WINDOW_RUN);
                return;
            }
            break;
        }
        break;
    case WINDOW_CLOSE:
        beginClose(this);
        for (int i = 0; i < DEVICE_ROWS; i++) {
            resetCellColor(this, FIELD_LIST_NAMES, g_statusFontNames[i]);
            resetCellColor(this, FIELD_LIST_REST, g_statusFontNames[i]);
        }
        return;
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

enum { BIT_DIGITS = 7 };

/* What stands before the name of an equipped device, and before every other one (Shift-JIS codes of the game's font). */
#define EQUIPPED_MARK "\x81\xba"
#define PLAIN_MARK "\x8aq"

/* Writes the page of the device folder (or of the bank's) again: the names with their mark, in the colour of their upgrade or greyed when they cannot
 * be chosen, and the page number; and, or only, the description of the device under the cursor. The descriptions of weapons and blue armor end
 * in front of the number of pockets, which is added here, unless the device is not identified. */
void beNDMWStatusCtrlD0::refreshText(int refreshRows, int refreshDescription) {
    beDataObjList *player = getPlayer(this);
    beNDMWItemBaseList *folder;
    if (_isBankFolder) {
        beDataObjObjectList *record = player->searchObjectList("BANKDEVICE");
        folder = (beNDMWItemBaseList *)record->_data.p;
    } else {
        beDataObjObjectList *record = player->searchObjectList("DEVICEFOLDER");
        folder = (beNDMWItemBaseList *)record->_data.p;
    }
    beNDMWStatus *status = statusOf(this);
    igSmartPointer<igStringObj> line(((beSystem *)_insight->getManagerByType(beSystem::getClassMeta()))->_globalStrObj);
    char page[2];
    char chipDigit[2];
    char armorDigit[2];
    if (refreshRows != 0) {
        for (int i = 0; i < DEVICE_ROWS; i++) {
            const char *onOff;
            int index = _nowPage * DEVICE_ROWS + i;
            if (index < folder->getCount()) {
                beNDMWItemBase *item = folder->get(index);
                const char *name = item->getRecordString(status, "NAME");
                line->set(name);
                if (item->_isEquip) {
                    line->prepend(EQUIPPED_MARK);
                } else {
                    line->prepend(PLAIN_MARK);
                }
                _messenger->selectGroup("TEXTCTL");
                _messenger->appendString(FIELD_LIST_NAMES);
                _messenger->appendString(g_statusFontNames[i]);
                beMessenger *messenger = _messenger;
                messenger->appendString(line->getBuffer());
                _messenger->dispatchSelected("TEXTSET");
                _messenger->selectGroup("TEXTCTL");
                _messenger->appendString(FIELD_LIST_NAMES);
                _messenger->appendString(g_statusFontNames[i]);
                if (_decideList->get(i)) {
                    igVec3f color;
                    beMessenger *messenger = _messenger;
                    beNDMWItemBase::getRevisionColor(&color, item);
                    messenger->appendVec3(color);
                    _messenger->dispatchSelected("COLOR");
                } else {
                    _messenger->dispatchSelected("CANCELCOLOR");
                }
                setCellText(this, FIELD_LIST_REST, g_statusFontNames[i], " ");
                onOff = "DISPON";
            } else {
                onOff = "DISPOFF";
            }
            switchCell(this, FIELD_LIST_NAMES, g_statusFontNames[i], onOff);
            switchCell(this, FIELD_LIST_REST, g_statusFontNames[i], onOff);
        }
        page[0] = _nowPage + '1';
        page[1] = 0;
        _messenger->selectGroup("TEXTCTL");
        if (_isBankFolder) {
            _messenger->appendString(FIELD_BANK_PAGE);
        } else {
            _messenger->appendString(FIELD_DEVICE_PAGE);
        }
        _messenger->appendString(g_statusFontNames[0]);
        _messenger->appendString(page);
        _messenger->dispatchSelected("TEXTSET");
        page[0] = _maxPage + '0';
        page[1] = 0;
        _messenger->selectGroup("TEXTCTL");
        if (_isBankFolder) {
            _messenger->appendString(FIELD_BANK_PAGE);
        } else {
            _messenger->appendString(FIELD_DEVICE_PAGE);
        }
        _messenger->appendString(g_statusFontNames[1]);
        _messenger->appendString(page);
        _messenger->dispatchSelected("TEXTSET");
    }
    if (refreshDescription != 0) {
        const char *onOff;
        int index = RowIndex(_nowPage * DEVICE_ROWS, _retCode);
        if (index < folder->getCount()) {
            beNDMWItemBase *item = folder->get(index);
            const char *text = item->getRecordString(status, "TXT");
            if (item->_kindNo == ITEM_KIND_WEAPON) {
                if (item->_recNo != UNIDENTIFIED_WEAPON) {
                    chipDigit[1] = 0;
                    chipDigit[0] = ((beNDMWItemBlueArmor *)item)->_pocket + '0';
                    line->set(text);
                    line->append(chipDigit);
                    text = line->getBuffer();
                }
            } else if (item->_kindNo == ITEM_KIND_BLUE_ARMOR && item->_recNo != UNIDENTIFIED_BLUE_ARMOR) {
                armorDigit[1] = 0;
                armorDigit[0] = ((beNDMWItemBlueArmor *)item)->_pocket + '0';
                line->set(text);
                line->append(armorDigit);
                text = line->getBuffer();
            }
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString(FIELD_MESSAGE);
            _messenger->appendString(g_statusFontNames[0]);
            if (text != 0) {
                _messenger->appendString(text);
            } else {
                _messenger->appendString(" ");
            }
            _messenger->dispatchSelected("TEXTSET");
            onOff = "DISPON";
        } else {
            onOff = "DISPOFF";
        }
        switchCell(this, FIELD_MESSAGE, g_statusFontNames[0], onOff);
    }
}

int beNDMWStatusCtrlD0::updatePageCount() {
    beDataObjList *player = getPlayer(this);
    beNDMWItemBaseList *folder;
    if (_isBankFolder) {
        beDataObjObjectList *record = player->searchObjectList("BANKDEVICE");
        folder = (beNDMWItemBaseList *)record->_data.p;
    } else {
        beDataObjObjectList *record = player->searchObjectList("DEVICEFOLDER");
        folder = (beNDMWItemBaseList *)record->_data.p;
    }
    int pages;
    if (folder->getCount() % DEVICE_ROWS != 0) {
        pages = folder->getCount() / DEVICE_ROWS + 1;
    } else {
        pages = folder->getCount() / DEVICE_ROWS;
    }
    _maxPage = pages;
    int left = folder->getCount() - _nowPage * DEVICE_ROWS;
    int shown;
    if (left >= DEVICE_ROWS) {
        shown = DEVICE_ROWS;
    } else {
        shown = left % DEVICE_ROWS;
    }
    _decideList->_count = 0;
    for (int row = 0; row < shown; row++) {
        beNDMWItemBase *item = folder->get(_nowPage * DEVICE_ROWS + row);
        bool enabled = true;
        if (_kindList->getCount() > 0) {
            enabled = false;
            for (int k = 0; k < _kindList->getCount(); k++) {
                int kind = _kindList->get(k);
                if (kind == ITEM_KIND_ABILITY_CHIP) {
                    if (item->_kindNo == ITEM_KIND_ABILITY_CHIP) {
                        beNDMWStatus *status = (beNDMWStatus *)_insight->getManagerByType(beNDMWStatus::getClassMeta());
                        bool isWU = item->getRecordBool(status, "WU");
                        bool isBlueAB = item->getRecordBool(status, "BLUEAB");
                        bool fits;
                        switch (_isAbType) {
                        default: fits = true; break;
                        case 0: fits = isWU; break;
                        case 1: fits = isBlueAB; break;
                        }
                        if (fits == true) { enabled = true; break; }
                    }
                } else if ((kind == ITEM_KIND_WEAPON && item->_kindNo == ITEM_KIND_WEAPON) || (kind == ITEM_KIND_BLUE_ARMOR && item->_kindNo == ITEM_KIND_BLUE_ARMOR) || (kind == ITEM_KIND_YELLOW_ARMOR && item->_kindNo == ITEM_KIND_YELLOW_ARMOR)) {
                    enabled = true;
                    break;
                }
            }
        }
        if (_isEquipDisable && item->_isEquip) enabled = false;
        if (_isUnknownDisable) {
            if ((item->_kindNo == ITEM_KIND_WEAPON && item->_recNo == UNIDENTIFIED_WEAPON) || (item->_kindNo == ITEM_KIND_BLUE_ARMOR && item->_recNo == UNIDENTIFIED_BLUE_ARMOR) || (item->_kindNo == ITEM_KIND_YELLOW_ARMOR && item->_recNo == UNIDENTIFIED_YELLOW_ARMOR)) enabled = false;
        }
        if (_isUnknownEnable) {
            if ((item->_kindNo == ITEM_KIND_WEAPON && item->_recNo == UNIDENTIFIED_WEAPON) || (item->_kindNo == ITEM_KIND_BLUE_ARMOR && item->_recNo == UNIDENTIFIED_BLUE_ARMOR) || (item->_kindNo == ITEM_KIND_YELLOW_ARMOR && item->_recNo == UNIDENTIFIED_YELLOW_ARMOR)) enabled = true;
            else enabled = false;
        }
        appendTo(_decideList.get(), enabled);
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
    return RowIndex(_nowPage * DEVICE_ROWS, row);
}

enum FolderStep { FOLDER_MENU, FOLDER_DEVICES, FOLDER_KEYS, FOLDER_DISKS, FOLDER_BITS };
enum DevicesPhase { DEVICES_OPEN, DEVICES_CHOOSE, DEVICES_WAIT_MENU, DEVICES_WAIT_CLOSED, DEVICES_RESTART };

void beNDMWStatusCtrlFolder::update() {
    beNDMWStatusCtrlD0 *found;
    switch (_st0) {
    case WINDOW_OPEN:

        OPEN_CHILD(beNDMWStatusTitle04, STATUS_MSG_FOLDER_TITLE);
        _folderMenu = 0;
        nextState(this);
        setStep(this, FOLDER_MENU);
    case WINDOW_RUN:
        switch (_st1) {
        case FOLDER_MENU:
            switch (_st2) {
            case MENU_OPEN:

                {
                    igSmartPointer<beNDMWStatusSelect01> menu = beNDMWStatusSelect01::_instantiateRefFromPool(userPool(this));
                    addChild(this, menu, STATUS_MSG_FOLDER_MENU);
                    menu->_startPoint = _folderMenu;
                    menu->queueText(FIELD_MESSAGE, g_statusFontNames[0], " ", "LEFT");
                }
                countChildren(this);
                nextSubStep(this);
            case MENU_DESCRIBE:
                if (_retCode != SELECT_NONE) {
                    runMessageScript("txt_status.lua", STATUS_MSG_ABOUT_FOLDER + _retCode);
                }
                nextSubStep(this);
                _st3 = _retCode;
            case MENU_WAIT:
                if (!childClosed(this)) {
                    if (_retCode == SELECT_NONE) { return; }
                    if (_st3 == _retCode) { return; }
                    setSubStep(this, MENU_DESCRIBE);
                    return;
                }
                if (_retCode != SELECT_NONE) {
                    _folderMenu = _retCode;
                }
                switch (_retCode) {
                case FOLDER_MENU_DEVICES:
                    setStep(this, FOLDER_DEVICES);
                    return;
                case FOLDER_MENU_KEYS:
                    setStep(this, FOLDER_KEYS);
                    return;
                case FOLDER_MENU_DISKS:
                    setStep(this, FOLDER_DISKS);
                    return;
                case FOLDER_MENU_BITS:
                    setStep(this, FOLDER_BITS);
                    return;
                default:
                    nextState(this);
                    return;
                }
            }
            break;
        case FOLDER_DEVICES:
            switch (_st2) {
            case DEVICES_OPEN:

                {
                    igSmartPointer<beNDMWStatusCtrlD0> deviceList = beNDMWStatusCtrlD0::_instantiateRefFromPool(userPool(this));
                    addChild(this, deviceList, 0);
                    deviceList->_isAutoClose = 0;
                }
                countChildren(this);
                nextSubStep(this);
            case DEVICES_CHOOSE:
                if (_st3 == 0) {
                    runMessageScript("txt_status.lua", STATUS_MSG_SELECT_ITEM);
                    _st3 = 1;
                }
                found = findChild<beNDMWStatusCtrlD0>(*this);
                if (found != 0) {
                    if (_retCode == SELECT_NONE) {
                        switchCell(this, FIELD_MESSAGE, "font100", "DISPOFF");
                        setState(found, WINDOW_CLOSE);
                        setSubStep(this, DEVICES_WAIT_CLOSED);
                        return;
                    }
                    if (found->_st0 == WINDOW_RUN && found->_st1 == DEVICE_LIST_PICKED) {
                        switchCell(this, FIELD_MESSAGE, "font100", "DISPOFF");

                        {
                            igSmartPointer<beNDMWStatusSubMenu> subMenu = beNDMWStatusSubMenu::_instantiateRefFromPool(userPool(this));
                            addChild(this, subMenu, _retCode);
                            subMenu->_selectDevice = _retCode;
                            subMenu->setDeviceFolderList(found);
                        }
                        countChildren(this);
                        nextSubStep(this);
                        return;
                    }
                }
                break;
            case DEVICES_WAIT_MENU:
                if (_subWindow.p->_count != _nowProcKazu) {
                    countChildren(this);
                    _retCode = 0;
                    playQueuedModelClose();
                    DROP_MODEL_CLOSES(this)
                    clearQueuedText();
                    found = findChild<beNDMWStatusCtrlD0>(*this);
                    if (found != 0) {
                        setSubStep(found, DEVICE_LIST_REOPEN);
                        setSubStep(this, DEVICES_CHOOSE);
                        return;
                    }
                    setSubStep(this, DEVICES_RESTART);
                    return;
                }
                break;
            case DEVICES_WAIT_CLOSED:
                found = findChild<beNDMWStatusCtrlD0>(*this);
                if (found == 0) {
                    _retCode = _folderMenu;
                    setStep(this, FOLDER_MENU);
                    return;
                }
                break;
            case DEVICES_RESTART:
                if (childClosed(this)) {
                    setSubStep(this, DEVICES_OPEN);
                    return;
                }
                break;
            }
            break;
        case FOLDER_KEYS:
        case FOLDER_DISKS:
        case FOLDER_BITS:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWWindowCtrl> child;
                    switch (_st1) {
                    case FOLDER_KEYS:
                        child = beNDMWStatusCtrlFlag::_instantiateRefFromPool(userPool(this));
                        break;
                    case FOLDER_DISKS:
                        child = beNDMWStatusCtrlDisk::_instantiateRefFromPool(userPool(this));
                        break;
                    case FOLDER_BITS:
                        child = beNDMWStatusCtrlBit::_instantiateRefFromPool(userPool(this));
                        break;
                    }
                    addChild(this, child, 0);
                }
                countChildren(this);
                nextSubStep(this);
            case CHILD_WAIT:
                if (childClosed(this)) {
                    _retCode = _folderMenu;
                    setStep(this, FOLDER_MENU);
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

enum KeysStep { KEYS_REFRESH, KEYS_SHOW };

/* The key folder: lists the key items the players have, and shows the description of the one under the cursor. The list is only to look at, so any
 * button that closes the row window closes the folder. */
void beNDMWStatusCtrlFlag::update() {
    switch (_st0) {
    case WINDOW_OPEN: {
        _messenger->sendGroup("GAMERAM", "GETCOMMON");
        igUnsignedCharList *flags = (igUnsignedCharList *)((beDataObjList *)_messenger->getObject(0))->searchBoolList("FLAGFOLDER")->_data.p;
        /* one flag for each key item, by its number in the table impItem */
        for (int i = 0; i < flags->getCount(); i++) {
            if (flags->get(i) != 0) _impItems->append(i);
        }
        CLOSE_TEXT_LATER(this, FIELD_LIST_TITLE, g_statusFontNames[0]);
        runMessageScript("txt_status.lua", STATUS_MSG_KEY_FOLDER_TITLE);
        for (int i = 0; i < DEVICE_ROWS; i++) {
            queueText(FIELD_LIST_NAMES, g_statusFontNames[i], " ", "LEFT");
        }
        queueText(FIELD_DEVICE_PAGE, g_statusFontNames[0], " ", "RIGHT");
        queueText(FIELD_DEVICE_PAGE, g_statusFontNames[1], " ", "RIGHT");
        queueText(FIELD_MESSAGE, g_statusFontNames[0], " ", "LEFT");
        {
            igSmartPointer<beNDMWStatusSelectE1> win = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
            addChild(this, win, 0);
            int itemCount = _impItems->getCount();
            if (itemCount == 0) {
                win->_selectMax = 1; /* the cursor needs a row to stand on */
            } else {
                win->_selectMax = itemCount;
            }
            win->_offsetPos.set(AT_LIST);
            win->_startPoint = 0;
            CLOSE_TEXT_LATER(win, FIELD_MESSAGE, "font100");
            win->runMessageScript("txt_status.lua", STATUS_MSG_SCROLL_HELP);
        }
        countChildren(this);
        presentModelAtOrigin("i_stfolder", 0, "SQ_FLAGOPEN", "SQ_CLOSE");
        nextState(this);
    }
    case WINDOW_RUN:
        switch (_st1) {
        case KEYS_REFRESH:
            refreshText(1, 1); /* names and description */
            nextStep(this);
        case KEYS_SHOW:
            if (!childClosed(this)) {
                /* the cursor has moved: _st2 is the row described last */
                if (_retCode != SELECT_NONE && _st2 != _retCode) {
                    refreshText(0, 1);
                    setSubStep(this, _retCode);
                }
            } else {
                nextState(this);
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

void beNDMWStatusCtrlFlag::refreshText(int refreshRows, int refreshDescription) {
    beDataBase *database = openDatabase(this, "impItem");
    if (refreshRows != 0) {
        for (int i = 0; i < _impItems->getCount(); i++) {
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString(FIELD_LIST_NAMES);
            _messenger->appendString(g_statusFontNames[i]);
            beMessenger *messenger = _messenger;
            messenger->appendString(database->getRecordString(_impItems->get(i), "NAME"));
            _messenger->dispatchSelected("TEXTSET");
        }
        for (int i = _impItems.p->getCount(); i < DEVICE_ROWS; i++) {
            switchCell(this, FIELD_LIST_NAMES, g_statusFontNames[i], "DISPOFF");
        }
    }
    if (refreshDescription != 0 && _impItems->getCount() > 0) {
        _messenger->selectGroup("TEXTCTL");
        _messenger->appendString(FIELD_MESSAGE);
        _messenger->appendString(g_statusFontNames[0]);
        beMessenger *messenger = _messenger;
        messenger->appendString(database->getRecordString(_impItems->get(_retCode), "TXT"));
        _messenger->dispatchSelected("TEXTSET");
    }
}

/* The step of the disk folder. matching construct: with _st1 itself in the switch of update, its code differs from the original's. */
static inline int st1Of(const beNDMWStatusCtrlDisk *w) { return w->_st1; }

/* DISKS_REOPEN: the window opens again and keeps its cursor. */
enum DisksStep {
    DISKS_OPEN, DISKS_REOPEN, DISKS_CHOOSE, DISKS_MENU, DISKS_SORT, DISKS_CHECK_GIVE, DISKS_GIVE, DISKS_LEAVE_GIVE
};
enum DiskGivePhase {
    DISK_GIVE_CLEAR, DISK_GIVE_CLEARED, DISK_GIVE_SHOW, DISK_GIVE_OPEN_PLAYERS, DISK_GIVE_WAIT_PLAYER, DISK_GIVE_OPEN_AMOUNT,
    DISK_GIVE_SHOW_AMOUNT, DISK_GIVE_WAIT_AMOUNT, DISK_GIVE_WAIT_DONE, DISK_GIVE_REFUSE = 10, DISK_GIVE_WAIT_REFUSAL
};
enum RefusalPhase { REFUSAL_OPEN, REFUSAL_COUNT, REFUSAL_WAIT };
enum LeaveGivePhase { LEAVE_GIVE_CLEAR, LEAVE_GIVE_REOPEN };

/* The disk folder. A disk can change places with another one, or some of it can be given to another player: that window shows how many each of the
 * others has, and asks for the player and the amount. A disk one has none of, a full receiver or playing alone end in a message. */
void beNDMWStatusCtrlDisk::update() {
    switch (_st0) {
    case WINDOW_OPEN: {
        if (_st1 == DISKS_OPEN) _cursor = 0;
        getPlayer(this)->searchObjectList("DISKFOLDER");
        presentModelAtOrigin("i_stfolder", 0, "SQ_AWINOFFOPEN", "SQ_CLOSE");
        CLOSE_TEXT_LATER(this, FIELD_LIST_TITLE, g_statusFontNames[0]);
        runMessageScript("txt_status.lua", STATUS_MSG_DISK_FOLDER_TITLE);
        for (int i = 0; i < DEVICE_ROWS; i++)
            queueText(FIELD_LIST_NAMES, g_statusFontNames[i], " ", "LEFT");
        for (int j = 0; j < DEVICE_ROWS; j++)
            queueText(FIELD_LIST_COUNTS, g_statusFontNames[j], " ", "RIGHT");
        queueText(FIELD_MESSAGE, g_statusFontNames[0], " ", "LEFT");
        nextState(this);
    }
    case WINDOW_RUN:
        switch (st1Of(this)) {
        case DISKS_OPEN: {

            { igSmartPointer<beNDMWStatusSelectE1> diskWin = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
                addChild(this, diskWin, 0);
                getPlayer(this)->searchObjectList("DISKFOLDER");
                diskWin->_selectMax = DISK_ROWS;
                diskWin->_offsetPos.set(AT_LIST);
                diskWin->_startPoint = _cursor;
                CLOSE_TEXT_LATER(diskWin, FIELD_MESSAGE, "font100");
                diskWin->runMessageScript("txt_status.lua", STATUS_MSG_SELECT_ITEM);
            }
            countChildren(this);
            setStep(this, DISKS_CHOOSE);
            setSubStep(this, _cursor);
            _st3 = NO_ROW_SHOWN;
            refreshText(1, 0);
            return;
        }
        case DISKS_CHOOSE:
            if (!childClosed(this)) {
                if (_retCode != SELECT_NONE && (_st2 != _retCode || _st3 == NO_ROW_SHOWN)) {
                    refreshText(0, 1);
                    setSubStep(this, _retCode);
                    return;
                }
                break;
            }
            switch (_retCode) {
            case -1:
                nextState(this);
                return;
            default:
                nextStep(this);
                _cursor = _retCode;
                return;
            }
        case DISKS_MENU:
            switch (_st2) {
            case MENU_OPEN: {
                static ModelNameTable openSequences = {{"SQ_OPEN00", "SQ_OPEN01", "SQ_OPEN02", "SQ_OPEN03", "SQ_OPEN04", "SQ_OPEN05", "SQ_OPEN06", "SQ_OPEN07", "SQ_OPEN08", "SQ_OPEN09", "SQ_OPEN10", "SQ_OPEN11"}};
                ModelNameTable sequences = openSequences;
                presentModel("i_stcursor04", 0, sequences.v[_cursor], (const char *)0, igVec3f(AT_LIST));

                { igSmartPointer<beNDMWStatusSelectE1> actionWin = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
                    addChild(this, actionWin, 0);
                    actionWin->_selectMax = 2;
                    actionWin->_offsetPos.set(AT_ACTIONS);
                    actionWin->_startPoint = 0;
                    actionWin->presentModelAtOrigin("i_stmenu02", 0, "SQ_2LINEOPEN", "SQ_CLOSE");
                    actionWin->queueText(FIELD_ACTION_MENU, g_statusFontNames[0], " ", "LEFT");
                    actionWin->queueText(FIELD_ACTION_MENU, g_statusFontNames[1], " ", "LEFT");
                }
                countChildren(this);
                nextSubStep(this);
            }
            case MENU_DESCRIBE:
                runMessageScript("txt_status.lua", STATUS_MSG_SORT_OR_GIVE);
                nextSubStep(this);
            case MENU_WAIT:
                if (childClosed(this)) {
                    switch (_retCode) {
                    case DISK_MENU_SORT: setStep(this, DISKS_SORT); return;
                    case DISK_MENU_GIVE: setStep(this, DISKS_CHECK_GIVE); return;
                    default:
                        closeRowMark(this);
                        setStep(this, DISKS_OPEN);
                        return;
                    }
                }
                break;
            }
            break;
        case DISKS_SORT:
            switch (_st2) {
            case MENU_OPEN: {

                { igSmartPointer<beNDMWStatusSelectE1> orderWin = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
                    addChild(this, orderWin, 0);
                    getPlayer(this)->searchObjectList("DISKFOLDER");
                    orderWin->_selectMax = DISK_ROWS;
                    orderWin->_offsetPos.set(AT_LIST);
                    orderWin->_startPoint = _cursor;

                    igSmartPointer<igBoolList> enabled = igBoolList::_instantiateRefFromPool(userPool(this));
                    for (int i = 0; i < DISK_ROWS; i++) {
                        if (i == _cursor) { appendTo(enabled.get(), false); } else { appendTo(enabled.get(), true); }
                    }
                    /* matching construct: setDecideList() is expanded here (9604 bytes, retail 9540), where retail is past the inline
                     * budget and calls the assignment; this function has used about 7500 of the 10000 nodes at this point */
                    ObjectRef_AssignRetained((void **)&orderWin->_decideList.p, (igObject *)enabled.p);
                }
                countChildren(this);
                nextSubStep(this);
            }
            case MENU_DESCRIBE:
                nextSubStep(this);
                _st3 = _cursor;
                return;
            case MENU_WAIT:
                if (!childClosed(this)) {
                    if (_retCode != SELECT_NONE && _st3 != _retCode) {
                        refreshText(0, 1);
                        _st3 = _retCode;
                        return;
                    }
                } else {
                    if (_retCode != SELECT_NONE) {
                        beNDMWItemBaseList *disks = (beNDMWItemBaseList *)getPlayer(this)->searchObjectList("DISKFOLDER")->_data.p;
                        igSmartPointer<beNDMWItemDisk> cursorDisk((beNDMWItemDisk *)disks->get(_cursor));
                        igSmartPointer<beNDMWItemDisk> targetDisk((beNDMWItemDisk *)disks->get(_retCode));
                        disks->set(_cursor, targetDisk);
                        disks->set(_retCode, cursorDisk);
                    }
                    closeRowMark(this);
                    setStep(this, DISKS_OPEN);
                    return;
                }
                break;
            }
            break;
        case DISKS_CHECK_GIVE:
            switch (_st2) {
            case REFUSAL_OPEN: {
                beNDMWItemBaseList *ownDisks = (beNDMWItemBaseList *)getPlayer(this)->searchObjectList("DISKFOLDER")->_data.p;
                beNDMWItemDisk *item = (beNDMWItemDisk *)ownDisks->get(_cursor);
                if (item->_kazu <= 0) {

                    { igSmartPointer<beNDMWShopSelect00> emptyWin = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                        addChild(this, emptyWin, 0);
                        nextSubStep(this);
                        CLOSE_TEXT_LATER(emptyWin, FIELD_MESSAGE, g_statusFontNames[0]);
                        emptyWin->runMessageScript("txt_status.lua", STATUS_MSG_NO_DISK);
                    }
                } else {
                    _playerNoList->removeAll();
                    _diskList->removeAll();
                    for (int i = 0; i < MAX_PLAYERS; i++) {
                        beDataObjList *player = (beDataObjList *)getPlayer(this, i);
                        if (player->searchBool("ISUSE")->_data && i != _playerNo) {
                            _playerNoList->append(i);
                            beNDMWItemBaseList *disks = (beNDMWItemBaseList *)player->searchObjectList("DISKFOLDER")->_data.p;
                            beNDMWItemDisk *found = 0;
                            for (int k = 0; k < disks->getCount(); k++) {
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
                    if (_playerNoList->getCount() <= 0) {

                        { igSmartPointer<beNDMWShopSelect00> noPlayerWin = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                            addChild(this, noPlayerWin, 0);
                            nextSubStep(this);
                            CLOSE_TEXT_LATER(noPlayerWin, FIELD_MESSAGE, g_statusFontNames[0]);
                            noPlayerWin->runMessageScript("txt_status.lua", STATUS_MSG_NOBODY_FOR_DISK);
                        }
                    } else {
                        setStep(this, DISKS_GIVE);
                        _receipt = 0;
                        return;
                    }
                }
                break;
            }
            case REFUSAL_COUNT:
                countChildren(this);
                nextSubStep(this);
            case REFUSAL_WAIT:
                if (childClosed(this)) {
                    closeRowMark(this);
                    setStep(this, DISKS_OPEN);
                    return;
                }
                break;
            }
            break;
        case DISKS_GIVE:
            switch (_st2) {
            case DISK_GIVE_CLEAR:
                closeRowMark(this);
                playQueuedModelClose();
                DROP_MODEL_CLOSES(this)
                clearQueuedText();
            case DISK_GIVE_CLEARED:
                nextSubStep(this);
                return;
            case DISK_GIVE_SHOW: {
                switch (_playerNoList->getCount()) {
                case 1:
                default:
                    presentModelAtOrigin("i_stmenu02", 0, "SQ_1ITEMOPEN", "SQ_CLOSE");
                    break;
                case 2:
                    presentModelAtOrigin("i_stmenu02", 0, "SQ_2ITEMOPEN", "SQ_CLOSE");
                    break;
                case 3:
                    presentModelAtOrigin("i_stmenu02", 0, "SQ_3ITEMOPEN", "SQ_CLOSE");
                    break;
                }
                CLOSE_TEXT_LATER(this, FIELD_GIVE_TITLE, "font000");
                CLOSE_TEXT_LATER(this, FIELD_GIVE_TITLE, "font001");
                runMessageScript("txt_status.lua", STATUS_MSG_GIVE_DISKS);
                beNDMWItemBaseList *disks = (beNDMWItemBaseList *)getPlayer(this)->searchObjectList("DISKFOLDER")->_data.p;
                beNDMWStatus *status = statusOf(this);
                beNDMWItemBase *disk = disks->get(_cursor);
                queueText(FIELD_LIST_NAMES, "font000", disk->getRecordString(status, "NAME"), "LEFT");
                /* matching construct: `_sendDisk = disk` is expanded, as the order window's decide list above */
                beNDMWLoadIntf2_igObject_Retain((ObjectRefTarget *)disk);
                beNDMWLoadIntf2_igObject_Release(_sendDisk.p);
                _sendDisk.p = (beNDMWItemDisk *)disk;
                static CellNameRow playerCells = {{"font001", "font002", "font003"}};
                CellNameRow names = playerCells;
                for (int i = 0; i < _playerNoList->getCount(); i++) {
                    igObjectList *playerNames = getPlayer(this, _playerNoList->get(i))->searchObjectList("PLAYERNAME")->_data;
                    if (playerNames->getCount() > 0) {
                        igSmartPointer<igObject> playerName(playerNames->get(0));
                        queueObjectText(FIELD_LIST_NAMES, names.v[i], playerName, "LEFT");
                    }
                    char countText[8];
                    countText[0] = ((beNDMWItemDisk *)_diskList->get(i))->_kazu + '0';
                    countText[1] = 0;
                    queueText(FIELD_LIST_COUNTS, names.v[i], countText, "CENTER");
                }
                {
                    char countText[2];
                    countText[0] = _sendDisk->_kazu + '0';
                    countText[1] = 0;
                    queueText(FIELD_GIVE_COUNTS, "font000", countText, "CENTER");
                }
                queueText(FIELD_GIVE_COUNTS, "font001", "0", "CENTER");
                nextSubStep(this);
            }
            case DISK_GIVE_OPEN_PLAYERS: {

                { igSmartPointer<beNDMWStatusSelectE1> playerWin = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
                    addChild(this, playerWin, 0);
                    playerWin->_offsetPos.set(AT_RECEIVERS);
                    playerWin->_selectMax = _playerNoList->getCount();
                    playerWin->_startPoint = _receipt;
                }
                countChildren(this);
                nextSubStep(this);
            }
            case DISK_GIVE_WAIT_PLAYER:
                if (childClosed(this)) {
                    if (_retCode == SELECT_NONE) {
                        setStep(this, DISKS_LEAVE_GIVE);
                        return;
                    }
                    _receipt = _retCode;
                    if (((beNDMWItemDisk *)_diskList->get(_receipt))->_kazu >= MAX_DISKS) {
                        setSubStep(this, DISK_GIVE_REFUSE);
                        return;
                    }
                    /* matching construct: markReceiver written out; past the inline budget here, it would be a call */
                    switch (_receipt) {
                    case 0:
                        presentModel("i_stcursor04", 0, "SQ_OPEN00", (const char *)0, igVec3f(AT_RECEIVERS));
                        break;
                    case 1:
                        presentModel("i_stcursor04", 0, "SQ_OPEN01", (const char *)0, igVec3f(AT_RECEIVERS));
                        break;
                    case 2:
                        presentModel("i_stcursor04", 0, "SQ_OPEN02", (const char *)0, igVec3f(AT_RECEIVERS));
                        break;
                    }
                    nextSubStep(this);
                    return;
                }
                break;
            case DISK_GIVE_OPEN_AMOUNT: {

                { igSmartPointer<beNDMWShopSelect52> quantityWin = beNDMWShopSelect52::_instantiateRefFromPool(userPool(this));
                    int held = _sendDisk->_kazu;
                    int room = MAX_DISKS - ((beNDMWItemDisk *)_diskList->get(_receipt))->_kazu;
                    _sendMax = held < room ? held : room;
                    addChild(this, quantityWin, _sendMax);
                    quantityWin->_offsetPos.set(68.0f, -3.0f, 0.0f);
                }
                countChildren(this);
                nextSubStep(this);
                return;
            }
            case DISK_GIVE_SHOW_AMOUNT: {
                char countText[2];
                countText[0] = '0' + _sendMax - _retCode;
                countText[1] = 0;
                setCellText(this, FIELD_GIVE_COUNTS, "font001", countText);
            }
                nextSubStep(this);
                _st3 = _retCode;
            case DISK_GIVE_WAIT_AMOUNT:
                if (!childClosed(this)) {
                    if (_retCode != SELECT_NONE && _retCode != _st3) {
                        setSubStep(this, DISK_GIVE_SHOW_AMOUNT);
                        return;
                    }
                } else {
                    int amount = _retCode;
                    if (amount == -1) {
                        setCellText(this, FIELD_GIVE_COUNTS, "font001", "0");
                        closeRowMark(this);
                        setSubStep(this, DISK_GIVE_OPEN_PLAYERS);
                        return;
                    }
                    {
                        amount = _sendMax - amount;
                        beNDMWItemDisk *sent = _sendDisk;
                        beNDMWItemDisk *received = (beNDMWItemDisk *)_diskList->get(_receipt);
                        { unsigned held = sent->_kazu; sent->_kazu = held - amount; }
                        { unsigned held = received->_kazu; received->_kazu = amount + held; }

                        { igSmartPointer<beNDMWShopSelect00> sentWin = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                            addChild(this, sentWin, 0);
                            runMessageScript("txt_status.lua", STATUS_MSG_CONFIRM_GIVE_DISK);
                        }
                        countChildren(this);
                        nextSubStep(this);
                        return;
                    }
                }
                break;
            case DISK_GIVE_WAIT_DONE:
                if (childClosed(this)) {
                    switchCell(this, FIELD_MESSAGE, "font000", "DISPOFF");
                    setCellText(this, FIELD_GIVE_COUNTS, "font001", "0");
                    closeRowMark(this);
                    setStep(this, DISKS_LEAVE_GIVE);
                    return;
                }
                break;
            case DISK_GIVE_REFUSE: {

                { igSmartPointer<beNDMWShopSelect00> fullWin = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                    addChild(this, fullWin, 0);
                    CLOSE_TEXT_LATER(fullWin, FIELD_MESSAGE, g_statusFontNames[0]);
                    fullWin->runMessageScript("txt_status.lua", STATUS_MSG_RECEIVER_DISKS_FULL);
                }
                countChildren(this);
                nextSubStep(this);
            }
            case DISK_GIVE_WAIT_REFUSAL:
                if (childClosed(this)) {
                    setCellText(this, FIELD_GIVE_COUNTS, "font001", "0");
                    closeRowMark(this);
                    setSubStep(this, DISK_GIVE_OPEN_PLAYERS);
                    return;
                }
                break;
            }
            break;
        case DISKS_LEAVE_GIVE:
            switch (_st2) {
            case LEAVE_GIVE_CLEAR:
                playQueuedModelClose();
                DROP_MODEL_CLOSES(this)
                clearQueuedText();
                nextSubStep(this);
            case LEAVE_GIVE_REOPEN:
                setState(this, WINDOW_OPEN);
                setStep(this, DISKS_REOPEN);
                return;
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

/* Holds a reference to `object` in the slot in place of the one it held. */
void **ObjectRef_AssignRetained(void **slot, igObject *object) {
    igObject::ref(object);
    igObject::release((igObject *)*slot);
    *slot = object;
    return slot;
}

void beNDMWStatusCtrlDisk::refreshText(int refreshRows, int refreshDescription) {
    char digit[2];
    beNDMWItemBaseList *disks = (beNDMWItemBaseList *)getPlayer(this)->searchObjectList("DISKFOLDER")->_data.p;
    beNDMWStatus *status = statusOf(this);
    if (refreshRows != 0) {
        digit[1] = 0;
        for (int i = 0; i < disks->getCount(); i++) {
            beNDMWItemDisk *disk = (beNDMWItemDisk *)disks->get(i);
            if (disk != 0) {
                const char *name = disk->getRecordString(status, "NAME");
                setCellText(this, FIELD_LIST_NAMES, g_statusFontNames[i], name);
                digit[0] = disk->_kazu + '0';
                setCellText(this, FIELD_LIST_COUNTS, g_statusFontNames[i], digit);
            }
        }
    }
    if (refreshDescription != 0) {
        int row = _retCode;
        if (row != -1) {
            const char *description = disks->get(row)->getRecordString(status, "TXT");
            setCellText(this, FIELD_MESSAGE, g_statusFontNames[0], description);
            switchCell(this, FIELD_MESSAGE, g_statusFontNames[0], "DISPON");
        } else {
            switchCell(this, FIELD_MESSAGE, g_statusFontNames[0], "DISPOFF");
        }
    }
}

enum BitsStep { BITS_NOBODY, BITS_SEND };

void beNDMWStatusCtrlBit::update() {
    switch (_st0) {
    case WINDOW_OPEN:
        _messenger->sendGroup("GAMERAM", "GETCOMMON");
        ((beDataObjList *)_messenger->getObject(0))->searchInt("NINZU");
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (getPlayer(this, i)->searchBool("ISUSE")->_data && i != _playerNo) {
                _playerNoList->append(i);
            }
        }
        nextState(this);
        if (_playerNoList->getCount() == 0) {
            setStep(this, BITS_NOBODY);
        } else {
            setStep(this, BITS_SEND);
        }
    case WINDOW_RUN:
        switch (_st1) {
        case BITS_NOBODY:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWShopSelect00> win = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                    addChild(this, win, 0);
                    CLOSE_TEXT_LATER(win, FIELD_MESSAGE, g_statusFontNames[0]);
                    runMessageScript("txt_status.lua", STATUS_MSG_NOBODY_FOR_BIT);
                }
                countChildren(this);
                nextSubStep(this);
                return;
            case CHILD_WAIT:
                if (childClosed(this)) {
                    nextState(this);
                }
                break;
            }
            break;
        case BITS_SEND:
            switch (_st2) {
            case CHILD_OPEN:
                {
                    igSmartPointer<beNDMWStatusCtrlSendBit> win = beNDMWStatusCtrlSendBit::_instantiateRefFromPool(userPool(this));
                    addChild(this, win, 0);
                    win->setPlayerNoList(_playerNoList);
                }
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

enum SendBitPhase { SEND_OPEN_PLAYERS, SEND_WAIT_PLAYER, SEND_EDIT, SEND_CONFIRM, SEND_WAIT_DONE };

void beNDMWStatusCtrlSendBit::update() {

    switch (_st0) {
    case WINDOW_OPEN: {
        switch (_playerNoList->getCount()) {
        case 1:
        default: presentModelAtOrigin("i_stmenu02", 0, "SQ_1BITOPEN", "SQ_CLOSE"); break;
        case 2: presentModelAtOrigin("i_stmenu02", 0, "SQ_2BITOPEN", "SQ_CLOSE"); break;
        case 3: presentModelAtOrigin("i_stmenu02", 0, "SQ_3BITOPEN", "SQ_CLOSE"); break;
        }
        CLOSE_TEXT_LATER(this, FIELD_GIVE_TITLE, "font000");
        CLOSE_TEXT_LATER(this, FIELD_GIVE_TITLE, "font001");
        runMessageScript("txt_status.lua", STATUS_MSG_GIVE_BIT);
        queueText(FIELD_BITS_TO_GIVE, "font000", " ", "CENTER");
        queueText(FIELD_BITS_HELD, "font000", " ", "RIGHT");
        static CellNameRow playerCells = {{"font001", "font002", "font003"}};
        CellNameRow cellNames = playerCells;
        for (int i = 0; i < _playerNoList->getCount(); i++) {
            beDataObjList *player = getPlayer(this, _playerNoList->get(i));
            queueText(FIELD_LIST_NAMES, cellNames.v[i], " ", "LEFT");
            char bitsText[16];
            sprintf(bitsText, "%d", player->searchInt("BIT")->_data);
            queueText(FIELD_BITS_HELD, cellNames.v[i], " ", "RIGHT");
        }
        _receipt = 0;
        nextState(this);
    }
    case WINDOW_RUN:
        switch (_st2) {
        case SEND_OPEN_PLAYERS: {
            for (int i = 0; i < BIT_DIGITS; i++) {
                char cellText[16];
                sprintf(cellText, "font%03d", i);
                switchCell(this, FIELD_BITS_TO_GIVE, cellText, "DISPOFF");
            }
            _editBit = 0;
            alignCell(this, FIELD_BITS_TO_GIVE, "font000", "CENTER");
            setCellText(this, FIELD_BITS_TO_GIVE, "font000", "0");
            switchCell(this, FIELD_BITS_TO_GIVE, "font000", "DISPON");
            char playerBitsText[16];
            sprintf(playerBitsText, "%d", getPlayer(this)->searchInt("BIT")->_data);
            setCellText(this, FIELD_BITS_HELD, "font000", playerBitsText);
            static CellNameRow playerCells = {{"font001", "font002", "font003"}};
            CellNameRow cellNamesInRow = playerCells;
            for (int i = 0; i < _playerNoList->getCount(); i++) {
                beDataObjList *player = getPlayer(this, _playerNoList->get(i));
                igSmartPointer<igObject> playerName(player->searchObjectList("PLAYERNAME")->_data->get(0));
                _messenger->selectGroup("TEXTCTL");
                _messenger->appendString(FIELD_LIST_NAMES);
                _messenger->appendString(cellNamesInRow.v[i]);
                _messenger->appendObject(playerName.p);
                _messenger->dispatchSelected("TEXTSET");
                char rowBitsText[16];
                sprintf(rowBitsText, "%d", player->searchInt("BIT")->_data);
                setCellText(this, FIELD_BITS_HELD, cellNamesInRow.v[i], rowBitsText);
            }
            {
                igSmartPointer<beNDMWStatusSelectE1> playerWin = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
                addChild(this, playerWin, 0);
                playerWin->_offsetPos.set(AT_RECEIVERS);
                playerWin->_selectMax = _playerNoList->getCount();
                playerWin->_startPoint = _receipt;
            }
            countChildren(this);
            nextSubStep(this);
        }
        case SEND_WAIT_PLAYER:
            if (childClosed(this)) {
                if (_retCode == SELECT_NONE) {
                    nextState(this);
                    return;
                }
                _receipt = _retCode;
                markReceiver(this, _receipt);
                {
                    igSmartPointer<beNDMWShopSelect34> digitWin = beNDMWShopSelect34::_instantiateRefFromPool(userPool(this));
                    addChild(this, digitWin, 3);
                    digitWin->showPaddedDigits(_editBit, 1, "font%03d");
                }
                countChildren(this);
                int held = getPlayer(this)->searchInt("BIT")->_data;
                if (held >= MAX_BIT) held = MAX_BIT;
                int room = MAX_BIT - getPlayer(this, _playerNoList->get(_receipt))->searchInt("BIT")->_data;
                _editMax = held < room ? held : room;
                countChildren(this);
                nextSubStep(this);
                return;
            }
            break;
        case SEND_EDIT:
            if (!childClosed(this)) {
                if (_retCode != SELECT_NONE) {
                    if (_st3 == _retCode) {
                        _messenger->sendNamed("SELECTCTRL", "i_stcursor03", _playerNo, "ISSELECTNOW");
                        if (_messenger->getBool(0) != false) {
                            bePadData *pad = _padManager->getPadForPlayer(_playerNo);
                            int trigger = pad->_trigger;
                            int repeat = pad->_repeat;
                            int stick = pad->_lTrg | pad->_lRpt;
                            bool up = (stick & STICK_UP) || ((trigger | repeat) & PAD_UP);
                            bool down = (stick & STICK_DOWN) || ((trigger | repeat) & PAD_DOWN);
                            if (up || down) {
                                int step = 1;
                                int before = _editBit;
                                int digits = BIT_DIGITS - _retCode;
                                for (int i = digits; i > 1; i--) step *= 10;
                                if (up) {
                                    _editBit = _editBit + step;
                                    if (_editBit >= _editMax) _editBit = _editMax;
                                } else if (down) {
                                    _editBit = _editBit - step;
                                    if (_editBit <= 0) _editBit = 0;
                                }
                                if (_editBit != before) {
                                    ((beNDMWShopSelect34 *)_subWindow->get(0))->showPaddedDigits(_editBit, digits, "font%03d");
                                    playSound(this, "CURSOR_MOVE");
                                    return;
                                }
                            }
                        }
                    } else {
                        ((beNDMWShopSelect34 *)_subWindow->get(0))->showPaddedDigits(_editBit, BIT_DIGITS - _retCode, "font%03d");
                        _st3 = _retCode;
                        return;
                    }
                }
            } else {
                if (_retCode == SELECT_NONE || _editBit <= 0) {
                    closeRowMark(this);
                    setSubStep(this, SEND_OPEN_PLAYERS);
                    return;
                }
                switchCell(this, FIELD_MESSAGE, "font100", "DISPOFF");
                beDataObjList *sender = getPlayer(this);
                int left = sender->searchInt("BIT")->_data - _editBit;
                sender->searchInt("BIT")->_data = left;
                beDataObjList *receiver = getPlayer(this, _playerNoList->get(_receipt));
                int carried = receiver->searchInt("BIT")->_data;
                int sum = carried + _editBit;
                receiver->searchInt("BIT")->_data = sum;
                nextSubStep(this);
                return;
            }
            break;
        case SEND_CONFIRM: {
            {
                igSmartPointer<beNDMWShopSelect00> doneWin = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                addChild(this, doneWin, 0);
                runMessageScript("txt_status.lua", STATUS_MSG_CONFIRM_GIVE_BIT);
            }
            countChildren(this);
            nextSubStep(this);
            return;
        }
        case SEND_WAIT_DONE:
            if (childClosed(this)) {
                switchCell(this, FIELD_MESSAGE, "font000", "DISPOFF");
                sendSubWindow(this, "UPDATE");
                closeRowMark(this);
                setSubStep(this, SEND_OPEN_PLAYERS);
                return;
            }
            break;
        }
        break;
    case WINDOW_CLOSE: {
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        int i = 0;
        nextState(this);
        for (; i < BIT_DIGITS; i++) {
            char clearCellText[16];
            sprintf(clearCellText, "font%03d", i);
            switchCell(this, FIELD_BITS_TO_GIVE, clearCellText, "DISPOFF");
        }
        return;
    }
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* Orange: a skill that cannot rise before the character's level does. */
#define AT_LIMIT_COLOR 0.9f, 0.4f, 0.2f

enum TechniquesStep { TECHNIQUES_MENU_OPEN, TECHNIQUES_MENU_DESCRIBE, TECHNIQUES_MENU_WAIT, TECHNIQUES_LIST };

/* The techniques page: a menu of three lists, and the list that was chosen. Leaving a list leads back to the menu. The first list has two pages
 * when it is longer than the window; skills that have reached the limit of the character's level are orange. */
void beNDMWStatusCtrlSkill::update() {
    switch (_st0) {
    case WINDOW_OPEN:
        presentModelAtOrigin("i_sttitle", 0, "SQ_OPEN", 0);
        runMessageScript("txt_status.lua", STATUS_MSG_TECHNIQUE_TITLE);
        _skillMenu = TECHNIQUE_MENU_DIGIVOLVE;
        nextState(this);
    case WINDOW_RUN:
        switch (_st1) {
        case TECHNIQUES_MENU_OPEN: {
            igSmartPointer<beNDMWStatusSelect01> menuWin = beNDMWStatusSelect01::_instantiateRefFromPool(userPool(this));
            addChild(this, menuWin, STATUS_MSG_TECHNIQUE_MENU);
            menuWin->_startPoint = _skillMenu;
            menuWin->queueText(FIELD_MESSAGE, g_statusFontNames[0], " ", "LEFT");

        }
            countChildren(this);
            nextStep(this);
        case TECHNIQUES_MENU_DESCRIBE:
            if (_retCode != SELECT_NONE)
                runMessageScript("txt_status.lua", STATUS_MSG_ABOUT_TECHNIQUES + _retCode);
            nextStep(this);
            _st3 = _retCode;
        case TECHNIQUES_MENU_WAIT:
            if (!childClosed(this)) {
                if (_retCode != SELECT_NONE && _st3 != _retCode) {
                    setStep(this, TECHNIQUES_MENU_DESCRIBE);
                }
            } else
            switch (_retCode) {
            case TECHNIQUE_MENU_DIGIVOLVE:
                _shinkaCtrl->setup(_insight, _playerNo);
                if (_shinkaCtrl->_list->getCount() > TECHNIQUE_ROWS)
                    _maxPage = 2;
                else
                    _maxPage = 1;
                _nowPage = 0;
                _cursor = 0;
            case TECHNIQUE_MENU_SKILLS:
            case TECHNIQUE_MENU_MP:
                _skillMenu = _retCode;
                setStep(this, TECHNIQUES_LIST);
                break;
            default:
                nextState(this);
                break;
            }
            break;
        case TECHNIQUES_LIST:
            switch (_st2) {
            case MENU_OPEN: {
                const char *model;
                switch (_skillMenu) {
                default: {
                    if (_maxPage > 1)
                        model = "SQ_BWINONOPEN";
                    else
                        model = "SQ_BWINOFFOPEN";
                    presentPageArrows(igVec3f(AT_FORMS_LEFT), igVec3f(AT_FORMS_RIGHT));
                    break;
                }
                case TECHNIQUE_MENU_SKILLS:
                    model = "SQ_BWINOFFOPEN";
                    break;
                case TECHNIQUE_MENU_MP:
                    model = "SQ_WAZAOPEN";
                    break;
                }
                presentModelAtOrigin("i_stfolder", 0, model, "SQ_CLOSE");
                igSmartPointer<beNDMWStatusSelectE1> listWin = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
                addChild(this, listWin, 0);
                listWin->_offsetPos.set(AT_LIST);
                listWin->_startPoint = 0;
                CLOSE_TEXT_LATER(this, FIELD_LIST_TITLE, g_statusFontNames[0]);
                runMessageScript("txt_status.lua", STATUS_MSG_TECHNIQUE_LIST_TITLE + _skillMenu);
                switch (_skillMenu) {
                case TECHNIQUE_MENU_DIGIVOLVE: {
                    int rows;
                    igObjectList *shinkaList = _shinkaCtrl->_list;
                    if (_maxPage > 1) {
                        rows = TECHNIQUE_ROWS;
                        queueText(FIELD_TECHNIQUE_PAGE, g_statusFontNames[0], " ", "CENTER");
                        queueText(FIELD_TECHNIQUE_PAGE, g_statusFontNames[1], " ", "CENTER");
                    } else {
                        /* without any form the window shows two empty rows */
                        if (shinkaList->getCount() == 0) rows = 2; else rows = shinkaList->getCount();
                    }
                    for (int i = 0; i < rows; i++) {
                        queueText(FIELD_LIST_NAMES, g_statusFontNames[i], " ", "LEFT");
                        queueText(FIELD_LEVEL_LABEL, g_statusFontNames[i], " ", "LEFT");
                        queueText(FIELD_LIST_LEVELS, g_statusFontNames[i], " ", "RIGHT");
                    }
                    refreshText(1, 0);
                    listWin->_selectMax = rows;
                    break;
                }
                case TECHNIQUE_MENU_SKILLS: {
                    char levelText[24];
                    beDataObjList *player = getPlayer(this);
                    igIntList *skills = player->searchIntList("SKILL")->_data;
                    int level = player->searchInt("LEVEL")->_data;
                    int limit = SkillLimitForLevel(level);
                    for (int i = 0; i < skills->getCount(); i++) {
                        CLOSE_TEXT_LATER(this, FIELD_LIST_NAMES, g_statusFontNames[i]);
                        sprintf(levelText, "%d", skills->get(i));
                        queueText(FIELD_LIST_LEVELS, g_statusFontNames[i], levelText, "RIGHT");
                        _messenger->selectGroup("TEXTCTL");
                        _messenger->appendString(FIELD_LIST_NAMES);
                        _messenger->appendString(g_statusFontNames[i]);
                        if (skills->get(i) >= limit) {
                            _messenger->appendVec3(igVec3f(AT_LIMIT_COLOR));
                            _messenger->dispatchSelected("COLOR");
                        } else {
                            _messenger->dispatchSelected("DEFAULTCOLOR");
                        }
                    }
                    runMessageScript("txt_status.lua", STATUS_MSG_SKILL_NAMES);
                    listWin->_selectMax = skills->getCount();
                    break;
                }
                case TECHNIQUE_MENU_MP: {
                    igObjectList *techniques = getPlayer(this)->searchObjectList("WAZALIST")->_data;
                    beNDMWStatus *status = statusOf(this);
                    for (int i = 0; i < techniques->getCount(); i++) {
                        queueText(FIELD_LIST_NAMES, g_statusFontNames[i], ((beNDMWItemBase *)techniques->get(i))->getRecordString(status, "NAME"), "LEFT");
                    }
                    int techniqueCount = techniques->getCount();
                    if (techniqueCount == 0)
                        listWin->_selectMax = 1;
                    else
                        listWin->_selectMax = techniqueCount;
                    break;
                }
                }
                queueText(FIELD_MESSAGE, g_statusFontNames[0], " ", "LEFT");

            }
                countChildren(this);
                nextSubStep(this);
                _retCode = 0;
            case MENU_DESCRIBE:
                if (_retCode != SELECT_NONE)
                    refreshText(0, 1);
                nextSubStep(this);
                _st3 = _retCode;
            case MENU_WAIT: {
                if (!childClosed(this)) {
                    if (_retCode != SELECT_NONE) {
                        if (_st3 != _retCode) {
                            setSubStep(this, MENU_DESCRIBE);
                        } else
                        if (_skillMenu == TECHNIQUE_MENU_DIGIVOLVE) {
                            beNDMWStatusSelectE1 *listWin = findChild<beNDMWStatusSelectE1>(*this);
                            if (listWin) {
                                bool pageTurned = false;
                                if (listWin->canRequestFO2TOP()) {
                                    if (prevPage())
                                        pageTurned = true;
                                    else if (nextPage())
                                        pageTurned = true;
                                }
                                if (pageTurned) {
                                    setState(listWin, WINDOW_RELOAD);
                                    switch (_nowPage) {
                                    default:
                                        listWin->_selectMax = TECHNIQUE_ROWS;
                                        break;
                                    case 1:
                                        listWin->_selectMax = _shinkaCtrl->_list->getCount() - TECHNIQUE_ROWS;
                                        break;
                                    }
                                    setSubStep(this, MENU_DESCRIBE);
                                    _retCode = 0;
                                    refreshText(1, 0);
                                }
                            }
                        }
                    }
                } else {
                    if (_skillMenu == TECHNIQUE_MENU_SKILLS) {
                        for (int i = 0; i < SKILL_COUNT; i++) {
                            resetCellColor(this, FIELD_LIST_NAMES, g_statusFontNames[i]);
                        }
                    }
                    playQueuedModelClose();
                    DROP_MODEL_CLOSES(this)
                    clearQueuedText();
                    _retCode = _skillMenu;
                    setStep(this, TECHNIQUES_MENU_OPEN);
                }
                break;
            }
            }
            break;
        }
        break;
    case WINDOW_CLOSE:
        beginClose(this);
        sendModelSequence("i_sttitle", 0, "SQ_CLOSE");
        switchCell(this, FIELD_PAGE_TITLE, g_statusFontNames[0], "DISPOFF");
        return;
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete())
            _isRun = 0;
        break;
    }
}

/* Writes the rows of the list of forms again (the other two are written once, when they open), and, or only, the description of the row
 * under the cursor of any of the three lists. */
void beNDMWStatusCtrlSkill::refreshText(int refreshRows, int refreshDescription) {
    if (_retCode != SELECT_NONE) {
        if (refreshRows != 0) {
            igObjectList *evolutions = _shinkaCtrl->_list;
            for (int row = 0; row < TECHNIQUE_ROWS; row++) {
                int index = row + _nowPage * TECHNIQUE_ROWS;
                const char *onOff;
                if (evolutions->getCount() > 0 && index < evolutions->getCount()) {
                    const char *name = ((beNDMWShinkaObject *)evolutions->get(index))->_name;
                    setCellText(this, FIELD_LIST_NAMES, g_statusFontNames[row], name);
                    setLevelLabel(this, FIELD_LEVEL_LABEL, g_statusFontNames[row]);
                    char level[28];
                    sprintf(level, "%d", ((beNDMWShinkaObject *)evolutions->get(index))->_level);
                    setCellText(this, FIELD_LIST_LEVELS, g_statusFontNames[row], level);
                    onOff = "DISPON";
                } else {
                    onOff = "DISPOFF";
                }
                switchCell(this, FIELD_LIST_NAMES, g_statusFontNames[row], onOff);
                switchCell(this, FIELD_LEVEL_LABEL, g_statusFontNames[row], onOff);
                switchCell(this, FIELD_LIST_LEVELS, g_statusFontNames[row], onOff);
            }
            if (_maxPage > 1) {
                char page[4];
                page[1] = 0;
                page[0] = _nowPage + '1';
                setCellText(this, FIELD_TECHNIQUE_PAGE, g_statusFontNames[0], page);
                page[0] = _maxPage + '0';
                setCellText(this, FIELD_TECHNIQUE_PAGE, g_statusFontNames[1], page);
            }
        }
        if (refreshDescription != 0) {
            switch (_skillMenu) {
            case TECHNIQUE_MENU_DIGIVOLVE: {
                beDataBase *database = openDatabase(this, "shinka");
                igObjectList *evolutions = _shinkaCtrl->_list;
                int index = RowIndex(_nowPage * TECHNIQUE_ROWS, _retCode);
                if (evolutions->getCount() > 0 && index < evolutions->getCount()) {
                    const char *text = database->getRecordString(((beNDMWShinkaObject *)evolutions->get(index))->_id, "EXPLANATION");
                    setCellText(this, FIELD_MESSAGE, g_statusFontNames[0], text);
                }
                break;
            }
            case TECHNIQUE_MENU_SKILLS:
                runMessageScript("txt_status.lua", STATUS_MSG_ABOUT_SKILL + _retCode);
                break;
            case TECHNIQUE_MENU_MP: {
                beNDMWItemBaseList *techniques = (beNDMWItemBaseList *)getPlayer(this)->searchObjectList("WAZALIST")->_data.p;
                const char *text = ((beNDMWItemBase **)techniques->_data)[_retCode]->getRecordString(statusOf(this), "TXT");
                setCellText(this, FIELD_MESSAGE, g_statusFontNames[0], text);
                break;
            }
            }
        }
    }
}

enum DeviceStep { DEVICE_MENU, DEVICE_BREAK, DEVICE_SORT, DEVICE_GIVE };
enum BreakPhase { BREAK_ASK, BREAK_OPEN_ANSWER, BREAK_WAIT_ANSWER, BREAK_REFUSED = 10 };
enum DeviceGivePhase {
    DEVICE_GIVE_CHECK, DEVICE_GIVE_SHOW, DEVICE_GIVE_OPEN_PLAYERS, DEVICE_GIVE_WAIT_PLAYER, DEVICE_GIVE_WAIT_MESSAGE
};

/* _st3 when the menu closes after a receiver was chosen: the name of the device still has the colour of its upgrade. */
enum { DEVICE_NAME_COLOURED = -1 };

/* The menu over a device in the folder. Breaking asks first and refuses what is equipped or must not be lost. Sorting puts what is equipped in front, with
 * its chips, then weapons, blue and yellow armor by their upgrades, then the chips. Giving takes the folder away and lists the other players;
 * who has a full folder gets nothing. */
void beNDMWStatusSubMenu::update() {
    igVec3f color;
    switch (_st0) {
    case WINDOW_OPEN: {
        static ModelNameTable openSequences = {{"SQ_OPEN00", "SQ_OPEN01", "SQ_OPEN02", "SQ_OPEN03", "SQ_OPEN04", "SQ_OPEN05", "SQ_OPEN06", "SQ_OPEN07", "SQ_OPEN08", "SQ_OPEN09", "SQ_OPEN10", "SQ_OPEN11"}};
        ModelNameTable sequences = openSequences;

        presentModel("i_stcursor04", 0, sequences.v[_entCode % DEVICE_ROWS], "SQ_CLOSE", igVec3f(AT_LIST));
        presentModelAtOrigin("i_stmenu02", 0, "SQ_3LINEOPEN", "SQ_CLOSE");
        CLOSE_TEXT_LATER(this, FIELD_ACTION_MENU, g_statusFontNames[0]);
        CLOSE_TEXT_LATER(this, FIELD_ACTION_MENU, g_statusFontNames[1]);
        CLOSE_TEXT_LATER(this, FIELD_ACTION_MENU, g_statusFontNames[2]);
        runMessageScript("txt_status.lua", STATUS_MSG_BREAK_SORT_OR_GIVE);

        { igSmartPointer<beNDMWStatusSelectE1> menuWin = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
            addChild(this, menuWin, 0);
            menuWin->_selectMax = DEVICE_MENU_ENTRIES;
            menuWin->_offsetPos.set(AT_ACTIONS);
            menuWin->_startPoint = 0;
        }
        countChildren(this);
        nextState(this);
        setStep(this, DEVICE_MENU);
    }
    case WINDOW_RUN:
        switch (_st1) {
        case DEVICE_MENU: {
            if (!childClosed(this)) break;
            switch (_retCode) {
            case DEVICE_MENU_BREAK: setStep(this, DEVICE_BREAK); return;
            case DEVICE_MENU_SORT: setStep(this, DEVICE_SORT); return;
            case DEVICE_MENU_GIVE: setStep(this, DEVICE_GIVE); return;
            default: nextState(this); return;
            }
            break;
        }
        case DEVICE_BREAK:
            switch (_st2) {
            case BREAK_ASK: {


                { igSmartPointer<beNDMWShopSelect00> messageWin = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                    addChild(this, messageWin, 0);
                    CLOSE_TEXT_LATER(messageWin, FIELD_MESSAGE, "font000");
                    beDataObjObjectList *devicesRecord = getPlayer(this)->searchObjectList("DEVICEFOLDER");
                    beNDMWItemBase *item = (beNDMWItemBase *)devicesRecord->_data.p->get(_selectDevice);
                    beNDMWStatus *status = statusOf(this);
                    if (item->_isEquip) {
                        messageWin->runMessageScript("txt_status.lua", STATUS_MSG_CANNOT_BREAK_EQUIPPED);
                        setSubStep(this, BREAK_REFUSED);
                    } else if (isKind(item, ITEM_KIND_WEAPON) == true && item->getRecordBool(status, "ISHAKAI") == false) {
                        messageWin->runMessageScript("txt_status.lua", STATUS_MSG_CANNOT_BREAK);
                        setSubStep(this, BREAK_REFUSED);
                    } else {
                        messageWin->runMessageScript("txt_status.lua", STATUS_MSG_ASK_BREAK);
                        nextSubStep(this);
                    }
                }
                countChildren(this);
            }
            case BREAK_OPEN_ANSWER:
                if (childClosed(this)) {

                    { igSmartPointer<beNDMWStatusSelectE0> yesNoWin = beNDMWStatusSelectE0::_instantiateRefFromPool(userPool(this));
                        addChild(this, yesNoWin, STATUS_MSG_BREAK_CHOICE);
                        yesNoWin->_selectMax = 2; /* yes, no */
                    }
                    countChildren(this);
                    nextSubStep(this);
                case BREAK_WAIT_ANSWER:
                    if (childClosed(this)) {
                        if (_retCode == 0) { /* yes */
                            beDataObjObjectList *devicesRecord = getPlayer(this)->searchObjectList("DEVICEFOLDER");
                            LIST_REMOVE(devicesRecord->_data.p, _selectDevice)
                        }
                    default:
                        if (childClosed(this)) {
                            nextState(this);
                            return;
                        }
                    }
                }
                break;
            }
            break;
        case DEVICE_SORT: {
            beDataObjList *player = getPlayer(this);
            beNDMWItemBaseList *folder = (beNDMWItemBaseList *)player->searchObjectList("DEVICEFOLDER")->_data.p;
            {
                igSmartPointer<beNDMWItemBaseList> keptItems = beNDMWItemBaseList::_instantiateRefFromPool(userPool(this));
                beNDMWItemBaseList *powerSocket = (beNDMWItemBaseList *)player->searchObjectList("POWERSOCKET")->_data.p;
                beNDMWItemBaseList *mainSlot = (beNDMWItemBaseList *)player->searchObjectList("MAINSLOT")->_data.p;
                beNDMWItemBaseList *subSlot = (beNDMWItemBaseList *)player->searchObjectList("SUBSLOT")->_data.p;
                beNDMWItemBaseList *powerPocket = (beNDMWItemBaseList *)player->searchObjectList("POWERPOCKET")->_data.p;
                beNDMWItemBaseList *mainPocket = (beNDMWItemBaseList *)player->searchObjectList("MAINPOCKET")->_data.p;
                sortByRecordNo(igSmartPointer<beNDMWItemBaseList>(folder));
                AppendBoth(keptItems, powerSocket, powerPocket);
                AppendBoth(keptItems, mainSlot, mainPocket);
                for (int i = 0; i < subSlot->getCount(); i++) {
                    beNDMWItemBase *item = subSlot->get(i);
                    if (item != 0) keptItems->append(item);
                }
                for (int i = 0; i < keptItems->getCount(); i++) {
                    folder->removeByValue(keptItems->get(i), 0);
                }
                igSmartPointer<beNDMWItemBaseList> weapons = beNDMWItemBaseList::_instantiateRefFromPool(userPool(this));
                igSmartPointer<beNDMWItemBaseList> blueArmors = beNDMWItemBaseList::_instantiateRefFromPool(userPool(this));
                igSmartPointer<beNDMWItemBaseList> yellowArmors = beNDMWItemBaseList::_instantiateRefFromPool(userPool(this));
                igSmartPointer<beNDMWItemBaseList> chips = beNDMWItemBaseList::_instantiateRefFromPool(userPool(this));
                if (folder->getCount() > 0) do {
                    beNDMWItemBase *item = folder->get(0);
                    if (item->_kindNo == ITEM_KIND_WEAPON) {
                        weapons->append(item);
                    } else if (item->_kindNo == ITEM_KIND_BLUE_ARMOR) {
                        blueArmors->append(item);
                    } else if (item->_kindNo == ITEM_KIND_YELLOW_ARMOR) {
                        yellowArmors->append(item);
                    } else if (item->_kindNo == ITEM_KIND_ABILITY_CHIP) {
                        chips->append(item);
                    } else {
                        _insight->getManagerByType(beNDMWStatus::getClassMeta());
                    }
                    LIST_REMOVE(folder, 0)
                } while (folder->getCount() > 0);
                sortByRevision(weapons);
                sortByRevision(blueArmors);
                sortByRevision(yellowArmors);
                sortByRecordNo(chips);
                while (keptItems->getCount() > 0) {
                    folder->append(keptItems->get(0));
                    LIST_REMOVE(keptItems, 0)
                }
                while (weapons->getCount() > 0) {
                    folder->append(weapons->get(0));
                    LIST_REMOVE(weapons, 0)
                }
                while (blueArmors->getCount() > 0) {
                    folder->append(blueArmors->get(0));
                    LIST_REMOVE(blueArmors, 0)
                }
                while (yellowArmors->getCount() > 0) {
                    folder->append(yellowArmors->get(0));
                    LIST_REMOVE(yellowArmors, 0)
                }
                while (chips->getCount() > 0) {
                    folder->append(chips->get(0));
                    LIST_REMOVE(chips, 0)
                }
            }
            nextState(this);
            return;
        }
        case DEVICE_GIVE:
            switch (_st2) {
            case DEVICE_GIVE_CHECK: {
                int i;
                int index;
                beNDMWItemBaseList *devices = (beNDMWItemBaseList *)getPlayer(this)->searchObjectList("DEVICEFOLDER")->_data.p;
                beNDMWItemBase *item = (beNDMWItemBase *)devices->get(_selectDevice);
                beNDMWStatus *status = statusOf(this);
                for (i = 0; i < MAX_PLAYERS; i++) {
                    if (getPlayer(this, i)->searchBool("ISUSE")->_data && i != _playerNo) {
                        /* matching construct: append(i) swaps s1 and s2 (from word 1389); the index is a local of the function here */
                        index = _playerNoList->_count;
                        igDataList *others = (igDataList *)_playerNoList.p;
                        if (index < others->_capacity) others->_count = others->getCount() + 1;
                        else others->resizeAndSetCount(index + 1, sizeof(int));
                        ((int *)others->_data)[index] = i;
                    }
                }
                bool refused = false;
                if (item->_isEquip) {
                    refused = true;
                    _st3 = STATUS_MSG_CANNOT_GIVE_EQUIPPED;
                } else if (item->getRecordBool(status, "ISJYOUDO") == false) {
                    refused = true;
                    _st3 = STATUS_MSG_CANNOT_GIVE;
                } else if (_playerNoList->getCount() == 0) {
                    refused = true;
                    _st3 = STATUS_MSG_NOBODY_FOR_ITEM;
                }
                if (refused) {

                    { igSmartPointer<beNDMWShopSelect00> refusalWin = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                        addChild(this, refusalWin, 0);
                        refusalWin->runMessageScript("txt_status.lua", _st3);
                        countChildren(this);
                        setSubStep(this, DEVICE_GIVE_WAIT_MESSAGE);
                    }
                } else {
                    beNDMWWindow *win = _deviceFolderList.p;
                    if (win != 0) {
                        setState(win, WINDOW_CLOSE);
                        sendModelSequence("i_stcursor04", 0, "SQ_CLOSE");
                        nextSubStep(this);
                    } else {
                        nextState(this);
                    }
                    clearQueuedText();
                    return;
                }
                break;
            }
            case DEVICE_GIVE_SHOW:
                if (_deviceFolderList->pollCloseComplete()) {
                    beNDMWItemBase *item;
                    int i;
                    beNDMWLoadIntf2_igObject_Retain(0);
                    beNDMWLoadIntf2_igObject_Release(_deviceFolderList.p);
                    _deviceFolderList.p = 0;
                    int playerCount = _playerNoList->getCount();
                    switch (playerCount) {
                    case 1:
                    default:
                        presentModelAtOrigin("i_stmenu02", 0, "SQ_1CHIPOPEN", "SQ_CLOSE");
                        break;
                    case 2:
                        presentModelAtOrigin("i_stmenu02", 0, "SQ_2CHIPOPEN", "SQ_CLOSE");
                        break;
                    case 3:
                        presentModelAtOrigin("i_stmenu02", 0, "SQ_3CHIPOPEN", "SQ_CLOSE");
                        break;
                    }
                    CLOSE_TEXT_LATER(this, FIELD_GIVE_TITLE, "font000");
                    runMessageScript("txt_status.lua", STATUS_MSG_GIVE_TO);
                    beDataObjObjectList *devicesRecord = getPlayer(this)->searchObjectList("DEVICEFOLDER");
                    {
                        igObjectList *devices = devicesRecord->_data.p;
                        beNDMWStatus *status = statusOf(this);
                        item = (beNDMWItemBase *)devices->get(_selectDevice);
                        queueText(FIELD_LIST_NAMES, "font000", item->getRecordString(status, "NAME"), "LEFT");
                    }
                    beNDMWItemBase::getRevisionColor(&color, item);
                    _messenger->selectGroup("TEXTCTL");
                    _messenger->appendString(FIELD_LIST_NAMES);
                    _messenger->appendString("font000");
                    _messenger->appendVec3(igVec3f(color[0], color[1], color[2]));
                    _messenger->dispatchSelected("COLOR");
                    static CellNameRow playerCells = {{"font001", "font002", "font003"}};
                    CellNameRow names = playerCells;
                    for (i = 0; i < _playerNoList->getCount(); i++) {
                        int playerNo = _playerNoList->get(i);
                        beDataObjList *player = getPlayer(this, playerNo);
                        igObjectList *folder = player->searchObjectList("DEVICEFOLDER")->_data.p;
                        igObjectList *nameList = player->searchObjectList("PLAYERNAME")->_data;
                        if (nameList->getCount() > 0) {
                            igSmartPointer<igObject> playerName(nameList->get(0));
                            queueObjectText(FIELD_LIST_NAMES, names.v[i], playerName, "LEFT");
                        }
                        int deviceCount = folder->getCount();
                        _playerDeviceCnt->append(deviceCount);
                    }
                    nextSubStep(this);
                    return;
                }
                break;
            case DEVICE_GIVE_OPEN_PLAYERS: {

                { igSmartPointer<beNDMWStatusSelectE1> playerWin = beNDMWStatusSelectE1::_instantiateRefFromPool(userPool(this));
                    addChild(this, playerWin, 0);
                    playerWin->_offsetPos.set(AT_RECEIVERS);
                    playerWin->_selectMax = _playerNoList->getCount();
                    playerWin->_startPoint = _receipt;
                }
                countChildren(this);
                nextSubStep(this);
            }
            case DEVICE_GIVE_WAIT_PLAYER:
                if (childClosed(this)) {

                    if (_retCode == SELECT_NONE) {
                        nextState(this);
                        return;
                    }

                    { igSmartPointer<beNDMWShopSelect00> resultWin = beNDMWShopSelect00::_instantiateRefFromPool(userPool(this));
                        addChild(this, resultWin, 0);
                        countChildren(this);
                        nextSubStep(this);
                        _st3 = DEVICE_NAME_COLOURED;
                        CLOSE_TEXT_LATER(resultWin, FIELD_MESSAGE, g_statusFontNames[0]);
                        _receipt = _retCode;
                        if (_playerDeviceCnt->get(_receipt) >= MAX_DEVICES) {
                            resultWin->runMessageScript("txt_status.lua", STATUS_MSG_RECEIVER_DEVICES_FULL);
                        } else {

                            resultWin->runMessageScript("txt_status.lua", STATUS_MSG_CONFIRM_GIVE_ITEM);
                            igObjectList *devices = getPlayer(this)->searchObjectList("DEVICEFOLDER")->_data;
                            igSmartPointer<beNDMWItemBase> movedItem((beNDMWItemBase *)devices->get(_selectDevice));
                            int givenDevice = _selectDevice;
                            LIST_REMOVE(devices, givenDevice)
                            int receiver = _playerNoList->get(_receipt);
                            getPlayer(this, receiver)->searchObjectList("DEVICEFOLDER")->_data->append(movedItem.p);
                        }
                        markReceiver(this, _retCode);
                    }
                }
                break;
            case DEVICE_GIVE_WAIT_MESSAGE:
            default:
                if (childClosed(this)) {
                    closeRowMark(this);
                    int keep = _st3;
                    nextState(this);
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
    case WINDOW_CLOSE:
        playQueuedModelClose();
        clearQueuedText();
        requestChildrenClose();
        if (_st3 == DEVICE_NAME_COLOURED) {
            resetCellColor(this, FIELD_LIST_NAMES, "font000");
        }
        nextState(this);
        return;
    case WINDOW_WAIT_CLOSED:
        if (pollCloseComplete()) {
            _isRun = 0;
        }
        break;
    }
}

/* Sorts the items by revision, highest first: the best remaining one moves to a scratch list until none
 * is left, and the scratch list moves back. The unidentified ones then go to the end. */
void beNDMWStatusSubMenu::sortByRevision(igSmartPointer<beNDMWItemBaseList> items) {
    igSmartPointer<beNDMWItemBaseList> sorted = beNDMWItemBaseList::_instantiateRefFromPool(userPool(this));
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
        if ((item->_kindNo == ITEM_KIND_WEAPON && item->_recNo == UNIDENTIFIED_WEAPON) || (item->_kindNo == ITEM_KIND_BLUE_ARMOR && item->_recNo == UNIDENTIFIED_BLUE_ARMOR) || (item->_kindNo == ITEM_KIND_YELLOW_ARMOR && item->_recNo == UNIDENTIFIED_YELLOW_ARMOR)) {
            items->append(item);
            items->remove(i);
        }
    }
}

/* Sorts the items by record number, lowest first, the same way. */
void beNDMWStatusSubMenu::sortByRecordNo(igSmartPointer<beNDMWItemBaseList> items) {
    igSmartPointer<beNDMWItemBaseList> sorted = beNDMWItemBaseList::_instantiateRefFromPool(userPool(this));
    while (items->getCount() > 0) {
        beNDMWItemBase *best = items->get(0);
        for (int i = 1; i < items->getCount(); i++) {
            beNDMWItemBase *item = items->get(i);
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
