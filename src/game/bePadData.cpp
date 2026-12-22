#include "dw4/support/reflected.h"
#include "dw4/scenegraph/igTraversal.h"
#include "dw4/scenegraph/igCommonTraversal.h"
#include "dw4/game/bePadData.h"
#include "dw4/core/igObject.h"
#include "dw4/support/softfloat.h"
#include "dw4/core/igTDataList.h"
#include "dw4/scenegraph/igAttrStackManager.h"
#include "dw4/scenegraph/igTObjectPool.h"
#include <math.h>

extern "C" {

void bePadData_StickDirections(bePadData *pad, int *directions, igVec2f stick);
}

namespace Gap {
namespace Bec {

#define CLOCK_TICK_SHIFT 18
#define NODE_ANIM_MAX_STEP_NS 33333333

Gap::Sg::IG_TRAVERSAL_RETURN beNodeAnim::traversalFunction(igTraversal *traversal, igObject *node)
{
    return ((beNodeAnim *)node)->traverse((igCommonTraversal *)traversal);
}

/* Moves the time bias so that the clock reads `time` at the traversal clock `now`. */
void beNodeAnim::setTime(long long time, long long now)
{
    float scaled = (float)(unsigned int)(int)(now >> CLOCK_TICK_SHIFT);
    scaled = scaled * _timeScale;
    long long ticks = __fixsfdi(scaled);
    _timeBias = time - (ticks << CLOCK_TICK_SHIFT);
}

/* Advances the play clock to `now` and returns the node time, wrapped into the loop. */
long long beNodeAnim::updateTime(long long now)
{
    float scaledTicks;
    const long long savedNow = now;
    long long loopEnd;
    long long time;

    time = _stopTime;
    switch (time) {
    default:
        break;
    case 0: {
        const long long play = _playTime;
        now = savedNow - _beforeTime;
        _playTime = now + play;
        if (NODE_ANIM_MAX_STEP_NS < now) {
            _timeBias = _timeBias - (now - NODE_ANIM_MAX_STEP_NS);
        }
        _beforeTime = savedNow;
        scaledTicks = (float)(unsigned int)(int)(savedNow >> CLOCK_TICK_SHIFT);
        scaledTicks = scaledTicks * _timeScale;
        time = __fixsfdi(scaledTicks);
        loopEnd = _loop2Time;
        time <<= CLOCK_TICK_SHIFT;
        time += _timeBias;
        if (time >= loopEnd) {
            if (loopEnd < time) {
                do {
                    time -= loopEnd;
                } while (loopEnd < time);
            }
            time += _loop1Time;
            setTime(time, savedNow);
        }
    }
    }
    return time;
}

#undef NODE_ANIM_MAX_STEP_NS
#undef CLOCK_TICK_SHIFT

Gap::Sg::IG_TRAVERSAL_RETURN beNodeAnim::traverse(igCommonTraversal *traversal)
{
    igAttrStackManager *manager = traversal->_attrStack;
    long long now = traversal->getTime();
    if (_isFirstTime != 0) {
        setTime(_startTime, now);
        _beforeTime = now;
        _isFirstTime = 0;
    }
    long long time = updateTime(now);
    igTimeAttrPool *pool = traversal->_timePool;
    igTimeAttr *attr = pool->allocate();
    attr->_time = time;
    traversal->pushTime(time);
    manager->fastPushAttr(attr);
    const Gap::Sg::IG_TRAVERSAL_RETURN result = Gap::Sg::igTraverseGroup(traversal, this);
    manager->fastPopAttr(attr);
    traversal->popTime();
    if (result == Gap::Sg::IG_TRAVERSAL_STOP) {
        return Gap::Sg::IG_TRAVERSAL_STOP;
    }
    return Gap::Sg::IG_TRAVERSAL_CONTINUE;
}

void beNodeAnim::userRegister()
{
    igMetaObject *meta = getClassTypeSafe();
    igTraversal::_setFunction(igCommonTraversal::_getTraversalFunctions(), meta, traversalFunction);
}

Gap::Sg::IG_TRAVERSAL_RETURN beLoadingNode::traversalFunction(igTraversal *traversal, igObject *node)
{
    return ((beNodeAnim *)node)->traverse((igCommonTraversal *)traversal);
}

void beLoadingNode::lock()
{
    _stopTime = _lockTime;
}

bool beLoadingNode::isPastPlayLimit() const
{
    return _playTime > _playLimitTime;
}

void beLoadingNode::userRegister()
{
    igMetaObject *meta = getClassTypeSafe();
    igTraversal::_setFunction(igCommonTraversal::_getTraversalFunctions(), meta, traversalFunction);
}

void bePadData::userConstruct(int flag)
{
    igObject::userConstruct(flag);
    /* the dead zone is the length of the vector (0.4, 0) */
    _enaLen = 0.4f;
    float x = _enaLen;
    float y = 0.0f;
    float xx = x * x;
    _enaLen = sqrtf(xx + y);
    _adAngle = 0.7853982f;
    _1sttime = 10;
    _2ndtime = 6;
    _lTime = 0; _lLast = 0; _lStk = 0; _lRpt = 0; _lTrg = 0;
    _rTime = 0; _rLast = 0; _rStk = 0; _rRpt = 0; _rTrg = 0;
    _rptime = 0; _last = 0; _repeat = 0; _trigger = 0; _button = 0;
}

void bePadData::userDestruct()
{
    igObject::userDestruct();
}
}
}

/* Button edges and auto-repeat: the first repeat after _1sttime frames, then every _2ndtime. */
extern "C" void bePadData_UpdateButtons(bePadData *pad, int buttons)
{
    pad->_last = pad->_button;
    pad->_button = buttons;
    int held = pad->_button;
    pad->_trigger = held & (pad->_last ^ held);
    if ((pad->_last ^ pad->_button) != 0) {
        pad->_repeat = pad->_trigger;
        pad->_rptime = pad->_1sttime;
        return;
    }
    int wait = pad->_rptime - 1;
    pad->_rptime = wait;
    if (wait != 0) {
        pad->_repeat = 0;
        return;
    }
    pad->_repeat = pad->_button;
    pad->_rptime = pad->_2ndtime;
}

extern "C" void bePadData_UpdateLeftStick(bePadData *pad, igVec2f stick)
{
    *(igVec2f *)pad->_LStick = stick;
    pad->_lLast = pad->_lStk;
    bePadData_StickDirections(pad, &pad->_lStk, *(igVec2f *)pad->_LStick);
    pad->_lTrg = pad->_lStk & (pad->_lLast ^ pad->_lStk);
    if ((pad->_lLast ^ pad->_lStk) != 0) {
        pad->_lRpt = pad->_lTrg;
        pad->_lTime = pad->_1sttime;
    } else {
        if (--pad->_lTime != 0) {
            pad->_lRpt = 0;
        } else {
            pad->_lRpt = pad->_lStk;
            pad->_lTime = pad->_2ndtime;
        }
    }
}

extern "C" void bePadData_UpdateRightStick(bePadData *pad, igVec2f stick)
{
    *(igVec2f *)pad->_RStick = stick;
    pad->_rLast = pad->_rStk;
    bePadData_StickDirections(pad, &pad->_rStk, *(igVec2f *)pad->_RStick);
    int held = pad->_rStk;
    pad->_rTrg = held & (pad->_rLast ^ held);
    if ((pad->_rLast ^ pad->_rStk) != 0) {
        pad->_rRpt = pad->_rTrg;
        pad->_rTime = pad->_1sttime;
        return;
    }
    int wait = pad->_rTime - 1;
    pad->_rTime = wait;
    if (wait != 0) {
        pad->_rRpt = 0;
        return;
    }
    pad->_rRpt = pad->_rStk;
    pad->_rTime = pad->_2ndtime;
}

/* Stick vector to direction bits (8 left, 4 down, 2 right, 1 up): a quadrant widened by half of
 * _adAngle on each side, nothing inside the _enaLen dead zone. */
extern "C" void bePadData_StickDirections(bePadData *pad, int *directions, igVec2f stick)
{
    float length = stick.length();
    float angle = atan2f(stick[1], stick[0]);
    float half = 0.5f * pad->_adAngle;
    *directions = 0;
    if (!(length < pad->_enaLen)) {
        if (angle < -2.3561945f + half) {
            *directions |= 8;
        }
        if (!(angle < -2.3561945f - half) && (angle <= -0.7853982f + half)) {
            *directions |= 4;
        }
        if (!(angle <= -0.7853982f - half) && (angle < 0.7853982f + half)) {
            *directions |= 2;
        }
        if (!(angle < 0.7853982f - half) && (angle <= 2.3561945f + half)) {
            *directions |= 1;
        }
        if (!(angle <= 2.3561945f - half)) {
            *directions |= 8;
        }
    }
}

