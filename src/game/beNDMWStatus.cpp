#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beDataBase.h"
#include "dw4/game/ndmw/beNDMWWindow.h"
#include "dw4/core/igDataLists.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igTDataList.h"
#include <stdio.h>
#include <string.h>

namespace Gap {
namespace Bec {

/* The SUBWND service menu: beNDMWStatus opens one window per _subWndNo (status, XDATA, lab, bank,
 * CNOS, disk, the four shops and the card window), shows the selected player's parameters, and
 * prepares the shop stock lists in its beNDMWStatusInfoWork. */

#define NEXT_STATE(ram) { (ram)->_st0 = (ram)->_st0 + 1; (ram)->_st3 = 0; (ram)->_st2 = 0; (ram)->_st1 = 0; }
#define REPLACE_WINDOW(create) { \
    igMemoryPool *pool = userPool(this); \
    window = create(pool); }
/* The 5 and 2 byte copies are the compiler's __memcpy intrinsic, which only the alternate compiler has. */
#if __MWERKS__ >= 0x3000
#define COPY_BYTES(d, s, n) __memcpy(d, (void *)(s), n)
#else
#define COPY_BYTES(d, s, n) { char *cd_ = (char *)(d); const char *cs_ = (const char *)(s); int k_; for (k_ = 0; k_ < (n); k_++) cd_[k_] = cs_[k_]; }
#endif
#define PARAMETERS work->_parameter
#define PARAMETER(i) PARAMETERS->get(i)
#define APPEND_PARAMETER(value) PARAMETERS->append(value);
#define SET_TEXT(font, label, text) { \
    _messenger->selectGroup("TEXTCTL"); \
    _messenger->appendString(font); \
    _messenger->appendString(label); \
    _messenger->appendString(text); \
    _messenger->dispatchSelected("TEXTSET"); }
#define SELECT_TEXT_COLOR(label) \
    _messenger->selectGroup("TEXTCTL"); \
    _messenger->appendString("STWINFONT06"); \
    _messenger->appendString(label);
static inline int propertyInt(beDataObjList *player, const char *record) { return player->searchInt(record)->_data; }
/* Shows a parameter row and records the shown value, the base the preview colours compare against. */
#define SHOW_PARAMETER(record, label) { \
    int value = propertyInt(player, record); \
    sprintf(text, "%d", value); \
    SET_TEXT("STWINFONT06", label, text) \
    APPEND_PARAMETER(value) }
#define SHOW_VALUE(record, label) { \
    int value = propertyInt(player, record); \
    sprintf(text, "%d", value); \
    SET_TEXT("STWINFONT06", label, text) }
/* Equal: grey; lower than the shown base: red; higher: blue. */
#define PREVIEW_COLOR(value, base) { if (value == base) { r = 0.9f; g = 0.9f; b = 0.9f; } else if (value < base) { r = 0.94f; g = 0.4f; b = 0.25f; } else { g = 0.96f; b = 1.0f; r = 0.0f; } }
#define SHOW_PREVIEW(record, label, index, color) { \
    int value = propertyInt(player, record); \
    int base = PARAMETER(index); \
    PREVIEW_COLOR(value, base) \
    sprintf(previewText, "%d", value); \
    SET_TEXT("STWINFONT06", label, previewText) \
    SELECT_TEXT_COLOR(label) \
    color[0] = r; color[1] = g; color[2] = b; \
    _messenger->appendVec3(*(igVec3f *)color); \
    _messenger->dispatchSelected("COLOR"); }
#define RESTORE_PARAMETER(index, label) \
    sprintf(restoreText, "%d", PARAMETER(index)); \
    SET_TEXT("STWINFONT06", label, restoreText) \
    SELECT_TEXT_COLOR(label) \
    _messenger->dispatchSelected("DEFAULTCOLOR");
#define STOCK_ITEM(T, holder, list, id) { \
    igSmartPointer<T> holder = T::_instantiateRefFromPool(poolFor(this, kIGMemoryPoolHandleUser0)); \
    holder->setRandom(id, this, level); \
    (list)->append(holder); }
#define STOCK_CHIP(holder, list, id) { \
    igSmartPointer<beNDMWItemAbilityChip> holder = beNDMWItemAbilityChip::_instantiateRefFromPool(poolFor(this, kIGMemoryPoolHandleUser0)); \
    holder->set(id); \
    (list)->append(holder); }
#define COLUMN_KEY(key, column) { key[0] = column / 10 + '0'; key[1] = column % 10 + '0'; key[2] = 0; }

void beNDMWStatus::prepare() {
    _windowPro = 0;
}

igMetaObject *beNDMWStatus::getInfoMeta()
{
    return beNDMWStatusInfo::getClassMeta();
}

void beNDMWStatus::onAddRam(beBaseInfoRam *ram) {
    if (_infoList->_count == 1) {
        _messenger->registerReceiverFromInfo(ram, "SUBWND");
        ram->_isRun = 0;
    }
}

void beNDMWStatus::updateRam(beBaseInfoRam *ram)
{
    int state;
    if (ram->_isRun == 0) return;
    state = ram->_st0;
    switch (state) {
    case 0:
        prepareWork((beNDMWStatusInfoRam *)ram);
        _messenger->selectGroup("STAGECTL");
        _messenger->appendString("ENABLE");
        _messenger->dispatchSelected("PADINPUT");
        {
        igSmartPointer<beNDMWWindow> window(0);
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
            REPLACE_WINDOW(beNDMWStatusCtrl00::_instantiateRefFromPool)
            break;
        case XDATA: case BANK: case CNOS: case DISK:
        case WPU: case APU: case CHIP: case JUNK:
            REPLACE_WINDOW(beNDMWShopCtrl00::_instantiateRefFromPool)
            break;
        case LABO:
            REPLACE_WINDOW(beNDMWShopCtrlDigilabo::_instantiateRefFromPool)
            break;
        case CARD:
            REPLACE_WINDOW(beNDMWShopCtrlA0::_instantiateRefFromPool)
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
        NEXT_STATE(ram)
    case 1:
        if (_windowPro != 0) _windowPro->updateTree();
        if (_windowPro->_isRun != 0) return;
        NEXT_STATE(ram)
    default:
        {
            int player;
            _windowPro = 0;
            _messenger->sendGroup("SOUND", "OFFREEZE");
            _messenger->sendGroup("GENERATER", "OFFREEZE");
            _messenger->sendGroup("MODELCTRL", "OFFREEZE");
            _messenger->setFreezeTime(0);
            ram->_isRun = 0;
            for (player = 0; player < 4; player++) {
                _messenger->selectGroup("GAMERAM");
                _messenger->appendInt(player);
                _messenger->dispatchSelected("GETPLAYER");
                if (((beDataObjList *)_messenger->getObject(0))->searchBool("ISUSE")->_data != 0) {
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
    float maxHpColor[3];
    float maxMpColor[3];
    float strengthColor[3];
    float defenseColor[3];
    float wisdomColor[3];
    float spiritColor[3];
    float speedColor[3];
    float fireResistColor[3];
    float iceResistColor[3];
    float thunderResistColor[3];
    float darkResistColor[3];
    char text[16];
    char previewText[16];
    char restoreText[16];
    int playerNo;
    int level;
    int hp;
    int mp;
    beNDMWStatusInfoWork *work;
    beDataObjList *player;
    switch (message) {
    case ISRUN:
        _messenger->appendBool(ram->_isRun);
        return 1;
    case GENERATE:
        if (ram->_isRun == 0) {
            int whoGenerate = _messenger->getInt(0);
            const char *subWndName = _messenger->getString(0);
            unsigned int subWndNo = _messenger->resolveEnumValue(getSubWndMetaEnum(), subWndName);
            ram->_isRun = 1;
            ram->_st0 = 0;
            ram->_st3 = 0;
            ram->_st2 = 0;
            ram->_st1 = 0;
            _subWndNo = subWndNo;
            _whoGenerate = whoGenerate;
            _messenger->sendGroup("MODELCTRL", "ONFREEZE");
            _messenger->sendGroup("GENERATER", "ONFREEZE");
            _messenger->setFreezeTime(1);
            _messenger->sendGroup("SOUND", "ONFREEZE");
        }
        return 1;
    case REMOVE:
        if (ram->_isRun == 1) {
            beNDMWWindow *window = _windowPro;
            if (window != 0) {
                window->_st0 = 2;
                window->_st3 = 0;
                window->_st2 = 0;
                window->_st1 = 0;
            } else {
                _messenger->setFreezeTime(0);
                _messenger->sendDelayedGroup("SUBWND", "REMOVE", 1);
            }
        }
        return 1;
    case UPDATE: {
        beNDMWStatusInfoRam *statusRam = (beNDMWStatusInfoRam *)ram;
        work = statusRam->_work.p;
        playerNo = _messenger->getInt(0);
        if (work == 0) {
            prepareWork((beNDMWStatusInfoRam *)ram);
            work = statusRam->_work;
        }
        PARAMETERS->removeAll();
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(playerNo);
        _messenger->dispatchSelected("GETPLAYER");
        player = (beDataObjList *)_messenger->getObject(0);
        igSmartPointer<igObject> name(player->searchObjectList("PLAYERNAME")->_data->get(0), kRetainReference);
        _messenger->selectGroup("TEXTCTL");
        _messenger->appendString("STWINFONT02");
        _messenger->appendString("font000");
        _messenger->appendObject(name.p);
        _messenger->dispatchSelected("TEXTSET");
        level = player->searchInt("LEVEL")->_data;
        if (level > 999) level = 999;
        sprintf(text, "%d", level);
        SET_TEXT("STWINFONT04", "font000", text)
        _messenger->sendNamed("DATABASE", "shinka", 0, "GETDATABASE");
        {
            beDataBase *database = (beDataBase *)_messenger->getObject(0);
            const char *digimonName = database->getRecordString(player->searchInt("DIGIMONNO")->_data, "NAME");
            SET_TEXT("STWINFONT04", "font001", digimonName)
        }
        hp = player->searchInt("HP")->_data;
        sprintf(text, "%d", hp);
        SET_TEXT("STWINFONT06", "font000", text)
        mp = player->searchInt("MP")->_data;
        sprintf(text, "%d", mp);
        SET_TEXT("STWINFONT06", "font001", text)
        SHOW_PARAMETER("MHP", "font010")
        SHOW_PARAMETER("MMP", "font011")
        SHOW_PARAMETER("TSUYOSA", "font040")
        SHOW_PARAMETER("MAMORI", "font041")
        SHOW_PARAMETER("KASHIKOSA", "font042")
        SHOW_PARAMETER("SEISHIN", "font043")
        SHOW_PARAMETER("SUBAYASA", "font044")
        SHOW_PARAMETER("HONOOTEIKO", "font045")
        SHOW_PARAMETER("KOORITEIKO", "font046")
        SHOW_PARAMETER("KAMINARITEIKO", "font047")
        SHOW_PARAMETER("YAMITEIKO", "font048")
        SHOW_VALUE("XDATA", "font049")
        SHOW_VALUE("BIT", "font070")
        {
            int exp = player->searchInt("EXP")->_data;
            int toNext = player->searchInt("NEXTEXP")->_data - exp;
            if (level >= 999) {
                COPY_BYTES(text, "----", 5);
            } else if (toNext < 0) {
                COPY_BYTES(text, "0", 2);
            } else {
                sprintf(text, "%d", toNext);
            }
            SET_TEXT("STWINFONT06", "font071", text)
        }
        APPEND_PARAMETER(hp)
        APPEND_PARAMETER(mp)
        return 1;
    }
    case ONPREVIEW: {
        int playerNo;
        beDataObjList *player;
        beNDMWStatusInfoWork *work = ((beNDMWStatusInfoRam *)ram)->_work.p;
        playerNo = _messenger->getInt(0);
        float r, g, b;
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(playerNo);
        _messenger->dispatchSelected("GETPLAYER");
        player = (beDataObjList *)_messenger->getObject(0);
        SHOW_PREVIEW("MHP", "font010", 0, maxHpColor)
        SHOW_PREVIEW("MMP", "font011", 1, maxMpColor)
        SHOW_PREVIEW("TSUYOSA", "font040", 2, strengthColor)
        SHOW_PREVIEW("MAMORI", "font041", 3, defenseColor)
        SHOW_PREVIEW("KASHIKOSA", "font042", 4, wisdomColor)
        SHOW_PREVIEW("SEISHIN", "font043", 5, spiritColor)
        SHOW_PREVIEW("SUBAYASA", "font044", 6, speedColor)
        SHOW_PREVIEW("HONOOTEIKO", "font045", 7, fireResistColor)
        SHOW_PREVIEW("KOORITEIKO", "font046", 8, iceResistColor)
        SHOW_PREVIEW("KAMINARITEIKO", "font047", 9, thunderResistColor)
        SHOW_PREVIEW("YAMITEIKO", "font048", 10, darkResistColor)
        return 1;
    }
    case OFPREVIEW: {
        int playerNo;
        beNDMWStatusInfoWork *work = ((beNDMWStatusInfoRam *)ram)->_work.p;
        playerNo = _messenger->getInt(0);
        const int *parameters;
        int shownHp, shownMp;
        beDataObjList *player;
        RESTORE_PARAMETER(0, "font010")
        RESTORE_PARAMETER(1, "font011")
        RESTORE_PARAMETER(2, "font040")
        RESTORE_PARAMETER(3, "font041")
        RESTORE_PARAMETER(4, "font042")
        RESTORE_PARAMETER(5, "font043")
        RESTORE_PARAMETER(6, "font044")
        RESTORE_PARAMETER(7, "font045")
        RESTORE_PARAMETER(8, "font046")
        RESTORE_PARAMETER(9, "font047")
        RESTORE_PARAMETER(10, "font048")
        parameters = PARAMETERS->getArray();
        shownHp = parameters[11];
        shownMp = parameters[12];
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(playerNo);
        _messenger->dispatchSelected("GETPLAYER");
        player = (beDataObjList *)_messenger->getObject(0);
        player->searchInt("HP")->_data = shownHp;
        player->searchInt("MP")->_data = shownMp;
        return 1;
    }
    case GETSHOPDATA: {
        beNDMWStatusInfoWork *work = ((beNDMWStatusInfoRam *)ram)->_work.p;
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
        return 1;
    }
    default:
        return 0;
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
    beDataObjList *player;
    int level;
    int baseRow;
    int row;
    beDataBase *database;
    int chipRow;
    int weaponColumn, blueColumn, yellowColumn, chipColumn, junkColumn;
    int id;
    int itemKind;
    int weaponRow;
    beDataObjList *common;
    int junkCounter;
    int junkRow;
    beDataObjIntList *counters;

    work = ram->_work.p;
    if (work == 0) {
        igSmartPointer<beNDMWStatusInfoWork> created = beNDMWStatusInfoWork::_instantiateRefFromPool(userPool(this));
        ram->_work = created;
        work = ram->_work.p;
    }
    partySize = 0;
    for (playerNo = 0; playerNo < 4; playerNo++) {
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(playerNo);
        _messenger->dispatchSelected("GETPLAYER");
        player = (beDataObjList *)_messenger->getObject(0);
        if (player->searchBool("ISUSE")->_data != 0) {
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
            if (level < 10) row = 0;
            else if (level < 17) row = 1;
            else if (level < 22) row = 2;
            else if (level < 27) row = 3;
            else if (level < 32) row = 4;
            else if (level < 37) row = 5;
            else if (level < 42) row = 6;
            else if (level < 47) row = 7;
            else if (level < 52) row = 8;
            else if (level < 61) row = 9;
            else if (level < 68) row = 10;
            else if (level < 73) row = 11;
            else if (level < 78) row = 12;
            else if (level < 83) row = 13;
            else if (level < 88) row = 14;
            else if (level < 93) row = 15;
            else if (level < 98) row = 16;
            else if (level < 103) row = 17;
            else if (level < 108) row = 18;
            else if (level < 113) row = 19;
            else if (level < 118) row = 20;
            else if (level < 128) row = 21;
            else if (level < 138) row = 22;
            else if (level < 148) row = 23;
            else row = 24;
            _messenger->sendNamed("DATABASE", "shopWeapon", 0, "GETDATABASE");
            database = (beDataBase *)_messenger->getObject(0);
            weaponRow = baseRow + row;
            for (weaponColumn = 0; weaponColumn < 36; weaponColumn++) {
                COLUMN_KEY(weaponKey, weaponColumn)
                id = database->getRecordInt(weaponRow, weaponKey);
                if (id != -1) {
                    STOCK_ITEM(beNDMWItemWeapon, weapon, work->_weaponSalesList, id)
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
            if (level < 10) row = 0;
            else if (level < 17) row = 1;
            else if (level < 22) row = 2;
            else if (level < 27) row = 3;
            else if (level < 32) row = 4;
            else if (level < 37) row = 5;
            else if (level < 42) row = 6;
            else if (level < 47) row = 7;
            else if (level < 52) row = 8;
            else if (level < 61) row = 9;
            else if (level < 68) row = 10;
            else if (level < 73) row = 11;
            else if (level < 78) row = 12;
            else if (level < 83) row = 13;
            else if (level < 88) row = 14;
            else if (level < 93) row = 15;
            else if (level < 98) row = 16;
            else if (level < 103) row = 17;
            else if (level < 108) row = 18;
            else if (level < 113) row = 19;
            else if (level < 118) row = 20;
            else if (level < 128) row = 21;
            else if (level < 138) row = 22;
            else if (level < 148) row = 23;
            else if (level < 158) row = 24;
            else if (level < 168) row = 25;
            else if (level < 178) row = 26;
            else if (level < 188) row = 27;
            else if (level < 198) row = 28;
            else row = 29;
            _messenger->sendNamed("DATABASE", "shopArmor", 0, "GETDATABASE");
            database = (beDataBase *)_messenger->getObject(0);
            for (blueColumn = 0; blueColumn < 12; blueColumn++) {
                COLUMN_KEY(armorKey, blueColumn)
                id = database->getRecordInt(row, armorKey);
                STOCK_ITEM(beNDMWItemBlueArmor, blueArmor, work->_armorSalesList, id)
            }
            for (yellowColumn = 12; yellowColumn < 36; yellowColumn++) {
                COLUMN_KEY(armorKey, yellowColumn)
                itemKind = database->getRecordInt(row, armorKey);
                if (itemKind != -1) {
                    STOCK_ITEM(beNDMWItemYellowArmor, yellowArmor, work->_armorSalesList, itemKind)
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
            if (level < 10) chipRow = 0;
            else if (level < 17) chipRow = 1;
            else if (level < 22) chipRow = 2;
            else if (level < 27) chipRow = 3;
            else if (level < 32) chipRow = 4;
            else if (level < 37) chipRow = 5;
            else if (level < 42) chipRow = 6;
            else if (level < 47) chipRow = 7;
            else if (level < 52) chipRow = 8;
            else if (level < 61) chipRow = 9;
            else if (level < 68) chipRow = 10;
            else if (level < 73) chipRow = 11;
            else if (level < 78) chipRow = 12;
            else if (level < 83) chipRow = 13;
            else if (level < 88) chipRow = 14;
            else if (level < 93) chipRow = 15;
            else if (level < 98) chipRow = 16;
            else if (level < 103) chipRow = 17;
            else if (level < 108) chipRow = 18;
            else if (level < 113) chipRow = 19;
            else if (level < 118) chipRow = 20;
            else if (level < 128) chipRow = 21;
            else if (level < 138) chipRow = 22;
            else if (level < 148) chipRow = 23;
            else if (level < 158) chipRow = 24;
            else if (level < 168) chipRow = 25;
            else if (level < 178) chipRow = 26;
            else if (level < 188) chipRow = 27;
            else if (level < 198) chipRow = 28;
            else chipRow = 29;
            _messenger->sendNamed("DATABASE", "shopChip", 0, "GETDATABASE");
            database = (beDataBase *)_messenger->getObject(0);
            for (chipColumn = 0; chipColumn < 36; chipColumn++) {
                COLUMN_KEY(chipKey, chipColumn)
                id = database->getRecordInt(chipRow, chipKey);
                if (id != -1) {
                    STOCK_CHIP(chip, work->_chipSalesList, id)
                } else {
                    work->_chipSalesList->append(0);
                }
            }
        }
        break;
    case JUNK:
        _messenger->sendGroup("GAMERAM", "GETCOMMON");
        common = (beDataObjList *)_messenger->getObject(0);
        counters = common->searchIntList("COUNTER");
        junkCounter = counters->_data->get(1);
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
                for (junkColumn = 0; junkColumn < 36; junkColumn++) {
                    COLUMN_KEY(junkKey, junkColumn)
                    id = database->getRecordInt(junkRow, junkKey);
                    if (id != -1) {
                        strcat(junkKey, "kind");
                        itemKind = database->getRecordInt(junkRow, junkKey);
                        switch (itemKind) {
                        case 0:
                            STOCK_ITEM(beNDMWItemWeapon, junkWeapon, work->_junkSalesList, id)
                            break;
                        case 1:
                            STOCK_ITEM(beNDMWItemBlueArmor, junkBlueArmor, work->_junkSalesList, id)
                            break;
                        case 2:
                            STOCK_ITEM(beNDMWItemYellowArmor, junkYellowArmor, work->_junkSalesList, id)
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
