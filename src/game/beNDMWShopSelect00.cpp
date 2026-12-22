#include "dw4/support/reflected.h"
#include "dw4/game/ndmw/beNDMWShopCtrlEditBit.h"
#include "dw4/game/ndmw/beNDMWWindowSelect.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/StringPool.h"
#include "dw4/game/beDataBase.h"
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
#include <stdio.h>
#include <string.h>
#include "dw4/game/beDBManager.h"

extern "C" char STWINFONT13_3[];
extern "C" char STWINFONT14_3[];
extern "C" char STWINFONT19[];
extern "C" char STWINFONT25_2[];
extern "C" char STWINFONT28_2[];
extern "C" char STWINFONT29_4[];
extern "C" char STWINFONT33_2[];
extern "C" char STWINFONT34[];
extern "C" char STWINFONT35_2[];
extern "C" char TALKFONT01_2[];
extern "C" char font00[];
extern "C" char font000_4[];
extern "C" char font001_4[];
extern "C" char font002_3[];
extern "C" char font003_3[];
extern "C" char font004_2[];
extern "C" char font005_2[];
extern "C" char font006_2[];
extern "C" char font100_4[];
extern "C" char font_03d_3[];
extern "C" char font01_d_2[];
extern "C" char font02_d_2[];
extern "C" char txt_shop_lua_3[];
extern "C" char i_messky[];
extern "C" char i_stmessky[];
extern "C" char i_stmesscr_2[];
extern "C" char i_stcursor01_2[];
extern "C" char i_stcursor03_3[];
extern "C" char i_stcursor05[];
extern "C" char j_shwin_2[];
extern "C" char j_shcardwin_2[];
extern "C" char j_shcardcursor[];
extern "C" char SQ_XDATASTATUSOPEN[];
extern "C" char SQ_OPEN_7[];
extern "C" char SQ_CLOSE_8[];
extern "C" char GAMERAM_10[];
extern "C" char GETPLAYER_7[];
extern "C" char RECALCPLAYER_6[];
extern "C" char TEXTCTL_6[];
extern "C" char TEXTSET_4[];
extern "C" char COLOR_2[];
extern "C" char DEFAULTCOLOR_4[];
extern "C" char CANCELCOLOR_3[];
extern "C" char ALIGN_4[];
extern "C" char LEFT_5[];
extern "C" char CENTER_3[];
extern "C" char RIGHT_4[];
extern "C" char SWITCH_5[];
extern "C" char DISPON_4[];
extern "C" char DISPOFF_3[];
extern "C" char space_3[];
extern "C" char dashdashdashdash_3[];
extern "C" char percent_d_6[];
extern "C" char percent_02d[];
extern "C" char percent_03d[];
extern "C" char percent_04d[];
extern "C" char percent_05d[];
extern "C" char percent_06d[];
extern "C" char percent_07d[];
extern "C" char TALKFONT04[];
extern "C" char text_font01[];
extern "C" char text_font02[];
extern "C" char text_font03[];
extern "C" char text_font04[];
extern "C" char text_i_messcr[];
extern "C" char ISUSE_10[];
extern "C" char PLAYERNAME_5[];
extern "C" char DATABASE_13[];
extern "C" char text_shinka[];
extern "C" char GETDATABASE_12[];
extern "C" char DIGIMONNO_7[];
extern "C" char NAME_7[];

namespace Gap {
namespace Bec {

/* The seven XDATA stats: property key, cost-display cap and value font, in display order. */
typedef struct StatNameTable { const char *names[7]; } StatNameTable;
typedef struct StatCapTable { int caps[7]; } StatCapTable;
extern "C" const StatNameTable g_shopStatPropertyNames;
extern "C" const StatCapTable g_shopStatCaps;
extern "C" const StatNameTable g_shopStatValueFonts;
/* STWINFONT29 fonts naming the decision rows of ShopSelectB0. */
typedef struct DecideFontPair { const char *fonts[2]; } DecideFontPair;
extern "C" const DecideFontPair g_shopDecideFlagFonts;

/* Font slots of the four party rows of ShopSelect02. */
typedef struct PlayerFontTable { const char *fonts[4]; } __attribute__((aligned(16))) PlayerFontTable;
extern "C" const PlayerFontTable g_shopPlayerNameFonts;

void beNDMWShopSelect00::setup() {
    if (_entCode > 0) {
        _textCloseTypeList->append(STWINFONT29_4);
        if (_panelName == 0) {
            _textCloseNameList->append(font000_4);
        } else {
            _textCloseNameList->append(_panelName);
        }
        runMessageScript(txt_shop_lua_3, _entCode);
    }
    _infoName = i_stmessky;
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
        _textCloseTypeList->append(STWINFONT29_4);
        _textCloseNameList->append(font000_4);
        _textCloseTypeList->append(STWINFONT29_4);
        _textCloseNameList->append(font001_4);
        runMessageScript(txt_shop_lua_3, _entCode);
        _selectMax = 2;
        break;
    case 0x47E: case 0x546: case 0x60E: case 0x672: case 0x6D6: case 0x73A: case 0x79E:
        _textCloseTypeList->append(STWINFONT29_4);
        _textCloseNameList->append(font000_4);
        _textCloseTypeList->append(STWINFONT29_4);
        _textCloseNameList->append(font001_4);
        _textCloseTypeList->append(STWINFONT29_4);
        _textCloseNameList->append(font002_3);
        runMessageScript(txt_shop_lua_3, _entCode);
        _selectMax = 3;
        break;
    }
    _infoName = i_stmesscr_2;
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
            _messenger->selectGroup(GAMERAM_10);
            _messenger->appendInt(playerNo);
            _messenger->dispatchSelected(GETPLAYER_7);
            ::igObject *player = (::igObject *)_messenger->getObject(0);
            igProperty_GetRecordByte(player, ISUSE_10);
            igObjectList *names = (igObjectList *)igProperty_GetRecordFolder(player, PLAYERNAME_5)->_data;
            if (names->_count > 0) {
                igSmartPointer<igObject> name(names->get(0), kRetainReference);
                queueObjectText(TALKFONT01_2, fonts.fonts[i], name, LEFT_5);
            }
            _messenger->sendNamed(DATABASE_13, text_shinka, 0, GETDATABASE_12);
            ::beDataBase *digimon = (::beDataBase *)_messenger->getObject(0);
            queueText(TALKFONT04, fonts.fonts[i],
                beDataBase_GetRecordString(digimon, igProperty_GetRecord(player, DIGIMONNO_7)->_data, NAME_7), LEFT_5);
        }
        _selectMax = _playerNoList->getCount();
        break;
    }
    case 1262: case 1268: case 2003: case 2005: case 2008:
        _textCloseTypeList->append(TALKFONT01_2);
        _textCloseNameList->append(text_font01);
        _textCloseTypeList->append(TALKFONT01_2);
        _textCloseNameList->append(text_font02);
        runMessageScript(txt_shop_lua_3, _entCode);
        _selectMax = 2;
        break;
    case 2: case 3: case 4:
        _selectMax = 4;
        _textCloseTypeList->append(TALKFONT01_2);
        _textCloseNameList->append(text_font01);
        _textCloseTypeList->append(TALKFONT01_2);
        _textCloseNameList->append(text_font02);
        _textCloseTypeList->append(TALKFONT01_2);
        _textCloseNameList->append(text_font03);
        _textCloseTypeList->append(TALKFONT01_2);
        _textCloseNameList->append(text_font04);
        runMessageScript(txt_shop_lua_3, 2030);
        break;
    case 1:
        _selectMax = 3;
        _textCloseTypeList->append(TALKFONT01_2);
        _textCloseNameList->append(text_font01);
        _textCloseTypeList->append(TALKFONT01_2);
        _textCloseNameList->append(text_font02);
        _textCloseTypeList->append(TALKFONT01_2);
        _textCloseNameList->append(text_font03);
        runMessageScript(txt_shop_lua_3, 2034);
        break;
    }
    _infoName = text_i_messcr;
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
        _textCloseTypeList->append(TALKFONT01_2);
        _textCloseNameList->append(font00);
        runMessageScript(txt_shop_lua_3, _entCode);
    }
    _infoName = i_messky;
    _selectMax = 1;
    _offsetPos[0] = 0;
    _offsetPos[1] = 0;
    _offsetPos[2] = 0;
    _startPoint = 0;
    _isNoCancel = 0;
}

void beNDMWShopSelect11::setup() {
    presentModelAtOrigin(j_shwin_2, 0, SQ_XDATASTATUSOPEN, SQ_CLOSE_8);
    _textCloseTypeList->append(STWINFONT29_4);
    _textCloseNameList->append(font100_4);
    runMessageScript(txt_shop_lua_3, 0x481);
    _textCloseTypeList->append(STWINFONT13_3);
    _textCloseNameList->append(font000_4);
    _textCloseTypeList->append(STWINFONT35_2);
    _textCloseNameList->append(font001_4);
    runMessageScript(txt_shop_lua_3, 0x44D);
    _textCloseTypeList->append(STWINFONT14_3);
    _textCloseNameList->append(font000_4);
    _textCloseTypeList->append(STWINFONT14_3);
    _textCloseNameList->append(font001_4);
    _textCloseTypeList->append(STWINFONT14_3);
    _textCloseNameList->append(font002_3);
    _textCloseTypeList->append(STWINFONT14_3);
    _textCloseNameList->append(font003_3);
    _textCloseTypeList->append(STWINFONT14_3);
    _textCloseNameList->append(font004_2);
    _textCloseTypeList->append(STWINFONT14_3);
    _textCloseNameList->append(font005_2);
    _textCloseTypeList->append(STWINFONT14_3);
    _textCloseNameList->append(font006_2);
    runMessageScript(txt_shop_lua_3, 0x44F);
    queueText(STWINFONT19, font000_4, space_3, RIGHT_4);
    queueText(STWINFONT19, font001_4, space_3, RIGHT_4);
    queueText(STWINFONT19, font002_3, space_3, RIGHT_4);
    queueText(STWINFONT19, font003_3, space_3, RIGHT_4);
    queueText(STWINFONT19, font004_2, space_3, RIGHT_4);
    queueText(STWINFONT19, font005_2, space_3, RIGHT_4);
    queueText(STWINFONT19, font006_2, space_3, RIGHT_4);
    queueText(STWINFONT29_4, font000_4, space_3, LEFT_5);
    _messenger->selectGroup(GAMERAM_10);
    _messenger->appendInt(_playerNo);
    _messenger->appendBool(0);
    _messenger->dispatchSelected(RECALCPLAYER_6);
    refreshStatCosts();
    runMessageScript(txt_shop_lua_3, _entCode + 0x482);
    _infoName = i_stcursor01_2;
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

    _messenger->selectGroup(GAMERAM_10);
    _messenger->appendInt(_playerNo);
    _messenger->dispatchSelected(GETPLAYER_7);
    player = (int)_messenger->getObject(0);
    properties = g_shopStatPropertyNames;
    caps = g_shopStatCaps;
    fonts = g_shopStatValueFonts;
    property = properties.names;
    cap = caps.caps;
    font = fonts.names;
    i = 0;
    do {
        value = igProperty_GetRecord((::igObject *)player, *property)->_data;
        {
            int rest = (value - 45) % 5;
            int cost = (value - 45 - rest) / 5 + (rest ? 1 : 0);
            cost = cost > 400 ? 400 : (cost < 0 ? 1 : cost);
            if (value >= *cap)
                sprintf(text, dashdashdashdash_3, cost);
            else
                sprintf(text, percent_d_6, cost);
        }
        _messenger->selectGroup(TEXTCTL_6);
        _messenger->appendString(STWINFONT19);
        _messenger->appendString(*font);
        _messenger->appendString(text);
        _messenger->dispatchSelected(TEXTSET_4);
        _messenger->selectGroup(TEXTCTL_6);
        _messenger->appendString(STWINFONT14_3);
        _messenger->appendString(*font);
        if (value >= *cap) {
            color[0] = 0.9f;
            color[1] = 0.4f;
            color[2] = 0.2f;
            _messenger->appendVec3(*(igVec3f *)color);
            _messenger->dispatchSelected(COLOR_2);
        } else {
            _messenger->dispatchSelected(DEFAULTCOLOR_4);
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
            sprintf(slot, font_03d_3, i);
            _messenger->selectGroup(TEXTCTL_6);
            _messenger->appendString(STWINFONT28_2);
            _messenger->appendString(slot);
            _messenger->appendString(CENTER_3);
            _messenger->dispatchSelected(ALIGN_4);
            break;
        default:
            sprintf(slot, font_03d_3, i);
            _messenger->selectGroup(TEXTCTL_6);
            _messenger->appendString(STWINFONT25_2);
            _messenger->appendString(slot);
            _messenger->appendString(CENTER_3);
            _messenger->dispatchSelected(ALIGN_4);
            sprintf(slot, font01_d_2, i);
            _messenger->selectGroup(TEXTCTL_6);
            _messenger->appendString(STWINFONT25_2);
            _messenger->appendString(slot);
            _messenger->appendString(CENTER_3);
            _messenger->dispatchSelected(ALIGN_4);
            sprintf(slot, font02_d_2, i);
            _messenger->selectGroup(TEXTCTL_6);
            _messenger->appendString(STWINFONT25_2);
            _messenger->appendString(slot);
            _messenger->appendString(CENTER_3);
            _messenger->dispatchSelected(ALIGN_4);
            break;
        }
        i++;
    } while (i < 7);
    _infoName = i_stcursor03_3;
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
        slotFormat = font01_d_2;
        break;
    case 1:
        slotFormat = font_03d_3;
        break;
    }
    i = 0;
    do {
        sprintf(slot, slotFormat, i);
        _messenger->selectGroup(TEXTCTL_6);
        _messenger->appendString(STWINFONT25_2);
        _messenger->appendString(slot);
        _messenger->appendString(DISPOFF_3);
        _messenger->dispatchSelected(SWITCH_5);
        i += 1;
    } while (i < 7);
    sprintf(digits, percent_d_6, value);
    length = strlen(digits);
    pos = length - 1;
    digit[1] = 0;
    if (pos > -1) {
        do {
            sprintf(slot, slotFormat, pos);
            digit[0] = digits[(length - 1) - pos];
            _messenger->selectGroup(TEXTCTL_6);
            _messenger->appendString(STWINFONT25_2);
            _messenger->appendString(slot);
            _messenger->appendString(digit);
            _messenger->dispatchSelected(TEXTSET_4);
            _messenger->selectGroup(TEXTCTL_6);
            _messenger->appendString(STWINFONT25_2);
            _messenger->appendString(slot);
            _messenger->appendString(DISPON_4);
            _messenger->dispatchSelected(SWITCH_5);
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
        type = STWINFONT28_2;
    } else {
        type = STWINFONT25_2;
    }
    i = 0;
    do {
        sprintf(slot, slotFormat, i);
        _messenger->selectGroup(TEXTCTL_6);
        _messenger->appendString(type);
        _messenger->appendString(slot);
        _messenger->appendString(DISPOFF_3);
        _messenger->dispatchSelected(SWITCH_5);
        i++;
    } while (i < 7);
    switch (digits) {
    case 0: return;
    case 1: sprintf(text, percent_d_6, value); break;
    case 2: sprintf(text, percent_02d, value); break;
    case 3: sprintf(text, percent_03d, value); break;
    case 4: sprintf(text, percent_04d, value); break;
    case 5: sprintf(text, percent_05d, value); break;
    case 6: sprintf(text, percent_06d, value); break;
    case 7: sprintf(text, percent_07d, value); break;
    default: return;
    }
    length = strlen(text);
    i = length - 1;
    digit[1] = 0;
    if (i > -1) {
        do {
            sprintf(slot, slotFormat, i);
            digit[0] = text[(length - 1) - i];
            _messenger->selectGroup(TEXTCTL_6);
            _messenger->appendString(type);
            _messenger->appendString(slot);
            _messenger->appendString(digit);
            _messenger->dispatchSelected(TEXTSET_4);
            _messenger->selectGroup(TEXTCTL_6);
            _messenger->appendString(type);
            _messenger->appendString(slot);
            _messenger->appendString(DISPON_4);
            _messenger->dispatchSelected(SWITCH_5);
            i--;
        } while (i > -1);
    }
}

void beNDMWShopSelect52::setup() {
    _infoName = i_stcursor05;
    _selectMax = _entCode;
    _startPoint = _entCode - 1;
    _isNoCancel = 0;
}

void beNDMWShopSelectA0::setup() {
    presentModelAtOrigin(j_shcardwin_2, 0, SQ_OPEN_7, SQ_CLOSE_8);
    _textCloseTypeList->append(STWINFONT34);
    _textCloseNameList->append(font000_4);
    _textCloseTypeList->append(STWINFONT34);
    _textCloseNameList->append(font001_4);
    runMessageScript(txt_shop_lua_3, 0x7D1);
    queueText(STWINFONT33_2, font000_4, space_3, CENTER_3);
    queueText(STWINFONT33_2, font001_4, space_3, CENTER_3);
    _infoName = j_shcardcursor;
    _selectMax = 9;
    _offsetPos[0] = 0;
    _offsetPos[1] = 0;
    _offsetPos[2] = 0;
    _startPoint = 0;
    _isNoCancel = 0;
}

void beNDMWShopSelectB0::setup() {
    _textCloseTypeList->append(STWINFONT29_4);
    _textCloseNameList->append(font100_4);
    _textCloseTypeList->append(STWINFONT29_4);
    _textCloseNameList->append(font000_4);
    _textCloseTypeList->append(STWINFONT29_4);
    _textCloseNameList->append(font001_4);
    runMessageScript(txt_shop_lua_3, 0x625);
    if (getDecideList() != 0) {
        DecideFontPair rowFonts = g_shopDecideFlagFonts;
        for (int i = 0; i < getDecideList()->_count; i++) {
            const char *color = getDecideList()->get(i) ? DEFAULTCOLOR_4 : CANCELCOLOR_3;
            _messenger->selectGroup(TEXTCTL_6);
            _messenger->appendString(STWINFONT29_4);
            _messenger->appendString(rowFonts.fonts[i]);
            _messenger->dispatchSelected(color);
        }
    }
    _infoName = i_stmesscr_2;
    _selectMax = 2;
    _offsetPos[0] = 0;
    _offsetPos[1] = 0;
    _offsetPos[2] = 0;
    _startPoint = 0;
    _isNoCancel = 0;
}
}
}
