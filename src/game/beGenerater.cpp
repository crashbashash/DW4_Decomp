#include "dw4/game/beDataBase.h"
#include "dw4/game/beDataObjInt.h"
#include "dw4/game/beDataObjList.h"
#include "dw4/game/beGenerater.h"
#include "dw4/game/beGeneraterInfo.h"
#include "dw4/game/beGeneraterInfoRam.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beSystem.h"
#include "dw4/game/beTargetObj.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/be.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igObject.h"
#include <string.h>
#include "dw4/support/emptyString.h"
#include "dw4/game/stateSteps.h"
#include "dw4/maths/igMath.h"
#include "dw4/game/receivers.h"

/* The generator data the ram plays: its entry in the parent info's data list. */
static inline beGeneraterData *dataOf(beGeneraterInfoRam *geneRam)
{
    return ((beGeneraterInfo *)geneRam->_parentInfo)->_dataList_->get(geneRam->_ramNo);
}

namespace Gap {
namespace Bec {

/* What a running generator does, in _st1. */
enum { WAIT_FOR_START, SPAWN_FIRST, REFILL, WAIT_FOR_LAST };

void beGenerater::prepare() {
    if (_luaManager == 0) {
        _luaManager = (beLua *)_insight->getManagerByType(beLua::getClassMeta());
    }
}

igMetaObject *beGenerater::getInfoMeta()
{
    return beGeneraterInfo::getClassMeta();
}

void beGenerater::onAddRam(beBaseInfoRam *ramArg) {
    beGeneraterInfoRam *ram = (beGeneraterInfoRam *)ramArg;
    const char *name = ram->_parentInfo->_name;
    int ramNo = ram->_ramNo;
    _messenger->registerReceiver(ram, "GENERATER", name ? name : emptyString, ramNo);
}

/* Sends FIND_SPACE for each enemy still to spawn and GENERATE to the model that answers, at the next spawn point;
 * returns how many it spawned. */
int beGenerater::spawnEnemies(beBaseInfoRam *ram, int count)
{
    beGeneraterInfoRam *geneRam = (beGeneraterInfoRam *)ram;
    if (count <= 0) {
        return 0;
    }
    beGeneraterInfoWork *work = geneRam->_work;
    int spawned = 0;
    beGeneraterData *data = dataOf(geneRam);
    int point = work->_genePoint;
    int pointCount = data->_genePosList->getCount();
    do {
        _messenger->sendNamed("MODELCTRL", work->_geneEnemyName, -1, "FIND_SPACE");
        if (_messenger->getObjectCount() == 0) {
            break;
        }
        beBaseInfoRam *enemyRam = (beBaseInfoRam *)_messenger->getObject(0);
        work->_enemyRamList->append(enemyRam);
        _messenger->selectReceivers("MODELCTRL", work->_geneEnemyName, enemyRam->_ramNo);
        igVec3f position;
        if (data->_genePosIsGlobal) {
            position = data->_genePosList->get(point);
        } else {
            igVec3f relative = data->_genePosList->get(point);
            for (int axis = 0; axis < 3; axis++) {
                position[axis] = relative[axis] + data->getPos()[axis];
            }
        }
        float degrees = igRadiansToDegreesf(data->_geneRotYRadianList->get(point));
        const char *sequence = data->_geneEnemySeq == 0 ? "SQ_ENTR" : data->_geneEnemySeq.p;
        _messenger->appendVec3(igVec3f(position));
        _messenger->appendVec3(igVec3f(0.0f, degrees, 0.0f));
        _messenger->appendString(sequence);
        _messenger->appendInt(work->_geneEnemyRecNo);
        _messenger->appendInt(work->_geneEnemyMHp);
        _messenger->dispatchSelected("GENERATE");
        point++;
        spawned++;
        if (point == pointCount) {
            point = 0;
        }
        work->_genePoint = point;
    } while (count == -1 || --count != 0);
    return spawned;
}

/* The item categories of the database and the model each one drops as; 0 takes the item record's own MODEL. */
static const char *g_itemDropCategories[] = {
    "conItem", 0,
    "insItem", 0,
    "impItem", "g_000key",
    "weapon", "g_000weapon",
    "armor1", "g_000armor",
    "armor2", "g_000armor",
    "abChip", "g_000access",
    0, 0,
};

/* The rates of a drop list are parts of this whole. */
enum { RATE_WHOLE = 10000 };

/* Rolls the item drop of every enemy that has died since the last call and removes it from the live list. The list depends on the number of
 * players and the difficulty; the last enemy of the last wave has one of its own. The rates are taken off the roll one after the other; when
 * they do not use it up nothing drops, unless PERFECTDROP has it rolled again until something does. */
void beGenerater::dropItemsForDead(beBaseInfoRam *ram, bool lastWave)
{
    beGeneraterInfoRam *geneRam = (beGeneraterInfoRam *)ram;
    beGeneraterInfoWork *work = geneRam->_work;
    bool dropped;
    int count = work->_enemyRamList->getCount();
    for (int index = 0; index < count; index++) {
        if (!work->_enemyRamList->get(index)->_isRun) {
            beBaseInfoRam *enemyRam = work->_enemyRamList->get(index);
            beGeneraterData *data = dataOf(geneRam);
            _messenger->sendNamed("MODELCTRL", work->_geneEnemyName, enemyRam->_ramNo, "GETMATRIX_ALL");
            igMatrix44f matrix = _messenger->getMatrix(0);
            igVec3f position;
            matrix.getTranslation(position);
            _messenger->sendGroup("GAMERAM", "GETCOMMON");
            int difficulty = ((beDataObjList *)_messenger->getObject(0))->searchInt("DIFFICULTY")->_data;
            int playerIndex = work->_playerCount - 1;
            beGeneraterPlayerData *playerData = data->_playerDataList->get(playerIndex);
            beGeneraterItemData *items;
            if (lastWave && count == 1) {
                items = playerData->_itemLastDataList->get(difficulty);
            } else {
                items = playerData->_itemDataList->get(difficulty);
            }
            int dropCount = items->_dataList->getCount();
            if (dropCount != 0) {
                do {
                    dropped = false;
                    unsigned int roll = _system->_random->getNumber() % RATE_WHOLE;
                    for (int i = 0; i < dropCount; i++) {
                        beGeneraterItemDataOne *drop = items->_dataList->get(i);
                        roll -= drop->_rate;
                        if ((int)roll <= 0) {
                            const char *category = drop->getName();
                            int itemId = drop->_id;
                            _messenger->sendNamed("DATABASE", category, 0, "GETDATABASE");
                            beDataBase *database = (beDataBase *)_messenger->getObject(0);
                            for (int k = 0;; k += 2) {
                                const char *entry = g_itemDropCategories[k];
                                if (entry == 0) {
                                    break;
                                }
                                if (strcmp(entry, category) == 0) {
                                    const char *model = g_itemDropCategories[k + 1] ? g_itemDropCategories[k + 1] : database->getRecordString(itemId, "MODEL");
                                    _messenger->selectReceivers("MODELCTRL", model, IDLE_RAM);
                                    _messenger->appendVec3(igVec3f(position));
                                    _messenger->appendInt(itemId);
                                    _messenger->appendInt(k / 2);
                                    _messenger->dispatchSelected("GENERATE");
                                    dropped = true;
                                    break;
                                }
                            }
                            break;
                        }
                    }
                } while (!dropped && _isPerfectDrop);
            }
            work->_enemyRamList->remove(index);
            count--;
            index--;
        }
    }
}

/* The enemy record the generator spawns. */
static inline int enemyRecNo(beGeneraterInfoRam *geneRam)
{
    return dataOf(geneRam)->_geneEnemyId;
}

/* Looks up enemy record `recNo` in the enemy database and copies its model and maximum HP into the work. */
static inline void setGeneEnemy(beGenerater *self, igSmartPointer<beGeneraterInfoWork> &work, int recNo)
{
    self->_messenger->sendNamed("DATABASE", "enemy", 0, "GETDATABASE");
    beDataBase *database = (beDataBase *)self->_messenger->getObject(0);
    work->_geneEnemyRecNo = recNo;
    work->setGeneEnemyName(database->getRecordString(recNo, "MODEL"));
    int maxHp = database->getRecordInt(recNo, "HPMAX");
    work->_geneEnemyMHp = maxHp;
}

/* Frames at 60 per second, as timer nanoseconds. */
static inline long long framesToTime(const float frames)
{
    return (long long)(1e9f * frames / 60.0f);
}

/* Spawns `count` enemies and counts them off the generator's remainder; true when none are left. */
static inline bool spawnRemaining(beGenerater *self, beBaseInfoRam *ram, beGeneraterInfoWork *work, int count)
{
    work->_nokoriKazu -= self->spawnEnemies(ram, count);
    return work->_nokoriKazu <= 0;
}

void beGenerater::updateRam(beBaseInfoRam *ramArg)
{
    beGeneraterInfoRam *geneRam = (beGeneraterInfoRam *)ramArg;
    if (!geneRam->_isRun) {
        return;
    }
    if (geneRam->_work == 0) {
        _messenger->sendGroup("PLAYER", "GETMATRIX");
        int playerCount = _messenger->getMatrixCount();
        if (playerCount == 0) {
            return;
        }
        igSmartPointer<beGeneraterInfoWork> created = beGeneraterInfoWork::_instantiateRefFromPool(userPool(this));
        created->_playerCount = playerCount;
        geneRam->_work = created;
        setGeneEnemy(this, created, enemyRecNo(geneRam));
    }
    beGeneraterInfoWork *work = geneRam->_work;
    beGeneraterData *data = dataOf(geneRam);
    beGeneraterPlayerData *playerData = data->_playerDataList->get(work->_playerCount - 1);
    if (work->_isFreeze || work->_isSystemFreeze) {
        dropItemsForDead(ramArg, false);
        return;
    }
    switch (geneRam->_st1) {
    case WAIT_FOR_START: {
        bool ready = false;
        switch (*data->_startModeStr) {
        case 'd': /* at once */
            ready = true;
            break;
        case 't': /* after a time */
            if (geneRam->hasTimer("BOOT_TIMER") == false) {
                geneRam->startTimer("BOOT_TIMER", framesToTime(data->_startData));
            } else if (geneRam->isTimerExpired("BOOT_TIMER")) {
                ready = true;
                geneRam->removeTimer("BOOT_TIMER");
            }
            break;
        case 'r': { /* when a player is near */
            igMatrix44f matrix;
            matrix.setTranslation(data->_pos);
            if (beTargetObj::selectTarget(matrix, "PLAYER", "NEAR") != 0) {
                float range = data->_startData;
                if (beTargetObj::getTargetDistanceSq() <= range) {
                    ready = true;
                }
            }
            break;
        }
        }
        if (ready == false) {
            return;
        }
        nextStep(geneRam);
    }
    /* fall through */
    case SPAWN_FIRST:
        {
            int total = playerData->_geneCount;
            work->_nokoriKazu = total - spawnEnemies(ramArg, playerData->_geneMaxCount);
        }
        nextStep(geneRam);
        if (work->_nokoriKazu <= 0) {
            nextStep(geneRam);
            return;
        }
        switch (*data->_fillModeStr) {
        case 't':
            geneRam->startTimer("GENE_TIMER", framesToTime(data->_fillData));
            break;
        }
        break;
    case REFILL:
        dropItemsForDead(ramArg, false);
        switch (*data->_fillModeStr) {
        case 'w': /* a new wave when all are gone */
            if (work->_enemyRamList->getCount() == 0) {
                int remaining = work->_nokoriKazu;
                int wave = playerData->_geneMaxCount;
                if (spawnRemaining(this, ramArg, work, remaining < wave ? remaining : wave)) {
                    nextStep(geneRam);
                    return;
                }
            }
            break;
        case 'a': /* one for each that is gone */
            if (work->_enemyRamList.p->_count != playerData->_geneMaxCount) {
                if (spawnRemaining(this, ramArg, work, 1)) {
                    nextStep(geneRam);
                    return;
                }
            }
            break;
        case 't': /* one at a time, by the clock */
            if (geneRam->isTimerExpired("GENE_TIMER")) {
                if (spawnRemaining(this, ramArg, work, 1)) {
                    nextStep(geneRam);
                    geneRam->removeTimer("GENE_TIMER");
                    return;
                }
                geneRam->startTimer("GENE_TIMER", framesToTime(data->_fillData));
                return;
            }
            break;
        }
        break;
    case WAIT_FOR_LAST:
        dropItemsForDead(ramArg, true);
        if (work->_enemyRamList->getCount() == 0) {
            if (data->_callLua != 0) {
                g_mdlEntity = 0;
                _luaManager->runNamedChunk(data->_callLua, 0);
            }
            geneRam->_isRun = false;
            geneRam->_work = 0;
            setState(geneRam, 1);
        }
        break;
    }
}

/* Script messages. A generator name as the first argument leaves out all others. STOP and START halt and go on (START also begins one that has
 * not run), ONFREEZE and OFFREEZE do so for the whole game. STOPREVERS halts, takes the living enemies away and counts them as still to come.
 * RESET ends a generator as if it had never run; RESTART begins it anew. */
bool beGenerater::onMessageText(beBaseInfoRam *ram, const char *message)
{
    beGeneraterInfoRam *geneRam = (beGeneraterInfoRam *)ram;
    beGeneraterInfoWork *work = geneRam->_work;
    beGeneraterData *data = dataOf(geneRam);
    if (_messenger->getStringCount() != 0) {
        if (strcmp(_messenger->getString(0), data->getName()) != 0) {
            return true;
        }
    }
    switch (_messenger->resolveEnumValue(getMsgActionMetaEnum(), message)) {
    case STOP:
        if (work != 0) {
            work->_isFreeze = true;
        }
        break;
    case START:
        if (work == 0) {
            if (geneRam->_st0 == 0) {
                geneRam->_isRun = true;
            }
        } else {
            work->_isFreeze = false;
        }
        break;
    case ONFREEZE:
        if (work != 0) {
            work->_isSystemFreeze = true;
        }
        break;
    case OFFREEZE:
        if (work != 0) {
            work->_isSystemFreeze = false;
        }
        break;
    case STOPREVERS:
        if (work != 0) {
            work->_isFreeze = true;
            int count = work->_enemyRamList->getCount();
            for (int i = 0; i < count; i++) {
                _messenger->pushArgContext();
                beBaseInfoRam *enemyRam = work->_enemyRamList->get(i);
                int ramNo = enemyRam->_ramNo;
                const char *parentName = enemyRam->_parentInfo->getName();
                _messenger->sendNamed("MODELCTRL", parentName, ramNo, "SQ_ERAS");
                _messenger->popArgContext();
            }
            work->_enemyRamList->removeAll();
            work->_enemyRamList->setCapacity(0);
            work->_nokoriKazu = count + work->getNokoriKazu();
            if (work->_nokoriKazu != 0 && geneRam->_st1 == WAIT_FOR_LAST) {
                setStep(geneRam, REFILL);
            }
        }
        break;
    case RESET: {
        geneRam->_isRun = false;
        geneRam->_work = 0;
        setState(geneRam, 0);
        break;
    }
    case RESTART: {
        geneRam->_isRun = true;
        geneRam->_work = 0;
        setStep(geneRam, WAIT_FOR_START);
        break;
    }
    case PERFECTDROP:
        if (_messenger->getInt(0) == 0) {
            _isPerfectDrop = false;
        } else {
            _isPerfectDrop = true;
        }
        break;
    }
    return true;
}
}
}
