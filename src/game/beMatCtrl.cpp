/* beMatCtrl: the material controller. Each update marks, per material, which players stand inside one
 * of its boxes (a player bit in an igIntList element) and runs the material's Lua script when a
 * player's bit changes; the Lua MAT bindings read the current and previous masks of the material whose
 * script is running. The MATCTRL messages show or hide a material's switch graph, toggle the Lua call
 * trace and pause or restart a RAM. */
#include "dw4/game/beLua.h"
#include "dw4/game/beMatCtrl.h"
#include "dw4/game/beMatCtrlInfo.h"
#include "dw4/game/beMatCtrlInfoRam.h"
#include "dw4/game/beMatCtrlSearch.h"
#include "dw4/game/beMessenger.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/ndmw/listSet.h"
#include "dw4/core/igTDataList.h"
#include "dw4/game/be.h"
#include "dw4/core/igDataLists.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igObject.h"
#include <stdio.h>

/* getPlayerMatStat's results. */
enum PlayerMatStat { MATSTAT_OUTSIDE, MATSTAT_LEAVE, MATSTAT_ENTER, MATSTAT_STAY };

/* The Shift-JIS marks of the Lua call trace. */
#define MARK_YES "\x81\x9b" /* ○ */
#define MARK_NO "\x81~"     /* × */
#define MARK_NONE "\x81|"   /* － */

/* The trace's rows for each player: on the material, rode on it, rode off it. */
enum TraceRow { TRACE_ON, TRACE_RIDE, TRACE_RIDE_OFF, TRACE_ROWS };

#include "dw4/support/emptyString.h"
#include "dw4/game/stateSteps.h"
#include "dw4/game/gameLimits.h"
#include "dw4/game/receivers.h"

/* The mask lists' memory is addressed by byte offset: the queries scale the running material's index
 * once and read both lists at that offset. */
static inline int MaskAt(const igIntList *masks, int offset) {
    return *(const int *)((const char *)masks->_data + offset);
}

/* Whether the player whose bit this is stands on the material the mask belongs to. */
static inline bool HasPlayer(int mask, int bit) {
    return bit == (bit & mask);
}

namespace Gap {
namespace Bec {

/* The questions a material's script can ask. They are about the material whose script runs (_wkChkMat): who stands on it
 * now (_wkMatOnList) and who did in the frame before (_wkMatOldOnList), one bit for each player. */

/* Whether anybody stands on it. */
bool beMatCtrl::isPlayer() {
    bool onMaterial = false;
    if (MaskAt(_wkMatOnList, _wkChkMat * sizeof(int)) != 0) {
        onMaterial = true;
    }
    return onMaterial;
}

/* Whether every player in the stage stands on it; also true when there is none. */
bool beMatCtrl::isAllPlayer() {
    bool all = true;
    for (int player = 0; player < MAX_PLAYERS; player++) {
        if (_wkPlExist[player]) {
            int bit = 1 << player;
            if (!HasPlayer(MaskAt(_wkMatOnList, _wkChkMat * sizeof(int)), bit)) {
                all = false;
                break;
            }
        }
    }
    return all;
}

/* The first player who has just stepped on it. 0 is also the answer when nobody has, for instance when the script runs
 * because somebody stepped off. */
int beMatCtrl::getPlayerNo() {
    for (int player = 0; player < MAX_PLAYERS; player++) {
        if (_wkPlExist[player]) {
            int offset = _wkChkMat * sizeof(int);
            int bit = 1 << player;
            if (HasPlayer(MaskAt(_wkMatOnList, offset), bit) && !HasPlayer(MaskAt(_wkMatOldOnList, offset), bit)) return player;
        }
    }
    return 0;
}

/* Whether this player has just stepped on it. */
bool beMatCtrl::isRidePlayer(int player) {
    int offset = _wkChkMat * sizeof(int);
    int bit = 1 << player;
    if (HasPlayer(MaskAt(_wkMatOnList, offset), bit) && !HasPlayer(MaskAt(_wkMatOldOnList, offset), bit)) {
        return true;
    }
    return false;
}

/* Whether this player has just stepped off it. */
bool beMatCtrl::isRideOffPlayer(int player) {
    int offset = _wkChkMat * sizeof(int);
    int bit = 1 << player;
    if (!HasPlayer(MaskAt(_wkMatOnList, offset), bit) && HasPlayer(MaskAt(_wkMatOldOnList, offset), bit)) {
        return true;
    }
    return false;
}

/* Asks the update to set the running material's run flag once its script returns. */
void beMatCtrl::setRun(bool run) {
    _wkChgFlagNO = _wkChkMat;
    _wkChgFlag = run;
}

/* Where this player stands to it: outside, just gone, just come, or staying (MATSTAT_...). */
int beMatCtrl::getPlayerMatStat(int player) {
    int bit;
    bool wasOn;
    int offset = _wkChkMat * sizeof(int);
    bit = 1 << player;
    wasOn = bit == (bit & MaskAt(_wkMatOldOnList, offset));
    int isOn = bit == (bit & MaskAt(_wkMatOnList, offset));
    int stat = MATSTAT_OUTSIDE;
    if (isOn == 1 && wasOn == 1) stat = MATSTAT_STAY;
    else if (isOn == 1 && wasOn != 1) stat = MATSTAT_ENTER;
    else if (isOn != 1 && wasOn == 1) stat = MATSTAT_LEAVE;
    else if (isOn != 1 && wasOn != 1) stat = MATSTAT_OUTSIDE;
    return stat;
}

/* Empties a published mask list and drops the controller's reference to it. */
static inline void DropMaskList(igSmartPointer<igIntList> &masks) {
    if (masks != 0) {
        masks->_count = 0;
        masks = 0;
    }
}

void beMatCtrl::prepare() {
    _lua = (beLua *)_insight->getManagerByType(beLua::getClassMeta());
    DropMaskList(_wkMatOnList);
    DropMaskList(_wkMatOldOnList);
}

igMetaObject *beMatCtrl::getInfoMeta() {
    return beMatCtrlInfo::getClassMeta();
}

void beMatCtrl::onAddRam(beBaseInfoRam *ram) {
    _messenger->registerReceiver(ram, "MATCTRL", 0, ANY_RAM);
}

static inline beMatCtrlSearch *SearchNode(beMatCtrlSearchList *nodes, int i) {
    return nodes->get(i);
}

/* Sets the player's bit in the mask of every material whose box holds the point. A node whose X range
 * misses the point skips its subtree; a node with material -1 only groups its members. */
void beMatCtrl::markContacts(igIntList *masks, beMatCtrlSearchList *nodes, int player, const igVec3f &point, beMatCtrlDataList *materials) {
    int count = nodes->getCount();
    if (count != 0) {
        for (int i = 0; i < count; i++) {
            float pointX = point[0];
            beMatCtrlSearch *node = SearchNode(nodes, i);
            if (node->_minX <= pointX && !(node->_maxX < pointX)) {
                int material = node->_matNO;
                if (material != -1) {
                    beMatCtrlData *data = materials->get(material);
                    if (igAABox::igAABoxContainsVec(data->_chkBox, point) == IG_MATH_CONTAINMENT_RESULTS_ALL) {
                        int *mask = (int *)masks->_data;
                        int marked = mask[material];
                        int maskCount = masks->getCount();
                        marked |= 1 << player;
                        if (maskCount != 0 && material >= 0 && material < maskCount) mask[material] = marked;
                    }
                }
                markContacts(masks, SearchNode(nodes, i)->_memberList, player, point, materials);
            }
        }
    }
}

/* The work's current (0) and previous (1) mask list. */
static inline igIntList *MaskListAt(beMatCtrlInfoWork *work, int index) {
    return work->_matOnPlLists->get(index);
}

static inline const char *MaterialName(beMatCtrlInfo *info, int material) {
    return info->_dataList_->get(material)->_name;
}

static inline unsigned char *RunFlags(beMatCtrlInfoWork *work) {
    return work->_runFlagList->_data;
}

/* The first update of a RAM creates its work: the current and previous mask lists and the run flag of
 * every material. Later updates rebuild the current masks from the players' positions, publish both
 * lists and run the script of each running material on which a player's bit changed; the lists then
 * swap, so this update's masks are the next one's previous masks. */
void beMatCtrl::updateRam(beBaseInfoRam *ramArg) {
    beMatCtrlInfoRam *ram = (beMatCtrlInfoRam *)ramArg;
    if (ram->_isRun) {
        beMatCtrlInfo *info = (beMatCtrlInfo *)ram->_parentInfo;
        /* matching construct: the cast keeps the pointer in a register of its own */
        beMatCtrlInfoWork *work = ((beMatCtrlInfoRam *)ram)->_work;
        switch (ram->_st0) {
        case 1:
            break;
        default: {
            ram->_work = 0;
            {
                igSmartPointer<beMatCtrlInfoWork> created = beMatCtrlInfoWork::_instantiateRefFromPool(userPool(this));
                ram->_work = created;
                work = ram->_work.p;
            }
            int materialCount = info->_dataList_->_count;
            {
                igSmartPointer<igIntList> masks = igIntList::_instantiateRefFromPool(userPool(this));
                masks->setCount(materialCount);
                masks->setAll(0);
                work->_matOnPlLists->append(masks);
            }
            {
                igSmartPointer<igIntList> masks = igIntList::_instantiateRefFromPool(userPool(this));
                masks->setCount(materialCount);
                masks->setAll(0);
                work->_matOnPlLists->append(masks);
            }
            work->_runFlagList->setCount(materialCount);
            work->_runFlagList->setAll(true);
            for (int player = 0; player < MAX_PLAYERS; player++) _wkPlExist[player] = 0;
            setState(ram, 1);
            return;
        }
        }
        igVec3f point;
        char chunk[32];
        char trace[TRACE_ROWS][MAX_PLAYERS][16];
        igSmartPointer<igIntList> current(MaskListAt(work, 0));
        igSmartPointer<igIntList> previous(MaskListAt(work, 1));
        current->setAll(0);
        _messenger->sendGroup("PLAYER", "GETMATRIX");
        int resultCount = _messenger->getMatrixCount();
        for (int player = 0; player < MAX_PLAYERS; player++) {
            bool *exists = &_wkPlExist[player];
            *exists = 0;
            for (int i = 0; i < resultCount; i++) {
                if (player == _messenger->getInt(i)) {
                    *exists = 1;
                    break;
                }
            }
        }
        for (int i = 0; i < resultCount; i++) {
            int player = _messenger->getInt(i);
            if (_wkPlExist[player]) {
                igMatrix44f matrix = _messenger->getMatrix(i);
                matrix.getTranslation(point);
                markContacts(current, info->_search, player, point, info->_dataList_);
            }
        }
        int materialCount = info->_dataList_->getCount();
        _wkMatOnList = current;
        _wkMatOldOnList = previous;
        for (int material = 0; material < materialCount; material++) {
            unsigned char *runFlags = RunFlags(work);
            if (runFlags[material] != 0) {
                for (int bit = 0; bit < MAX_PLAYERS; bit++) {
                    int mask = 1 << bit;
                    bool now = HasPlayer(current->get(material), mask);
                    bool was = HasPlayer(previous->get(material), mask);
                    if (now != was) {
                        _wkChkMat = material;
                        _wkChgFlagNO = -1;
                        _wkChgFlag = 1;
                        const char *name = MaterialName(info, material);
                        sprintf(chunk, "%s.lua", name != 0 ? name : emptyString);
                        if (_isLuaCallDisp == 1) {
                            for (int p = 0; p < MAX_PLAYERS; p++) {
                                int playerBit = 1 << p;
                                bool wasOn = HasPlayer(previous->get(material), playerBit);
                                bool isOn = HasPlayer(current->get(material), playerBit);
                                if (isOn == 1) {
                                    sprintf(trace[TRACE_ON][p], MARK_YES);
                                    if (wasOn == 0) {
                                        sprintf(trace[TRACE_RIDE][p], MARK_YES);
                                    } else {
                                        sprintf(trace[TRACE_RIDE][p], MARK_NONE);
                                    }
                                    sprintf(trace[TRACE_RIDE_OFF][p], MARK_NONE);
                                } else {
                                    sprintf(trace[TRACE_ON][p], MARK_NO);
                                    sprintf(trace[TRACE_RIDE][p], MARK_NONE);
                                    if (wasOn == 1) {
                                        sprintf(trace[TRACE_RIDE_OFF][p], MARK_YES);
                                    } else {
                                        sprintf(trace[TRACE_RIDE_OFF][p], MARK_NONE);
                                    }
                                }
                            }
                        }
                        g_mdlEntity = 0;
                        _lua->runNamedChunk(chunk, 0);
                        if (_wkChgFlagNO != -1) ListSet(work->_runFlagList.get(), _wkChgFlagNO, _wkChgFlag);
                        break;
                    }
                }
            }
        }
        work->_matOnPlLists->set(0, previous);
        work->_matOnPlLists->set(1, current);
    }
}

bool beMatCtrl::onMessage(beBaseInfoRam *ram, beMessengerWork *message) {
    beMatCtrlInfo *info = (beMatCtrlInfo *)ram->_parentInfo;
    switch (_messenger->resolveEnumValue(getMessageMetaEnum(), message->_message)) {
    case SHOWMAT:
        info->_switchgraph->activateAllChildren();
        break;
    case HIDEMAT:
        info->_switchgraph->deactivateAllChildren();
        break;
    case SHOW_LUACALL:
        _isLuaCallDisp = 1;
        break;
    case HIDE_LUACALL:
        _isLuaCallDisp = 0;
        break;
    case PAUSE:
        ram->_isRun = 0;
        break;
    case RESTART:
        ram->_isRun = 1;
        break;
    default:
        return 0;
    }
    return 1;
}
}
}
