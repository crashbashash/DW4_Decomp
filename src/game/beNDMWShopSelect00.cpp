#include "dw4/game/beDataBase.h"
#include "dw4/game/beDataObjInt.h"
#include "dw4/game/beDataObjList.h"
#include "dw4/game/beDataObjObjectList.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/ndmw/beNDMWShopSelect00.h"
#include "dw4/game/ndmw/beNDMWShopSelect01.h"
#include "dw4/game/ndmw/beNDMWShopSelect02.h"
#include "dw4/game/ndmw/beNDMWShopSelect03.h"
#include "dw4/game/ndmw/beNDMWShopSelect11.h"
#include "dw4/game/ndmw/beNDMWShopSelect34.h"
#include "dw4/game/ndmw/beNDMWShopSelect52.h"
#include "dw4/game/ndmw/beNDMWShopSelectA0.h"
#include "dw4/game/ndmw/beNDMWShopSelectB0.h"
#include "dw4/game/ndmw/windowMessages.h"
#include "dw4/game/ndmw/beNDMWWindow.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/game/ndmw/shopMessages.h"
#include <stdio.h>
#include <string.h>

namespace Gap {
namespace Bec {

/* The seven XDATA stats: property key, cost-display cap and value font, in display order. */
typedef struct StatNameTable { const char *names[7]; } StatNameTable;
typedef struct StatCapTable { int caps[7]; } StatCapTable;
static StatNameTable g_shopStatPropertyNames = {{
    "TSUYOSA", "MAMORI", "KASHIKOSA", "SEISHIN", "SUBAYASA", "MHP", "MMP",
}};
static StatCapTable g_shopStatCaps = {{
    9999, 9999, 9999, 9999, 9999, 99999, 99999,
}};
static StatNameTable g_shopStatValueFonts = {{
    "font000", "font001", "font002", "font003", "font004", "font005", "font006",
}};
/* STWINFONT29 fonts naming the decision rows of ShopSelectB0. */
typedef struct DecideFontPair { const char *fonts[2]; } DecideFontPair;
static DecideFontPair g_shopDecideFlagFonts = {{
    "font000", "font001",
}};

/* Font slots of the four party rows of ShopSelect02. */
typedef struct PlayerFontTable { const char *fonts[4]; } __attribute__((aligned(16))) PlayerFontTable;
static PlayerFontTable g_shopPlayerNameFonts = {{
    "font01", "font02", "font03", "font04",
}};

void beNDMWShopSelect00::setup() {
    if (_entCode > 0) {
        _textCloseTypeList->append("STWINFONT29");
        if (_panelName == 0) {
            _textCloseNameList->append("font000");
        } else {
            _textCloseNameList->append(_panelName);
        }
        runMessageScript("txt_shop.lua", _entCode);
    }
    _infoName = "i_stmessky";
    _selectMax = 1;
    _offsetPos[0] = 0;
    _offsetPos[1] = 0;
    _offsetPos[2] = 0;
    _startPoint = 0;
    _isNoCancel = 0;
}

void beNDMWShopSelect01::setup() {
    switch (_entCode) {
    case SHOP_MSG_XDATA_RAISE_STAT:
    case SHOP_MSG_XDATA_GO_ON:
    case SHOP_MSG_CHIP_RAISE:
    case SHOP_MSG_LAB_USE_TECH:
    case SHOP_MSG_LAB_USE_TECH_OR_RETURN:
    case SHOP_MSG_LAB_EQUIP_IN_PANEL:
    case SHOP_MSG_BANK_ITEM_OR_BIT:
    case SHOP_MSG_DISK_BUY:
    case SHOP_MSG_WEAPON_BUY:
    case SHOP_MSG_ARMOR_BUY:
    case SHOP_MSG_CHIP_BUY:
    case SHOP_MSG_SELL:
    case SHOP_MSG_APPRAISAL_CONFIRM:
    case SHOP_MSG_JUNK_DONATE:
        CLOSE_TEXT_LATER(this, "STWINFONT29", "font000");
        CLOSE_TEXT_LATER(this, "STWINFONT29", "font001");
        runMessageScript("txt_shop.lua", _entCode);
        _selectMax = 2;
        break;
    case SHOP_MSG_XDATA_MENU:
    case SHOP_MSG_BANK_MENU:
    case SHOP_MSG_DISK_MENU:
    case SHOP_MSG_WEAPON_MENU:
    case SHOP_MSG_ARMOR_MENU:
    case SHOP_MSG_CHIP_MENU:
    case SHOP_MSG_JUNK_MENU:
        CLOSE_TEXT_LATER(this, "STWINFONT29", "font000");
        CLOSE_TEXT_LATER(this, "STWINFONT29", "font001");
        CLOSE_TEXT_LATER(this, "STWINFONT29", "font002");
        runMessageScript("txt_shop.lua", _entCode);
        _selectMax = 3;
        break;
    }
    _infoName = "i_stmesscr";
    _offsetPos[0] = 0;
    _offsetPos[1] = 0;
    _offsetPos[2] = 0;
    _isNoCancel = 0;
}

void beNDMWShopSelect02::setup() {
    switch (_entCode) {
    case -1: {
        PlayerFontTable fonts = g_shopPlayerNameFonts;
        for (int i = 0; i < _playerNoList->getCount(); i++) {
            int playerNo = _playerNoList->get(i);
            beDataObjList *player = getPlayer(this, playerNo);
            player->searchBool("ISUSE");
            igObjectList *names = player->searchObjectList("PLAYERNAME")->_data;
            if (names->getCount() > 0) {
                igSmartPointer<igObject> name(names->get(0));
                queueObjectText("TALKFONT01", fonts.fonts[i], name, "LEFT");
            }
            beDataBase *digimon = openDatabase(this, "shinka");
            queueText("TALKFONT04", fonts.fonts[i],
                digimon->getRecordString(player->searchInt("DIGIMONNO")->_data, "NAME"), "LEFT");
        }
        _selectMax = _playerNoList->getCount();
        break;
    }
    case SHOP_MSG_LAB_EQUIP:
    case SHOP_MSG_LAB_CHANGE:
    case SHOP_MSG_CARD_SELECT_DIGIMON:
    case SHOP_MSG_CARD_MENU:
    case SHOP_MSG_CARD_OPEN_ANOTHER:
        CLOSE_TEXT_LATER(this, "TALKFONT01", "font01");
        CLOSE_TEXT_LATER(this, "TALKFONT01", "font02");
        runMessageScript("txt_shop.lua", _entCode);
        _selectMax = 2;
        break;
    case 2: case 3: case 4:
        _selectMax = 4;
        CLOSE_TEXT_LATER(this, "TALKFONT01", "font01");
        CLOSE_TEXT_LATER(this, "TALKFONT01", "font02");
        CLOSE_TEXT_LATER(this, "TALKFONT01", "font03");
        CLOSE_TEXT_LATER(this, "TALKFONT01", "font04");
        runMessageScript("txt_shop.lua", SHOP_MSG_LAB_MENU_FOR_TEAM);
        break;
    case 1:
        _selectMax = 3;
        CLOSE_TEXT_LATER(this, "TALKFONT01", "font01");
        CLOSE_TEXT_LATER(this, "TALKFONT01", "font02");
        CLOSE_TEXT_LATER(this, "TALKFONT01", "font03");
        runMessageScript("txt_shop.lua", SHOP_MSG_LAB_MENU_FOR_ONE);
        break;
    }
    _infoName = "i_messcr";
    _offsetPos[0] = 0;
    _offsetPos[1] = 0;
    _offsetPos[2] = 0;
    _startPoint = 0;
    if (_entCode == SHOP_MSG_CARD_SELECT_DIGIMON) {
        _isNoCancel = 1;
        return;
    }
    _isNoCancel = 0;
}

void beNDMWShopSelect03::setup() {
    if (_entCode > 0) {
        CLOSE_TEXT_LATER(this, "TALKFONT01", "font00");
        runMessageScript("txt_shop.lua", _entCode);
    }
    _infoName = "i_messky";
    _selectMax = 1;
    _offsetPos[0] = 0;
    _offsetPos[1] = 0;
    _offsetPos[2] = 0;
    _startPoint = 0;
    _isNoCancel = 0;
}

void beNDMWShopSelect11::setup() {
    presentModelAtOrigin("j_shwin", 0, "SQ_XDATASTATUSOPEN", "SQ_CLOSE");
    CLOSE_TEXT_LATER(this, "STWINFONT29", "font100");
    runMessageScript("txt_shop.lua", SHOP_MSG_XDATA_SELECT_STAT);
    CLOSE_TEXT_LATER(this, "STWINFONT13", "font000");
    CLOSE_TEXT_LATER(this, "STWINFONT35", "font001");
    runMessageScript("txt_shop.lua", SHOP_MSG_XDATA_TITLES);
    CLOSE_TEXT_LATER(this, "STWINFONT14", "font000");
    CLOSE_TEXT_LATER(this, "STWINFONT14", "font001");
    CLOSE_TEXT_LATER(this, "STWINFONT14", "font002");
    CLOSE_TEXT_LATER(this, "STWINFONT14", "font003");
    CLOSE_TEXT_LATER(this, "STWINFONT14", "font004");
    CLOSE_TEXT_LATER(this, "STWINFONT14", "font005");
    CLOSE_TEXT_LATER(this, "STWINFONT14", "font006");
    runMessageScript("txt_shop.lua", SHOP_MSG_XDATA_STAT_NAMES);
    queueText("STWINFONT19", "font000", " ", "RIGHT");
    queueText("STWINFONT19", "font001", " ", "RIGHT");
    queueText("STWINFONT19", "font002", " ", "RIGHT");
    queueText("STWINFONT19", "font003", " ", "RIGHT");
    queueText("STWINFONT19", "font004", " ", "RIGHT");
    queueText("STWINFONT19", "font005", " ", "RIGHT");
    queueText("STWINFONT19", "font006", " ", "RIGHT");
    queueText("STWINFONT29", "font000", " ", "LEFT");
    _messenger->selectGroup("GAMERAM");
    _messenger->appendInt(_playerNo);
    _messenger->appendBool(0);
    _messenger->dispatchSelected("RECALCPLAYER");
    refreshStatCosts();
    runMessageScript("txt_shop.lua", SHOP_MSG_XDATA_ABOUT_STAT + _entCode);
    _infoName = "i_stcursor01";
    _selectMax = 7;
    _offsetPos[0] = -121.0f;
    _offsetPos[1] = 128.0f;
    _offsetPos[2] = 0.0f;
    _startPoint = _entCode;
    _isNoCancel = 0;
}

/* Shows the raise cost of each of the player's seven stats, or ---- once the stat reached its cap. */
void beNDMWShopSelect11::refreshStatCosts() {
    char text[16];
    StatNameTable properties;
    int i;
    int value;
    const char **property;

    beDataObjList *player = getPlayer(this);
    properties = g_shopStatPropertyNames;
    StatCapTable caps = g_shopStatCaps;
    StatNameTable fonts = g_shopStatValueFonts;
    property = properties.names;
    int *cap = caps.caps;
    const char **font = fonts.names;
    for (i = 0; i < 7; i++, property++, cap++, font++) {
        value = player->searchInt(*property)->_data;
        {
            int rest = (value - 45) % 5;
            int cost = (value - 45 - rest) / 5 + (rest ? 1 : 0);
            cost = cost > 400 ? 400 : (cost < 0 ? 1 : cost);
            if (value >= *cap)
                sprintf(text, "----", cost);
            else
                sprintf(text, "%d", cost);
        }
        setCellText(this, "STWINFONT19", *font, text);
        _messenger->selectGroup("TEXTCTL");
        _messenger->appendString("STWINFONT14");
        _messenger->appendString(*font);
        if (value >= *cap) {
            float color[3];
            color[0] = 0.9f;
            color[1] = 0.4f;
            color[2] = 0.2f;
            _messenger->appendVec3(*(igVec3f *)color);
            _messenger->dispatchSelected("COLOR");
        } else {
            _messenger->dispatchSelected("DEFAULTCOLOR");
        }
    }
}

void beNDMWShopSelect34::setup() {
    char slot[16];
    for (int i = 0; i < 7; i++) {
        switch (_entCode) {
        case 3:
            sprintf(slot, "font%03d", i);
            alignCell(this, "STWINFONT28", slot, "CENTER");
            break;
        default:
            sprintf(slot, "font%03d", i);
            alignCell(this, "STWINFONT25", slot, "CENTER");
            sprintf(slot, "font01%d", i);
            alignCell(this, "STWINFONT25", slot, "CENTER");
            sprintf(slot, "font02%d", i);
            alignCell(this, "STWINFONT25", slot, "CENTER");
            break;
        }
    }
    _infoName = "i_stcursor03";
    _selectMax = 7;
    _startPoint = 6;
    _isNoCancel = 0;
    switch (_entCode) {
    case 2:
    case 0:
        _offsetPos[0] = -20.0f;
        _offsetPos[1] = 138.0f;
        _offsetPos[2] = 0;
        break;
    case 1:
        _offsetPos[0] = -20.0f;
        _offsetPos[1] = -1.0f;
        _offsetPos[2] = 0;
        break;
    case 3:
        _offsetPos[0] = 147.0f;
        _offsetPos[1] = -2.0f;
        _offsetPos[2] = 0;
        break;
    }
}

/* Hides the seven STWINFONT25 digit slots, then shows `value` right-aligned in them. */
void beNDMWShopSelect34::showValueDigits(int mode, int value) {
    char slot[16];
    const char *slotFormat;

    switch (mode) {
    default:
        slotFormat = "font01%d";
        break;
    case 1:
        slotFormat = "font%03d";
        break;
    }
    for (int i = 0; i < 7; i++) {
        sprintf(slot, slotFormat, i);
        switchCell(this, "STWINFONT25", slot, "DISPOFF");
    }
    char digits[12];
    sprintf(digits, "%d", value);
    int length = strlen(digits);
    int pos = length - 1;
    char digit[2];
    digit[1] = 0;
    for (; pos > -1; pos--) {
            sprintf(slot, slotFormat, pos);
            digit[0] = digits[length - 1 - pos];
            setCellText(this, "STWINFONT25", slot, digit);
            switchCell(this, "STWINFONT25", slot, "DISPON");
    }
}

/* Hides the seven digit slots named by `slotFormat`, then shows `value` zero-padded to
 * `digits` places (1..7; 0 or more leaves them hidden). */
void beNDMWShopSelect34::showPaddedDigits(int value, unsigned int digits, const char *slotFormat) {
    char slot[16];
    char text[12];
    char *type;

    if (_entCode == 3) {
        type = "STWINFONT28";
    } else {
        type = "STWINFONT25";
    }
    for (int i = 0; i < 7; i++) {
        sprintf(slot, slotFormat, i);
        switchCell(this, type, slot, "DISPOFF");
    }
    switch (digits) {
    case 0: return;
    case 1: sprintf(text, "%d", value); break;
    case 2: sprintf(text, "%02d", value); break;
    case 3: sprintf(text, "%03d", value); break;
    case 4: sprintf(text, "%04d", value); break;
    case 5: sprintf(text, "%05d", value); break;
    case 6: sprintf(text, "%06d", value); break;
    case 7: sprintf(text, "%07d", value); break;
    default: return;
    }
    int length = strlen(text);
    int i = length - 1;
    char digit[2];
    digit[1] = 0;
    for (; i > -1; i--) {
            sprintf(slot, slotFormat, i);
            digit[0] = text[length - 1 - i];
            setCellText(this, type, slot, digit);
            switchCell(this, type, slot, "DISPON");
    }
}

void beNDMWShopSelect52::setup() {
    _infoName = "i_stcursor05";
    _selectMax = _entCode;
    _startPoint = _entCode - 1;
    _isNoCancel = 0;
}

void beNDMWShopSelectA0::setup() {
    presentModelAtOrigin("j_shcardwin", 0, "SQ_OPEN", "SQ_CLOSE");
    CLOSE_TEXT_LATER(this, "STWINFONT34", "font000");
    CLOSE_TEXT_LATER(this, "STWINFONT34", "font001");
    runMessageScript("txt_shop.lua", SHOP_MSG_CARD_ALBUM_KEYS);
    queueText("STWINFONT33", "font000", " ", "CENTER");
    queueText("STWINFONT33", "font001", " ", "CENTER");
    _infoName = "j_shcardcursor";
    _selectMax = 9;
    _offsetPos[0] = 0;
    _offsetPos[1] = 0;
    _offsetPos[2] = 0;
    _startPoint = 0;
    _isNoCancel = 0;
}

void beNDMWShopSelectB0::setup() {
    CLOSE_TEXT_LATER(this, "STWINFONT29", "font100");
    CLOSE_TEXT_LATER(this, "STWINFONT29", "font000");
    CLOSE_TEXT_LATER(this, "STWINFONT29", "font001");
    runMessageScript("txt_shop.lua", SHOP_MSG_WHICH_FOLDER);
    if (getDecideList() != 0) {
        DecideFontPair rowFonts = g_shopDecideFlagFonts;
        for (int i = 0; i < getDecideList()->getCount(); i++) {
            const char *color = getDecideList()->get(i) ? "DEFAULTCOLOR" : "CANCELCOLOR";
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("STWINFONT29");
            _messenger->appendString(rowFonts.fonts[i]);
            _messenger->dispatchSelected(color);
        }
    }
    _infoName = "i_stmesscr";
    _selectMax = 2;
    _offsetPos[0] = 0;
    _offsetPos[1] = 0;
    _offsetPos[2] = 0;
    _startPoint = 0;
    _isNoCancel = 0;
}
}
}
