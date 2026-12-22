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
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/ndmw/beNDMWWindow.h"
#include "dw4/core/igDataLists.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igTDataList.h"
#include <stdio.h>
#include <string.h>
#include "dw4/game/stateSteps.h"

namespace Gap {
namespace Bec {

/* The SUBWND service menu: beNDMWStatus opens one window per _subWndNo (status, XDATA, lab, bank,
 * CNOS, disk, the four shops and the card window), shows the selected player's parameters, and
 * prepares the shop stock lists in its beNDMWStatusInfoWork. */

/* Sends `text` to the window's text cell `cell`. */
inline void beNDMWStatus::setCellText(const char *font, const char *cell, const char *text) {
    _messenger->selectGroup("TEXTCTL");
    _messenger->appendString(font);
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
    setCellText("STWINFONT06", cell, text);
}

/* Writes a parameter's value back into its cell, in the cell's own colour.
 * matching construct: the colour reset is written out; as a helper of its own it stays a call here. */
inline void beNDMWStatus::restoreParameter(const char *cell, int value, char *text) {
    sprintf(text, "%d", value);
    setCellText("STWINFONT06", cell, text);
    _messenger->selectGroup("TEXTCTL");
    _messenger->appendString("STWINFONT06");
    _messenger->appendString(cell);
    _messenger->dispatchSelected("DEFAULTCOLOR");
}

/* Shows a parameter row and records the shown value, the base the preview colours compare against. */
inline void beNDMWStatus::showParameter(beDataObjList *player, const char *record, const char *cell, char *text, beNDMWStatusInfoWork *work) {
    int value = propertyInt(player, record);
    sprintf(text, "%d", value);
    setCellText("STWINFONT06", cell, text);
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
    _messenger->appendString("STWINFONT06");
    _messenger->appendString(cell);
    _messenger->appendString(text);
    _messenger->dispatchSelected("TEXTSET");
    _messenger->selectGroup("TEXTCTL");
    _messenger->appendString("STWINFONT06");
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

/* The row of the weapon shop table for the first player's level. */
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

void beNDMWStatus::prepare() {
    _windowPro = 0;
}

igMetaObject *beNDMWStatus::getInfoMeta()
{
    return beNDMWStatusInfo::getClassMeta();
}

void beNDMWStatus::onAddRam(beBaseInfoRam *ram) {
    if (_infoList->getCount() == 1) {
        _messenger->registerReceiverFromInfo(ram, "SUBWND");
        ram->_isRun = 0;
    }
}

void beNDMWStatus::updateRam(beBaseInfoRam *ram)
{
    if (!ram->_isRun) return;
    switch (ram->_st0) {
    case 0:
        prepareWork((beNDMWStatusInfoRam *)ram);
        _messenger->selectGroup("STAGECTL");
        _messenger->appendString("ENABLE");
        _messenger->dispatchSelected("PADINPUT");
        {
        igSmartPointer<beNDMWWindow> window;
        switch (_subWndNo) {
        case STATUS:
            _messenger->selectGroup("LAYERCTL");
            _messenger->appendString("WN01");
            _messenger->appendString("DISPOFF");
            _messenger->dispatchSelected("SWITCH");
            _messenger->selectGroup("LAYERCTL");
            _messenger->appendString("WN00");
            _messenger->appendString("DISPOFF");
            _messenger->dispatchSelected("SWITCH");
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
            _messenger->selectGroup("SOUND");
            _messenger->appendString("RM_NSHOP");
            _messenger->dispatchSelected("PLAY");
        }
        }
        nextState(ram);
    case 1:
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
            for (int player = 0; player < 4; player++) {
                _messenger->selectGroup("GAMERAM");
                _messenger->appendInt(player);
                _messenger->dispatchSelected("GETPLAYER");
                if (((beDataObjList *)_messenger->getObject(0))->searchBool("ISUSE")->_data) {
                    _messenger->selectGroup("GAMERAM");
                    _messenger->appendInt(player);
                    _messenger->appendInt(0);
                    _messenger->dispatchSelected("ADDHP");
                    _messenger->selectGroup("GAMERAM");
                    _messenger->appendInt(player);
                    _messenger->appendInt(0);
                    _messenger->dispatchSelected("ADDMP");
                }
            }
            if (_subWndNo == CARD) {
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
                _messenger->selectGroup("LAYERCTL");
                _messenger->appendString("WN01");
                _messenger->appendString("DISPON");
                _messenger->dispatchSelected("SWITCH");
                _messenger->selectGroup("LAYERCTL");
                _messenger->appendString("WN00");
                _messenger->appendString("DISPON");
                _messenger->dispatchSelected("SWITCH");
                if (_subWndNo != STATUS)
                    ((beLua *)_insight->getManagerByType(beLua::getClassMeta()))->runNamedChunk("shopexit.lua", 0);
            }
        }
    }
}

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
            setState(ram, 0);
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
                setState(window, 2);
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
        _messenger->appendString("STWINFONT02");
        _messenger->appendString("font000");
        _messenger->appendObject(name.p);
        _messenger->dispatchSelected("TEXTSET");
        int level = player->searchInt("LEVEL")->_data;
        if (level > 999) level = 999;
        sprintf(text, "%d", level);
        setCellText("STWINFONT04", "font000", text);
        _messenger->sendNamed("DATABASE", "shinka", 0, "GETDATABASE");
        {
            beDataBase *database = (beDataBase *)_messenger->getObject(0);
            const char *digimonName = database->getRecordString(player->searchInt("DIGIMONNO")->_data, "NAME");
            setCellText("STWINFONT04", "font001", digimonName);
        }
        int hp = player->searchInt("HP")->_data;
        sprintf(text, "%d", hp);
        setCellText("STWINFONT06", "font000", text);
        int mp = player->searchInt("MP")->_data;
        sprintf(text, "%d", mp);
        setCellText("STWINFONT06", "font001", text);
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
            if (level >= 999) {
                strcpy(text, "----");
            } else if (toNext < 0) {
                strcpy(text, "0");
            } else {
                sprintf(text, "%d", toNext);
            }
            setCellText("STWINFONT06", "font071", text);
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
        previewParameter(player, "MHP", "font010", work, 0, previewText);
        previewParameter(player, "MMP", "font011", work, 1, previewText);
        previewParameter(player, "TSUYOSA", "font040", work, 2, previewText);
        previewParameter(player, "MAMORI", "font041", work, 3, previewText);
        previewParameter(player, "KASHIKOSA", "font042", work, 4, previewText);
        previewParameter(player, "SEISHIN", "font043", work, 5, previewText);
        previewParameter(player, "SUBAYASA", "font044", work, 6, previewText);
        previewParameter(player, "HONOOTEIKO", "font045", work, 7, previewText);
        previewParameter(player, "KOORITEIKO", "font046", work, 8, previewText);
        previewParameter(player, "KAMINARITEIKO", "font047", work, 9, previewText);
        previewParameter(player, "YAMITEIKO", "font048", work, 10, previewText);
        return true;
    }
    case OFPREVIEW: {
        beNDMWStatusInfoWork *work = statusRam->_work;
        int playerNo = _messenger->getInt(0);
        restoreParameter("font010", work->_parameter->get(0), restoreText);
        restoreParameter("font011", work->_parameter->get(1), restoreText);
        restoreParameter("font040", work->_parameter->get(2), restoreText);
        restoreParameter("font041", work->_parameter->get(3), restoreText);
        restoreParameter("font042", work->_parameter->get(4), restoreText);
        restoreParameter("font043", work->_parameter->get(5), restoreText);
        restoreParameter("font044", work->_parameter->get(6), restoreText);
        restoreParameter("font045", work->_parameter->get(7), restoreText);
        restoreParameter("font046", work->_parameter->get(8), restoreText);
        restoreParameter("font047", work->_parameter->get(9), restoreText);
        restoreParameter("font048", work->_parameter->get(10), restoreText);
        int shownHp = work->_parameter->get(11);
        int shownMp = work->_parameter->get(12);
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
    for (playerNo = 0; playerNo < 4; playerNo++) {
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(playerNo);
        _messenger->dispatchSelected("GETPLAYER");
        player = (beDataObjList *)_messenger->getObject(0);
        if (player->searchBool("ISUSE")->_data) {
            partySize += 1;
            if (player->searchInt("BIT")->_data > 9999999) {
                beDataObjInt *bit = player->searchInt("BIT");
                bit->_data = 9999999;
            }
            if (player->searchInt("XDATA")->_data > 9999) {
                beDataObjInt *xdata = player->searchInt("XDATA");
                xdata->_data = 9999;
            }
        }
    }
    _messenger->selectGroup("GAMERAM");
    _messenger->appendInt(0);
    _messenger->dispatchSelected("GETPLAYER");
    player = (beDataObjList *)_messenger->getObject(0);
    level = player->searchInt("LEVEL")->_data;
    int baseRow;
    int row;
    beDataBase *database;
    int id;
    int itemKind;
    switch (_subWndNo) {
    case WPU:
        if (work->_weaponSalesList->getCount() <= 0) {
            work->_weaponSalesList->setCapacity(36);
            work->_weaponSalesList->setAll(0);
            if (partySize > 1) {
                baseRow = 150;
            } else {
                switch (player->searchInt("DIGIMONNO")->_data) {
                case 15: default: baseRow = 0; break;
                case 1: case 4: case 12: baseRow = 25; break;
                case 2: case 7: case 14: baseRow = 50; break;
                case 3: case 9: baseRow = 75; break;
                case 8: case 11: case 13: baseRow = 125; break;
                case 6: case 10: baseRow = 100; break;
                }
            }
            row = WeaponRow(level);
            _messenger->sendNamed("DATABASE", "shopWeapon", 0, "GETDATABASE");
            database = (beDataBase *)_messenger->getObject(0);
            int weaponRow = baseRow + row;
            for (weaponColumn = 0; weaponColumn < 36; weaponColumn++) {
                ColumnKey(weaponKey, weaponColumn);
                id = database->getRecordInt(weaponRow, weaponKey);
                if (id != -1) {
                    StockItem<beNDMWItemWeapon>(this, work->_weaponSalesList, id, level);
                } else {
                    work->_weaponSalesList->append(0);
                }
            }
        }
        break;
    case APU:
        if (work->_armorSalesList->getCount() <= 0) {
            work->_armorSalesList->setCapacity(36);
            work->_armorSalesList->setAll(0);
            row = ShopRow(level);
            _messenger->sendNamed("DATABASE", "shopArmor", 0, "GETDATABASE");
            database = (beDataBase *)_messenger->getObject(0);
            for (int blueColumn = 0; blueColumn < 12; blueColumn++) {
                ColumnKey(armorKey, blueColumn);
                id = database->getRecordInt(row, armorKey);
                StockItem<beNDMWItemBlueArmor>(this, work->_armorSalesList, id, level);
            }
            for (yellowColumn = 12; yellowColumn < 36; yellowColumn++) {
                ColumnKey(armorKey, yellowColumn);
                itemKind = database->getRecordInt(row, armorKey);
                if (itemKind != -1) {
                    StockItem<beNDMWItemYellowArmor>(this, work->_armorSalesList, itemKind, level);
                } else {
                    work->_armorSalesList->append(0);
                }
            }
        }
        break;
    case CHIP:
        if (work->_chipSalesList->getCount() <= 0) {
            work->_chipSalesList->setCapacity(36);
            work->_chipSalesList->setAll(0);
            int chipRow = ShopRow(level);
            _messenger->sendNamed("DATABASE", "shopChip", 0, "GETDATABASE");
            database = (beDataBase *)_messenger->getObject(0);
            for (int chipColumn = 0; chipColumn < 36; chipColumn++) {
                ColumnKey(chipKey, chipColumn);
                id = database->getRecordInt(chipRow, chipKey);
                if (id != -1) {
                    StockChip(this, work->_chipSalesList, id);
                } else {
                    work->_chipSalesList->append(0);
                }
            }
        }
        break;
    case JUNK: {
        int junkRow;
        _messenger->sendGroup("GAMERAM", "GETCOMMON");
        beDataObjList *common = (beDataObjList *)_messenger->getObject(0);
        beDataObjIntList *counters = common->searchIntList("COUNTER");
        int junkCounter = counters->_data->get(1);
        if (junkCounter >= 3956000) junkRow = 8;
        else if (junkCounter >= 1956000) junkRow = 7;
        else if (junkCounter >= 956000) junkRow = 6;
        else if (junkCounter >= 456000) junkRow = 5;
        else if (junkCounter >= 206000) junkRow = 4;
        else if (junkCounter >= 86000) junkRow = 3;
        else if (junkCounter >= 26000) junkRow = 2;
        else if (junkCounter >= 6000) junkRow = 1;
        else if (junkCounter >= 1000) junkRow = 0;
        else junkRow = -1;
        if (work->_junkSalesList->getCount() <= 0) {
            work->_junkGift = junkCounter;
            work->_junkSalesList->setCapacity(36);
            work->_junkSalesList->setAll(0);
            if (junkRow != -1) {
                _messenger->sendNamed("DATABASE", "shopJunk", 0, "GETDATABASE");
                database = (beDataBase *)_messenger->getObject(0);
                for (int junkColumn = 0; junkColumn < 36; junkColumn++) {
                    ColumnKey(junkKey, junkColumn);
                    id = database->getRecordInt(junkRow, junkKey);
                    if (id != -1) {
                        strcat(junkKey, "kind");
                        itemKind = database->getRecordInt(junkRow, junkKey);
                        switch (itemKind) {
                        case 0:
                            StockItem<beNDMWItemWeapon>(this, work->_junkSalesList, id, level);
                            break;
                        case 1:
                            StockItem<beNDMWItemBlueArmor>(this, work->_junkSalesList, id, level);
                            break;
                        case 2:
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
