#include "dw4/game/beDataBase.h"
#include "dw4/game/beDataObjObjectList.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/bePadManager.h"
#include "dw4/game/ndmw/beNDMWGameRam.h"
#include "dw4/game/ndmw/beNDMWItemDisk.h"
#include "dw4/game/ndmw/beNDMWPanelWaza.h"
#include "dw4/game/ndmw/beNDMWPanelWazaInfo.h"
#include "dw4/game/ndmw/beNDMWPanelWazaInfoRam.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/game/padBits.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/game/ndmw/itemKind.h"
#include "dw4/game/ndmw/windowMessages.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/game/stateSteps.h"
#include <stdio.h>
#include <string.h>

extern "C" {
/* Sequences by panel page (waza, item, status) and step (open 3, open 2, open 1, close). */
const char *g_panelPageSeqs[3][4] = {
    {"SQ_OPENWZ03", "SQ_OPENWZ02", "SQ_OPENWZ01", "SQ_CLOSEWZ"},
    {"SQ_OPENIT03", "SQ_OPENIT02", "SQ_OPENIT01", "SQ_CLOSEIT"},
    {"SQ_OPENST03", "SQ_OPENST02", "SQ_OPENST01", "SQ_CLOSEST"}
};
const char *g_panelLineSelectSeqs[4] = { "SQ_LINESL00", "SQ_LINESL01", "SQ_LINESL02", "SQ_LINESL03" };
const char *g_panelFontGroups[3] = { "WZSELFONT", "WZMPFONT", "WZXFONT" };
const char *g_panelFontNames[16] = { "font00", "font01", "font02", "font03", "font04", "font05", "font06", "font07", "font08", "font09", "font10", "font11", "font12", "font13", "font14", "font15" };
}

enum { PANEL_ROWS = 4, CELLS_PER_FONT = 16 };
/* Where a page has its closing sequence in g_panelPageSeqs; the three before it open the page, by _lineMode. */
enum { CLOSE_SEQ = 3 };
/* The panel's waits run in nanoseconds; the records count them in frames. */
enum { SECOND = 1000000000, FRAMES_PER_SECOND = 60 };
/* The B-Pack and the Key Chain, last in the disk folder, have no use of their own, so the panel does not list them. */
enum { UNLISTED_DISKS = 2 };
/* The states the panel names, each a line of `wazaPanel`: those of beNDMWMdlPEBase::StatusName before RARE. */
enum { PANEL_STATES = 10 };
/* The panel's pages, its three fonts, and the colour a line is written in: usable, too few MP, forbidden here. */
enum PanelPage { PAGE_WAZA, PAGE_ITEM, PAGE_STATUS };
enum CellGroup { NAME_CELLS, MP_CELLS, AMOUNT_CELLS };
enum LineColor { LINE_USABLE, LINE_NO_MP, LINE_FORBIDDEN };

namespace Gap {
namespace Bec {

/* One TEXTCTL message about a cell of the panel's fonts. */
static inline void sendCell(beNDMWPanelObject *panel, int group, int cell, const char *value, const char *command)
{
    panel->_messenger->selectGroup("TEXTCTL");
    panel->_messenger->appendString(g_panelFontGroups[group]);
    panel->_messenger->appendString(g_panelFontNames[cell]);
    panel->_messenger->appendString(value);
    panel->_messenger->dispatchSelected(command);
}

/* Writes a cell of one of the panel's three fonts (technique, MP, amount), or clears it when there is no text. A text or colour
 * the cell already has is not sent again. */
void beNDMWPanelObject::setCellText(int group, int cell, const char *text, int color)
{
    static igVec3f colors[4] = { igVec3f(0.9f, 0.9f, 0.9f), igVec3f(0.5f, 0.5f, 0.7f), igVec3f(1.0f, 0.68f, 1.0f), igVec3f(0.0f, 0.96f, 1.0f) };

    int index = cell + group * CELLS_PER_FONT;
    if (text != 0) {
        if (_textSetList->get(index).p == 0 || strcmp(_textSetList->get(index).p, text) != 0) {
            _textSetList->set(index, igStringRef(text));
            sendCell(this, group, cell, text, "TEXTSET");
            if (group == MP_CELLS) {
                sendCell(this, group, cell, "CENTER", "ALIGN");
            }
            sendCell(this, group, cell, "SET", "SWITCH");
        }
        if (color != _textColorList->get(index)) {
            _textColorList->set(index, color);
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString(g_panelFontGroups[group]);
            _messenger->appendString(g_panelFontNames[cell]);
            _messenger->appendVec3(igVec3f(colors[color]));
            _messenger->dispatchSelected("COLOR");
        }
    } else {
        _textSetList->set(index, igStringRef());
        _textColorList->set(index, -1);
        sendCell(this, group, cell, "CLR", "SWITCH");
    }
}

/* Where the player's panel stands: the four lie side by side along the bottom of the screen. */
void beNDMWPanelObject::getBasePosition(igVec3f *position)
{
    position->set(150.0f * _playerNo - 260.0f, -160.0f, 0.0f);
}

/* Sends a message to one of the panel's models, with a position and a sequence where the message takes them. */
void beNDMWPanelObject::sendModelCommand(const char *model, const char *message, const igVec3f *position, const char *sequence)
{
    _messenger->selectReceivers("MODELCTRL", model, _playerNo);
    if (position != 0) {
        _messenger->appendVec3(igVec3f(*position));
    }
    if (sequence != 0) {
        _messenger->appendString(sequence);
    }
    _messenger->dispatchSelected(message);
}

/* Opens the panel as high as its list needs: the fewer lines, the more rows stay empty above them. */
void beNDMWPanelObject::open(bool generate, bool silent)
{
    int lineMode;
    switch (_listKazu) {
    case 0:
    case 1:
    case 2:
        lineMode = 2;
        break;
    case 3:
        lineMode = 1;
        break;
    default:
        lineMode = 0;
        break;
    }
    _lineMode = lineMode;
    if (generate) {
        igVec3f position;
        getBasePosition(&position);
        sendModelCommand("i_wzslbase00", "GENERATE", &position, g_panelPageSeqs[_page][lineMode]);
    } else {
        sendModelCommand("i_wzslbase00", g_panelPageSeqs[_page][lineMode], 0, 0);
    }
    if (silent == false) playSound(this, "WINDOW_OPEN");
}

/* Closes the page and empties the player's cells: a name and an amount in each row, the MP once. */
void beNDMWPanelObject::close()
{
    sendModelCommand("i_wzslbase00", g_panelPageSeqs[_page][CLOSE_SEQ], 0, 0);
    for (int i = 0; i < PANEL_ROWS; i++) {
        int cell = i + _playerNo * PANEL_ROWS;
        setCellText(NAME_CELLS, cell, 0, 0);
        setCellText(AMOUNT_CELLS, cell, 0, 0);
        if (i == 0) {
            setCellText(MP_CELLS, cell / PANEL_ROWS, 0, 0);
        }
    }
}

void beNDMWPanelObject::moveCursorUp()
{
    if (_cursor != 0) {
        _cursor--;
        playSound(this, "CURSOR_MOVE");
    } else if (_offset != 0) {
        _offset--;
        playSound(this, "CURSOR_MOVE");
    }
}

void beNDMWPanelObject::moveCursorDown()
{
    if (_listKazu != 0 && _cursor != _listKazu - 1) {
        if (_cursor != PANEL_ROWS - 1) {
            _cursor++;
            playSound(this, "CURSOR_MOVE");
        } else if (_offset + PANEL_ROWS < _listKazu) {
            _offset++;
            playSound(this, "CURSOR_MOVE");
        }
    }
}
}
}

namespace Gap {
namespace Bec {

/* Lists the player's techniques. One the player has too few MP for, or whose kind the area forbids, gets a colour of its
 * own and cannot be fired. */
void beNDMWPanelObjectWaza::refresh()
{
    if (_playerDataList == 0) {
        _playerDataList = getPlayer(this);
    }
    igObjectList *wazaList = _playerDataList->searchObjectList("WAZALIST")->_data;
    _listFolder->removeAll();
    int wazaCount = wazaList->getCount();
    for (int i = 0; i < wazaCount; i++) {
        _listFolder->append(wazaList->get(i));
    }
    int colorCount = _listFolder->getCount();
    if (_listColor->getCount() < colorCount) {
        _listColor->setCapacity(colorCount);
    }
    _listColor->setCount(colorCount);
    int count = _listFolder->getCount();
    if (count != _listKazu) {
        _cursor = 0;
        _offset = 0;
        _listKazu = count;
    }
    igVec3f position;
    getBasePosition(&position);
    for (int row = 0; row < PANEL_ROWS; row++) {
        int cell = row + _playerNo * PANEL_ROWS;
        int line = row + _offset - _lineMode;
        if (_lineMode <= row) {
            if (line < _listFolder->getCount()) {
                int color = LINE_USABLE;
                beNDMWItemBase *waza = (beNDMWItemBase *)_listFolder->get(line);
                const char *name = waza->getRecordString(_manager, "NAME");
                int mp = _playerDataList->searchInt("MP")->_data;
                if (mp < waza->getRecordInt(_manager, "MP")) {
                    color = LINE_NO_MP;
                }
                /* techniques 40 to 49 heal, 50 to 64 cure, 65 to 69 and 75 to 84 raise a parameter */
                if (_isNoHealing) {
                    int recNo = waza->_recNo;
                    if (recNo >= TECHNIQUE_HEAL && recNo < TECHNIQUE_RAISE) color = LINE_FORBIDDEN;
                }
                if (_isNoParaUp) {
                    int recNo = waza->_recNo;
                    if (recNo >= 65 && recNo < 70) color = LINE_FORBIDDEN;
                    else if (recNo >= 75 && recNo < 85) color = LINE_FORBIDDEN;
                }
                if (_isNoCureling) {
                    int recNo = waza->_recNo;
                    if (recNo >= 50 && recNo < 65) color = LINE_FORBIDDEN;
                }
                _listColor->set(line, color);
                setCellText(NAME_CELLS, cell, name, color);
            } else {
                setCellText(NAME_CELLS, cell, 0, 0);
            }
        } else {
            setCellText(NAME_CELLS, cell, 0, 0);
        }
        setCellText(AMOUNT_CELLS, cell, 0, 0);
        if (row == 0) {
            char mpText[8];
            /* A bug of the original: the list is not tested, and a player without a technique has no entry here. */
            sprintf(mpText, "%d", ((beNDMWItemBase *)_listFolder->get(_cursor + _offset))->getRecordInt(_manager, "MP"));
            setCellText(MP_CELLS, cell / PANEL_ROWS, mpText, 0);
        }
    }
}

/* Fires the chosen technique: `label` is the action to run and `wait` the time until the panel takes the next one. The MP
 * are taken at once and their meter and number follow. */
void beNDMWPanelObjectWaza::fire(const char **label, long long *wait)
{
    *wait = 0;
    *label = 0;
    int index = _cursor + _offset;
    if (_listColor->get(index) == LINE_USABLE) {
        beNDMWItemBase *waza = (beNDMWItemBase *)_listFolder->get(index);
        beDataObjInt *mp = _playerDataList->searchInt("MP");
        int mpCost = waza->getRecordInt(_manager, "MP");
        if (mp->_data >= mpCost) {
            *wait = waza->getRecordInt(_manager, "DELAY");
            *wait = *wait * SECOND / FRAMES_PER_SECOND;
            *label = waza->getRecordString(_manager, "LABEL");
            mp->_data = mp->_data - mpCost;
            int maxMp = _playerDataList->searchInt("MMP")->_data;
            _messenger->prepareDelayedSelection("METERCTRL", "mpmt", _playerNo);
            _messenger->appendFloat(mp->_data * 100 / maxMp); /* percent */
            _messenger->enqueueSelected("SETPERCENT", 1);
            _messenger->prepareDelayedSelection("NUMBERCTRL", "mpnm", _playerNo);
            _messenger->appendInt(mp->_data);
            _messenger->enqueueSelected("SETVALUE", 1);
        } else {
            playSound(this, "CURSOR_NG");
        }
    } else {
        playSound(this, "CURSOR_NG");
    }
}

/* Lists the disks the player has left. The last two of the folder are not listed (UNLISTED_DISKS). */
void beNDMWPanelObjectItem::refresh()
{
    if (_playerDataList == 0) {
        _playerDataList = getPlayer(this);
    }
    igObjectList *diskFolder = _playerDataList->searchObjectList("DISKFOLDER")->_data;
    _listFolder->removeAll();
    int diskCount = diskFolder->getCount() - UNLISTED_DISKS;
    for (int i = 0; i < diskCount; i++) {
        beNDMWItemDisk *disk = (beNDMWItemDisk *)diskFolder->get(i);
        if (disk->_kazu != 0) {
            _listFolder->append(disk);
        }
    }
    int colorCount = _listFolder->getCount();
    if (_listColor->getCount() < colorCount) {
        _listColor->setCapacity(colorCount);
    }
    _listColor->setCount(colorCount);
    int count = _listFolder->getCount();
    if (count != _listKazu) {
        _cursor = 0;
        _offset = 0;
        _listKazu = count;
    }
    igVec3f position;
    getBasePosition(&position);
    for (int row = 0; row < PANEL_ROWS; row++) {
        int cell = row + _playerNo * PANEL_ROWS;
        int line = row + _offset - _lineMode;
        if (_lineMode <= row) {
            if (line < _listFolder->getCount()) {
                beNDMWItemDisk *disk = (beNDMWItemDisk *)_listFolder->get(line);
                const char *name = disk->getRecordString(_manager, "NAME");
                int color = LINE_USABLE;
                if (_isNoGateDisk && disk->_recNo == DISK_GATE) {
                    color = LINE_FORBIDDEN;
                }
                if (_isNoHealing) {
                    int recNo = disk->_recNo;
                    if (recNo <= DISK_MP_3 || recNo == DISK_RECOVERY) color = LINE_FORBIDDEN;
                }
                if (_isNoCureling) {
                    int recNo = disk->_recNo;
                    if (recNo >= DISK_CURE && recNo < DISK_GATE) color = LINE_FORBIDDEN;
                }
                _listColor->set(line, color);
                setCellText(NAME_CELLS, cell, name, _listColor->get(line));
            } else {
                setCellText(NAME_CELLS, cell, 0, 0);
            }
        } else {
            setCellText(NAME_CELLS, cell, 0, 0);
        }
        if (_lineMode <= row && line < _listFolder->getCount()) {
            char kazuText[8];
            sprintf(kazuText, "x%d", ((beNDMWItemDisk *)_listFolder->get(line))->_kazu);
            setCellText(AMOUNT_CELLS, cell, kazuText, _listColor->get(line));
        } else {
            setCellText(AMOUNT_CELLS, cell, 0, 0);
        }
        if (row == 0) {
            setCellText(MP_CELLS, cell / PANEL_ROWS, 0, 0);
        }
    }
}

/* Shows an effect on the panel's player. */
static inline void playEffect(beNDMWPanelObject &panel, const char *model, const char *sequence)
{
    panel._messenger->prepareDelayedSelection("PLAYER", 0, panel._playerNo);
    panel._messenger->appendString(model);
    panel._messenger->appendString(sequence);
    panel._messenger->appendFloat(1.0f);
    panel._messenger->appendVec3(igVec3f(g_vec3Zero));
    panel._messenger->appendBool(false);
    panel._messenger->appendBool(true);
    panel._messenger->enqueueSelected("SETEFFECT", 1);
}

/* Uses the chosen disk and shows its effect on the player. A disk has no action of its own to run, so `label` stays 0. `wait` is
 * a second, or -1, which closes the panel, after the Gate Disk: the only one whose use returns true. */
void beNDMWPanelObjectItem::fire(const char **label, long long *wait)
{
    *wait = 0;
    *label = 0;
    int index = _cursor + _offset;
    if (_listColor->get(index) == LINE_USABLE) {
        beNDMWItemDisk *disk = (beNDMWItemDisk *)_listFolder->get(index);
        int count = disk->_kazu;
        if (count != 0) {
            bool used = disk->use(_manager, _playerNo);
            if (!used) {
                *wait = SECOND;
            } else {
                *wait = -1;
            }
            disk->_kazu = count - 1;
            switch (disk->_recNo) {
            case DISK_HP_1:
            case DISK_HP_2:
            case DISK_HP_3:
            case DISK_MP_1:
            case DISK_MP_2:
            case DISK_MP_3:
            case DISK_RAISE:
            case DISK_RECOVERY:
                playEffect(*this, "x_250healhit00", "SQ_HEALEFONLY");
                break;
            case DISK_CURE:
                playEffect(*this, "x_250curehit00", "SQ_CUREEFONLY");
                break;
            case DISK_GATE:
            case DISK_B_PACK:
            case DISK_KEY_CHAIN:
                break;
            }
        } else {
            playSound(this, "CURSOR_NG");
        }
    } else {
        playSound(this, "CURSOR_NG");
    }
}

/* Lists the states the player is in: those whose timer runs and that have a colour in the `wazaPanel` table. */
void beNDMWPanelObjectStat::refresh()
{
    if (_playerDataList == 0) {
        _playerDataList = getPlayer(this);
    }
    _listFolder->removeAll();
    _listColor->removeAll();
    if (_playerWork->_timerList != 0) {
        beDataBase *states = openDatabase(this, "wazaPanel");
        for (int i = 0; i < PANEL_STATES; i++) {
            if (_playerWork->_timerList->get(i) != 0) {
                int color = states->getRecordInt(i, "COLOR");
                if (color >= 0) {
                    _listColor->append(color);
                    _listFolder->append(states->getRecordString(i, "NAME"));
                }
            }
        }
    }
    int count = _listFolder->getCount();
    if (count != _listKazu) {
        _cursor = 0;
        _offset = 0;
        _listKazu = count;
    }
    igVec3f position;
    getBasePosition(&position);
    for (int row = 0; row < PANEL_ROWS; row++) {
        int cell = row + _playerNo * PANEL_ROWS;
        int line = row + _offset - _lineMode;
        if (_lineMode <= row) {
            if (line < _listFolder->getCount()) {
                const char *name = _listFolder->get(line).p;
                setCellText(NAME_CELLS, cell, name, _listColor->get(line));
            } else {
                setCellText(NAME_CELLS, cell, 0, 0);
            }
        } else {
            setCellText(NAME_CELLS, cell, 0, 0);
        }
        setCellText(AMOUNT_CELLS, cell, 0, 0);
        if (row == 0) {
            setCellText(MP_CELLS, cell / PANEL_ROWS, 0, 0);
        }
    }
}

void beNDMWPanelWaza::prepare() {
    if (_padManager == 0) {
        _padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
    }
}

igMetaObject *beNDMWPanelWaza::getInfoMeta()
{
    return beNDMWPanelWazaInfo::getClassMeta();
}

void beNDMWPanelWaza::onAddRam(beBaseInfoRam *ram) {
    _messenger->registerReceiver(ram, "NDMWPANEL", 0, ram->_ramNo);
    ram->_isRun = 0;
}

/* The panel's run: opening, taking input (step 1 waits out the action just fired), closing, closed. */
enum PanelState { STATE_OPEN, STATE_SELECT, STATE_CLOSE, STATE_CLOSED };
enum SelectStep { STEP_INPUT, STEP_FIRED };
/* 16 frames: the pause after a shot that did not go off, and between two sounds of a heal that found nothing. */
#define RETRY_TIME (16 * 1000000000LL / 60)

/* The frames the panel has taken input for, up to two: before that the button that opened it does not fire yet. */
static inline int inputFrames(const beNDMWPanelWazaInfoRam *ram) { return ram->_st3; }

/* A page's own button: it turns to the page, and pressed again there closes the panel. */
static inline void switchPage(beNDMWPanelWaza *manager, beNDMWPanelWazaInfoRam *ram, beNDMWPanelWazaInfoWork *work, int page)
{
    if (work->_page != page) {
        work->_page = page;
        setState(ram, STATE_OPEN);
    } else {
        work->_retWazaLabel = (const char *)0;
        setState(ram, STATE_CLOSE);
        playSound(manager, "CURSOR_CANCEL");
    }
}

void beNDMWPanelWaza::updateRam(beBaseInfoRam *infoRam)
{
    if (infoRam->_isRun == true) {
        beNDMWPanelWazaInfoRam *ram;
        beNDMWPanelObject *panel;
        int prevRow;
        beNDMWPanelWazaInfoWork *work = ((beNDMWPanelWazaInfoRam *)infoRam)->_work.p;
        ram = (beNDMWPanelWazaInfoRam *)infoRam;
        bePadData *pad = _padManager->getPadForPlayer(ram->_ramNo);
        int trigger = pad->_trigger;
        int stick = pad->_rTrg | pad->_rRpt;
        int repeat = pad->_repeat;
        bool up = (stick & STICK_UP) || ((trigger | repeat) & PAD_UP);
        bool down = (stick & STICK_DOWN) || ((trigger | repeat) & PAD_DOWN);
        switch (work->_page) {
        case PAGE_WAZA:
            panel = work->_panelWaza;
            break;
        case PAGE_ITEM:
            panel = work->_panelItem;
            break;
        case PAGE_STATUS:
            panel = work->_panelStat;
            break;
        }
        int prevKazu = panel->_listKazu;
        prevRow = panel->_cursor + panel->_lineMode;
        igObjectList *moveList = work->_playerWork->_moveObjectList;
        bool blocked = false;
        if (moveList->getCount() != 0 && ((beModelCtrlMoveObject *)moveList->get(1))->_isRun) {
            blocked = true;
        }
        switch (ram->_st0) {
        case STATE_OPEN:
            work->clearText();
            prevKazu = prevRow = -1;
            nextState(ram);
        case STATE_SELECT: {
            bool waiting = true;
            switch (ram->_st1) {
            case STEP_INPUT:
                if (ram->isTimerExpired("FIRE") != false) {
                    waiting = false;
                    if (panel->_isEmg ||
                        (blocked == false && (trigger & PAD_CROSS) && panel->_listKazu != 0 && work->_page != PAGE_STATUS)) {
                        if (inputFrames(ram) >= 2) {
                            const char *label;
                            long long wait;
                            panel->fire(&label, &wait);
                            if (0 < wait) {
                                work->_retWazaLabel = label;
                                work->_retIsFire = true;
                                ram->startTimer("FIRE", wait);
                                nextStep(ram);
                                panel->_isEmg = false;
                            } else if (wait < 0) {
                                setState(ram, STATE_CLOSE);
                            } else {
                                ram->startTimer("FIRE", RETRY_TIME);
                                nextStep(ram);
                            }
                        }
                    } else if (up) {
                        panel->moveCursorUp();
                    } else if (down) {
                        panel->moveCursorDown();
                    } else if (trigger & PAD_R1) {
                        switchPage(this, ram, work, PAGE_WAZA);
                    } else if (trigger & PAD_L1) {
                        switchPage(this, ram, work, PAGE_ITEM);
                    } else if (trigger & PAD_R2) {
                        switchPage(this, ram, work, PAGE_STATUS);
                    }
                    if (inputFrames(ram) < 2) {
                        ram->_st3++;
                    }
                }
                break;
            case STEP_FIRED:
                if (ram->isTimerExpired("FIRE")) {
                    setStep(ram, STEP_INPUT);
                }
                break;
            }
            panel->refresh();
            if (prevKazu != panel->_listKazu) {
                if (panel->_isEmg && waiting) {
                    panel->open(work->_isWindowGenerate, true);
                } else {
                    panel->open(work->_isWindowGenerate, false);
                }
                work->_isWindowGenerate = false;
            }
            bool showCursor = true;
            if (ram->_st0 == STATE_SELECT && ram->_st1 == STEP_FIRED) {
                showCursor = false;
            } else if (panel->_listKazu == 0) {
                showCursor = false;
            } else if (blocked) {
                showCursor = false;
            }
            if (showCursor) {
                int row = panel->_cursor + panel->_lineMode;
                if (!work->_isCursorGenerate) {
                    igVec3f position;
                    panel->getBasePosition(&position);
                    panel->sendModelCommand("i_wzslcursel", "GENERATE", &position, g_panelLineSelectSeqs[row]);
                    work->_isCursorGenerate = true;
                } else if (prevRow != row) {
                    panel->sendModelCommand("i_wzslcursel", g_panelLineSelectSeqs[row], 0, 0);
                }
            } else if (work->_isCursorGenerate) {
                panel->sendModelCommand("i_wzslcursel", "SQ_CLOSE", 0, 0);
                work->_isCursorGenerate = false;
            }
            break;
        }
        case STATE_CLOSE:
            playSound(this, "WINDOW_CLOSE");
            panel->close();
            if (work->_isCursorGenerate) {
                panel->sendModelCommand("i_wzslcursel", "SQ_CLOSE", 0, 0);
            }
            setState(ram, STATE_CLOSED);
            break;
        case STATE_CLOSED:
            ram->_isRun = false;
            work->clean();
            break;
        }
    }
}

/* Puts the panel's cursor on the strongest healing disk the player has: the Recovery Disk, else the best HP Disk. False when
 * there is none, or healing is forbidden here. */
bool beNDMWPanelWaza::findEmergencyHealDisk(beNDMWPanelWazaInfoRam *ram)
{
    beNDMWPanelWazaInfoWork *work = ram->_work;
    if (work->_panelItem->_isNoHealing) {
        return false;
    }
    _messenger->selectGroup("GAMERAM");
    _messenger->appendInt(ram->_ramNo);
    _messenger->dispatchSelected("GETPLAYER");
    beDataObjList *player = (beDataObjList *)_messenger->getObject(0);
    igObjectList *diskFolder = player->searchObjectList("DISKFOLDER")->_data;
    int best = -1;
    int offset;
    int cursor;
    int line = 0;
    int diskCount = diskFolder->getCount() - UNLISTED_DISKS;
    for (int i = 0; i < diskCount; i++) {
        beNDMWItemDisk *disk = (beNDMWItemDisk *)diskFolder->get(i);
        if (disk->_kazu != 0) {
            int recNo = disk->_recNo;
            if ((recNo <= DISK_HP_3 || recNo == DISK_RECOVERY) && best < recNo) {
                best = recNo;
                cursor = line;
                offset = line - (PANEL_ROWS - 1);
                if (offset < 0) {
                    offset = 0;
                } else {
                    cursor = line - offset;
                }
            }
            line++;
        }
    }
    if (best != -1) {
        work->_panelItem->refresh();
        work->_panelItem->_cursor = cursor;
        work->_panelItem->_offset = offset;
        work->_panelItem->_isEmg = true;
        return true;
    }
    return false;
}

/* Puts the panel's cursor on the last healing technique (for the player alone or for all) that the player has the MP for. */
bool beNDMWPanelWaza::findEmergencyHealWaza(beNDMWPanelWazaInfoRam *ram)
{
    beNDMWPanelWazaInfoWork *work = ram->_work;
    if (work->_panelWaza->_isNoHealing) {
        return false;
    }
    _messenger->selectGroup("GAMERAM");
    _messenger->appendInt(ram->_ramNo);
    _messenger->dispatchSelected("GETPLAYER");
    beDataObjList *player = (beDataObjList *)_messenger->getObject(0);
    int mp = player->searchInt("MP")->getData();
    igObjectList *wazaList = player->searchObjectList("WAZALIST")->_data.p;
    int cursor = wazaList->getCount();
    for (int i = cursor - 1; i >= 0; i--) {
        beNDMWItemBase *waza = (beNDMWItemBase *)wazaList->get(i);
        int recNo = waza->_recNo;
        cursor--;
        if (recNo >= TECHNIQUE_HEAL && recNo < TECHNIQUE_RAISE && mp >= waza->getRecordInt(this, "MP")) {
            int offset = cursor - (PANEL_ROWS - 1);
            if (offset < 0) {
                offset = 0;
            } else {
                cursor -= offset;
            }
            work->_panelWaza->refresh();
            work->_panelWaza->_cursor = cursor;
            work->_panelWaza->_offset = offset;
            work->_panelWaza->_isEmg = true;
            return true;
        }
    }
    return false;
}

/* Opens a page for the player. A panel still running only turns to it, and keeps its models. */
void beNDMWPanelWaza::openPanel(beNDMWPanelWazaInfoRam *ram, int page, igObject *player)
{
    beNDMWPanelWazaInfoWork *work = ram->_work.p;
    if (ram->_isRun) {
        if (ram->_st0 == STATE_CLOSED) {
            ram->_isRun = true;
            work->_isWindowGenerate = true;
            work->_isCursorGenerate = false;
        }
        setState(ram, STATE_OPEN);
    } else {
        ram->_isRun = true;
        work->_isWindowGenerate = true;
        work->_isCursorGenerate = false;
        setState(ram, STATE_OPEN);
    }
    work->_page = page;
    work->_retIsFire = false;
    work->_playerWork = (beNDMWMdlPlayerInfoWork *)player;
    beNDMWPanelObjectStat *status = work->_panelStat;
    status->_playerWork = (beNDMWMdlPlayerInfoWork *)player;
}

bool beNDMWPanelWaza::onMessage(beBaseInfoRam *infoRam, beMessengerWork *message)
{
    beNDMWPanelWazaInfoRam *ram = (beNDMWPanelWazaInfoRam *)infoRam;
    int kind = _messenger->resolveEnumValue(getMessageMetaEnum(), message->_message);
    beNDMWPanelWazaInfoWork *work = ram->_work.p;
    if (work == 0) {
        igSmartPointer<beNDMWPanelWazaInfoWork> created = beNDMWPanelWazaInfoWork::_instantiateRefFromPool(userPool(this));
        ram->_work = created;
        work = created.p;
        work->_panelWaza->setTextSetList(work->_textSetList);
        work->_panelWaza->setTextColorList(work->_textColorList);
        work->_panelWaza->_playerNo = ram->_ramNo;
        work->_panelWaza->_manager = this;
        work->_panelWaza->_messenger = _messenger;
        work->_panelItem->setTextSetList(work->_textSetList);
        work->_panelItem->setTextColorList(work->_textColorList);
        work->_panelItem->_playerNo = ram->_ramNo;
        work->_panelItem->_manager = this;
        work->_panelItem->_messenger = _messenger;
        work->_panelStat->setTextSetList(work->_textSetList);
        work->_panelStat->setTextColorList(work->_textColorList);
        work->_panelStat->_playerNo = ram->_ramNo;
        work->_panelStat->_manager = this;
        work->_panelStat->_messenger = _messenger;
    }
    /* No panel opens over a menu window. */
    switch (kind) {
    case GENERATEWAZA:
    case GENERATEITEM:
    case GENERATESTAT:
    case GENEEMGHEAL: {
        bool menuOpen = true;
        _messenger->pushArgContext();
        _messenger->sendNamed("SUBWND", 0, 0, "ISRUN");
        if (_messenger->getBoolCount() == 0) {
            menuOpen = false;
        } else if (_messenger->getBool(0) == false) {
            menuOpen = false;
        }
        _messenger->popArgContext();
        if (menuOpen) {
            return true;
        }
        break;
    }
    }
    switch (kind) {
    case GENERATEITEM:
    case GENERATEWAZA:
    case GENERATESTAT: {
        igObject *player = _messenger->getObject(0);
        switch (kind) {
        case GENERATEWAZA:
            openPanel(ram, PAGE_WAZA, player);
            break;
        case GENERATEITEM:
            openPanel(ram, PAGE_ITEM, player);
            break;
        case GENERATESTAT:
            openPanel(ram, PAGE_STATUS, player);
            break;
        }
        work->_panelWaza->_isEmg = false;
        work->_panelItem->_isEmg = false;
        work->_panelStat->_isEmg = false;
        _messenger->appendBool(true);
        return true;
    }
    case GENEEMGHEAL: {
        igObject *player = _messenger->getObject(0);
        if (findEmergencyHealDisk(ram)) {
            openPanel(ram, PAGE_ITEM, player);
        } else if (findEmergencyHealWaza(ram)) {
            openPanel(ram, PAGE_WAZA, player);
        } else if (ram->isTimerExpired("EMGHEAL")) {
            _messenger->pushArgContext();
            playSound(this, "CURSOR_NG");
            _messenger->popArgContext();
            ram->startTimer("EMGHEAL", RETRY_TIME);
        }
        _messenger->appendBool(true);
        return true;
    }
    case REMOVE:
        if (!ram->_isRun) {
            return true;
        }
        setState(ram, STATE_CLOSE);
        work->_retIsFire = false;
        return true;
    case ISRUN:
        if (_messenger->getBoolCount() == 0) {
            _messenger->appendBool(ram->_isRun);
        } else if (_messenger->getBool(0) == false) {
            _messenger->setBool(0, ram->_isRun);
        }
        return true;
    case ISCHECK:
        /* the panel runs, a disk was used, and whether and what it fired */
        _messenger->appendBool(ram->_isRun);
        switch (work->_page) {
        case PAGE_WAZA:
            _messenger->appendBool(false);
            _messenger->appendBool(work->_retIsFire);
            _messenger->appendString(work->_retWazaLabel);
            break;
        case PAGE_ITEM:
            _messenger->appendBool(true);
            _messenger->appendBool(work->_retIsFire);
            break;
        case PAGE_STATUS:
            _messenger->appendBool(false);
            _messenger->appendBool(false);
            break;
        }
        work->_retIsFire = false;
        return true;
    case NOGATEDISK:
        if (_messenger->getInt(0) == 1) {
            work->_panelItem->_isNoGateDisk = true;
        } else {
            work->_panelItem->_isNoGateDisk = false;
        }
        return true;
    case NOHEALING:
        if (_messenger->getInt(0) == 1) {
            work->_panelItem->_isNoHealing = true;
            work->_panelWaza->_isNoHealing = true;
        } else {
            work->_panelItem->_isNoHealing = false;
            work->_panelWaza->_isNoHealing = false;
        }
        return true;
    case NOPARAUP:
        if (_messenger->getInt(0) == 1) {
            work->_panelWaza->_isNoParaUp = true;
        } else {
            work->_panelWaza->_isNoParaUp = false;
        }
        return true;
    case NOCURELING:
        if (_messenger->getInt(0) == 1) {
            work->_panelItem->_isNoCureling = true;
            work->_panelWaza->_isNoCureling = true;
        } else {
            work->_panelItem->_isNoCureling = false;
            work->_panelWaza->_isNoCureling = false;
        }
        return true;
    default:
        return false;
    }
}

void beNDMWPanelObjectStat::fire(const char **label, long long *wait)
{
}
}
}

