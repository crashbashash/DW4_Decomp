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
#include "dw4/game/ndmw/shopMessages.h"
#include "dw4/game/ndmw/shopRules.h"
#include "dw4/game/ndmw/textFields.h"
#include "dw4/game/gameLimits.h"
#include <stdio.h>
#include <string.h>

namespace Gap {
namespace Bec {

/* The seven XDATA stats: property key, cost-display cap and value font, in display order. */
typedef struct StatNameTable { const char *names[XDATA_STAT_COUNT]; } StatNameTable;
typedef struct StatCapTable { int caps[XDATA_STAT_COUNT]; } StatCapTable;
static StatNameTable g_shopStatPropertyNames = {{
    "TSUYOSA", "MAMORI", "KASHIKOSA", "SEISHIN", "SUBAYASA", "MHP", "MMP",
}};
static StatCapTable g_shopStatCaps = {{
    XDATA_STAT_CAP, XDATA_STAT_CAP, XDATA_STAT_CAP, XDATA_STAT_CAP, XDATA_STAT_CAP, XDATA_HP_MP_CAP, XDATA_HP_MP_CAP,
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

/* The setup functions of the shop's choices, one for each window that asks something. Each names the text cells to clear when
 * the window closes, lets a script write the texts, and sets the cursor: _infoName is its model, _selectMax the number of
 * rows, _startPoint the row it begins on, _offsetPos its place, and _isNoCancel keeps Circle from leaving. */

/* One line in the message box that waits for a button: _entCode is the number of its text, 0 when the owner writes it. The
 * text stands in the cell font000, or in the one the owner names (_panelName). */
void beNDMWShopSelect00::setup() {
    if (_entCode > 0) {
        _textCloseTypeList->append(FIELD_MESSAGE);
        if (_panelName == 0) {
            _textCloseNameList->append("font000");
        } else {
            _textCloseNameList->append(_panelName);
        }
        runMessageScript("txt_shop.lua", _entCode);
    }
    _infoName = "i_stmessky";
    _selectMax = 1;
    _offsetPos.set(0.0f, 0.0f, 0.0f);
    _startPoint = 0;
    _isNoCancel = 0;
}

/* The counters' questions and menus in the message box: two or three rows, by message. */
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
        CLOSE_TEXT_LATER(this, FIELD_MESSAGE, "font000");
        CLOSE_TEXT_LATER(this, FIELD_MESSAGE, "font001");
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
        CLOSE_TEXT_LATER(this, FIELD_MESSAGE, "font000");
        CLOSE_TEXT_LATER(this, FIELD_MESSAGE, "font001");
        CLOSE_TEXT_LATER(this, FIELD_MESSAGE, "font002");
        runMessageScript("txt_shop.lua", _entCode);
        _selectMax = 3;
        break;
    }
    _infoName = "i_stmesscr";
    _offsetPos.set(0.0f, 0.0f, 0.0f);
    _isNoCancel = 0;
}

/* The same in the talk window: which player (name and form of each), the lab's menu, which has one row more when there is a
 * team to choose from, and the yes or no questions of the lab and the card album. */
void beNDMWShopSelect02::setup() {
    switch (_entCode) {
    case SELECT_NONE: { /* a player */
        PlayerFontTable fonts = g_shopPlayerNameFonts;
        for (int i = 0; i < _playerNoList->getCount(); i++) {
            int playerNo = _playerNoList->get(i);
            beDataObjList *player = getPlayer(this, playerNo);
            player->searchBool("ISUSE");
            igObjectList *names = player->searchObjectList("PLAYERNAME")->_data;
            if (names->getCount() > 0) {
                igSmartPointer<igObject> name(names->get(0));
                queueObjectText(FIELD_TALK, fonts.fonts[i], name, "LEFT");
            }
            beDataBase *digimon = openDatabase(this, "shinka");
            queueText(FIELD_TALK_FORMS, fonts.fonts[i],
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
        CLOSE_TEXT_LATER(this, FIELD_TALK, "font01");
        CLOSE_TEXT_LATER(this, FIELD_TALK, "font02");
        runMessageScript("txt_shop.lua", _entCode);
        _selectMax = 2;
        break;
    /* the lab's menu, by the number of players */
    case 2: case 3: case 4:
        _selectMax = 4;
        CLOSE_TEXT_LATER(this, FIELD_TALK, "font01");
        CLOSE_TEXT_LATER(this, FIELD_TALK, "font02");
        CLOSE_TEXT_LATER(this, FIELD_TALK, "font03");
        CLOSE_TEXT_LATER(this, FIELD_TALK, "font04");
        runMessageScript("txt_shop.lua", SHOP_MSG_LAB_MENU_FOR_TEAM);
        break;
    case 1:
        _selectMax = 3;
        CLOSE_TEXT_LATER(this, FIELD_TALK, "font01");
        CLOSE_TEXT_LATER(this, FIELD_TALK, "font02");
        CLOSE_TEXT_LATER(this, FIELD_TALK, "font03");
        runMessageScript("txt_shop.lua", SHOP_MSG_LAB_MENU_FOR_ONE);
        break;
    }
    _infoName = "i_messcr";
    _offsetPos.set(0.0f, 0.0f, 0.0f);
    _startPoint = 0;
    if (_entCode == SHOP_MSG_CARD_SELECT_DIGIMON) {
        _isNoCancel = 1;
        return;
    }
    _isNoCancel = 0;
}

/* A message without a choice in the talk window: writes the text _entCode of the shop's script, if any, and waits with the mark i_messky for a
 * button. For the list that is a menu with a single entry. */
void beNDMWShopSelect03::setup() {
    if (_entCode > 0) {
        CLOSE_TEXT_LATER(this, FIELD_TALK, "font00");
        runMessageScript("txt_shop.lua", _entCode);
    }
    _infoName = "i_messky";
    _selectMax = 1;
    _offsetPos.set(0.0f, 0.0f, 0.0f);
    _startPoint = 0;
    _isNoCancel = 0;
}

/* The list of the seven stats XDATA can raise, with the price of each; the cursor starts on the stat last raised. */
void beNDMWShopSelect11::setup() {
    presentModelAtOrigin("j_shwin", 0, "SQ_XDATASTATUSOPEN", "SQ_CLOSE");
    CLOSE_TEXT_LATER(this, FIELD_MESSAGE, "font100");
    runMessageScript("txt_shop.lua", SHOP_MSG_XDATA_SELECT_STAT);
    CLOSE_TEXT_LATER(this, FIELD_LIST_TITLE, "font000");
    CLOSE_TEXT_LATER(this, FIELD_XDATA_HEADING, "font001");
    runMessageScript("txt_shop.lua", SHOP_MSG_XDATA_TITLES);
    CLOSE_TEXT_LATER(this, FIELD_LIST_NAMES, "font000");
    CLOSE_TEXT_LATER(this, FIELD_LIST_NAMES, "font001");
    CLOSE_TEXT_LATER(this, FIELD_LIST_NAMES, "font002");
    CLOSE_TEXT_LATER(this, FIELD_LIST_NAMES, "font003");
    CLOSE_TEXT_LATER(this, FIELD_LIST_NAMES, "font004");
    CLOSE_TEXT_LATER(this, FIELD_LIST_NAMES, "font005");
    CLOSE_TEXT_LATER(this, FIELD_LIST_NAMES, "font006");
    runMessageScript("txt_shop.lua", SHOP_MSG_XDATA_STAT_NAMES);
    queueText(FIELD_STAT_PRICES, "font000", " ", "RIGHT");
    queueText(FIELD_STAT_PRICES, "font001", " ", "RIGHT");
    queueText(FIELD_STAT_PRICES, "font002", " ", "RIGHT");
    queueText(FIELD_STAT_PRICES, "font003", " ", "RIGHT");
    queueText(FIELD_STAT_PRICES, "font004", " ", "RIGHT");
    queueText(FIELD_STAT_PRICES, "font005", " ", "RIGHT");
    queueText(FIELD_STAT_PRICES, "font006", " ", "RIGHT");
    queueText(FIELD_MESSAGE, "font000", " ", "LEFT");
    _messenger->selectGroup("GAMERAM");
    _messenger->appendInt(_playerNo);
    _messenger->appendBool(0);
    _messenger->dispatchSelected("RECALCPLAYER");
    refreshStatCosts();
    runMessageScript("txt_shop.lua", SHOP_MSG_XDATA_ABOUT_STAT + _entCode);
    _infoName = "i_stcursor01";
    _selectMax = XDATA_STAT_COUNT;
    _offsetPos.set(AT_LIST);
    _startPoint = _entCode;
    _isNoCancel = 0;
}

/* Shows the raise cost of each of the player's seven stats, or ---- once the stat reached its cap, and its name in orange
 * then. */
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
    for (i = 0; i < XDATA_STAT_COUNT; i++, property++, cap++, font++) {
        value = player->searchInt(*property)->_data;
        int cost;
        ComputeXdataCost(cost, value);
        if (value >= *cap)
            sprintf(text, "----", cost);
        else
            sprintf(text, "%d", cost);
        setCellText(this, FIELD_STAT_PRICES, *font, text);
        _messenger->selectGroup("TEXTCTL");
        _messenger->appendString(FIELD_LIST_NAMES);
        _messenger->appendString(*font);
        if (value >= *cap) {
            _messenger->appendVec3(igVec3f(0.9f, 0.4f, 0.2f));
            _messenger->dispatchSelected("COLOR");
        } else {
            _messenger->dispatchSelected("DEFAULTCOLOR");
        }
    }
}

/* The first digit of the amount to enter: the upper of the bank's (also the junk shop's), its lower, and in the window for
 * giving bits to a player, whose cells the fourth mode uses. */
#define AT_UPPER_AMOUNT -20.0f, 138.0f, 0.0f
#define AT_LOWER_AMOUNT -20.0f, -1.0f, 0.0f
#define AT_GIVEN_AMOUNT 147.0f, -2.0f, 0.0f

/* The seven digits of an amount of bits, the cursor on the last. The bank shows up to three amounts. */
void beNDMWShopSelect34::setup() {
    char slot[16];
    for (int i = 0; i < BIT_DIGITS; i++) {
        switch (_entCode) {
        case EDITBIT_UNUSED:
            sprintf(slot, "font%03d", i);
            alignCell(this, FIELD_BITS_TO_GIVE, slot, "CENTER");
            break;
        default:
            sprintf(slot, "font%03d", i);
            alignCell(this, FIELD_AMOUNT_DIGITS, slot, "CENTER");
            sprintf(slot, "font01%d", i);
            alignCell(this, FIELD_AMOUNT_DIGITS, slot, "CENTER");
            sprintf(slot, "font02%d", i);
            alignCell(this, FIELD_AMOUNT_DIGITS, slot, "CENTER");
            break;
        }
    }
    _infoName = "i_stcursor03";
    _selectMax = BIT_DIGITS;
    _startPoint = BIT_DIGITS - 1;
    _isNoCancel = 0;
    switch (_entCode) {
    case EDITBIT_JUNK:
    case EDITBIT_DEPOSIT:
        _offsetPos.set(AT_UPPER_AMOUNT);
        break;
    case EDITBIT_WITHDRAW:
        _offsetPos.set(AT_LOWER_AMOUNT);
        break;
    case EDITBIT_UNUSED:
        _offsetPos.set(AT_GIVEN_AMOUNT);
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
    case EDITBIT_WITHDRAW:
        slotFormat = "font%03d";
        break;
    }
    for (int i = 0; i < BIT_DIGITS; i++) {
        sprintf(slot, slotFormat, i);
        switchCell(this, FIELD_AMOUNT_DIGITS, slot, "DISPOFF");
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
            setCellText(this, FIELD_AMOUNT_DIGITS, slot, digit);
            switchCell(this, FIELD_AMOUNT_DIGITS, slot, "DISPON");
    }
}

/* Hides the seven digit slots named by `slotFormat`, then shows `value` zero-padded to
 * `digits` places, 1 to 7; any other number leaves them hidden. */
void beNDMWShopSelect34::showPaddedDigits(int value, unsigned int digits, const char *slotFormat) {
    char slot[16];
    char text[12];
    char *type;

    if (_entCode == EDITBIT_UNUSED) {
        type = FIELD_BITS_TO_GIVE;
    } else {
        type = FIELD_AMOUNT_DIGITS;
    }
    for (int i = 0; i < BIT_DIGITS; i++) {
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

/* The cursor for an amount, at most _entCode. Its first row is the highest amount and its last one, where it starts, a single piece: the window that
 * opened it takes the row off the highest amount. */
void beNDMWShopSelect52::setup() {
    _infoName = "i_stcursor05";
    _selectMax = _entCode;
    _startPoint = _entCode - 1;
    _isNoCancel = 0;
}

void beNDMWShopSelectA0::setup() {
    presentModelAtOrigin("j_shcardwin", 0, "SQ_OPEN", "SQ_CLOSE");
    CLOSE_TEXT_LATER(this, FIELD_ALBUM_KEYS, "font000");
    CLOSE_TEXT_LATER(this, FIELD_ALBUM_KEYS, "font001");
    runMessageScript("txt_shop.lua", SHOP_MSG_CARD_ALBUM_KEYS);
    queueText(FIELD_ALBUM_PAGE, "font000", " ", "CENTER");
    queueText(FIELD_ALBUM_PAGE, "font001", " ", "CENTER");
    _infoName = "j_shcardcursor";
    _selectMax = 9;
    _offsetPos.set(0.0f, 0.0f, 0.0f);
    _startPoint = 0;
    _isNoCancel = 0;
}

/* Which folder to sell from, devices or disks; one with nothing in it is dim. */
void beNDMWShopSelectB0::setup() {
    CLOSE_TEXT_LATER(this, FIELD_MESSAGE, "font100");
    CLOSE_TEXT_LATER(this, FIELD_MESSAGE, "font000");
    CLOSE_TEXT_LATER(this, FIELD_MESSAGE, "font001");
    runMessageScript("txt_shop.lua", SHOP_MSG_WHICH_FOLDER);
    if (getDecideList() != 0) {
        DecideFontPair rowFonts = g_shopDecideFlagFonts;
        for (int i = 0; i < getDecideList()->getCount(); i++) {
            const char *color = getDecideList()->get(i) ? "DEFAULTCOLOR" : "CANCELCOLOR";
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString(FIELD_MESSAGE);
            _messenger->appendString(rowFonts.fonts[i]);
            _messenger->dispatchSelected(color);
        }
    }
    _infoName = "i_stmesscr";
    _selectMax = 2;
    _offsetPos.set(0.0f, 0.0f, 0.0f);
    _startPoint = 0;
    _isNoCancel = 0;
}
}
}
