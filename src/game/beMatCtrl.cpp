/* beMatCtrl: the material controller. Each update marks, per material, which players stand inside one
 * of its boxes (a player bit in an igIntList element) and runs the material's Lua script when a
 * player's bit changes; the Lua MAT bindings read the current and previous masks of the material whose
 * script is running. The MATCTRL messages show or hide a material's switch graph, toggle the Lua call
 * trace and pause or restart a RAM. */
#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/ndmw/listSet.h"
#include "dw4/core/igTDataList.h"
#include "dw4/game/beMatCtrl.h"
#include "dw4/game/be.h"
#include "dw4/core/igDataLists.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igObject.h"
#include <stdio.h>

/* beMatCtrl_GetPlayerMatStat results. */
enum PlayerMatStat { MATSTAT_OUTSIDE, MATSTAT_LEAVE, MATSTAT_ENTER, MATSTAT_STAY };

#define PLAYER_MAX 4

/* The Shift-JIS marks of the Lua call trace. */
#define MARK_YES "\x81\x9b" /* ○ */
#define MARK_NO "\x81~"     /* × */
#define MARK_NONE "\x81|"   /* － */

/* The trace's rows for each player: on the material, rode on it, rode off it. */
enum TraceRow { TRACE_ON, TRACE_RIDE, TRACE_RIDE_OFF, TRACE_ROWS };

#include "dw4/support/emptyString.h"

/* The mask lists' memory is addressed by byte offset: the queries scale the running material's index
 * once and read both lists at that offset. */
static inline int MaskAt(const igIntList *masks, int offset) {
    return *(const int *)((const char *)masks->_data + offset);
}

static inline bool HasPlayer(int mask, int bit) {
    return bit == (bit & mask);
}

namespace Gap {
namespace Bec {

bool beMatCtrl::isPlayer() {
    bool onMaterial = false;
    if (MaskAt(_wkMatOnList.p, _wkChkMat * sizeof(int)) != 0) {
        onMaterial = true;
    }
    return onMaterial;
}

bool beMatCtrl::isAllPlayer() {
    bool all = true;
    for (int player = 0; player < PLAYER_MAX; player++) {
        if (_wkPlExist[player] != 0) {
            int bit = 1 << player;
            if (!HasPlayer(MaskAt(_wkMatOnList.p, _wkChkMat * sizeof(int)), bit)) {
                all = false;
                break;
            }
        }
    }
    return all;
}

int beMatCtrl::getPlayerNo() {
    for (int player = 0; player < PLAYER_MAX; player++) {
        if (_wkPlExist[player] != 0) {
            int offset = _wkChkMat * sizeof(int);
            int bit = 1 << player;
            if (HasPlayer(MaskAt(_wkMatOnList.p, offset), bit) && !HasPlayer(MaskAt(_wkMatOldOnList.p, offset), bit)) return player;
        }
    }
    return 0;
}

bool beMatCtrl::isRidePlayer(int player) {
    int offset = _wkChkMat * sizeof(int);
    int bit = 1 << player;
    if (HasPlayer(MaskAt(_wkMatOnList.p, offset), bit) && !HasPlayer(MaskAt(_wkMatOldOnList.p, offset), bit)) {
        return true;
    }
    return false;
}

bool beMatCtrl::isRideOffPlayer(int player) {
    int offset = _wkChkMat * sizeof(int);
    int bit = 1 << player;
    if (!HasPlayer(MaskAt(_wkMatOnList.p, offset), bit) && HasPlayer(MaskAt(_wkMatOldOnList.p, offset), bit)) {
        return true;
    }
    return false;
}

/* Asks the update to set the running material's run flag once its script returns. */
void beMatCtrl::setRun(bool run) {
    _wkChgFlagNO = _wkChkMat;
    _wkChgFlag = run;
}

int beMatCtrl::getPlayerMatStat(int player) {
    int bit;
    int offset;
    bool wasOn;
    int isOn;
    int stat;
    offset = _wkChkMat * sizeof(int);
    bit = 1 << player;
    wasOn = bit == (bit & MaskAt(_wkMatOldOnList.p, offset));
    isOn = bit == (bit & MaskAt(_wkMatOnList.p, offset));
    stat = MATSTAT_OUTSIDE;
    if (isOn == 1 && wasOn == 1) stat = MATSTAT_STAY;
    else if (isOn == 1 && wasOn != 1) stat = MATSTAT_ENTER;
    else if (isOn != 1 && wasOn == 1) stat = MATSTAT_LEAVE;
    else if (isOn != 1 && wasOn != 1) stat = MATSTAT_OUTSIDE;
    return stat;
}
}
}

/* Empties a published mask list and drops the controller's reference to it. */
static inline void DropMaskList(igSmartPointer<igIntList> &masks) {
    if (masks != 0) {
        masks->_count = 0;
        masks = 0;
    }
}

namespace Gap {
namespace Bec {

void beMatCtrl::prepare() {
    _lua = (beLua *)(_insight->getManagerByType(beLua::getClassMeta()));
    DropMaskList(_wkMatOnList);
    DropMaskList(_wkMatOldOnList);
}

igMetaObject *beMatCtrl::getInfoMeta() {
    return beMatCtrlInfo::getClassMeta();
}

void beMatCtrl::onAddRam(beBaseInfoRam *ramArg) {
    beMatCtrlInfoRam *ram = (beMatCtrlInfoRam *)ramArg;
    _messenger->registerReceiver(ram, "MATCTRL", 0, -1);
}
}
}

static inline beMatCtrlSearch *SearchNode(beMatCtrlSearchList *nodes, int i) {
    return nodes->get(i);
}

namespace Gap {
namespace Bec {

/* Sets the player's bit in the mask of every material whose box holds the point. A node whose X range
 * misses the point skips its subtree; a node with material -1 only groups its members. */
void beMatCtrl::markContacts(igIntList *masks, beMatCtrlSearchList *nodes, int player, float *point, beMatCtrlDataList *materials) {
    int count = nodes->_count;
    int i;
    if (count != 0) {
        for (i = 0; i < count; i++) {
            float pointX = *point;
            beMatCtrlSearch *node = SearchNode(nodes, i);
            if (node->_minX <= pointX && !(node->_maxX < pointX)) {
                int material = node->_matNO;
                if (material != -1) {
                    beMatCtrlData *data = materials->get(material);
                    if (igAABox::igAABoxContainsVec(data->_chkBox, *(const igVec3f *)point) == IG_MATH_CONTAINMENT_RESULTS_ALL) {
                        int *mask = (int *)masks->_data;
                        int marked = mask[material];
                        int maskCount = masks->_count;
                        marked |= (1 << player);
                        if (maskCount != 0 && material >= 0 && material < maskCount) mask[material] = marked;
                    }
                }
                markContacts(masks, SearchNode(nodes, i)->_memberList, player, point, materials);
            }
        }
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
    return (unsigned char *)work->_runFlagList->_data;
}

static inline void SetState(beMatCtrlInfoRam *ram, int state) {
    ram->_st0 = state;
    ram->_st3 = 0;
    ram->_st2 = 0;
    ram->_st1 = 0;
}

namespace Gap {
namespace Bec {

/* The first update of a RAM creates its work: the current and previous mask lists and the run flag of
 * every material. Later updates rebuild the current masks from the players' positions, publish both
 * lists and run the script of each running material on which a player's bit changed; the lists then
 * swap, so this update's masks are the next one's previous masks. */
void beMatCtrl::updateRam(beBaseInfoRam *ramArg) {
    beMatCtrlInfoRam *ram = (beMatCtrlInfoRam *)ramArg;
    if (ram->_isRun != 0) {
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
            int materialCount = info->_dataList_.p->_count;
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
            for (int player = 0; player < PLAYER_MAX; player++) _wkPlExist[player] = 0;
            SetState(ram, 1);
            return;
        }
        }
        igVec3f point;
        char chunk[32];
        char trace[TRACE_ROWS][PLAYER_MAX][16];
        igSmartPointer<igIntList> current(MaskListAt(work, 0), kRetainReference);
        igSmartPointer<igIntList> previous(MaskListAt(work, 1), kRetainReference);
        current->setAll(0);
        _messenger->sendGroup("PLAYER", "GETMATRIX");
        int resultCount = _messenger->getMatrixCount();
        for (int player = 0; player < PLAYER_MAX; player++) {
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
            if (_wkPlExist[player] != 0) {
                igMatrix44f matrix = _messenger->getMatrix(i);
                matrix.getTranslation(point);
                markContacts(current.p, info->_search, player, point.vec, info->_dataList_);
            }
        }
        int materialCount = info->_dataList_.p->_count;
        _wkMatOnList = current;
        _wkMatOldOnList = previous;
        for (int material = 0; material < materialCount; material++) {
            unsigned char *runFlags = RunFlags(work);
            if (runFlags[material] != 0) {
                for (int bit = 0; bit < PLAYER_MAX; bit++) {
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
                            for (int p = 0; p < PLAYER_MAX; p++) {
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

bool beMatCtrl::onMessage(beBaseInfoRam *ram, beMessengerWork *message) {    beMatCtrlInfo *info = (beMatCtrlInfo *)ram->_parentInfo;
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
