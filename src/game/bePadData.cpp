#include "dw4/game/beLoadingNode.h"
#include "dw4/game/bePadData.h"
#include "dw4/scenegraph/igTraversal.h"
#include "dw4/scenegraph/igCommonTraversal.h"
#include "dw4/core/igObject.h"
#include "dw4/game/beTime.h"
#include "dw4/game/padBits.h"
#include "dw4/maths/igMath.h"
#include <math.h>


namespace Gap {
namespace Bec {

#define NODE_ANIM_MAX_STEP_NS 33333333

Gap::Sg::IG_TRAVERSAL_RETURN beNodeAnim::traversalFunction(igTraversal *traversal, igObject *node)
{
    return ((beNodeAnim *)node)->traverse((igCommonTraversal *)traversal);
}

/* Moves the time bias so that the clock reads `time` at the traversal clock `now`. */
void beNodeAnim::setTime(long long time, long long now)
{
    float scaled = (float)(unsigned int)(now >> CLOCK_TICK_SHIFT);
    scaled *= _timeScale;
    long long ticks = (long long)scaled;
    _timeBias = time - (ticks << CLOCK_TICK_SHIFT);
}

/* Advances the play clock to `now` and returns the node's time. A stopped node stays at `_stopTime`. More than two frames since the last
 * call count as two: the bias takes back the rest, so the animation goes on where it was after a long wait. Past the loop's end the time
 * is wrapped to its start, and the bias set so that the next call goes on from there. */
long long beNodeAnim::updateTime(long long now)
{
    const long long savedNow = now;

    long long time = _stopTime;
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
        float scaledTicks = (float)(unsigned int)(savedNow >> CLOCK_TICK_SHIFT);
        scaledTicks *= _timeScale;
        time = (long long)scaledTicks;
        long long loopEnd = _loop2Time;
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

Gap::Sg::IG_TRAVERSAL_RETURN beNodeAnim::traverse(igCommonTraversal *traversal)
{
    igAttrStackManager *manager = traversal->_attrStack;
    long long now = traversal->getTime();
    if (_isFirstTime) {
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

/* When everything is loaded: the loading picture stands still from now on, at the time that is set for that. */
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

/* Frames a direction or button is held before it repeats, and between two repeats. */
enum { FIRST_REPEAT = 10, NEXT_REPEAT = 6 };

/* Sets the stick's dead zone, the angle in which two neighbouring directions both count (45 degrees) and the repeat times, and forgets all
 * input. */
void bePadData::userInstantiate(bool fromPersistentObject)
{
    igObject::userInstantiate(fromPersistentObject);
    /* the dead zone is the length of the vector (0.4, 0) */
    _enaLen = 0.4f;
    float x = _enaLen;
    float y = 0.0f;
    float xx = x * x;
    _enaLen = sqrtf(xx + y);
    _adAngle = 0.25f * IGPIf;
    _1sttime = FIRST_REPEAT;
    _2ndtime = NEXT_REPEAT;
    _lTime = 0; _lLast = 0; _lStk = 0; _lRpt = 0; _lTrg = 0;
    _rTime = 0; _rLast = 0; _rStk = 0; _rRpt = 0; _rTrg = 0;
    _rptime = 0; _last = 0; _repeat = 0; _trigger = 0; _button = 0;
}

void bePadData::userRelease()
{
    igObject::userRelease();
}

/* Button edges and auto-repeat: the first repeat after _1sttime frames, then every _2ndtime. */
void bePadData::updateButtons(int buttons)
{
    _last = _button;
    _button = buttons;
    int held = _button;
    _trigger = held & (_last ^ held);
    if ((_last ^ _button) != 0) {
        _repeat = _trigger;
        _rptime = _1sttime;
        return;
    }
    int wait = _rptime - 1;
    _rptime = wait;
    if (wait != 0) {
        _repeat = 0;
        return;
    }
    _repeat = _button;
    _rptime = _2ndtime;
}

void bePadData::updateLeftStick(igVec2f stick)
{
    _LStick = stick;
    _lLast = _lStk;
    getStickDirections(&_lStk, _LStick);
    _lTrg = _lStk & (_lLast ^ _lStk);
    if ((_lLast ^ _lStk) != 0) {
        _lRpt = _lTrg;
        _lTime = _1sttime;
    } else {
        if (--_lTime != 0) {
            _lRpt = 0;
        } else {
            _lRpt = _lStk;
            _lTime = _2ndtime;
        }
    }
}

void bePadData::updateRightStick(igVec2f stick)
{
    _RStick = stick;
    _rLast = _rStk;
    getStickDirections(&_rStk, _RStick);
    int held = _rStk;
    _rTrg = held & (_rLast ^ held);
    if ((_rLast ^ _rStk) != 0) {
        _rRpt = _rTrg;
        _rTime = _1sttime;
        return;
    }
    int wait = _rTime - 1;
    _rTime = wait;
    if (wait != 0) {
        _rRpt = 0;
        return;
    }
    _rRpt = _rStk;
    _rTime = _2ndtime;
}

/* Stick vector to StickDirection bits: a quadrant widened by half of
 * _adAngle on each side, nothing inside the _enaLen dead zone. */
void bePadData::getStickDirections(int *directions, igVec2f stick)
{
    float length = stick.length();
    float angle = atan2f(stick[1], stick[0]);
    float half = 0.5f * _adAngle;
    *directions = 0;
    if (!(length < _enaLen)) {
        if (angle < -0.75f * IGPIf + half) {
            *directions |= STICK_LEFT;
        }
        if (!(angle < -0.75f * IGPIf - half) && angle <= -0.25f * IGPIf + half) {
            *directions |= STICK_DOWN;
        }
        if (!(angle <= -0.25f * IGPIf - half) && angle < 0.25f * IGPIf + half) {
            *directions |= STICK_RIGHT;
        }
        if (!(angle < 0.25f * IGPIf - half) && angle <= 0.75f * IGPIf + half) {
            *directions |= STICK_UP;
        }
        if (!(angle <= 0.75f * IGPIf - half)) {
            *directions |= STICK_LEFT;
        }
    }
}
}
}

