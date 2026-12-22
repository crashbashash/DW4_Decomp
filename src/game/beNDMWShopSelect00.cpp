#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/game/beDataBase.h"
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
    case 0x48B: case 0x48E: case 0x493: case 0x4E7: case 0x4EA: case 0x4F8: case 0x54B:
    case 0x614: case 0x678: case 0x6DC: case 0x740: case 0x61A: case 0x5AD: case 0x7AA:
        _textCloseTypeList->append("STWINFONT29");
        _textCloseNameList->append("font000");
        _textCloseTypeList->append("STWINFONT29");
        _textCloseNameList->append("font001");
        runMessageScript("txt_shop.lua", _entCode);
        _selectMax = 2;
        break;
    case 0x47E: case 0x546: case 0x60E: case 0x672: case 0x6D6: case 0x73A: case 0x79E:
        _textCloseTypeList->append("STWINFONT29");
        _textCloseNameList->append("font000");
        _textCloseTypeList->append("STWINFONT29");
        _textCloseNameList->append("font001");
        _textCloseTypeList->append("STWINFONT29");
        _textCloseNameList->append("font002");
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
        for (int i = 0; i < _playerNoList->_count; i++) {
            int playerNo = _playerNoList->get(i);
            _messenger->selectGroup("GAMERAM");
            _messenger->appendInt(playerNo);
            _messenger->dispatchSelected("GETPLAYER");
            beDataObjList *player = (beDataObjList *)_messenger->getObject(0);
            player->searchBool("ISUSE");
            igObjectList *names = player->searchObjectList("PLAYERNAME")->_data;
            if (names->_count > 0) {
                igSmartPointer<igObject> name(names->get(0), kRetainReference);
                queueObjectText("TALKFONT01", fonts.fonts[i], name, "LEFT");
            }
            _messenger->sendNamed("DATABASE", "shinka", 0, "GETDATABASE");
            beDataBase *digimon = (beDataBase *)_messenger->getObject(0);
            queueText("TALKFONT04", fonts.fonts[i],
                digimon->getRecordString(player->searchInt("DIGIMONNO")->_data, "NAME"), "LEFT");
        }
        _selectMax = _playerNoList->getCount();
        break;
    }
    case 1262: case 1268: case 2003: case 2005: case 2008:
        _textCloseTypeList->append("TALKFONT01");
        _textCloseNameList->append("font01");
        _textCloseTypeList->append("TALKFONT01");
        _textCloseNameList->append("font02");
        runMessageScript("txt_shop.lua", _entCode);
        _selectMax = 2;
        break;
    case 2: case 3: case 4:
        _selectMax = 4;
        _textCloseTypeList->append("TALKFONT01");
        _textCloseNameList->append("font01");
        _textCloseTypeList->append("TALKFONT01");
        _textCloseNameList->append("font02");
        _textCloseTypeList->append("TALKFONT01");
        _textCloseNameList->append("font03");
        _textCloseTypeList->append("TALKFONT01");
        _textCloseNameList->append("font04");
        runMessageScript("txt_shop.lua", 2030);
        break;
    case 1:
        _selectMax = 3;
        _textCloseTypeList->append("TALKFONT01");
        _textCloseNameList->append("font01");
        _textCloseTypeList->append("TALKFONT01");
        _textCloseNameList->append("font02");
        _textCloseTypeList->append("TALKFONT01");
        _textCloseNameList->append("font03");
        runMessageScript("txt_shop.lua", 2034);
        break;
    }
    _infoName = "i_messcr";
    _offsetPos[0] = 0;
    _offsetPos[1] = 0;
    _offsetPos[2] = 0;
    _startPoint = 0;
    if (_entCode == 2003) {
        _isNoCancel = 1;
        return;
    }
    _isNoCancel = 0;
}

void beNDMWShopSelect03::setup() {
    if (_entCode > 0) {
        _textCloseTypeList->append("TALKFONT01");
        _textCloseNameList->append("font00");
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
    _textCloseTypeList->append("STWINFONT29");
    _textCloseNameList->append("font100");
    runMessageScript("txt_shop.lua", 0x481);
    _textCloseTypeList->append("STWINFONT13");
    _textCloseNameList->append("font000");
    _textCloseTypeList->append("STWINFONT35");
    _textCloseNameList->append("font001");
    runMessageScript("txt_shop.lua", 0x44D);
    _textCloseTypeList->append("STWINFONT14");
    _textCloseNameList->append("font000");
    _textCloseTypeList->append("STWINFONT14");
    _textCloseNameList->append("font001");
    _textCloseTypeList->append("STWINFONT14");
    _textCloseNameList->append("font002");
    _textCloseTypeList->append("STWINFONT14");
    _textCloseNameList->append("font003");
    _textCloseTypeList->append("STWINFONT14");
    _textCloseNameList->append("font004");
    _textCloseTypeList->append("STWINFONT14");
    _textCloseNameList->append("font005");
    _textCloseTypeList->append("STWINFONT14");
    _textCloseNameList->append("font006");
    runMessageScript("txt_shop.lua", 0x44F);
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
    runMessageScript("txt_shop.lua", _entCode + 0x482);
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
    float color[3];
    char text[16];
    StatNameTable properties;
    StatCapTable caps;
    StatNameTable fonts;
    int player;
    int i;
    int value;
    const char **property;
    int *cap;
    const char **font;

    _messenger->selectGroup("GAMERAM");
    _messenger->appendInt(_playerNo);
    _messenger->dispatchSelected("GETPLAYER");
    player = (int)_messenger->getObject(0);
    properties = g_shopStatPropertyNames;
    caps = g_shopStatCaps;
    fonts = g_shopStatValueFonts;
    property = properties.names;
    cap = caps.caps;
    font = fonts.names;
    i = 0;
    do {
        value = ((beDataObjList *)player)->searchInt(*property)->_data;
        {
            int rest = (value - 45) % 5;
            int cost = (value - 45 - rest) / 5 + (rest ? 1 : 0);
            cost = cost > 400 ? 400 : (cost < 0 ? 1 : cost);
            if (value >= *cap)
                sprintf(text, "----", cost);
            else
                sprintf(text, "%d", cost);
        }
        _messenger->selectGroup("TEXTCTL");
        _messenger->appendString("STWINFONT19");
        _messenger->appendString(*font);
        _messenger->appendString(text);
        _messenger->dispatchSelected("TEXTSET");
        _messenger->selectGroup("TEXTCTL");
        _messenger->appendString("STWINFONT14");
        _messenger->appendString(*font);
        if (value >= *cap) {
            color[0] = 0.9f;
            color[1] = 0.4f;
            color[2] = 0.2f;
            _messenger->appendVec3(*(igVec3f *)color);
            _messenger->dispatchSelected("COLOR");
        } else {
            _messenger->dispatchSelected("DEFAULTCOLOR");
        }
        i++; property++; cap++; font++;
    } while (i < 7);
}

void beNDMWShopSelect34::setup() {
    char slot[16];
    int i;
    i = 0;
    do {
        switch (_entCode) {
        case 3:
            sprintf(slot, "font%03d", i);
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("STWINFONT28");
            _messenger->appendString(slot);
            _messenger->appendString("CENTER");
            _messenger->dispatchSelected("ALIGN");
            break;
        default:
            sprintf(slot, "font%03d", i);
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("STWINFONT25");
            _messenger->appendString(slot);
            _messenger->appendString("CENTER");
            _messenger->dispatchSelected("ALIGN");
            sprintf(slot, "font01%d", i);
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("STWINFONT25");
            _messenger->appendString(slot);
            _messenger->appendString("CENTER");
            _messenger->dispatchSelected("ALIGN");
            sprintf(slot, "font02%d", i);
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("STWINFONT25");
            _messenger->appendString(slot);
            _messenger->appendString("CENTER");
            _messenger->dispatchSelected("ALIGN");
            break;
        }
        i++;
    } while (i < 7);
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
    char digits[12];
    char digit[2];
    const char *slotFormat;
    int length;
    int i;
    int pos;

    switch (mode) {
    default:
        slotFormat = "font01%d";
        break;
    case 1:
        slotFormat = "font%03d";
        break;
    }
    i = 0;
    do {
        sprintf(slot, slotFormat, i);
        _messenger->selectGroup("TEXTCTL");
        _messenger->appendString("STWINFONT25");
        _messenger->appendString(slot);
        _messenger->appendString("DISPOFF");
        _messenger->dispatchSelected("SWITCH");
        i += 1;
    } while (i < 7);
    sprintf(digits, "%d", value);
    length = strlen(digits);
    pos = length - 1;
    digit[1] = 0;
    if (pos > -1) {
        do {
            sprintf(slot, slotFormat, pos);
            digit[0] = digits[(length - 1) - pos];
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("STWINFONT25");
            _messenger->appendString(slot);
            _messenger->appendString(digit);
            _messenger->dispatchSelected("TEXTSET");
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("STWINFONT25");
            _messenger->appendString(slot);
            _messenger->appendString("DISPON");
            _messenger->dispatchSelected("SWITCH");
            pos -= 1;
        } while (pos > -1);
    }
}

/* Hides the seven digit slots named by `slotFormat`, then shows `value` zero-padded to
 * `digits` places (1..7; 0 or more leaves them hidden). */
void beNDMWShopSelect34::showPaddedDigits(int value, unsigned int digits, const char *slotFormat) {
    char slot[16];
    char text[12];
    char digit[2];
    char *type;
    int i, length;

    if (_entCode == 3) {
        type = "STWINFONT28";
    } else {
        type = "STWINFONT25";
    }
    i = 0;
    do {
        sprintf(slot, slotFormat, i);
        _messenger->selectGroup("TEXTCTL");
        _messenger->appendString(type);
        _messenger->appendString(slot);
        _messenger->appendString("DISPOFF");
        _messenger->dispatchSelected("SWITCH");
        i++;
    } while (i < 7);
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
    length = strlen(text);
    i = length - 1;
    digit[1] = 0;
    if (i > -1) {
        do {
            sprintf(slot, slotFormat, i);
            digit[0] = text[(length - 1) - i];
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString(type);
            _messenger->appendString(slot);
            _messenger->appendString(digit);
            _messenger->dispatchSelected("TEXTSET");
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString(type);
            _messenger->appendString(slot);
            _messenger->appendString("DISPON");
            _messenger->dispatchSelected("SWITCH");
            i--;
        } while (i > -1);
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
    _textCloseTypeList->append("STWINFONT34");
    _textCloseNameList->append("font000");
    _textCloseTypeList->append("STWINFONT34");
    _textCloseNameList->append("font001");
    runMessageScript("txt_shop.lua", 0x7D1);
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
    _textCloseTypeList->append("STWINFONT29");
    _textCloseNameList->append("font100");
    _textCloseTypeList->append("STWINFONT29");
    _textCloseNameList->append("font000");
    _textCloseTypeList->append("STWINFONT29");
    _textCloseNameList->append("font001");
    runMessageScript("txt_shop.lua", 0x625);
    if (getDecideList() != 0) {
        DecideFontPair rowFonts = g_shopDecideFlagFonts;
        for (int i = 0; i < getDecideList()->_count; i++) {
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
