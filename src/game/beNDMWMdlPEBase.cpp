#include "dw4/game/beDataObjIntList.h"
#include "dw4/game/beDataObjList.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beModelCtrlInfoRamData.h"
#include "dw4/game/ndmw/beNDMWMdlPEBase.h"
#include "dw4/game/ndmw/beNDMWMdlPEBaseInfoWork.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/ndmw/playerLists.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/maths/igMatrix44f.h"
#include <string.h>

/* The model of each status icon, and the open and loop sequences by the place in the row. A bug of the original: eight
 * statuses can stand in the row at once, and only six places have sequences. */
extern "C" {
const char *g_statusIconModelNames[12] = {
    "i_stdownic01", "i_stdownic02", "i_stdownic03", "i_stdownic04", "i_stdownic05", "i_stdownic09", "i_stdownic10",
    "i_stdownic06", "i_stdownic07", "i_stdownic08", "i_rareicon", "i_stdownic00"
};
const char *g_statusIconOpenSequences[6] = { "SQ_OPEN01", "SQ_OPEN02", "SQ_OPEN03", "SQ_OPEN04", "SQ_OPEN05", "SQ_OPEN06" };
const char *g_statusIconLoopSequences[6] = { "SQ_LOOP01", "SQ_LOOP02", "SQ_LOOP03", "SQ_LOOP04", "SQ_LOOP05", "SQ_LOOP06" };
}

/* The status icons: one per StatusName, then STATUS_ANY, shown while any of the first eight runs. */
enum { STATUS_ANY = beNDMWMdlPEBase::RARE + 1, STATUS_ICON_COUNT };
/* An enemy's own lists end before the attack delay and the resistances: METAL and REFRACT do nothing to it. */
enum { ENEMY_DOWN_COUNT = DOWN_DELAY, ENEMY_UP_COUNT = UP_FIRE };
/* SETPOISON gives a duration in frames; the poison then ticks every two seconds. */
enum { POISON_TICK_FRAMES = 120, POISON_TICK_TIME = 2000000000 };
/* METAL makes the attack delay longer: by four frames every ATTACKDELAY * 120 frames. */
enum { METAL_STEP = 4, METAL_DELAY_SCALE = 120 };

/* Timers run in nanoseconds; durations arrive in frames at 60 per second. */
static inline long long framesToTime(int frames) { return (long long)frames * 1000000000 / 60; }

namespace Gap {
namespace Bec {

/* Shows a status icon over the model: a free one opens on its display slot, one shown already moves along, starting its
 * loop anew with `restart`. The icon's ram number, -1 when none is free. */
int beNDMWMdlPEBase::showStatusIcon(beBaseInfoRam *ram, const char *iconName, int iconRamNo, int slot, bool restart)
{
    igVec3f position;
    ((beModelCtrlInfoRamData *)ram->getData("ONE"))->_node->_m.getTranslation(position);
    if (iconRamNo == -1) {
        _messenger->sendNamed("MODELCTRL", iconName, -1, "FIND_SPACE");
        if (_messenger->getObjectCount() != 0) {
            beBaseInfoRam *icon = (beBaseInfoRam *)_messenger->getObject(0);
            _messenger->selectReceivers("MODELCTRL", iconName, icon->_ramNo);
            _messenger->appendString(g_statusIconOpenSequences[slot]);
            igVec3f openPosition = position;
            _messenger->appendVec3(openPosition);
            _messenger->dispatchSelected("GENERATE");
            return icon->_ramNo;
        }
    } else {
        if (restart) {
            _messenger->sendNamed("MODELCTRL", iconName, iconRamNo, g_statusIconLoopSequences[slot]);
        }
        _messenger->selectReceivers("MODELCTRL", iconName, iconRamNo);
        igVec3f movePosition = position;
        _messenger->appendVec3(movePosition);
        igVec3f moveOffset = g_vec3Zero;
        _messenger->appendVec3(moveOffset);
        _messenger->dispatchSelected("MOVETRANS");
        return iconRamNo;
    }
    return -1;
}

/* Runs the statuses down: each has its timer, and the icons of those running stand in a row.
 * matching construct: natural, a function for what all statuses do. The lists take their value by reference, so each 0
 * and false written here is a constant of its own, and retail has one for every status. */
void beNDMWMdlPEBase::onUpdateRam(beBaseInfoRam *ram)
{
    beNDMWMdlPEBaseInfoWork *work = (beNDMWMdlPEBaseInfoWork *)((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work.p;
    if (work->_timerList == 0) return;
    if (work->_hp->_data == 0) {
        for (int i = 0; i < STATUS_ICON_COUNT; i++) {
            int iconRamNo = work->_dispRamNoList->get(i);
            if (iconRamNo != -1) _messenger->sendNamed("MODELCTRL", g_statusIconModelNames[i], iconRamNo, "SQ_ERAS");
        }
        work->_timerList->setAll(0);
        work->_dispRamNoList->setAll(-1);
        return;
    }
    if (work->_messenger == 0) work->_messenger = _messenger;
    if (work->_isOnCtrl && work->_timerList->get(POISON) != 0) {
        if (work->_isFirstList->get(POISON)) {
            ram->startTimer("POISON", POISON_TICK_TIME);
            work->_timerList->set(POISON, work->_timerList->get(POISON) - 1);
            work->_isFirstList->set(POISON, false);
        }
        if (ram->isTimerExpired("POISON")) {
            beDataObjInt *hp = work->_hp;
            int left = hp->_data - work->_poisonDamage;
            hp->_data = left >= 0 ? left : 0;
            if (work->_isPlayer) {
                _messenger->selectReceivers("METERCTRL", "hpmt", ram->_ramNo);
                _messenger->appendFloat(100.0f * (float)work->_hp->_data / (float)work->_mHp->_data);
                _messenger->dispatchSelected("SETPERCENT");
                _messenger->selectReceivers("NUMBERCTRL", "hpnm", ram->_ramNo);
                _messenger->appendInt(work->_hp->_data);
                _messenger->dispatchSelected("SETVALUE");
            }
            hp = work->_hp;
            if (hp->_data <= 0) {
                if (work->_isPlayer) {
                    onMessageText(ram, "SQ_DEAD");
                    ram->removeTimer("POISON");
                    work->_timerList->set(POISON, 0);
                } else {
                    hp->_data = 1;
                    ram->removeTimer("POISON");
                    work->_timerList->set(POISON, 0);
                }
            } else {
                work->_timerList->set(POISON, work->_timerList->get(POISON) - 1);
                if (work->_timerList->get(POISON) <= 0) {
                    ram->removeTimer("POISON");
                    work->_timerList->set(POISON, 0);
                } else {
                    ram->startTimer("POISON", POISON_TICK_TIME);
                }
            }
        }
    }
    if (work->_isOnCtrl && work->_timerList->get(SLEEP) != 0) {
        if (work->_isFirstList->get(SLEEP)) {
            ram->startTimer("SLEEP", framesToTime(work->_timerList->get(SLEEP)));
            if (!isInSequence(work, "SQ_SLEP")) onMessageText(ram, "SQ_SLEP");
            work->_isFirstList->set(SLEEP, false);
        }
        if (ram->isTimerExpired("SLEEP")) {
            onMessageText(ram, "SQ_WAIT");
            ram->removeTimer("SLEEP");
            work->_timerList->set(SLEEP, 0);
        }
    }
    if (work->_isOnCtrl && work->_timerList->get(STUN) != 0 && isInSequence(work, "SQ_STUN")) {
        if (work->_isFirstList->get(STUN)) {
            ram->startTimer("STUN", framesToTime(work->_timerList->get(STUN)));
            work->_isFirstList->set(STUN, false);
        }
        if (ram->isTimerExpired("STUN")) {
            work->_timerList->set(STUN, 0);
            ram->removeTimer("STUN");
            onMessageText(ram, "SQ_WAIT");
        }
    }
    if (work->_isOnCtrl && work->_timerList->get(BIND) != 0) {
        if (work->_isFirstList->get(BIND)) {
            ram->startTimer("BIND", framesToTime(work->_timerList->get(BIND)));
            work->_isFirstList->set(BIND, false);
        }
        if (ram->isTimerExpired("BIND")) {
            ram->removeTimer("BIND");
            work->_timerList->set(BIND, 0);
            onMessageText(ram, "SQ_WAIT");
        } else {
            int damageSeq;
            if (getDamageSeqMetaEnum()->getEnumValue(work->_seqCodeName, damageSeq) != g_resultSuccess) {
                beModelCtrlMoveObjectList *moves = work->_moveObjectList;
                int count = moves->getCount();
                for (int i = 0; i < count; i++) {
                    if (i != 1) {
                        beModelCtrlMoveObject *move = moves->get(i);
                        move->_isRun = 0;
                        move->_speed = 0;
                    }
                }
            }
        }
    }
    if (work->_isOnCtrl && work->_timerList->get(ATTACKDOWN) != 0) {
        if (work->_isFirstList->get(ATTACKDOWN)) {
            ram->startTimer("ATKDOWN", framesToTime(work->_timerList->get(ATTACKDOWN)));
            work->_isFirstList->set(ATTACKDOWN, false);
        }
        if (ram->isTimerExpired("ATKDOWN")) {
            ram->removeTimer("ATKDOWN");
            work->_timerList->set(ATTACKDOWN, 0);
            work->_downDataList->set(DOWN_SUBAYASA, 0);
            work->_downDataList->set(DOWN_CHIMEIRITSU, 0);
            work->_downDataList->set(DOWN_MAHI, 0);
            work->_downDataList->set(DOWN_KAIHIRITSU, 0);
            recalcPlayer(ram, work);
        }
    }
    if (work->_isOnCtrl && work->_timerList->get(POWERDOWN) != 0) {
        if (work->_isFirstList->get(POWERDOWN)) {
            ram->startTimer("POWDOWN", framesToTime(work->_timerList->get(POWERDOWN)));
            work->_isFirstList->set(POWERDOWN, false);
        }
        if (ram->isTimerExpired("POWDOWN")) {
            ram->removeTimer("POWDOWN");
            work->_timerList->set(POWERDOWN, 0);
            work->_downDataList->set(DOWN_TSUYOSA, 0);
            work->_downDataList->set(DOWN_MAMORI, 0);
            recalcPlayer(ram, work);
        }
    }
    if (work->_isOnCtrl && work->_timerList->get(SPEEDUP) != 0) {
        if (work->_isFirstList->get(SPEEDUP)) {
            ram->startTimer("SPEEDUP", framesToTime(work->_timerList->get(SPEEDUP)));
            work->_isFirstList->set(SPEEDUP, false);
        }
        if (ram->isTimerExpired("SPEEDUP")) {
            ram->removeTimer("SPEEDUP");
            work->_timerList->set(SPEEDUP, 0);
            work->_upDataList->set(UP_SUBAYASA, 0);
            work->_upDataList->set(UP_CHIMEIRITSU, 0);
            work->_upDataList->set(UP_MAHI, 0);
            work->_upDataList->set(UP_KAIHIRITSU, 0);
            recalcPlayer(ram, work);
        }
    }
    if (work->_isOnCtrl && work->_timerList->get(POWERUP) != 0) {
        if (work->_isFirstList->get(POWERUP)) {
            ram->startTimer("POWERUP", framesToTime(work->_timerList->get(POWERUP)));
            work->_isFirstList->set(POWERUP, false);
        }
        if (ram->isTimerExpired("POWERUP")) {
            ram->removeTimer("POWERUP");
            work->_timerList->set(POWERUP, 0);
            work->_upDataList->set(UP_TSUYOSA, 0);
            work->_upDataList->set(UP_MAMORI, 0);
            work->_upDataList->set(UP_MHP, 0);
            recalcPlayer(ram, work);
        }
    }
    if (work->_isOnCtrl && work->_timerList->get(REFRACT) != 0) {
        if (work->_isFirstList->get(REFRACT)) {
            ram->startTimer("REFRACT", framesToTime(work->_timerList->get(REFRACT)));
            work->_isFirstList->set(REFRACT, false);
        }
        if (ram->isTimerExpired("REFRACT")) {
            ram->removeTimer("REFRACT");
            work->_timerList->set(REFRACT, 0);
            work->_upDataList->set(UP_FIRE, 0);
            work->_upDataList->set(UP_ICE, 0);
            work->_upDataList->set(UP_THUNDER, 0);
            work->_upDataList->set(UP_DARK, 0);
            recalcPlayer(ram, work);
        }
    }
    if (work->_isOnCtrl && work->_timerList->get(METAL) != 0) {
        if (work->_isFirstList->get(METAL)) {
            work->_downDataList->set(DOWN_DELAY, 0);
            ram->startTimer("METAL", 0);
            work->_isFirstList->set(METAL, false);
        }
        if (ram->isTimerExpired("METAL")) {
            work->_downDataList->set(DOWN_DELAY, work->_downDataList->get(DOWN_DELAY) + METAL_STEP);
            _messenger->selectGroup("GAMERAM");
            _messenger->appendInt(ram->_ramNo);
            _messenger->dispatchSelected("GETPLAYER");
            int delay = ((beDataObjList *)_messenger->getObject(0))->searchInt("ATTACKDELAY")->_data * METAL_DELAY_SCALE;
            ram->startTimer("METAL", framesToTime(delay));
            recalcPlayer(ram, work);
        }
    }
    bool anyShown = false;
    int slot = 0;
    for (int i = 0; i < STATUS_ICON_COUNT; i++) {
        if (i == STATUS_ANY) work->_timerList->set(i, anyShown);
        if (work->_timerList->get(i) != 0) {
            int iconRamNo;
            if (i <= METAL) {
                bool moved = false;
                if (slot != work->_dispPosNoList->get(i)) {
                    work->_dispPosNoList->set(i, slot);
                    moved = true;
                }
                iconRamNo = showStatusIcon(ram, g_statusIconModelNames[i], work->_dispRamNoList->get(i), slot, moved);
                slot++;
            } else if (i != RARE) {
                iconRamNo = showStatusIcon(ram, g_statusIconModelNames[i], work->_dispRamNoList->get(i), 0, false);
            } else {
                iconRamNo = showStatusIcon(ram, g_statusIconModelNames[i], work->_dispRamNoList->get(i), work->_timerList->get(RARE) - 1, false);
            }
            work->_dispRamNoList->set(i, iconRamNo);
            if (i <= METAL) anyShown = true;
        } else {
            int iconRamNo = work->_dispRamNoList->get(i);
            if (iconRamNo != -1) {
                _messenger->sendNamed("MODELCTRL", g_statusIconModelNames[i], iconRamNo, "SQ_ERAS");
                work->_dispRamNoList->set(i, -1);
            }
        }
    }
}

/* Ends the sleep or the stun a new sequence breaks, and every icon when the model is dead. */
void beNDMWMdlPEBase::checkStatusSequence(beBaseInfoRam *ram)
{
    beNDMWMdlPEBaseInfoWork *work = (beNDMWMdlPEBaseInfoWork *)((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work.p;
    if (work->_dispRamNoList != 0) {
        if (work->_dispRamNoList->getCount() != 0 && work->_hp->_data == 0) {
            for (int i = 0; i < STATUS_ICON_COUNT; i++) {
                int iconRamNo = work->_dispRamNoList->get(i);
                if (iconRamNo != -1) _messenger->sendNamed("MODELCTRL", g_statusIconModelNames[i], iconRamNo, "SQ_ERAS");
            }
            work->_timerList->setAll(0);
            work->_dispRamNoList->setAll(-1);
            return;
        }
        if (work->_timerList->getCount() != 0) {
            if (work->_timerList->get(SLEEP) != 0 && !isInSequence(work, "SQ_SLEP")) {
                ram->removeTimer("SLEEP");
                work->_isFirstList->set(SLEEP, false);
                work->_timerList->set(SLEEP, 0);
            }
            if (work->_timerList->get(STUN) != 0) {
                if (isInSequence(work, "SQ_WAIT")) {
                    onMessageText(ram, "SQ_STUN");
                    return;
                }
                if (!isInSequence(work, "SQ_STUN")) {
                    ram->removeTimer("STUN");
                    work->_isFirstList->set(STUN, false);
                    work->_timerList->set(STUN, 0);
                    _messenger->sendNamed("MODELCTRL", g_statusIconModelNames[STUN], work->_dispRamNoList->get(STUN), "SQ_ERAS");
                }
            }
        }
    }
}

/* The values the statuses take away: the player's own record, or an enemy's zeroes. */
void beNDMWMdlPEBase::loadDownData(beBaseInfoRam *ram, beNDMWMdlPEBaseInfoWork *work)
{
    if (work->_isPlayer) {
        _messenger->pushArgContext();
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(ram->_ramNo);
        _messenger->dispatchSelected("GETPLAYER");
        work->_downDataList = ((beDataObjList *)_messenger->getObject(0))->searchIntList("DOWNDATA")->_data;
        _messenger->popArgContext();
        return;
    }
    /* an enemy starts from zeroes */
    igSmartPointer<igIntList> created = igIntList::_instantiateRefFromPool(userPool(this));
    created->setCapacity(ENEMY_DOWN_COUNT);
    created->setCount(ENEMY_DOWN_COUNT);
    created->setAll(0);
    work->_downDataList = created.p;
}

/* The values the statuses add. */
void beNDMWMdlPEBase::loadUpData(beBaseInfoRam *ram, beNDMWMdlPEBaseInfoWork *work)
{
    if (work->_isPlayer) {
        _messenger->pushArgContext();
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(ram->_ramNo);
        _messenger->dispatchSelected("GETPLAYER");
        work->_upDataList = ((beDataObjList *)_messenger->getObject(0))->searchIntList("UPDATA")->_data;
        _messenger->popArgContext();
        return;
    }
    /* an enemy starts from zeroes */
    igSmartPointer<igIntList> created = igIntList::_instantiateRefFromPool(userPool(this));
    created->setCapacity(ENEMY_UP_COUNT);
    created->setCount(ENEMY_UP_COUNT);
    created->setAll(0);
    work->_upDataList = created.p;
}

/* Has the player's values worked out again. */
void beNDMWMdlPEBase::recalcPlayer(beBaseInfoRam *ram, beNDMWMdlPEBaseInfoWork *work)
{
    if (work->_isPlayer) {
        _messenger->pushArgContext();
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(ram->_ramNo);
        _messenger->dispatchSelected("RECALCPLAYER");
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(ram->_ramNo);
        _messenger->appendInt(0);
        _messenger->dispatchSelected("ADDHP");
        _messenger->popArgContext();
    }
}

/* The status messages (MsgAction). */
bool beNDMWMdlPEBase::onPreMessage(beBaseInfoRam *ram, const char *message)
{
    beNDMWMdlPEBaseInfoWork *work = (beNDMWMdlPEBaseInfoWork *)((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work.p;
    int action = _messenger->resolveEnumValue(getMsgActionMetaEnum(), message);
    switch (action) {
    default:
        if (work != 0 && work->_dispRamNoList == 0) {
            igSmartPointer<igIntList> intList;
            igSmartPointer<igBoolList> boolList;
            intList = igIntList::_instantiateRefFromPool(userPool(this));
            work->_dispRamNoList = intList.p;
            work->_dispRamNoList->setCapacity(STATUS_ICON_COUNT);
            work->_dispRamNoList->setCount(STATUS_ICON_COUNT);
            work->_dispRamNoList->setAll(-1);
            intList = igIntList::_instantiateRefFromPool(userPool(this));
            work->_dispPosNoList = intList.p;
            work->_dispPosNoList->setCapacity(STATUS_ICON_COUNT);
            work->_dispPosNoList->setCount(STATUS_ICON_COUNT);
            work->_dispPosNoList->setAll(-1);
            intList = igIntList::_instantiateRefFromPool(userPool(this));
            work->_timerList = intList.p;
            work->_timerList->setCapacity(STATUS_ICON_COUNT);
            work->_timerList->setCount(STATUS_ICON_COUNT);
            work->_timerList->setAll(0);
            boolList = igBoolList::_instantiateRefFromPool(userPool(this));
            work->_isFirstList = boolList.p;
            work->_isFirstList->setCapacity(STATUS_ANY);
            work->_isFirstList->setCount(STATUS_ANY);
            work->_isFirstList->setAll(false);
        }
        break;
    case CHECKSTATUS:
    case CLEARSTATUS:
        break;
    case -1:
        return false;
    }
    switch (action) {
    case GETPEBASEWORK:
        if (work != 0) {
            _messenger->clearObjects();
            _messenger->appendObject(ram);
            _messenger->appendObject(work);
        }
        return true;
    case SETPOISON:
        if (work != 0) {
            int ticks = _messenger->getInt(0) / POISON_TICK_FRAMES + 1;
            work->_timerList->set(POISON, ticks);
            work->_isFirstList->set(POISON, true);
            work->_poisonDamage = _messenger->getInt(1);
            if (_messenger->getIntCount() == 3) work->_poisonEndurance = _messenger->getInt(2);
        }
        return true;
    case SETSLEEP:
        if (work != 0) {
            int frames = _messenger->getInt(0);
            work->_timerList->set(SLEEP, frames);
            work->_isFirstList->set(SLEEP, true);
        }
        return true;
    case SETSTUN:
        if (work != 0) {
            int frames = _messenger->getInt(0);
            work->_timerList->set(STUN, frames);
            work->_isFirstList->set(STUN, true);
        }
        return true;
    case SETBIND:
        if (work != 0) {
            int frames = _messenger->getInt(0);
            work->_timerList->set(BIND, frames);
            work->_isFirstList->set(BIND, true);
        }
        return true;
    case SETATTACKDOWN:
        if (work != 0) {
            work->_isFirstList->set(ATTACKDOWN, true);
            work->_timerList->set(ATTACKDOWN, _messenger->getInt(0));
            int speedDown = _messenger->getInt(1);
            int criticalDown = _messenger->getInt(2);
            int paralysisResistDown = _messenger->getInt(3);
            int evasionDown = _messenger->getInt(4);
            if (work->_downDataList == 0) loadDownData(ram, work);
            work->_downDataList->set(DOWN_SUBAYASA, speedDown);
            work->_downDataList->set(DOWN_CHIMEIRITSU, criticalDown);
            work->_downDataList->set(DOWN_MAHI, paralysisResistDown);
            work->_downDataList->set(DOWN_KAIHIRITSU, evasionDown);
            recalcPlayer(ram, work);
        }
        return true;
    case SETPOWERDOWN:
        if (work != 0) {
            work->_isFirstList->set(POWERDOWN, true);
            work->_timerList->set(POWERDOWN, _messenger->getInt(0));
            int strengthDown = _messenger->getInt(1);
            int defenseDown = _messenger->getInt(2);
            if (work->_downDataList == 0) loadDownData(ram, work);
            work->_downDataList->set(DOWN_TSUYOSA, strengthDown);
            work->_downDataList->set(DOWN_MAMORI, defenseDown);
            recalcPlayer(ram, work);
        }
        return true;
    case SETSPEEDUP:
        if (work != 0) {
            work->_isFirstList->set(SPEEDUP, true);
            work->_timerList->set(SPEEDUP, _messenger->getInt(0));
            int speedUp = _messenger->getInt(1);
            int criticalUp = _messenger->getInt(2);
            int paralysisResistUp = _messenger->getInt(3);
            int evasionUp = _messenger->getInt(4);
            if (work->_upDataList == 0) loadUpData(ram, work);
            work->_upDataList->set(UP_SUBAYASA, speedUp);
            work->_upDataList->set(UP_CHIMEIRITSU, criticalUp);
            work->_upDataList->set(UP_MAHI, paralysisResistUp);
            work->_upDataList->set(UP_KAIHIRITSU, evasionUp);
            recalcPlayer(ram, work);
        }
        return true;
    case SETPOWERUP:
        if (work != 0) {
            work->_isFirstList->set(POWERUP, true);
            work->_timerList->set(POWERUP, _messenger->getInt(0));
            int strengthUp = _messenger->getInt(1);
            int defenseUp = _messenger->getInt(2);
            int maxHpUp = _messenger->getInt(3);
            if (work->_upDataList == 0) loadUpData(ram, work);
            work->_upDataList->set(UP_TSUYOSA, strengthUp);
            work->_upDataList->set(UP_MAMORI, defenseUp);
            work->_upDataList->set(UP_MHP, maxHpUp);
            recalcPlayer(ram, work);
        }
        return true;
    case SETREFRACT:
        if (work != 0) {
            work->_isFirstList->set(REFRACT, true);
            work->_timerList->set(REFRACT, _messenger->getInt(0));
            int fireResistUp = _messenger->getInt(1);
            int iceResistUp = _messenger->getInt(2);
            int thunderResistUp = _messenger->getInt(3);
            int darkResistUp = _messenger->getInt(4);
            if (work->_upDataList == 0) loadUpData(ram, work);
            work->_upDataList->set(UP_FIRE, fireResistUp);
            work->_upDataList->set(UP_ICE, iceResistUp);
            work->_upDataList->set(UP_THUNDER, thunderResistUp);
            work->_upDataList->set(UP_DARK, darkResistUp);
            recalcPlayer(ram, work);
        }
        return true;
    case SETMETAL:
        if (work != 0) {
            work->_isFirstList->set(METAL, true);
            work->_timerList->set(METAL, 1);
            if (work->_downDataList == 0) loadDownData(ram, work);
        }
        return true;
    case CLEARMETAL:
        /* A bug of the original: the player is not recalculated as in every other case, so its attacks stay slowed until
         * something else recalculates it. */
        if (work != 0) {
            work->_isFirstList->set(METAL, false);
            work->_timerList->set(METAL, 0);
            if (work->_downDataList != 0) {
                work->_downDataList->set(DOWN_DELAY, 0);
            }
        }
        return true;
    case SETRAREICON:
        if (work != 0) {
            work->_isFirstList->set(RARE, true);
            work->_timerList->set(RARE, _messenger->getInt(0));
        }
        return true;
    case CHECKSTATUS: {
        bool running = false;
        if (work != 0 && work->_dispRamNoList != 0 && work->_timerList != 0) {
            int status;
            const char *name = _messenger->getString(0);
            if (getStatusNameMetaEnum()->getEnumValue(name, status) == g_resultSuccess && work->_timerList->get(status) != 0) running = true;
        }
        _messenger->appendBool(running);
        return true;
    }
    case ALLCLEARSTATUS:
        if (work != 0 && work->_dispRamNoList != 0) {
            ram->removeTimer("POISON");
            work->_isFirstList->set(POISON, false);
            work->_timerList->set(POISON, 0);
            ram->removeTimer("ATKDOWN");
            work->_isFirstList->set(ATTACKDOWN, false);
            work->_timerList->set(ATTACKDOWN, 0);
            ram->removeTimer("POWDOWN");
            work->_isFirstList->set(POWERDOWN, false);
            work->_timerList->set(POWERDOWN, 0);
            ram->removeTimer("SPEEDUP");
            work->_isFirstList->set(SPEEDUP, false);
            work->_timerList->set(SPEEDUP, 0);
            ram->removeTimer("POWERUP");
            work->_isFirstList->set(POWERUP, false);
            work->_timerList->set(POWERUP, 0);
            ram->removeTimer("REFRACT");
            work->_isFirstList->set(REFRACT, false);
            work->_timerList->set(REFRACT, 0);
            if (work->_upDataList != 0) { work->_upDataList->setAll(0); }
            if (work->_downDataList != 0) { work->_downDataList->setAll(0); }
            if (work->_upDataList != 0 || work->_downDataList != 0) recalcPlayer(ram, work);
        }
        /* ALLCLEARSTATUS goes on to clear what CLEARSTATUS clears */
    case CLEARSTATUS:
        if (work != 0 && work->_dispRamNoList != 0) {
            ram->removeTimer("SLEEP");
            work->_isFirstList->set(SLEEP, false);
            work->_timerList->set(SLEEP, 0);
            ram->removeTimer("STUN");
            work->_isFirstList->set(STUN, false);
            work->_timerList->set(STUN, 0);
            ram->removeTimer("BIND");
            work->_isFirstList->set(BIND, false);
            work->_timerList->set(BIND, 0);
            onMessageText(ram, "SQ_WAIT");
        }
        return true;
    default:
        return false;
    }
}

/* Ends the player's raised and lowered values and takes the status icons off. */
void beNDMWMdlPEBaseInfoWork::userRelease()
{
    if (_messenger != 0 && _dispRamNoList != 0) {
        if (_isPlayer) {
            igIntList *up = _upDataList;
            if (up != 0) up->setAll(0);
            igIntList *down = _downDataList;
            if (down != 0) down->setAll(0);
        }
        for (int i = 0; i < STATUS_ICON_COUNT; i++) {
            int iconRamNo = _dispRamNoList->get(i);
            if (iconRamNo != -1) {
                _messenger->sendNamed("MODELCTRL", g_statusIconModelNames[i], iconRamNo, "SQ_ERAS");
            }
        }
        _dispRamNoList = 0;
        _dispPosNoList = 0;
        _timerList = 0;
        _isFirstList = 0;
    }
    igObject::userRelease();
}

bool beNDMWMdlPEBaseInfoWork::isPoisoned()
{
    if (_timerList == 0 || _timerList->get(beNDMWMdlPEBase::POISON) == 0) {
        return false;
    }
    return true;
}

void beNDMWMdlPEBaseInfoWork::curePoison(beBaseInfoRam *ram)
{
    ram->removeTimer("POISON");
    _timerList->set(beNDMWMdlPEBase::POISON, 0);
}
}
}
