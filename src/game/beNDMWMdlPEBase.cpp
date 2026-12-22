#include "dw4/support/reflected.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/game/beDBManager.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/ndmw/beNDMWMdlPEBaseInfoWork.h"
#include "dw4/game/ndmw/beNDMWMdlPlayerInfoWork.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/maths/igMatrix44f.h"
#include <string.h>

/* Per status icon: its model, and the open and loop sequences by display slot. */
extern "C" {
const char *g_statusIconModelNames[12] = { "i_stdownic01", "i_stdownic02", "i_stdownic03", "i_stdownic04", "i_stdownic05", "i_stdownic09", "i_stdownic10", "i_stdownic06", "i_stdownic07", "i_stdownic08", "i_rareicon", "i_stdownic00" };
const char *g_statusIconOpenSequences[6] = { "SQ_OPEN01", "SQ_OPEN02", "SQ_OPEN03", "SQ_OPEN04", "SQ_OPEN05", "SQ_OPEN06" };
const char *g_statusIconLoopSequences[6] = { "SQ_LOOP01", "SQ_LOOP02", "SQ_LOOP03", "SQ_LOOP04", "SQ_LOOP05", "SQ_LOOP06" };
}

/* The StatusName enum: one timer, first-tick flag and icon per status. STATUS_ANY is the icon shown
 * while any of the first eight runs. */
enum {
    STATUS_POISON, STATUS_ATTACKDOWN, STATUS_POWERDOWN, STATUS_BIND, STATUS_REFRACT, STATUS_SPEEDUP,
    STATUS_POWERUP, STATUS_METAL, STATUS_SLEEP, STATUS_STUN, STATUS_RARE, STATUS_ANY, STATUS_ICON_COUNT
};
/* The MsgAction enum: the messages the status handler answers. */
enum {
    MSG_SETPOISON, MSG_SETSLEEP, MSG_SETSTUN, MSG_SETBIND, MSG_SETATTACKDOWN, MSG_SETPOWERDOWN,
    MSG_SETRAREICON, MSG_SETSPEEDUP, MSG_SETPOWERUP, MSG_SETREFRACT, MSG_SETMETAL, MSG_CLEARMETAL,
    MSG_CHECKSTATUS, MSG_CLEARSTATUS, MSG_ALLCLEARSTATUS, MSG_GETPEBASEWORK
};
/* Ranges of the down and up data lists each status fills. */
enum { DOWN_ATTACK = 0, DOWN_POWER = 4, DOWN_METAL = 6, DOWN_DATA_COUNT = 6, UP_SPEED = 0, UP_POWER = 4, UP_REFRACT = 7, UP_DATA_COUNT = 7 };
/* SETPOISON gives a duration in frames; the poison then ticks every two seconds. */
enum { POISON_TICK_FRAMES = 120, POISON_TICK_TIME = 2000000000 };
/* METAL raises its down-data entry by four every ATTACKDELAY * 120 frames. */
enum { METAL_STEP = 4, METAL_DELAY_SCALE = 120 };

/* Timers run in nanoseconds; durations arrive in frames at 60 per second. */
static inline long long framesToTime(int frames) { return (long long)frames * 1000000000 / 60; }

namespace Gap {
namespace Bec {

/* Shows a status icon over the model: a free one opens on its display slot, one shown already moves along, starting its
 * loop anew with `restart`. The icon's ram number, -1 when none is free. */
int beNDMWMdlPEBase::showStatusIcon(beBaseInfoRam *ram, const char *iconName, int iconRamNo, int slot, bool restart)
{
    beBaseInfoRam *icon;
    igVec3f position, openPosition, movePosition, moveOffset;
    igMatrix44f_GetTranslation(((beModelCtrlInfoRamData *)ram->getData("ONE"))->_node->_m.m, position.vec);
    if (iconRamNo == -1) {
        _messenger->sendNamed("MODELCTRL", iconName, -1, "FIND_SPACE");
        if (_messenger->getObjectCount() == 0) goto fail;
        icon = (beBaseInfoRam *)_messenger->getObject(0);
        _messenger->selectReceivers("MODELCTRL", iconName, icon->_ramNo);
        _messenger->appendString(g_statusIconOpenSequences[slot]);
        openPosition = position;
        _messenger->appendVec3(openPosition);
        _messenger->dispatchSelected("GENERATE");
        return icon->_ramNo;
    }
    if (restart) {
        _messenger->sendNamed("MODELCTRL", iconName, iconRamNo, g_statusIconLoopSequences[slot]);
    }
    _messenger->selectReceivers("MODELCTRL", iconName, iconRamNo);
    movePosition = position;
    _messenger->appendVec3(movePosition);
    moveOffset = g_vec3Zero;
    _messenger->appendVec3(moveOffset);
    _messenger->dispatchSelected("MOVETRANS");
    return iconRamNo;
fail:
    return -1;
}

/* Runs the statuses down: each has its timer, and the icons of those running stand in a row. */
void beNDMWMdlPEBase::onUpdateRam(beBaseInfoRam *ram)
{
    beNDMWMdlPEBaseInfoWork *work;
    int damageSeq;
    work = (beNDMWMdlPEBaseInfoWork *)((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work.p;
    if (work->_timerList != 0) {
        if (work->_hp->_data == 0) {
            int i;
            for (i = 0; i < STATUS_ICON_COUNT; i++) {
                int iconRamNo = work->_dispRamNoList->get(i);
                if (iconRamNo != -1) _messenger->sendNamed("MODELCTRL", g_statusIconModelNames[i], iconRamNo, "SQ_ERAS");
            }
            work->_timerList->setAll(0);
            work->_dispRamNoList->setAll(-1);
            return;
        }
        if (work->_messenger == 0) work->_messenger = _messenger;
        if (work->_isOnCtrl && work->_timerList->get(STATUS_POISON) != 0) {
            if (work->_isFirstList->get(STATUS_POISON)) {
                ram->startTimer("POISON", POISON_TICK_TIME);
                {
                    int ticks = work->_timerList->get(STATUS_POISON) - 1;
                    work->_timerList->set(STATUS_POISON, ticks);
                }
                work->_isFirstList->set(STATUS_POISON, false);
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
                        work->_timerList->set(STATUS_POISON, 0);
                    } else {
                        hp->_data = 1;
                        ram->removeTimer("POISON");
                        work->_timerList->set(STATUS_POISON, 0);
                    }
                } else {
                    int ticks = work->_timerList->get(STATUS_POISON) - 1;
                    work->_timerList->set(STATUS_POISON, ticks);
                    if (work->_timerList->get(STATUS_POISON) <= 0) {
                        ram->removeTimer("POISON");
                        work->_timerList->set(STATUS_POISON, 0);
                    } else {
                        ram->startTimer("POISON", POISON_TICK_TIME);
                    }
                }
            }
        }
        if (work->_isOnCtrl && work->_timerList->get(STATUS_SLEEP) != 0) {
            if (work->_isFirstList->get(STATUS_SLEEP)) {
                ram->startTimer("SLEEP", framesToTime(work->_timerList->get(STATUS_SLEEP)));
                if (strcmp(work->_seqCodeName, "SQ_SLEP") != 0) onMessageText(ram, "SQ_SLEP");
                work->_isFirstList->set(STATUS_SLEEP, false);
            }
            if (ram->isTimerExpired("SLEEP")) {
                onMessageText(ram, "SQ_WAIT");
                ram->removeTimer("SLEEP");
                work->_timerList->set(STATUS_SLEEP, 0);
            }
        }
        if (work->_isOnCtrl && work->_timerList->get(STATUS_STUN) != 0 && strcmp(work->_seqCodeName, "SQ_STUN") == 0) {
            if (work->_isFirstList->get(STATUS_STUN)) {
                ram->startTimer("STUN", framesToTime(work->_timerList->get(STATUS_STUN)));
                work->_isFirstList->set(STATUS_STUN, false);
            }
            if (ram->isTimerExpired("STUN")) {
                work->_timerList->set(STATUS_STUN, 0);
                ram->removeTimer("STUN");
                onMessageText(ram, "SQ_WAIT");
            }
        }
        if (work->_isOnCtrl && work->_timerList->get(STATUS_BIND) != 0) {
            if (work->_isFirstList->get(STATUS_BIND)) {
                ram->startTimer("BIND", framesToTime(work->_timerList->get(STATUS_BIND)));
                work->_isFirstList->set(STATUS_BIND, false);
            }
            if (ram->isTimerExpired("BIND")) {
                ram->removeTimer("BIND");
                work->_timerList->set(STATUS_BIND, 0);
                onMessageText(ram, "SQ_WAIT");
            } else {
                if (!(((igMetaEnum *)DamageSeq_GetMetaEnum())->getEnumValue(work->_seqCodeName, damageSeq) == g_resultSuccess)) {
                    beModelCtrlMoveObjectList *moves = work->_moveObjectList;
                    int count = moves->_count;
                    int i;
                    for (i = 0; i < count; i++) {
                        if (i != 1) {
                            beModelCtrlMoveObject *move = moves->get(i);
                            move->_isRun = 0;
                            move->_speed = 0;
                        }
                    }
                }
            }
        }
        if (work->_isOnCtrl && work->_timerList->get(STATUS_ATTACKDOWN) != 0) {
            if (work->_isFirstList->get(STATUS_ATTACKDOWN)) {
                ram->startTimer("ATKDOWN", framesToTime(work->_timerList->get(STATUS_ATTACKDOWN)));
                work->_isFirstList->set(STATUS_ATTACKDOWN, false);
            }
            if (ram->isTimerExpired("ATKDOWN")) {
                ram->removeTimer("ATKDOWN");
                work->_timerList->set(STATUS_ATTACKDOWN, 0);
                work->_downDataList->set(DOWN_ATTACK + 0, 0);
                work->_downDataList->set(DOWN_ATTACK + 1, 0);
                work->_downDataList->set(DOWN_ATTACK + 2, 0);
                work->_downDataList->set(DOWN_ATTACK + 3, 0);
                recalcPlayer(ram, work);
            }
        }
        if (work->_isOnCtrl && work->_timerList->get(STATUS_POWERDOWN) != 0) {
            if (work->_isFirstList->get(STATUS_POWERDOWN)) {
                ram->startTimer("POWDOWN", framesToTime(work->_timerList->get(STATUS_POWERDOWN)));
                work->_isFirstList->set(STATUS_POWERDOWN, false);
            }
            if (ram->isTimerExpired("POWDOWN")) {
                ram->removeTimer("POWDOWN");
                work->_timerList->set(STATUS_POWERDOWN, 0);
                work->_downDataList->set(DOWN_POWER + 0, 0);
                work->_downDataList->set(DOWN_POWER + 1, 0);
                recalcPlayer(ram, work);
            }
        }
        if (work->_isOnCtrl && work->_timerList->get(STATUS_SPEEDUP) != 0) {
            if (work->_isFirstList->get(STATUS_SPEEDUP)) {
                ram->startTimer("SPEEDUP", framesToTime(work->_timerList->get(STATUS_SPEEDUP)));
                work->_isFirstList->set(STATUS_SPEEDUP, false);
            }
            if (ram->isTimerExpired("SPEEDUP")) {
                ram->removeTimer("SPEEDUP");
                work->_timerList->set(STATUS_SPEEDUP, 0);
                work->_upDataList->set(UP_SPEED + 0, 0);
                work->_upDataList->set(UP_SPEED + 1, 0);
                work->_upDataList->set(UP_SPEED + 2, 0);
                work->_upDataList->set(UP_SPEED + 3, 0);
                recalcPlayer(ram, work);
            }
        }
        if (work->_isOnCtrl && work->_timerList->get(STATUS_POWERUP) != 0) {
            if (work->_isFirstList->get(STATUS_POWERUP)) {
                ram->startTimer("POWERUP", framesToTime(work->_timerList->get(STATUS_POWERUP)));
                work->_isFirstList->set(STATUS_POWERUP, false);
            }
            if (ram->isTimerExpired("POWERUP")) {
                ram->removeTimer("POWERUP");
                work->_timerList->set(STATUS_POWERUP, 0);
                work->_upDataList->set(UP_POWER + 0, 0);
                work->_upDataList->set(UP_POWER + 1, 0);
                work->_upDataList->set(UP_POWER + 2, 0);
                recalcPlayer(ram, work);
            }
        }
        if (work->_isOnCtrl && work->_timerList->get(STATUS_REFRACT) != 0) {
            if (work->_isFirstList->get(STATUS_REFRACT)) {
                ram->startTimer("REFRACT", framesToTime(work->_timerList->get(STATUS_REFRACT)));
                work->_isFirstList->set(STATUS_REFRACT, false);
            }
            if (ram->isTimerExpired("REFRACT")) {
                ram->removeTimer("REFRACT");
                work->_timerList->set(STATUS_REFRACT, 0);
                work->_upDataList->set(UP_REFRACT + 0, 0);
                work->_upDataList->set(UP_REFRACT + 1, 0);
                work->_upDataList->set(UP_REFRACT + 2, 0);
                work->_upDataList->set(UP_REFRACT + 3, 0);
                recalcPlayer(ram, work);
            }
        }
        if (work->_isOnCtrl && work->_timerList->get(STATUS_METAL) != 0) {
            if (work->_isFirstList->get(STATUS_METAL)) {
                work->_downDataList->set(DOWN_METAL, 0);
                ram->startTimer("METAL", 0);
                work->_isFirstList->set(STATUS_METAL, false);
            }
            if (ram->isTimerExpired("METAL")) {
                int delay;
                {
                    int metal = work->_downDataList->get(DOWN_METAL) + METAL_STEP;
                    work->_downDataList->set(DOWN_METAL, metal);
                }
                _messenger->selectGroup("GAMERAM");
                _messenger->appendInt(ram->_ramNo);
                _messenger->dispatchSelected("GETPLAYER");
                delay = igProperty_GetRecord((::igObject *)_messenger->getObject(0), "ATTACKDELAY")->_data * METAL_DELAY_SCALE;
                ram->startTimer("METAL", framesToTime(delay));
                recalcPlayer(ram, work);
            }
        }
        {
            bool anyShown = false;
            int slot = 0;
            int i = 0;
            do {
                int iconRamNo;
                if (i == STATUS_ANY) work->_timerList->set(i, anyShown);
                if (work->_timerList->get(i) != 0) {
                    if (i <= STATUS_METAL) {
                        bool moved = false;
                        if (slot != work->_dispPosNoList->get(i)) {
                            work->_dispPosNoList->set(i, slot);
                            moved = true;
                        }
                        iconRamNo = showStatusIcon(ram, g_statusIconModelNames[i], work->_dispRamNoList->get(i), slot, moved);
                        slot++;
                    } else if (i != STATUS_RARE) {
                        iconRamNo = showStatusIcon(ram, g_statusIconModelNames[i], work->_dispRamNoList->get(i), 0, 0);
                    } else {
                        iconRamNo = showStatusIcon(ram, g_statusIconModelNames[i], work->_dispRamNoList->get(i), work->_timerList->get(STATUS_RARE) - 1, 0);
                    }
                    work->_dispRamNoList->set(i, iconRamNo);
                    if (i <= STATUS_METAL) anyShown = true;
                } else {
                    int iconRamNo = work->_dispRamNoList->get(i);
                    if (iconRamNo != -1) {
                        _messenger->sendNamed("MODELCTRL", g_statusIconModelNames[i], iconRamNo, "SQ_ERAS");
                        work->_dispRamNoList->set(i, -1);
                    }
                }
                i++;
            } while (i < STATUS_ICON_COUNT);
        }
    }
}

/* Ends the sleep or the stun a new sequence breaks, and every icon when the model is dead. */
void beNDMWMdlPEBase::checkStatusSequence(beBaseInfoRam *ram)
{
    beNDMWMdlPEBaseInfoWork *work;
    work = (beNDMWMdlPEBaseInfoWork *)((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work.p;
    if (work->_dispRamNoList != 0) {
        if (work->_dispRamNoList->_count != 0 && work->_hp->_data == 0) {
            int i;
            for (i = 0; i < STATUS_ICON_COUNT; i++) {
                int iconRamNo = work->_dispRamNoList->get(i);
                if (iconRamNo != -1) _messenger->sendNamed("MODELCTRL", g_statusIconModelNames[i], iconRamNo, "SQ_ERAS");
            }
            work->_timerList->setAll(0);
            work->_dispRamNoList->setAll(-1);
            return;
        }
        if (work->_timerList->_count != 0) {
            if (work->_timerList->get(STATUS_SLEEP) != 0 && strcmp(work->_seqCodeName, "SQ_SLEP") != 0) {
                ram->removeTimer("SLEEP");
                work->_isFirstList->set(STATUS_SLEEP, false);
                work->_timerList->set(STATUS_SLEEP, 0);
            }
            if (work->_timerList->get(STATUS_STUN) != 0) {
                if (strcmp(work->_seqCodeName, "SQ_WAIT") == 0) {
                    onMessageText(ram, "SQ_STUN");
                    return;
                }
                if (strcmp(work->_seqCodeName, "SQ_STUN") != 0) {
                    ram->removeTimer("STUN");
                    work->_isFirstList->set(STATUS_STUN, false);
                    work->_timerList->set(STATUS_STUN, 0);
                    _messenger->sendNamed("MODELCTRL", g_statusIconModelNames[STATUS_STUN], work->_dispRamNoList->get(STATUS_STUN), "SQ_ERAS");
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
        work->_downDataList = (igIntList *)igProperty_GetRecordIntList((::igObject *)_messenger->getObject(0), "DOWNDATA")->_data;
        _messenger->popArgContext();
        return;
    }
    /* an enemy starts from zeroes */
    igSmartPointer<igIntList> created(igIntList::_instantiateFromPool(userPool(this)));
    created->setCapacity(DOWN_DATA_COUNT);
    created->setCount(DOWN_DATA_COUNT);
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
        work->_upDataList = (igIntList *)igProperty_GetRecordIntList((::igObject *)_messenger->getObject(0), "UPDATA")->_data;
        _messenger->popArgContext();
        return;
    }
    /* an enemy starts from zeroes */
    igSmartPointer<igIntList> created(igIntList::_instantiateFromPool(userPool(this)));
    created->setCapacity(UP_DATA_COUNT);
    created->setCount(UP_DATA_COUNT);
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
    beNDMWMdlPEBaseInfoWork *work;
    int action;
    work = (beNDMWMdlPEBaseInfoWork *)((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work.p;
    action = _messenger->resolveEnumValue((igMetaEnum *)MsgAction_GetMetaEnum(), message);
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
    case MSG_CHECKSTATUS:
    case MSG_CLEARSTATUS:
        break;
    case -1:
        return false;
    }
    switch (action) {
    case MSG_GETPEBASEWORK:
        if (work != 0) {
            _messenger->clearObjects();
            _messenger->appendObject(ram);
            _messenger->appendObject(work);
        }
        return true;
    case MSG_SETPOISON:
        if (work != 0) {
            int ticks = _messenger->getInt(0) / POISON_TICK_FRAMES + 1;
            work->_timerList->set(STATUS_POISON, ticks);
            work->_isFirstList->set(STATUS_POISON, true);
            work->_poisonDamage = _messenger->getInt(1);
            if (_messenger->getIntCount() == 3) work->_poisonEndurance = _messenger->getInt(2);
        }
        return true;
    case MSG_SETSLEEP:
        if (work != 0) {
            int frames = _messenger->getInt(0);
            work->_timerList->set(STATUS_SLEEP, frames);
            work->_isFirstList->set(STATUS_SLEEP, true);
        }
        return true;
    case MSG_SETSTUN:
        if (work != 0) {
            int frames = _messenger->getInt(0);
            work->_timerList->set(STATUS_STUN, frames);
            work->_isFirstList->set(STATUS_STUN, true);
        }
        return true;
    case MSG_SETBIND:
        if (work != 0) {
            int frames = _messenger->getInt(0);
            work->_timerList->set(STATUS_BIND, frames);
            work->_isFirstList->set(STATUS_BIND, true);
        }
        return true;
    case MSG_SETATTACKDOWN:
        if (work != 0) {
            work->_isFirstList->set(STATUS_ATTACKDOWN, true);
            {
                int frames = _messenger->getInt(0);
                work->_timerList->set(STATUS_ATTACKDOWN, frames);
            }
            int value0 = _messenger->getInt(1);
            int value1 = _messenger->getInt(2);
            int value2 = _messenger->getInt(3);
            int value3 = _messenger->getInt(4);
            if (work->_downDataList == 0) loadDownData(ram, work);
            work->_downDataList->set(DOWN_ATTACK + 0, value0);
            work->_downDataList->set(DOWN_ATTACK + 1, value1);
            work->_downDataList->set(DOWN_ATTACK + 2, value2);
            work->_downDataList->set(DOWN_ATTACK + 3, value3);
            recalcPlayer(ram, work);
        }
        return true;
    case MSG_SETPOWERDOWN:
        if (work != 0) {
            work->_isFirstList->set(STATUS_POWERDOWN, true);
            {
                int frames = _messenger->getInt(0);
                work->_timerList->set(STATUS_POWERDOWN, frames);
            }
            int value0 = _messenger->getInt(1);
            int value1 = _messenger->getInt(2);
            if (work->_downDataList == 0) loadDownData(ram, work);
            work->_downDataList->set(DOWN_POWER + 0, value0);
            work->_downDataList->set(DOWN_POWER + 1, value1);
            recalcPlayer(ram, work);
        }
        return true;
    case MSG_SETSPEEDUP:
        if (work != 0) {
            work->_isFirstList->set(STATUS_SPEEDUP, true);
            {
                int frames = _messenger->getInt(0);
                work->_timerList->set(STATUS_SPEEDUP, frames);
            }
            int value0 = _messenger->getInt(1);
            int value1 = _messenger->getInt(2);
            int value2 = _messenger->getInt(3);
            int value3 = _messenger->getInt(4);
            if (work->_upDataList == 0) loadUpData(ram, work);
            work->_upDataList->set(UP_SPEED + 0, value0);
            work->_upDataList->set(UP_SPEED + 1, value1);
            work->_upDataList->set(UP_SPEED + 2, value2);
            work->_upDataList->set(UP_SPEED + 3, value3);
            recalcPlayer(ram, work);
        }
        return true;
    case MSG_SETPOWERUP:
        if (work != 0) {
            work->_isFirstList->set(STATUS_POWERUP, true);
            {
                int frames = _messenger->getInt(0);
                work->_timerList->set(STATUS_POWERUP, frames);
            }
            int value0 = _messenger->getInt(1);
            int value1 = _messenger->getInt(2);
            int value2 = _messenger->getInt(3);
            if (work->_upDataList == 0) loadUpData(ram, work);
            work->_upDataList->set(UP_POWER + 0, value0);
            work->_upDataList->set(UP_POWER + 1, value1);
            work->_upDataList->set(UP_POWER + 2, value2);
            recalcPlayer(ram, work);
        }
        return true;
    case MSG_SETREFRACT:
        if (work != 0) {
            work->_isFirstList->set(STATUS_REFRACT, true);
            {
                int frames = _messenger->getInt(0);
                work->_timerList->set(STATUS_REFRACT, frames);
            }
            int value0 = _messenger->getInt(1);
            int value1 = _messenger->getInt(2);
            int value2 = _messenger->getInt(3);
            int value3 = _messenger->getInt(4);
            if (work->_upDataList == 0) loadUpData(ram, work);
            work->_upDataList->set(UP_REFRACT + 0, value0);
            work->_upDataList->set(UP_REFRACT + 1, value1);
            work->_upDataList->set(UP_REFRACT + 2, value2);
            work->_upDataList->set(UP_REFRACT + 3, value3);
            recalcPlayer(ram, work);
        }
        return true;
    case MSG_SETMETAL:
        if (work != 0) {
            work->_isFirstList->set(STATUS_METAL, true);
            work->_timerList->set(STATUS_METAL, 1);
            if (work->_downDataList == 0) loadDownData(ram, work);
        }
        return true;
    case MSG_CLEARMETAL:
        if (work != 0) {
            work->_isFirstList->set(STATUS_METAL, false);
            work->_timerList->set(STATUS_METAL, 0);
            if (work->_downDataList != 0) {
                work->_downDataList->set(DOWN_METAL, 0);
            }
        }
        return true;
    case MSG_SETRAREICON:
        if (work != 0) {
            work->_isFirstList->set(STATUS_RARE, true);
            {
                int frames = _messenger->getInt(0);
                work->_timerList->set(STATUS_RARE, frames);
            }
        }
        return true;
    case MSG_CHECKSTATUS: {
        int status;
        bool running = false;
        if (work != 0 && work->_dispRamNoList != 0 && work->_timerList != 0) {
            const char *name = _messenger->getString(0);
            if (((igMetaEnum *)StatusName_GetMetaEnum())->getEnumValue(name, status) == g_resultSuccess && work->_timerList->get(status) != 0) running = true;
        }
        _messenger->appendBool(running);
        return true;
    }
    case MSG_ALLCLEARSTATUS:
        if (work != 0 && work->_dispRamNoList != 0) {
            ram->removeTimer("POISON");
            work->_isFirstList->set(STATUS_POISON, false);
            work->_timerList->set(STATUS_POISON, 0);
            ram->removeTimer("ATKDOWN");
            work->_isFirstList->set(STATUS_ATTACKDOWN, false);
            work->_timerList->set(STATUS_ATTACKDOWN, 0);
            ram->removeTimer("POWDOWN");
            work->_isFirstList->set(STATUS_POWERDOWN, false);
            work->_timerList->set(STATUS_POWERDOWN, 0);
            ram->removeTimer("SPEEDUP");
            work->_isFirstList->set(STATUS_SPEEDUP, false);
            work->_timerList->set(STATUS_SPEEDUP, 0);
            ram->removeTimer("POWERUP");
            work->_isFirstList->set(STATUS_POWERUP, false);
            work->_timerList->set(STATUS_POWERUP, 0);
            ram->removeTimer("REFRACT");
            work->_isFirstList->set(STATUS_REFRACT, false);
            work->_timerList->set(STATUS_REFRACT, 0);
            if (work->_upDataList != 0) { work->_upDataList->setAll(0); }
            if (work->_downDataList != 0) { work->_downDataList->setAll(0); }
            if (work->_upDataList != 0 || work->_downDataList != 0) recalcPlayer(ram, work);
        }
        /* ALLCLEARSTATUS goes on to clear what CLEARSTATUS clears */
    case MSG_CLEARSTATUS:
        if (work != 0 && work->_dispRamNoList != 0) {
            ram->removeTimer("SLEEP");
            work->_isFirstList->set(STATUS_SLEEP, false);
            work->_timerList->set(STATUS_SLEEP, 0);
            ram->removeTimer("STUN");
            work->_isFirstList->set(STATUS_STUN, false);
            work->_timerList->set(STATUS_STUN, 0);
            ram->removeTimer("BIND");
            work->_isFirstList->set(STATUS_BIND, false);
            work->_timerList->set(STATUS_BIND, 0);
            onMessageText(ram, "SQ_WAIT");
        }
        return true;
    default:
        return false;
    }
}

/* Ends the player's raised and lowered values and takes the status icons off. */
void beNDMWMdlPEBaseInfoWork::userDestruct()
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
    igObject::userDestruct();
}

bool beNDMWMdlPEBaseInfoWork::isPoisoned()
{
    if (_timerList == 0 || _timerList->get(STATUS_POISON) == 0) {
        return false;
    }
    return true;
}

void beNDMWMdlPEBaseInfoWork::curePoison(beBaseInfoRam *ram)
{
    ram->removeTimer("POISON");
    _timerList->set(STATUS_POISON, 0);
}
}
}
