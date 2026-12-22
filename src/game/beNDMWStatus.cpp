#include "dw4/game/beDataBase.h"
#include "dw4/game/beDataObjBool.h"
#include "dw4/game/beDataObjInt.h"
#include "dw4/game/beDataObjIntList.h"
#include "dw4/game/beDataObjList.h"
#include "dw4/game/beDataObjObjectList.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/ndmw/beNDMWItemAbilityChip.h"
#include "dw4/game/ndmw/beNDMWItemBlueArmor.h"
#include "dw4/game/ndmw/beNDMWItemWeapon.h"
#include "dw4/game/ndmw/beNDMWItemYellowArmor.h"
#include "dw4/game/ndmw/beNDMWShopCtrl00.h"
#include "dw4/game/ndmw/beNDMWShopCtrlA0.h"
#include "dw4/game/ndmw/beNDMWShopCtrlDigilabo.h"
#include "dw4/game/ndmw/beNDMWStatus.h"
#include "dw4/game/ndmw/beNDMWStatusCtrl00.h"
#include "dw4/game/ndmw/beNDMWStatusInfo.h"
#include "dw4/game/ndmw/beNDMWStatusInfoRam.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/ndmw/beNDMWWindow.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igTDataList.h"
#include <stdio.h>
#include <string.h>
#include "dw4/game/stateSteps.h"
#include "dw4/game/gameLimits.h"
#include "dw4/game/ndmw/windowMessages.h"
#include "dw4/game/ndmw/itemKind.h"
#include "dw4/game/ndmw/shopRules.h"
#include "dw4/game/ndmw/textFields.h"
#include "dw4/game/ndmw/species.h"

namespace Gap {
namespace Bec {

/* The SUBWND service menu: beNDMWStatus opens one window per _subWndNo (status, XDATA, lab, bank,
 * CNOS, disk, the four shops and the card window), shows the selected player's parameters, and
 * prepares the shop stock lists in its beNDMWStatusInfoWork. */

/* Sends `text` to cell `cell` of the text field `field` (FIELD_*). */
inline void beNDMWStatus::setCellText(const char *field, const char *cell, const char *text) {
    _messenger->selectGroup("TEXTCTL");
    _messenger->appendString(field);
    _messenger->appendString(cell);
    _messenger->appendString(text);
    _messenger->dispatchSelected("TEXTSET");
}
static inline int propertyInt(beDataObjList *player, const char *record) { return player->searchInt(record)->_data; }

/* The shop tables name their columns "00" to "35". */
static inline void ColumnKey(char *key, int column) { key[0] = column / 10 + '0'; key[1] = column % 10 + '0'; key[2] = 0; }

/* Shows one of the player's records in a parameter cell. */
inline void beNDMWStatus::showValue(beDataObjList *player, const char *record, const char *cell, char *text) {
    int value = propertyInt(player, record);
    sprintf(text, "%d", value);
    setCellText(FIELD_PARAMETERS, cell, text);
}

/* Writes a parameter's value back into its cell, in the cell's own colour.
 * matching construct: the colour reset is written out; as a helper of its own it stays a call here. */
inline void beNDMWStatus::restoreParameter(const char *cell, int value, char *text) {
    sprintf(text, "%d", value);
    setCellText(FIELD_PARAMETERS, cell, text);
    _messenger->selectGroup("TEXTCTL");
    _messenger->appendString(FIELD_PARAMETERS);
    _messenger->appendString(cell);
    _messenger->dispatchSelected("DEFAULTCOLOR");
}

/* Shows a parameter row and records the shown value, the base the preview colours compare against. */
inline void beNDMWStatus::showParameter(beDataObjList *player, const char *record, const char *cell, char *text, beNDMWStatusInfoWork *work) {
    int value = propertyInt(player, record);
    sprintf(text, "%d", value);
    setCellText(FIELD_PARAMETERS, cell, text);
    work->_parameter->append(value);
}

/* Previews a parameter against the shown value: grey when equal, red when lower, blue when higher.
 * matching construct: the two messages are written out; through setCellText and a colour helper calls
 * are left out of line. */
inline void beNDMWStatus::previewParameter(beDataObjList *player, const char *record, const char *cell, beNDMWStatusInfoWork *work, int index, char *text) {
    int value = propertyInt(player, record);
    int shown = work->_parameter->get(index);
    float r;
    float g;
    float b;
    if (value == shown) { r = 0.9f; g = 0.9f; b = 0.9f; } else if (value < shown) { r = 0.94f; g = 0.4f; b = 0.25f; } else { g = 0.96f; b = 1.0f; r = 0.0f; }
    sprintf(text, "%d", value);
    _messenger->selectGroup("TEXTCTL");
    _messenger->appendString(FIELD_PARAMETERS);
    _messenger->appendString(cell);
    _messenger->appendString(text);
    _messenger->dispatchSelected("TEXTSET");
    _messenger->selectGroup("TEXTCTL");
    _messenger->appendString(FIELD_PARAMETERS);
    _messenger->appendString(cell);
    _messenger->appendVec3(igVec3f(r, g, b));
    _messenger->dispatchSelected("COLOR");
}

/* Appends to a sales list an item of record `id` rolled for the party's level. */
template <class T> static inline void StockItem(beNDMWStatus *status, const igSmartPointer<beNDMWItemBaseList> &list, int id, int level) {
    igSmartPointer<T> item = T::_instantiateRefFromPool(poolFor(status, kIGMemoryPoolHandleUser0));
    item->setRandom(id, status, level);
    list->append(item);
}

/* Appends to a sales list the ability chip of record `id`. */
static inline void StockChip(beNDMWStatus *status, const igSmartPointer<beNDMWItemBaseList> &list, int id) {
    igSmartPointer<beNDMWItemAbilityChip> chip = beNDMWItemAbilityChip::_instantiateRefFromPool(poolFor(status, kIGMemoryPoolHandleUser0));
    chip->set(id);
    list->append(chip);
}

/* The row of the armour and chip shop tables for the first player's level. */
static inline int ShopRow(int level) {
    if (level < 10) return 0;
    else if (level < 17) return 1;
    else if (level < 22) return 2;
    else if (level < 27) return 3;
    else if (level < 32) return 4;
    else if (level < 37) return 5;
    else if (level < 42) return 6;
    else if (level < 47) return 7;
    else if (level < 52) return 8;
    else if (level < 61) return 9;
    else if (level < 68) return 10;
    else if (level < 73) return 11;
    else if (level < 78) return 12;
    else if (level < 83) return 13;
    else if (level < 88) return 14;
    else if (level < 93) return 15;
    else if (level < 98) return 16;
    else if (level < 103) return 17;
    else if (level < 108) return 18;
    else if (level < 113) return 19;
    else if (level < 118) return 20;
    else if (level < 128) return 21;
    else if (level < 138) return 22;
    else if (level < 148) return 23;
    else if (level < 158) return 24;
    else if (level < 168) return 25;
    else if (level < 178) return 26;
    else if (level < 188) return 27;
    else if (level < 198) return 28;
    else return 29;
}

/* The row of the weapon shop table, within its block, for the first player's level. */
static inline int WeaponRow(int level) {
    if (level < 10) return 0;
    else if (level < 17) return 1;
    else if (level < 22) return 2;
    else if (level < 27) return 3;
    else if (level < 32) return 4;
    else if (level < 37) return 5;
    else if (level < 42) return 6;
    else if (level < 47) return 7;
    else if (level < 52) return 8;
    else if (level < 61) return 9;
    else if (level < 68) return 10;
    else if (level < 73) return 11;
    else if (level < 78) return 12;
    else if (level < 83) return 13;
    else if (level < 88) return 14;
    else if (level < 93) return 15;
    else if (level < 98) return 16;
    else if (level < 103) return 17;
    else if (level < 108) return 18;
    else if (level < 113) return 19;
    else if (level < 118) return 20;
    else if (level < 128) return 21;
    else if (level < 138) return 22;
    else if (level < 148) return 23;
    else return 24;
}

/* When the manager begins and when the infos of a stage go: no status screen or shop is open. */
void beNDMWStatus::prepare() {
    _windowPro = 0;
}

igMetaObject *beNDMWStatus::getInfoMeta()
{
    return beNDMWStatusInfo::getClassMeta();
}

/* Only the ram of the first info gets the messages to SUBWND, which open the status screen and the shops; those of later ones get none. */
void beNDMWStatus::onAddRam(beBaseInfoRam *ram) {
    if (_infoList->getCount() == 1) {
        _messenger->registerReceiverFromInfo(ram, "SUBWND");
        ram->_isRun = 0;
    }
}

/* The rows of the table `shopWeapon`: a block of 25, one for each level step, by the weapon most of its goods are. The last
 * has all of them, for a party. */
enum WeaponBlock {
    WEAPON_BLOCK_BLUNT = 0,
    WEAPON_BLOCK_SLASH = 25,
    WEAPON_BLOCK_STAB = 50,
    WEAPON_BLOCK_BASH = 75,
    WEAPON_BLOCK_CRUSH = 100,
    WEAPON_BLOCK_SHOT = 125,
    WEAPON_BLOCK_PARTY = 150
};
/* The goods of a shop: a page has 12, and the armour shop's first page is blue armour. */
enum { SHOP_GOODS = 36, BLUE_ARMOR_GOODS = 12, NO_GOODS = -1 };

/* The row of the junk shop's table for all bits ever given to it; below the first sum it sells nothing. */
static inline int JunkRow(int gift) {
    if (gift >= JUNK_GIFT_9) return 8;
    else if (gift >= JUNK_GIFT_8) return 7;
    else if (gift >= JUNK_GIFT_7) return 6;
    else if (gift >= JUNK_GIFT_6) return 5;
    else if (gift >= JUNK_GIFT_5) return 4;
    else if (gift >= JUNK_GIFT_4) return 3;
    else if (gift >= JUNK_GIFT_3) return 2;
    else if (gift >= JUNK_GIFT_2) return 1;
    else if (gift >= JUNK_GIFT_1) return 0;
    else return NO_GOODS;
}

/* Shows or hides a layer of the picture. */
static inline void switchLayer(beNDMWStatus *status, const char *layer, const char *onOff) {
    status->_messenger->selectGroup("LAYERCTL");
    status->_messenger->appendString(layer);
    status->_messenger->appendString(onOff);
    status->_messenger->dispatchSelected("SWITCH");
}

/* Changes a player's HP or MP (ADDHP, ADDMP). */
static inline void addPoints(beNDMWStatus *status, int player, const char *command, int amount) {
    status->_messenger->selectGroup("GAMERAM");
    status->_messenger->appendInt(player);
    status->_messenger->appendInt(amount);
    status->_messenger->dispatchSelected(command);
}

/* The states of the one menu window of the game. */
enum MenuWindowState { MENU_WINDOW_OPEN, MENU_WINDOW_RUN };

/* Opens the window that was asked for, runs it with all its child windows, and puts the stage back when it has closed. The
 * GENERATE message has frozen the stage before. */
void beNDMWStatus::updateRam(beBaseInfoRam *ram)
{
    if (!ram->_isRun) return;
    switch (ram->_st0) {
    case MENU_WINDOW_OPEN:
        prepareWork((beNDMWStatusInfoRam *)ram);
        _messenger->selectGroup("STAGECTL");
        _messenger->appendString("ENABLE");
        _messenger->dispatchSelected("PADINPUT");
        {
        igSmartPointer<beNDMWWindow> window;
        switch (_subWndNo) {
        case STATUS:
            switchLayer(this, "WN01", "DISPOFF");
            switchLayer(this, "WN00", "DISPOFF");
            window = beNDMWStatusCtrl00::_instantiateRefFromPool(userPool(this));
            break;
        case XDATA: case BANK: case CNOS: case DISK:
        case WPU: case APU: case CHIP: case JUNK:
            window = beNDMWShopCtrl00::_instantiateRefFromPool(userPool(this));
            break;
        case LABO:
            window = beNDMWShopCtrlDigilabo::_instantiateRefFromPool(userPool(this));
            break;
        case CARD:
            window = beNDMWShopCtrlA0::_instantiateRefFromPool(userPool(this));
            break;
        }
        window->bindContext(0, _insight, _whoGenerate, 0);
        window->_entCode = _subWndNo;
        _windowPro = window;
        if (_subWndNo != STATUS) {
            _messenger->sendGroup("SOUND", "BGMSTOP");
            _messenger->sendGroup("SOUND", "ENVSTOP");
            playSound(this, "RM_NSHOP");
        }
        }
        nextState(ram);
    case MENU_WINDOW_RUN:
        if (_windowPro != 0) _windowPro->updateTree();
        if (_windowPro->_isRun) return;
        nextState(ram);
    default:
        {
            _windowPro = 0;
            _messenger->sendGroup("SOUND", "OFFREEZE");
            _messenger->sendGroup("GENERATER", "OFFREEZE");
            _messenger->sendGroup("MODELCTRL", "OFFREEZE");
            _messenger->setFreezeTime(0);
            ram->_isRun = 0;
            /* adding nothing has the panels show the new HP and MP */
            for (int player = 0; player < MAX_PLAYERS; player++) {
                if (getPlayer(this, player)->searchBool("ISUSE")->_data) {
                    addPoints(this, player, "ADDHP", 0);
                    addPoints(this, player, "ADDMP", 0);
                }
            }
            if (_subWndNo == CARD) {
                /* the card album goes on to the lobby stage, at its fifth entrance, unless the game is being reset */
                _messenger->sendGroup("STAGECTL", "ISRESETSTART");
                if (_messenger->getBool(0) == 0) {
                    _messenger->selectGroup("PLAYERPOINT");
                    _messenger->appendInt(4);
                    _messenger->dispatchSelected("SETGENERATEPOS");
                    _messenger->selectGroup("STAGECTL");
                    _messenger->appendString("stagML12");
                    _messenger->dispatchSelected("NEXTSTAGE");
                }
            } else {
                switchLayer(this, "WN01", "DISPON");
                switchLayer(this, "WN00", "DISPON");
                if (_subWndNo != STATUS)
                    ((beLua *)_insight->getManagerByType(beLua::getClassMeta()))->runNamedChunk("shopexit.lua", 0);
            }
        }
    }
}

/* The places in the work record's _parameter of the values UPDATE has shown: ONPREVIEW compares with them, OFPREVIEW puts them
 * back. */
enum ShownParameter {
    SHOWN_MHP, SHOWN_MMP, SHOWN_TSUYOSA, SHOWN_MAMORI, SHOWN_KASHIKOSA, SHOWN_SEISHIN, SHOWN_SUBAYASA,
    SHOWN_FIRE, SHOWN_ICE, SHOWN_THUNDER, SHOWN_DARK, SHOWN_HP, SHOWN_MP
};

/* GENERATE opens a menu window for a player, by its name in SubWnd, and freezes the stage; while one runs it does nothing.
 * REMOVE closes the window, or tries again in the next frame when it has not been made yet. UPDATE writes a player's status into
 * its cells; ONPREVIEW writes the values he has just now over those in the same cells, coloured by better or worse, and
 * OFPREVIEW puts the old ones back. GETSHOPDATA hands over a shop's goods. */
bool beNDMWStatus::onMessage(beBaseInfoRam *ram, beMessengerWork *info) {
    unsigned int message = _messenger->resolveEnumValue(getMessageMetaEnum(), info->_message);
    beNDMWStatusInfoRam *statusRam = (beNDMWStatusInfoRam *)ram;
    char text[16];
    char previewText[16];
    char restoreText[16];
    switch (message) {
    case ISRUN:
        _messenger->appendBool(ram->_isRun);
        return true;
    case GENERATE:
        if (!ram->_isRun) {
            int whoGenerate = _messenger->getInt(0);
            const char *subWndName = _messenger->getString(0);
            unsigned int subWndNo = _messenger->resolveEnumValue(getSubWndMetaEnum(), subWndName);
            ram->_isRun = 1;
            setState(ram, MENU_WINDOW_OPEN);
            _subWndNo = subWndNo;
            _whoGenerate = whoGenerate;
            _messenger->sendGroup("MODELCTRL", "ONFREEZE");
            _messenger->sendGroup("GENERATER", "ONFREEZE");
            _messenger->setFreezeTime(1);
            _messenger->sendGroup("SOUND", "ONFREEZE");
        }
        return true;
    case REMOVE:
        if (ram->_isRun == 1) {
            beNDMWWindow *window = _windowPro;
            if (window != 0) {
                setState(window, WINDOW_CLOSE);
            } else {
                _messenger->setFreezeTime(0);
                _messenger->sendDelayedGroup("SUBWND", "REMOVE", 1);
            }
        }
        return true;
    case UPDATE: {
        beNDMWStatusInfoWork *work = statusRam->_work;
        int playerNo = _messenger->getInt(0);
        if (work == 0) {
            prepareWork(statusRam);
            work = statusRam->_work;
        }
        work->_parameter->removeAll();
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(playerNo);
        _messenger->dispatchSelected("GETPLAYER");
        beDataObjList *player = (beDataObjList *)_messenger->getObject(0);
        igSmartPointer<igObject> name(player->searchObjectList("PLAYERNAME")->_data->get(0));
        _messenger->selectGroup("TEXTCTL");
        _messenger->appendString(FIELD_PLAYER_NAME);
        _messenger->appendString("font000");
        _messenger->appendObject(name.p);
        _messenger->dispatchSelected("TEXTSET");
        int level = player->searchInt("LEVEL")->_data;
        if (level > MAX_LEVEL) level = MAX_LEVEL;
        sprintf(text, "%d", level);
        setCellText(FIELD_LEVEL_AND_FORM, "font000", text);
        {
            beDataBase *database = openDatabase(this, "shinka");
            const char *digimonName = database->getRecordString(player->searchInt("DIGIMONNO")->_data, "NAME");
            setCellText(FIELD_LEVEL_AND_FORM, "font001", digimonName);
        }
        int hp = player->searchInt("HP")->_data;
        sprintf(text, "%d", hp);
        setCellText(FIELD_PARAMETERS, "font000", text);
        int mp = player->searchInt("MP")->_data;
        sprintf(text, "%d", mp);
        setCellText(FIELD_PARAMETERS, "font001", text);
        showParameter(player, "MHP", "font010", text, work);
        showParameter(player, "MMP", "font011", text, work);
        showParameter(player, "TSUYOSA", "font040", text, work);
        showParameter(player, "MAMORI", "font041", text, work);
        showParameter(player, "KASHIKOSA", "font042", text, work);
        showParameter(player, "SEISHIN", "font043", text, work);
        showParameter(player, "SUBAYASA", "font044", text, work);
        showParameter(player, "HONOOTEIKO", "font045", text, work);
        showParameter(player, "KOORITEIKO", "font046", text, work);
        showParameter(player, "KAMINARITEIKO", "font047", text, work);
        showParameter(player, "YAMITEIKO", "font048", text, work);
        showValue(player, "XDATA", "font049", text);
        showValue(player, "BIT", "font070", text);
        {
            int exp = player->searchInt("EXP")->_data;
            int toNext = player->searchInt("NEXTEXP")->_data - exp;
            if (level >= MAX_LEVEL) {
                strcpy(text, "----");
            } else if (toNext < 0) {
                strcpy(text, "0");
            } else {
                sprintf(text, "%d", toNext);
            }
            setCellText(FIELD_PARAMETERS, "font071", text);
        }
        work->_parameter->append(hp);
        work->_parameter->append(mp);
        return true;
    }
    case ONPREVIEW: {
        beNDMWStatusInfoWork *work = statusRam->_work;
        int playerNo = _messenger->getInt(0);
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(playerNo);
        _messenger->dispatchSelected("GETPLAYER");
        beDataObjList *player = (beDataObjList *)_messenger->getObject(0);
        previewParameter(player, "MHP", "font010", work, SHOWN_MHP, previewText);
        previewParameter(player, "MMP", "font011", work, SHOWN_MMP, previewText);
        previewParameter(player, "TSUYOSA", "font040", work, SHOWN_TSUYOSA, previewText);
        previewParameter(player, "MAMORI", "font041", work, SHOWN_MAMORI, previewText);
        previewParameter(player, "KASHIKOSA", "font042", work, SHOWN_KASHIKOSA, previewText);
        previewParameter(player, "SEISHIN", "font043", work, SHOWN_SEISHIN, previewText);
        previewParameter(player, "SUBAYASA", "font044", work, SHOWN_SUBAYASA, previewText);
        previewParameter(player, "HONOOTEIKO", "font045", work, SHOWN_FIRE, previewText);
        previewParameter(player, "KOORITEIKO", "font046", work, SHOWN_ICE, previewText);
        previewParameter(player, "KAMINARITEIKO", "font047", work, SHOWN_THUNDER, previewText);
        previewParameter(player, "YAMITEIKO", "font048", work, SHOWN_DARK, previewText);
        return true;
    }
    case OFPREVIEW: {
        beNDMWStatusInfoWork *work = statusRam->_work;
        int playerNo = _messenger->getInt(0);
        restoreParameter("font010", work->_parameter->get(SHOWN_MHP), restoreText);
        restoreParameter("font011", work->_parameter->get(SHOWN_MMP), restoreText);
        restoreParameter("font040", work->_parameter->get(SHOWN_TSUYOSA), restoreText);
        restoreParameter("font041", work->_parameter->get(SHOWN_MAMORI), restoreText);
        restoreParameter("font042", work->_parameter->get(SHOWN_KASHIKOSA), restoreText);
        restoreParameter("font043", work->_parameter->get(SHOWN_SEISHIN), restoreText);
        restoreParameter("font044", work->_parameter->get(SHOWN_SUBAYASA), restoreText);
        restoreParameter("font045", work->_parameter->get(SHOWN_FIRE), restoreText);
        restoreParameter("font046", work->_parameter->get(SHOWN_ICE), restoreText);
        restoreParameter("font047", work->_parameter->get(SHOWN_THUNDER), restoreText);
        restoreParameter("font048", work->_parameter->get(SHOWN_DARK), restoreText);
        int shownHp = work->_parameter->get(SHOWN_HP);
        int shownMp = work->_parameter->get(SHOWN_MP);
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(playerNo);
        _messenger->dispatchSelected("GETPLAYER");
        beDataObjList *player = (beDataObjList *)_messenger->getObject(0);
        player->searchInt("HP")->_data = shownHp;
        player->searchInt("MP")->_data = shownMp;
        return true;
    }
    case GETSHOPDATA: {
        beNDMWStatusInfoWork *work = statusRam->_work;
        int subWndNo = _messenger->getInt(0);
        switch (subWndNo) {
        case WPU:
            _messenger->appendObject(work->_weaponSalesList);
            break;
        case APU:
            _messenger->appendObject(work->_armorSalesList);
            break;
        case CHIP:
            _messenger->appendObject(work->_chipSalesList);
            break;
        case JUNK:
            _messenger->appendObject(work->_junkSalesList);
            _messenger->appendInt(work->_junkGift);
            break;
        }
        return true;
    }
    default:
        return false;
    }
}

/* Readies what the menus show: cuts every player's bits and XDATA to what the windows have digits for, and fills the opened
 * shop's list of goods, if it is still empty, from the shop's table. The first player's level chooses the row, whoever opened
 * the shop; for weapons within a block of rows for a party or for what a single player's species wields. In the junk shop the
 * bits given away so far choose it. Each piece of equipment gets a random revision and pocket. */
void beNDMWStatus::prepareWork(beNDMWStatusInfoRam *ram) {
    char weaponKey[8];
    char armorKey[8];
    char chipKey[8];
    char junkKey[8];
    beNDMWStatusInfoWork *work;
    int partySize;
    int playerNo;
    int level;
    int weaponColumn;
    int yellowColumn;

    work = ram->_work;
    if (work == 0) {
        igSmartPointer<beNDMWStatusInfoWork> created = beNDMWStatusInfoWork::_instantiateRefFromPool(userPool(this));
        ram->_work = created;
        work = ram->_work;
    }
    partySize = 0;
    beDataObjList *player;
    for (playerNo = 0; playerNo < MAX_PLAYERS; playerNo++) {
        player = getPlayer(this, playerNo);
        if (player->searchBool("ISUSE")->_data) {
            partySize += 1;
            if (player->searchInt("BIT")->_data > MAX_BIT) {
                beDataObjInt *bit = player->searchInt("BIT");
                bit->_data = MAX_BIT;
            }
            if (player->searchInt("XDATA")->_data > MAX_ATTRIBUTE) {
                beDataObjInt *xdata = player->searchInt("XDATA");
                xdata->_data = MAX_ATTRIBUTE;
            }
        }
    }
    player = getPlayer(this, 0);
    level = player->searchInt("LEVEL")->_data;
    int baseRow;
    int row;
    beDataBase *database;
    int id;
    int itemKind;
    switch (_subWndNo) {
    case WPU:
        if (work->_weaponSalesList->getCount() <= 0) {
            work->_weaponSalesList->setCapacity(SHOP_GOODS);
            work->_weaponSalesList->setAll(0);
            if (partySize > 1) {
                baseRow = WEAPON_BLOCK_PARTY;
            } else {
                switch (player->searchInt("DIGIMONNO")->_data) {
                case SPECIES_SUSANOOMON: default: baseRow = WEAPON_BLOCK_BLUNT; break;
                case SPECIES_VEEMON: case SPECIES_WEREGARURUMON: case SPECIES_IMPERIALDRAMON_PALADIN_MODE:
                    baseRow = WEAPON_BLOCK_SLASH;
                    break;
                case SPECIES_GUILMON: case SPECIES_CLAVIS_ANGEMON: case SPECIES_GALLANTMON_CRIMSON_MODE:
                    baseRow = WEAPON_BLOCK_STAB;
                    break;
                case SPECIES_DORUMON: case SPECIES_ALPHAMON: baseRow = WEAPON_BLOCK_BASH; break;
                case SPECIES_BEELZEMON_BLAST_MODE: case SPECIES_IMPERIALDRAMON_FIGHTER_MODE: case SPECIES_METALGARURUMON:
                    baseRow = WEAPON_BLOCK_SHOT;
                    break;
                case SPECIES_WARGREYMON: case SPECIES_BLACK_WARGREYMON: baseRow = WEAPON_BLOCK_CRUSH; break;
                }
            }
            row = WeaponRow(level);
            database = openDatabase(this, "shopWeapon");

            int weaponRow = baseRow + row;
            for (weaponColumn = 0; weaponColumn < SHOP_GOODS; weaponColumn++) {
                ColumnKey(weaponKey, weaponColumn);
                id = database->getRecordInt(weaponRow, weaponKey);
                if (id != NO_GOODS) {
                    StockItem<beNDMWItemWeapon>(this, work->_weaponSalesList, id, level);
                } else {
                    work->_weaponSalesList->append(0);
                }
            }
        }
        break;
    case APU:
        if (work->_armorSalesList->getCount() <= 0) {
            work->_armorSalesList->setCapacity(SHOP_GOODS);
            work->_armorSalesList->setAll(0);
            row = ShopRow(level);
            database = openDatabase(this, "shopArmor");

            for (int blueColumn = 0; blueColumn < BLUE_ARMOR_GOODS; blueColumn++) {
                ColumnKey(armorKey, blueColumn);
                id = database->getRecordInt(row, armorKey);
                /* A bug of the original: an empty column is not tested, and becomes a blue armour without a record. */
                StockItem<beNDMWItemBlueArmor>(this, work->_armorSalesList, id, level);
            }
            for (yellowColumn = BLUE_ARMOR_GOODS; yellowColumn < SHOP_GOODS; yellowColumn++) {
                ColumnKey(armorKey, yellowColumn);
                id = database->getRecordInt(row, armorKey);
                if (id != NO_GOODS) {
                    StockItem<beNDMWItemYellowArmor>(this, work->_armorSalesList, id, level);
                } else {
                    work->_armorSalesList->append(0);
                }
            }
        }
        break;
    case CHIP:
        if (work->_chipSalesList->getCount() <= 0) {
            work->_chipSalesList->setCapacity(SHOP_GOODS);
            work->_chipSalesList->setAll(0);
            int chipRow = ShopRow(level);
            database = openDatabase(this, "shopChip");

            for (int chipColumn = 0; chipColumn < SHOP_GOODS; chipColumn++) {
                ColumnKey(chipKey, chipColumn);
                id = database->getRecordInt(chipRow, chipKey);
                if (id != NO_GOODS) {
                    StockChip(this, work->_chipSalesList, id);
                } else {
                    work->_chipSalesList->append(0);
                }
            }
        }
        break;
    case JUNK: {
        _messenger->sendGroup("GAMERAM", "GETCOMMON");
        beDataObjList *common = (beDataObjList *)_messenger->getObject(0);
        beDataObjIntList *counters = common->searchIntList("COUNTER");
        int junkCounter = counters->_data->get(COUNTER_JUNK_GIFT);
        int junkRow = JunkRow(junkCounter);
        if (work->_junkSalesList->getCount() <= 0) {
            work->_junkGift = junkCounter;
            work->_junkSalesList->setCapacity(SHOP_GOODS);
            work->_junkSalesList->setAll(0);
            if (junkRow != NO_GOODS) {
                database = openDatabase(this, "shopJunk");

                for (int junkColumn = 0; junkColumn < SHOP_GOODS; junkColumn++) {
                    ColumnKey(junkKey, junkColumn);
                    id = database->getRecordInt(junkRow, junkKey);
                    if (id != NO_GOODS) {
                        strcat(junkKey, "kind");
                        itemKind = database->getRecordInt(junkRow, junkKey);
                        switch (itemKind) {
                        case ITEM_KIND_WEAPON:
                            StockItem<beNDMWItemWeapon>(this, work->_junkSalesList, id, level);
                            break;
                        case ITEM_KIND_BLUE_ARMOR:
                            StockItem<beNDMWItemBlueArmor>(this, work->_junkSalesList, id, level);
                            break;
                        case ITEM_KIND_YELLOW_ARMOR:
                            StockItem<beNDMWItemYellowArmor>(this, work->_junkSalesList, id, level);
                            break;
                        }
                    }
                }
            }
        }
        break;
    }
    }
}
}
}
