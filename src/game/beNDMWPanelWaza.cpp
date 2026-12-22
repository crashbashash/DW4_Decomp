#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beDataBase.h"
#include "dw4/game/ndmw/beNDMWPanelWazaInfoWork.h"
#include "dw4/core/igDataLists.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igObject.h"
#include "dw4/support/softfloat.h"
#include <stdio.h>
#include <string.h>


extern "C" {
int g_textColorNoneReset = -1;
/* Sequences by panel page (waza, item, status) and step (open 3, open 2, open 1, close). */
const char *g_panelPageSeqs[3][4] = {
    {"SQ_OPENWZ03", "SQ_OPENWZ02", "SQ_OPENWZ01", "SQ_CLOSEWZ"},
    {"SQ_OPENIT03", "SQ_OPENIT02", "SQ_OPENIT01", "SQ_CLOSEIT"},
    {"SQ_OPENST03", "SQ_OPENST02", "SQ_OPENST01", "SQ_CLOSEST"}
};
const char *g_panelLineSelectSeqs[4] = { "SQ_LINESL00", "SQ_LINESL01", "SQ_LINESL02", "SQ_LINESL03" };
const char *g_panelFontGroups[3] = { "WZSELFONT", "WZMPFONT", "WZXFONT" };
const char *g_panelFontNames[16] = { "font00", "font01", "font02", "font03", "font04", "font05", "font06", "font07", "font08", "font09", "font10", "font11", "font12", "font13", "font14", "font15" };
int g_textColorNone = -1;
}
extern "C" {
char g_textColorRgbReady;
float g_textColorRgb[12];
}
/* An interned-string holder whose constructor and destructor this unit calls out of line (the copies kept with
 * beNDMWPanelWazaInfoWork and at 0x130720) instead of inlining igStringRef's. */
class StringRef {
public:
    char *p;
    StringRef(const char *text);
    ~StringRef();
};

namespace Gap {
namespace Bec {

void beNDMWPanelObject::setCellText(int g, int s, const char *name, int val) {
    int idx;
    bool x;
    const char *t;

    if (g_textColorRgbReady == 0) {
        g_textColorRgb[0] = 0.9f;
        g_textColorRgb[1] = 0.9f;
        g_textColorRgb[2] = 0.9f;
        g_textColorRgb[3] = 0.5f;
        g_textColorRgb[4] = 0.5f;
        g_textColorRgb[5] = 0.7f;
        g_textColorRgb[6] = 1.0f;
        g_textColorRgb[7] = 0.68f;
        g_textColorRgb[8] = 1.0f;
        g_textColorRgb[9] = 0.0f;
        g_textColorRgb[10] = 0.96f;
        g_textColorRgb[11] = 1.0f;
        g_textColorRgbReady = 1;
    }
    idx = s + g * 16;
    if (name != 0) {
        if ((t = _textSetList->get(idx).p, x = true, t != 0) && (strcmp(_textSetList->get(idx).p, name) == 0 ? (x = false, 1) : 0)) {}
        if (x) {
            _textSetList->set(idx, igStringRef(name));
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString(g_panelFontGroups[g]);
            _messenger->appendString(g_panelFontNames[s]);
            _messenger->appendString(name);
            _messenger->dispatchSelected("TEXTSET");
            if (g == 1) {
                _messenger->selectGroup("TEXTCTL");
                _messenger->appendString(g_panelFontGroups[g]);
                _messenger->appendString(g_panelFontNames[s]);
                _messenger->appendString("CENTER");
                _messenger->dispatchSelected("ALIGN");
            }
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString(g_panelFontGroups[g]);
            _messenger->appendString(g_panelFontNames[s]);
            _messenger->appendString("SET");
            _messenger->dispatchSelected("SWITCH");
        }
        if (val != _textColorList->get(idx)) {
            _textColorList->set(idx, val);
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString(g_panelFontGroups[g]);
            _messenger->appendString(g_panelFontNames[s]);
            _messenger->appendVec3(igVec3f(((igVec3f *)g_textColorRgb)[val]));
            _messenger->dispatchSelected("COLOR");
        }
    } else {
        _textSetList->set(idx, igStringRef());
        _textColorList->set(idx, g_textColorNone);
        _messenger->selectGroup("TEXTCTL");
        _messenger->appendString(g_panelFontGroups[g]);
        _messenger->appendString(g_panelFontNames[s]);
        _messenger->appendString("CLR");
        _messenger->dispatchSelected("SWITCH");
    }
}

void beNDMWPanelObject::getBasePosition(igVec3f *position) {
    position->set(150.0f * (float) _playerNo - 260.0f, -160.0f, 0.0f);
}

void beNDMWPanelObject::sendModelCommand(const void *target, const void *message, float *position, int sequence) {
    float spawnPosition[4];

    _messenger->selectReceivers("MODELCTRL", (const char *)(int)target, _playerNo);
    if (position != 0) {
        spawnPosition[0] = position[0];
        spawnPosition[1] = position[1];
        spawnPosition[2] = position[2];
        _messenger->appendVec3(*(igVec3f *)&spawnPosition);
    }
    if (sequence != 0) {
        _messenger->appendString((const char *)sequence);
    }
    _messenger->dispatchSelected((const char *)(int)message);
}

void beNDMWPanelObject::open(int generate, int silent) {
    int origin[3];
    int lineMode;
    int k;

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
    if (generate != 0) {
        getBasePosition((igVec3f *)origin);
        sendModelCommand("i_wzslbase00", "GENERATE", (float *)origin, (int)g_panelPageSeqs[_page][lineMode]);
    } else {
        sendModelCommand("i_wzslbase00", g_panelPageSeqs[_page][lineMode], (float *)0, 0);
    }
    if (!(silent & 0xFF)) {
        _messenger->selectGroup("SOUND");
        _messenger->appendString("WINDOW_OPEN");
        _messenger->dispatchSelected("PLAY");
    }
}

void beNDMWPanelObject::close() {
    int i;
    int t;

    sendModelCommand("i_wzslbase00", g_panelPageSeqs[_page][3], (float *)0, 0);
    i = 0;
    do {
        t = i + _playerNo * 4;
        setCellText(0, t, 0, 0);
        setCellText(2, t, 0, 0);
        if (i == 0) {
            setCellText(1, t / 4, 0, 0);
        }
        i += 1;
    } while (i < 4);
}

void beNDMWPanelObject::moveCursorUp() {
    int cursor;
    int offset;
    cursor = _cursor;
    if (cursor != 0) {
        _cursor = cursor - 1;
        _messenger->selectGroup("SOUND");
        _messenger->appendString("CURSOR_MOVE");
        _messenger->dispatchSelected("PLAY");
        return;
    }
    offset = _offset;
    if (offset != 0) {
        _offset = offset - 1;
        _messenger->selectGroup("SOUND");
        _messenger->appendString("CURSOR_MOVE");
        _messenger->dispatchSelected("PLAY");
    }
}

void beNDMWPanelObject::moveCursorDown() {
    int n;
    int cur;
    int t;
    n = _listKazu;
    if (n != 0 && (cur = _cursor, cur != (n - 1))) {
        if (cur != 3) {
            _cursor = cur + 1;
            _messenger->selectGroup("SOUND");
            _messenger->appendString("CURSOR_MOVE");
            _messenger->dispatchSelected("PLAY");
            return;
        }
        t = _offset;
        if ((t + 4) < n) {
            _offset = t + 1;
            _messenger->selectGroup("SOUND");
            _messenger->appendString("CURSOR_MOVE");
            _messenger->dispatchSelected("PLAY");
        }
    }
}
}
}

namespace Gap {
namespace Bec {

void beNDMWPanelObjectWaza::refresh() {
    igVec3f pos;
    char mpText[8];
    if (_playerDataList == 0) {
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(_playerNo);
        _messenger->dispatchSelected("GETPLAYER");
        _playerDataList = (beDataObjList *)_messenger->getObject(0);
    }
    igObjectList *wazaFolder = _playerDataList->searchObjectList("WAZALIST")->_data;
    _listFolder->removeAll();
    int n2 = wazaFolder->_count;
    for (int k = 0; k < n2; k++) {
        _listFolder->append(wazaFolder->get(k));
    }
    int cnt = _listFolder->_count;
    if (_listColor->getCount() < cnt) {
        _listColor->setCapacity(cnt);
    }
    _listColor->setCount(cnt);
    int c2 = _listFolder->_count;
    if (c2 != _listKazu) {
        _cursor = 0;
        _offset = 0;
        _listKazu = c2;
    }
    getBasePosition(&pos);
    int i = 0;
    do {
        int slot = i + _playerNo * 4;
        int a = _lineMode;
        int row = (i + _offset) - a;
        if (a <= i) {
            igObjectList *folder = _listFolder;
            if (row < folder->_count) {
                int color = 0;
                beNDMWItemBase *waza = (beNDMWItemBase *)folder->get(row);
                const char *name = waza->getRecordString(_manager, "NAME");
                int mp = _playerDataList->searchInt("MP")->_data;
                if (mp < waza->getRecordInt(_manager, "MP")) {
                    color = 1;
                }
                if (_isNoHealing != 0) {
                    int t = waza->_recNo;
                    if (t >= 40 && t < 50) color = 2;
                }
                if (_isNoParaUp != 0) {
                    int t = waza->_recNo;
                    if (t >= 65 && t < 70) color = 2;
                    else if (t >= 75 && t < 85) color = 2;
                }
                if (_isNoCureling != 0) {
                    int t = waza->_recNo;
                    if (t >= 50 && t < 65) color = 2;
                }
                _listColor->set(row, color);
                setCellText(0, slot, name, color);
            } else {
                setCellText(0, slot, 0, 0);
            }
        } else {
            setCellText(0, slot, 0, 0);
        }
        setCellText(2, slot, 0, 0);
        if (i == 0) {
            sprintf(mpText, "%d", ((beNDMWItemBase *)_listFolder->get(_cursor + _offset))->getRecordInt(_manager, "MP"));
            setCellText(1, slot / 4, mpText, 0);
        }
        i++;
    } while (i < 4);
}

void beNDMWPanelObjectWaza::fire(int *label, long long *wait) {
    beNDMWItemBase *waza;
    beDataObjInt *mp;
    int maxMp;
    int index;
    int mpCost;

    *wait = 0;
    *label = 0;
    index = _cursor + _offset;
    if (_listColor->get(index) == 0) {
        waza = (beNDMWItemBase *)_listFolder->get(index);
        mp = _playerDataList->searchInt("MP");
        mpCost = waza->getRecordInt(_manager, "MP");
        if (mp->_data >= mpCost) {
            *wait = (long long)waza->getRecordInt(_manager, "DELAY");
            *wait = __divdi3(*wait * 0x3B9ACA00LL, 0x3C);
            *label = ((int)waza->getRecordString(_manager, "LABEL"));
            mp->_data = mp->_data - mpCost;
            maxMp = _playerDataList->searchInt("MMP")->_data;
            _messenger->prepareDelayedSelection("METERCTRL", "mpmt", _playerNo);
            _messenger->appendFloat((float)(mp->_data * 100 / maxMp));
            _messenger->enqueueSelected("SETPERCENT", 1);
            _messenger->prepareDelayedSelection("NUMBERCTRL", "mpnm", _playerNo);
            _messenger->appendInt(mp->_data);
            _messenger->enqueueSelected("SETVALUE", 1);
            return;
        }
        _messenger->selectGroup("SOUND");
        _messenger->appendString("CURSOR_NG");
        _messenger->dispatchSelected("PLAY");
        return;
    }
    _messenger->selectGroup("SOUND");
    _messenger->appendString("CURSOR_NG");
    _messenger->dispatchSelected("PLAY");
}

void beNDMWPanelObjectItem::refresh() {
    igVec3f pos;
    char kazuText[8];
    if (_playerDataList == 0) {
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(_playerNo);
        _messenger->dispatchSelected("GETPLAYER");
        _playerDataList = (beDataObjList *)_messenger->getObject(0);
    }
    igObjectList *diskFolder = _playerDataList->searchObjectList("DISKFOLDER")->_data;
    _listFolder->removeAll();
    /* the last two folder entries are not listed */
    int n2 = diskFolder->_count - 2;
    for (int k = 0; k < n2; k++) {
        beNDMWItemDisk *disk = (beNDMWItemDisk *)diskFolder->get(k);
        if (disk->_kazu != 0) {
            _listFolder->append(disk);
        }
    }
    int cnt = _listFolder->_count;
    if (_listColor->getCount() < cnt) {
        _listColor->setCapacity(cnt);
    }
    _listColor->setCount(cnt);
    int c2 = _listFolder->_count;
    if (c2 != _listKazu) {
        _cursor = 0;
        _offset = 0;
        _listKazu = c2;
    }
    getBasePosition(&pos);
    int i = 0;
    do {
        int slot = i + _playerNo * 4;
        int a = _lineMode;
        int row = (i + _offset) - a;
        if (a <= i) {
            igObjectList *folder = _listFolder;
            if (row < folder->_count) {
                beNDMWItemDisk *disk = (beNDMWItemDisk *)folder->get(row);
                const char *name = disk->getRecordString(_manager, "NAME");
                int color = 0;
                if (_isNoGateDisk != 0 && disk->_recNo == 8) {
                    color = 2;
                }
                if (_isNoHealing != 0) {
                    int t = disk->_recNo;
                    if (t <= 5 || t == 9) color = 2;
                }
                if (_isNoCureling != 0) {
                    int t = disk->_recNo;
                    if (t >= 6 && t < 8) color = 2;
                }
                _listColor->set(row, color);
                setCellText(0, slot, name, _listColor->get(row));
            } else {
                setCellText(0, slot, 0, 0);
            }
        } else {
            setCellText(0, slot, 0, 0);
        }
        if (_lineMode <= i && row < _listFolder->_count) {
            sprintf(kazuText, "x%d", ((beNDMWItemDisk **)_listFolder->_data)[row]->_kazu);
            setCellText(2, slot, kazuText, _listColor->get(row));
        } else {
            setCellText(2, slot, 0, 0);
        }
        if (i == 0) {
            setCellText(1, slot / 4, 0, 0);
        }
        i++;
    } while (i < 4);
}

void beNDMWPanelObjectItem::fire(int *label, long long *wait) {
    int idx;
    beNDMWItemDisk *disk;
    int kazu;
    bool used;

    *wait = 0;
    *label = 0;
    idx = _cursor + _offset;
    if (_listColor->get(idx) == 0) {
        disk = (beNDMWItemDisk *)_listFolder->get(idx);
        kazu = disk->_kazu;
        if (kazu != 0) {
            used = disk->use((beNDMWGameRam *)_manager, _playerNo);
            if (!used) {
                *wait = 1000000000;
            } else {
                *wait = -1;
            }
            disk->_kazu = kazu - 1;
            switch (disk->_recNo) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 7:
            case 9: {
                float pos[3];
                _messenger->prepareDelayedSelection("PLAYER", 0, _playerNo);
                _messenger->appendString("x_250healhit00");
                _messenger->appendString("SQ_HEALEFONLY");
                _messenger->appendFloat(1.0f);
                pos[0] = g_vec3Zero[0];
                pos[1] = g_vec3Zero[1];
                pos[2] = g_vec3Zero[2];
                _messenger->appendVec3(*(igVec3f *)pos);
                _messenger->appendBool(0);
                _messenger->appendBool(1);
                _messenger->enqueueSelected("SETEFFECT", 1);
                break;
            }
            case 6: {
                float pos[3];
                _messenger->prepareDelayedSelection("PLAYER", 0, _playerNo);
                _messenger->appendString("x_250curehit00");
                _messenger->appendString("SQ_CUREEFONLY");
                _messenger->appendFloat(1.0f);
                pos[0] = g_vec3Zero[0];
                pos[1] = g_vec3Zero[1];
                pos[2] = g_vec3Zero[2];
                _messenger->appendVec3(*(igVec3f *)pos);
                _messenger->appendBool(0);
                _messenger->appendBool(1);
                _messenger->enqueueSelected("SETEFFECT", 1);
                break;
            }
            case 8:
            case 10:
            case 11:
                break;
            }
        } else {
            _messenger->selectGroup("SOUND");
            _messenger->appendString("CURSOR_NG");
            _messenger->dispatchSelected("PLAY");
        }
    } else {
        _messenger->selectGroup("SOUND");
        _messenger->appendString("CURSOR_NG");
        _messenger->dispatchSelected("PLAY");
    }
}

void beNDMWPanelObjectStat::refresh() {
    igVec3f pos;
    if (_playerDataList == 0) {
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(_playerNo);
        _messenger->dispatchSelected("GETPLAYER");
        _playerDataList = (beDataObjList *)_messenger->getObject(0);
    }
    _listFolder->removeAll();
    _listColor->_count = 0;
    if (_playerWork->_timerList != 0) {
        _messenger->sendNamed("DATABASE", "wazaPanel", 0, "GETDATABASE");
        beDataBase *db = (beDataBase *)_messenger->getObject(0);
        for (int i = 0; i < 10; i++) {
            if (((int *)(_playerWork->_timerList.p)->_data)[i] != 0) {
                int color = db->getRecordInt(i, "COLOR");
                if (color >= 0) {
                    _listColor->append(color);
                    _listFolder->append(db->getRecordString(i, "NAME"));
                }
            }
        }
    }
    int c2 = _listFolder->_count;
    if (c2 != _listKazu) {
        _cursor = 0;
        _offset = 0;
        _listKazu = c2;
    }
    getBasePosition(&pos);
    int i = 0;
    do {
        int slot = i + _playerNo * 4;
        int a = _lineMode;
        int row = (i + _offset) - a;
        if (a <= i) {
            if (row < _listFolder->_count) {
                const char *name = _listFolder->get(row).p;
                setCellText(0, slot, name, _listColor->get(row));
            } else {
                setCellText(0, slot, 0, 0);
            }
        } else {
            setCellText(0, slot, 0, 0);
        }
        setCellText(2, slot, 0, 0);
        if (i == 0) {
            setCellText(1, slot / 4, 0, 0);
        }
        i++;
    } while (i < 4);
}

static inline void shareTextSets(igStringRefList *list, beNDMWPanelObject *panel) {
    igObject::ref(list);
    igObject::release(panel->_textSetList);
    panel->_textSetList.p = list;
}
static inline void shareTextColors(igIntList *list, beNDMWPanelObject *panel) {
    igObject::ref(list);
    igObject::release(panel->_textColorList);
    panel->_textColorList.p = list;
}
/* Gives one panel the work's text lists, its player and its manager. */
#define HOOK_PANEL(panel) \
    shareTextSets(work->_textSetList, panel); \
    shareTextColors(work->_textColorList, panel); \
    panel->_playerNo = ram->_ramNo; \
    panel->_manager = this; \
    panel->_messenger = _messenger;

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

/* Owning stack reference to a pooled string token (reference count at p[-1], chunk header at
 * p[-2]). The constructor interns the text and the destructor releases the token on scope exit;
 * both are out of line. */
static inline int st3(const beNDMWPanelWazaInfoRam *ram) { return ram->_st3; }

void beNDMWPanelWaza::updateRam(beBaseInfoRam *ram)
{
    bool show;
    beNDMWPanelWazaInfoRam *ramState;
    int sel;
    int both;
    beNDMWPanelObject *panel;
    int prevKazu;
    int vec[4];
    long long ret;
    igObjectList *moveList;
    bool emg;
    bePadData *pad;
    bool decide;
    int idx;
    int refStr;
    bool blocked;
    beNDMWPanelWazaInfoWork *work;
    int rep;
    bool cancel;
    int prevCursor;
    int trig;

    if (ram->_isRun == 1) {
        work = ((beNDMWPanelWazaInfoRam *)ram)->_work.p;
        ramState = (beNDMWPanelWazaInfoRam *)ram;
        pad = _padManager->getPadForPlayer(ramState->_ramNo);
        trig = pad->_trigger;
        decide = 1;
        both = pad->_rTrg | pad->_rRpt;
        rep = pad->_repeat;
        if (!(both & 1) && !((trig | rep) & 0x10)) {
            decide = 0;
        }
        cancel = 1;
        if (!(both & 4) && !((trig | rep) & 0x40)) {
            cancel = 0;
        }
        switch (work->_page) {
        case 0:
            panel = work->_panelWaza.p;
            break;
        case 1:
            panel = work->_panelItem.p;
            break;
        case 2:
            panel = work->_panelStat.p;
            break;
        }
        prevCursor = panel->_cursor;
        prevKazu = panel->_listKazu;
        idx = prevCursor + panel->_lineMode;
        moveList = work->_playerWork->_moveObjectList;
        blocked = 0;
        if (moveList->_count != 0 && *(unsigned char *)(*(int *)((int)moveList->_data + 4) + 8) != 0) {
            blocked = 1;
        }
        switch (ramState->_st0) {
        case 0:
            {
                StringRef empty(0);
                beNDMWPanelWazaInfoWork_igStringRefList_SetAll((igDataList *)work->getTextSetList(), (char **)&empty);
            }
            beNDMWPanelWazaInfoWork_igIntList_SetAll(work->getTextColorList(), &g_textColorNoneReset);
            prevKazu = idx = -1;
            ramState->_st0++;
            ramState->_st3 = 0;
            ramState->_st2 = 0;
            ramState->_st1 = 0;
        case 1:
            emg = 1;
            switch (ramState->_st1) {
            case 0:
                if (ramState->isTimerExpired("FIRE") != 0) {
                    emg = 0;
                    if (panel->_isEmg != 0 ||
                        (blocked == 0 && (trig & 0x4000) && panel->_listKazu != 0 && work->_page != 2)) {
                        if (ramState->_st3 >= 2) {
                            panel->fire(&refStr, &ret);
                            if (0 < ret) {
                                work->_retWazaLabel = (const char *)refStr;
                                work->_retIsFire = 1;
                                ramState->startTimer("FIRE", ret);
                                ramState->_st1 = ramState->_st1 + 1;
                                ramState->_st3 = 0;
                                ramState->_st2 = 0;
                                panel->_isEmg = 0;
                            } else if (ret < 0) {
                                ramState->_st0 = 2;
                                ramState->_st3 = 0;
                                ramState->_st2 = 0;
                                ramState->_st1 = 0;
                            } else {
                                ramState->startTimer("FIRE", 0x0FE502AA);
                                ramState->_st1 = ramState->_st1 + 1;
                                ramState->_st3 = 0;
                                ramState->_st2 = 0;
                            }
                        }
                    } else if (decide) {
                        panel->moveCursorUp();
                    } else if (cancel) {
                        panel->moveCursorDown();
                    } else if (trig & 0x800) {
                        if (work->_page != 0) {
                            work->_page = 0;
                            ramState->_st0 = 0;
                            ramState->_st3 = 0;
                            ramState->_st2 = 0;
                            ramState->_st1 = 0;
                        } else {
                            work->_retWazaLabel = (const char *)0;
                            ramState->_st0 = 2;
                            ramState->_st3 = 0;
                            ramState->_st2 = 0;
                            ramState->_st1 = 0;
                            _messenger->selectGroup("SOUND");
                            _messenger->appendString("CURSOR_CANCEL");
                            _messenger->dispatchSelected("PLAY");
                        }
                    } else if (trig & 0x400) {
                        if (work->_page != 1) {
                            work->_page = 1;
                            ramState->_st0 = 0;
                            ramState->_st3 = 0;
                            ramState->_st2 = 0;
                            ramState->_st1 = 0;
                        } else {
                            work->_retWazaLabel = (const char *)0;
                            ramState->_st0 = 2;
                            ramState->_st3 = 0;
                            ramState->_st2 = 0;
                            ramState->_st1 = 0;
                            _messenger->selectGroup("SOUND");
                            _messenger->appendString("CURSOR_CANCEL");
                            _messenger->dispatchSelected("PLAY");
                        }
                    } else if (trig & 0x200) {
                        if (work->_page != 2) {
                            work->_page = 2;
                            ramState->_st0 = 0;
                            ramState->_st3 = 0;
                            ramState->_st2 = 0;
                            ramState->_st1 = 0;
                        } else {
                            work->_retWazaLabel = (const char *)0;
                            ramState->_st0 = 2;
                            ramState->_st3 = 0;
                            ramState->_st2 = 0;
                            ramState->_st1 = 0;
                            _messenger->selectGroup("SOUND");
                            _messenger->appendString("CURSOR_CANCEL");
                            _messenger->dispatchSelected("PLAY");
                        }
                    }
                    if (st3(ramState) < 2) {
                        ramState->_st3 = ramState->_st3 + 1;
                    }
                }
                break;
            case 1:
                if (ramState->isTimerExpired("FIRE")) {
                    ramState->_st1 = 0;
                    ramState->_st3 = 0;
                    ramState->_st2 = 0;
                }
                break;
            }
            panel->refresh();
            if (prevKazu != panel->_listKazu) {
                if (panel->_isEmg != 0 && emg) {
                    panel->open(work->_isWindowGenerate, 1);
                } else {
                    panel->open(work->_isWindowGenerate, 0);
                }
                work->_isWindowGenerate = 0;
            }
            show = 1;
            if (ramState->_st0 == 1 && ramState->_st1 == 1) {
                show = 0;
            } else if (panel->_listKazu == 0) {
                show = 0;
            } else if (blocked) {
                show = 0;
            }
            if (show) {
                sel = panel->_cursor + panel->_lineMode;
                if (work->_isCursorGenerate == 0) {
                    panel->getBasePosition((igVec3f *)vec);
                    panel->sendModelCommand("i_wzslcursel", "GENERATE", (float *)vec, (int)g_panelLineSelectSeqs[sel]);
                    work->_isCursorGenerate = 1;
                    return;
                }
                if (idx != sel) {
                    panel->sendModelCommand("i_wzslcursel", g_panelLineSelectSeqs[sel], (float *)0, 0);
                    return;
                }
            } else if (work->_isCursorGenerate != 0) {
                panel->sendModelCommand("i_wzslcursel", "SQ_CLOSE", (float *)0, 0);
                work->_isCursorGenerate = 0;
                return;
            }
            break;
        case 2:
            _messenger->selectGroup("SOUND");
            _messenger->appendString("WINDOW_CLOSE");
            _messenger->dispatchSelected("PLAY");
            panel->close();
            if (work->_isCursorGenerate != 0) {
                panel->sendModelCommand("i_wzslcursel", "SQ_CLOSE", (float *)0, 0);
            }
            ramState->_st0 = 3;
            ramState->_st3 = 0;
            ramState->_st2 = 0;
            ramState->_st1 = 0;
            return;
        case 3:
            ramState->_isRun = 0;
            work->trimCapacity();
            break;
        }
    }
}

bool beNDMWPanelWaza::findEmergencyHealDisk(beNDMWPanelWazaInfoRam *ram) {
    int len;
    int start;
    beNDMWPanelWazaInfoWork *work;
    work = ram->_work;
    if (work->_panelItem->_isNoHealing != 0) {
        return 0;
    }
    _messenger->selectGroup("GAMERAM");
    _messenger->appendInt(ram->_ramNo);
    _messenger->dispatchSelected("GETPLAYER");
    int o = ((int)_messenger->getObject(0));
    igObjectList *arr = ((beDataObjList *)o)->searchObjectList("DISKFOLDER")->_data;
    int best = -1;
    int idx = 0;
    int n = arr->_count - 2;
    int j = 0;
    int t;
    beNDMWItemDisk *it;
    beNDMWItemDisk **p;
    if (j < n) {
        p = (beNDMWItemDisk **)arr->_data;
        do {
            it = *p;
            if (it->_kazu != 0) {
                t = it->_recNo;
                if ((t <= 2 || t == 9) && best < t) {
                    len = idx - 3;
                    best = t;
                    start = idx;
                    if (len < 0) {
                        len = 0;
                    } else {
                        start = idx - len;
                    }
                }
                idx += 1;
            }
            j += 1;
            p += 1;
        } while (j < n);
    }
    if (best != -1) {
        work->_panelItem->refresh();
        work->_panelItem->_cursor = start;
        work->_panelItem->_offset = len;
        work->_panelItem->_isEmg = 1;
        return 1;
    }
    return 0;
}

bool beNDMWPanelWaza::findEmergencyHealWaza(beNDMWPanelWazaInfoRam *ram) {
    igObjectList *s5 = 0;
    int s4 = 0;
    int s3 = 0;
    beNDMWPanelWazaInfoWork *work;
    int s1 = 0;
    int s0 = 0;
    work = ram->_work.p;
    if (work->_panelWaza->_isNoHealing != 0) {
        return 0;
    }
    _messenger->selectGroup("GAMERAM");
    _messenger->appendInt(ram->_ramNo);
    _messenger->dispatchSelected("GETPLAYER");
    int o = ((int)_messenger->getObject(0));
    s1 = ((beDataObjList *)o)->searchInt("MP")->_data;
    s5 = ((beDataObjList *)o)->searchObjectList("WAZALIST")->_data;
    s4 = s5->_count;
    s3 = s4 - 1;
    s0 = s3 * 4;
    if (s3 >= 0) {
        do {
            beNDMWItemBase *it = ((beNDMWItemBase **)(s5->_data + s0))[0];
            int t = it->_recNo;
            s4 -= 1;
            if (t >= 40 && t < 50 && s1 >= it->getRecordInt(this, "MP")) {
                int r = s4 - 3;
                if (r < 0) {
                    r = 0;
                } else {
                    s4 -= r;
                }
                work->_panelWaza->refresh();
                work->_panelWaza->_cursor = s4;
                work->_panelWaza->_offset = r;
                work->_panelWaza->_isEmg = 1;
                return 1;
            }
            s3 -= 1;
            s0 -= 4;
        } while (s3 >= 0);
    }
    return 0;
}

void beNDMWPanelWaza::openPanel(beNDMWPanelWazaInfoRam *ram, int page, igObject *player) {
    beNDMWPanelWazaInfoWork *work = ram->_work.p;
    beNDMWPanelObjectStat *stat;
    if (ram->_isRun != 0) {
        if (ram->_st0 == 3) {
            ram->_isRun = 1;
            work->_isWindowGenerate = 1;
            work->_isCursorGenerate = 0;
        }
        ram->_st0 = 0;
        ram->_st3 = 0;
        ram->_st2 = 0;
        ram->_st1 = 0;
    } else {
        ram->_isRun = 1;
        work->_isWindowGenerate = 1;
        work->_isCursorGenerate = 0;
        ram->_st0 = 0;
        ram->_st3 = 0;
        ram->_st2 = 0;
        ram->_st1 = 0;
    }
    work->_page = page;
    work->_retIsFire = 0;
    work->_playerWork = (beNDMWMdlPlayerInfoWork *)player;
    stat = work->_panelStat;
    stat->_playerWork = (beNDMWMdlPlayerInfoWork *)player;
}

/* matching constructs: ok is a C++ bool (daddiu); the AppendBool/SetBool bool arguments are unsigned char so
 * the byte load is scheduled like retail. */
bool beNDMWPanelWaza::onMessage(beBaseInfoRam *infoRam, beMessengerWork *message) {
    beNDMWPanelWazaInfoRam *ram = (beNDMWPanelWazaInfoRam *)infoRam;
    unsigned int kind;
    beNDMWPanelWazaInfoWork *work;
    bool ok;
    void *obj;
    kind = _messenger->resolveEnumValue(getMessageMetaEnum(), message->_message);
    work = ram->_work.p;
    if (work == 0) {
        igMemoryPool *alloc = getMemoryPool();
        alloc = g_useOwnerAllocator ? alloc : igGetMemoryPool(kIGMemoryPoolHandleUser1);
        igSmartPointer<beNDMWPanelWazaInfoWork> created = beNDMWPanelWazaInfoWork::_instantiateRefFromPool(alloc);
        ram->_work = created;
        work = created.p;
        HOOK_PANEL(work->_panelWaza.p)
        HOOK_PANEL(work->_panelItem.p)
        HOOK_PANEL(work->_panelStat.p)
    }
    switch (kind) {
    case GENERATEWAZA:
    case GENERATEITEM:
    case GENERATESTAT:
    case GENEEMGHEAL:
        ok = true;
        _messenger->pushArgContext();
        _messenger->sendNamed("SUBWND", 0, 0, "ISRUN");
        if (_messenger->getBoolCount() == 0) {
            ok = false;
        } else if (_messenger->getBool(0) == 0) {
            ok = false;
        }
        _messenger->popArgContext();
        if (ok) {
            return 1;
        }
        break;
    default:
        break;
    }
    switch (kind) {
    case GENERATEITEM:
    case GENERATEWAZA:
    case GENERATESTAT:
        obj = _messenger->getObject(0);
        switch (kind) {
        case GENERATEWAZA:
            openPanel(ram, 0, (igObject *)obj);
            break;
        case GENERATEITEM:
            openPanel(ram, 1, (igObject *)obj);
            break;
        case GENERATESTAT:
            openPanel(ram, 2, (igObject *)obj);
            break;
        }
        work->_panelWaza->_isEmg = 0;
        work->_panelItem->_isEmg = 0;
        work->_panelStat->_isEmg = 0;
        _messenger->appendBool(1);
        return 1;
    case GENEEMGHEAL:
        obj = _messenger->getObject(0);
        if (findEmergencyHealDisk(ram)) {
            openPanel(ram, 1, (igObject *)obj);
        } else if (findEmergencyHealWaza(ram)) {
            openPanel(ram, 0, (igObject *)obj);
        } else if (ram->isTimerExpired((const char *)"EMGHEAL")) {
            _messenger->pushArgContext();
            _messenger->selectGroup("SOUND");
            _messenger->appendString((const char *)(int)"CURSOR_NG");
            _messenger->dispatchSelected("PLAY");
            _messenger->popArgContext();
            ram->startTimer("EMGHEAL", 0x0FE502AA);
        }
        _messenger->appendBool(1);
        return 1;
    case REMOVE:
        if (ram->_isRun == 0) {
            return 1;
        }
        ram->_st0 = 2;
        ram->_st3 = 0;
        ram->_st2 = 0;
        ram->_st1 = 0;
        work->_retIsFire = 0;
        return 1;
    case ISRUN:
        if (_messenger->getBoolCount() == 0) {
            _messenger->appendBool(ram->_isRun);
        } else if (_messenger->getBool(0) == 0) {
            _messenger->setBool(0, ram->_isRun);
        }
        return 1;
    case ISCHECK:
        _messenger->appendBool(ram->_isRun);
        switch (work->_page) {
        case 0:
            _messenger->appendBool(0);
            _messenger->appendBool(work->_retIsFire);
            _messenger->appendString(work->_retWazaLabel);
            break;
        case 1:
            _messenger->appendBool(1);
            _messenger->appendBool(work->_retIsFire);
            break;
        case 2:
            _messenger->appendBool(0);
            _messenger->appendBool(0);
            break;
        }
        work->_retIsFire = 0;
        return 1;
    case NOGATEDISK:
        if (_messenger->getInt(0) == 1) {
            work->_panelItem->_isNoGateDisk = 1;
        } else {
            work->_panelItem->_isNoGateDisk = 0;
        }
        return 1;
    case NOHEALING:
        if (_messenger->getInt(0) == 1) {
            work->_panelItem->_isNoHealing = 1;
            work->_panelWaza->_isNoHealing = 1;
        } else {
            work->_panelItem->_isNoHealing = 0;
            work->_panelWaza->_isNoHealing = 0;
        }
        return 1;
    case NOPARAUP:
        if (_messenger->getInt(0) == 1) {
            work->_panelWaza->_isNoParaUp = 1;
        } else {
            work->_panelWaza->_isNoParaUp = 0;
        }
        return 1;
    case NOCURELING:
        if (_messenger->getInt(0) == 1) {
            work->_panelItem->_isNoCureling = 1;
            work->_panelWaza->_isNoCureling = 1;
        } else {
            work->_panelItem->_isNoCureling = 0;
            work->_panelWaza->_isNoCureling = 0;
        }
        return 1;
    default:
        return 0;
    }
}


void beNDMWPanelObjectStat::fire(int *label, long long *wait)
{
}
}
}

