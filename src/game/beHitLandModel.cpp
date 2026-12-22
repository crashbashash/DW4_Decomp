#include "dw4/core/igNamedObjectList.h"
#include "dw4/core/igStringObjList.h"
#include "dw4/game/beCopyTransform.h"
#include "dw4/game/beHitLandModel.h"
#include "dw4/game/beHitLandModelInfo.h"
#include "dw4/game/beMessenger.h"
#include "dw4/maths/igAABox.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igobject_release.h"
#include "dw4/core/igObject.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/core/igDataLists.h"
#include "dw4/scenegraph/igIntersectTraversal.h"
#include "dw4/game/beMemoryPool.h"
#include <math.h>
#include <string.h>
#include "dw4/core/igStringObj.h"
#include "dw4/support/emptyString.h"
#include "dw4/maths/igMath.h"
#include "dw4/game/receivers.h"

/* beHitLandModelInfo::_kind and beHitLandModelOrder::_kind: what a model is hit as, and what an order looks for. */
enum HitLandKind {
    HIT_LAND = 0x001,
    HIT_KINDS = 0x1FF,
    HIT_MOVING_PARTS = 0x400, /* the parts are beCopyTransforms: their boxes move with their source */
    HIT_NOT_TOGETHER = 0x800, /* such an order leaves such models out */
    HIT_FULL_CHECK = 0x1000   /* what checkWallFull asks for */
};

namespace Gap {
namespace Bec {

/* What the hit-land traversal calls for each hit. */
Gap::Sg::IG_TRAVERSAL_RETURN beHitLandModel::hitProc(igTraversal *traversal, igNode *node, igHit *hit) {
    ((beHitLandModelTraversal *)traversal)->_order->addHitResult(hit);
    return Gap::Sg::IG_TRAVERSAL_CONTINUE;
}

void beHitLandModel::prepare() {
    if (_order != 0) _order = 0;
    if (_hitTraversal != 0) _hitTraversal = 0;
    if (_probe != 0) _probe = 0;
    _isHitWall = true;
    _mat90.makeRotationRadians(0.0f, 0.5f * IGPIf, 0.0f);
}

igMetaObject *beHitLandModel::getInfoMeta()
{
    return beHitLandModelInfo::getClassMeta();
}

void beHitLandModel::onAddRam(beBaseInfoRam *ram)
{
    _messenger->registerReceiver(ram, "HITLANDMODEL", 0, ANY_RAM);
}

void beHitLandModel::updateRam(beBaseInfoRam *ram)
{
}

/* strcmp of a name against a string object's text, an unset string reading as empty. */
static inline int CompareStringObj(const char *name, igStringObj *string)
{
    return strcmp(name, string->getBuffer());
}

/* Answers a message to one of the model's rams: the wall and land checks, or switching the check
 * switch's child of the sent name on or off. */
bool beHitLandModel::onMessage(beBaseInfoRam *ram, beMessengerWork *work)
{
    if (_order == 0) {
        int count = _infoList->getCount();
        for (int i = 0; i < count; i++) {
            igObjectList *names = ((beHitLandModelInfo *)_infoList->get(i))->_nameList;
            if (names != 0) names->getMeta();
        }
    }
    if (_order == 0) _order = beHitLandModelOrder::_instantiateRefFromPool(userPool(this));
    if (_hitTraversal == 0) _hitTraversal = beHitLandModelTraversal::_instantiateRefFromPool(userPool(this));
    if (_probe == 0) _probe = igProbe::_instantiateRefFromPool(userPool(this));
    beHitLandModelInfo *info = (beHitLandModelInfo *)ram->_parentInfo;
    switch (_messenger->resolveEnumValue(getMessageMetaEnum(), work->_message)) {
    case CHECKWALL:
        if (_isHitWall) {
            checkWall();
        } else {
            _messenger->clearBool();
            _messenger->appendBool(false);
        }
        break;
    case CHECKWALLFULL:
        if (_isHitWall) {
            checkWallFull();
        } else {
            _messenger->clearBool();
            _messenger->appendBool(false);
        }
        break;
    case CHECKLAND:
        findLand();
        break;
    case ONHIT:
        if (info->_nameList != 0) {
            if (igStringObjList::getClassMeta() == info->_nameList->getMeta()) {
                igStringObjList *names = (igStringObjList *)info->_nameList.p;
                int count = names->getCount();
                for (int i = 0; i < count; i++) {
                    if (strcmp(work->_infoName, names->get(i)->getBuffer()) == 0) {
                        info->_checkSwitch->activateChild(i);
                        break;
                    }
                }
            } else if (igNamedObjectList::getClassMeta() == info->_nameList->getMeta()) {
                igNamedObjectList *names = (igNamedObjectList *)info->_nameList.p;
                int count = names->getCount();
                for (int i = 0; i < count; i++) {
                    if (strcmp(work->_infoName, names->get(i)->getName()) == 0) {
                        info->_checkSwitch->activateChild(i);
                        break;
                    }
                }
            }
        }
        break;
    case OFFHIT:
        if (info->_nameList != 0) {
            if (igStringObjList::getClassMeta() == info->_nameList->getMeta()) {
                igStringObjList *names = (igStringObjList *)info->_nameList.p;
                int count = names->getCount();
                for (int i = 0; i < count; i++) {
                    if (strcmp(work->_infoName, names->get(i)->getBuffer()) == 0) {
                        info->_checkSwitch->deactivateChild(i);
                        break;
                    }
                }
            } else if (igNamedObjectList::getClassMeta() == info->_nameList->getMeta()) {
                igNamedObjectList *names = (igNamedObjectList *)info->_nameList.p;
                int count = names->getCount();
                for (int i = 0; i < count; i++) {
                    if (strcmp(work->_infoName, names->get(i)->getName()) == 0) {
                        info->_checkSwitch->deactivateChild(i);
                        break;
                    }
                }
            }
        }
        break;
    default:
        _messenger->clearBool();
        _messenger->appendBool(false);
        return false;
    }
    return true;
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* The angle between two vectors. A bug of the original: all three calls pass the wall's normal twice, so the cosine taken of it
 * is always 1 and a wall met at a slant pushes too far; the ray's direction was meant against the normal. */
static inline float AngleBetween(const igVec3f &a, const igVec3f &b)
{
    float cosine = a.dot(b) / (a.length() * b.length());
    return acosf(MIN(MAX(cosine, -1.0f), 1.0f));
}

static inline igHit *OrderHit(beHitLandModelOrder *order, int index)
{
    return &order->_hitdataList->get(index)->_hit;
}

/* The order's hit that is closest to its ray's start. */
static inline int nearestHit(beHitLandModelOrder *order, int count)
{
    int nearest = 0;
    for (int i = 1; i < count; i++) {
        if (OrderHit(order, i)->_len < OrderHit(order, nearest)->_len) nearest = i;
    }
    return nearest;
}

/* Moves `position` out of the wall it is nearer to than `reach`, along the wall's normal. */
static inline void pushOut(igVec3f &position, igHit *wall, float reach)
{
    float push = (reach - wall->_len) * cosf(AngleBetween(wall->_normal, wall->_normal));
    position.addScaled(push, wall->_normal);
}

/* Tells whose wall was hit: its ram number and info name. */
static inline void postHit(beMessenger *&messenger, beHitLandModelOrder *order, int index)
{
    beHitLandResultData *result = order->_hitdataList->get(index);
    const char *name = result->_infoName;
    messenger->appendInt(result->_ramNo);
    messenger->appendString(name);
}

/* Checks the probe segment of 1.42 radii either side of the messenger's position along its direction
 * for walls, with two more segments beside it a radius away (int 1 set skips that check). On a hit it
 * moves the position back along the direction to the nearest wall the closer side probes find, then
 * probes sideways three quarters of the reach ahead and pushes the position off the nearest wall
 * along the wall's normal. Posts the hit's ram number and info name, the position and whether a wall
 * was hit. */
void beHitLandModel::checkWall()
{
    if (_messenger->getBoolCount() != 0) return;
    if (_messenger->getVec3Count() == 0) return;
    if (_messenger->getFloatCount() == 0) return;
    if (_messenger->getIntCount() == 0) return;
    igVec3f position = _messenger->getVec3(0);
    igVec3f direction = _messenger->getVec3(1);
    float radius = _messenger->getFloat(0);
    _messenger->getFloat(1);
    float height = _messenger->getFloat(2);
    int kind = _messenger->getInt(0);
    int skipPreCheck = _messenger->getInt(1);
    _messenger->clearInt();
    bool hit = false;
    float reach = 1.42f * radius;
    bool wallAhead = false;
    igVec3f start(position[0], height + position[1], position[2]);
    igVec3f end(start);
    igVec3f side;
    side.transformVector(direction, _mat90);
    side.normalize();
    {
        igVec3f offset(0.0f, 0.0f, 0.0f);
        offset.addScaled(reach, direction);
        end += offset;
    }
    {
        igVec3f offset(0.0f, 0.0f, 0.0f);
        offset.addScaled(-reach, direction);
        start += offset;
    }
    if (skipPreCheck == 0) {
        _order->reset();
        beHitLandModelOrder *order = _order;
        order->_kind = kind & ~HIT_LAND;
        order->addRay(start, end);
        igVec3f leftStart(start);
        igVec3f leftEnd(end);
        igVec3f rightStart(start);
        igVec3f rightEnd(end);
        {
            igVec3f offset(0.0f, 0.0f, 0.0f);
            offset.addScaled(reach, side);
            leftStart += offset;
            leftEnd += offset;
        }
        order->addRay(leftStart, leftEnd);
        {
            igVec3f offset(0.0f, 0.0f, 0.0f);
            offset.addScaled(-reach, side);
            rightStart += offset;
            rightEnd += offset;
        }
        order->addRay(rightStart, rightEnd);
        igVec3f max(leftStart);
        updateBound(max.vec, rightStart.vec, false);
        updateBound(max.vec, leftEnd.vec, false);
        updateBound(max.vec, rightEnd.vec, false);
        updateBound(&max.vec[2], &rightStart.vec[2], false);
        updateBound(&max.vec[2], &leftEnd.vec[2], false);
        updateBound(&max.vec[2], &rightEnd.vec[2], false);
        order->_raymax.set(max[0], position[1], max[2]);
        igVec3f min(leftStart);
        updateBound(min.vec, rightStart.vec, true);
        updateBound(min.vec, leftEnd.vec, true);
        updateBound(min.vec, rightEnd.vec, true);
        updateBound(&min.vec[2], &rightStart.vec[2], true);
        updateBound(&min.vec[2], &leftEnd.vec[2], true);
        updateBound(&min.vec[2], &rightEnd.vec[2], true);
        order->_raymin.set(min[0], position[1], min[2]);
        traceOrder(order);
        if (order->_hitdataCount > 0) wallAhead = true;
    } else {
        wallAhead = true;
    }
    if (wallAhead == true) {
        _order->reset();
        beHitLandModelOrder *order = _order;
        float probeLength = reach + reach;
        kind &= ~HIT_LAND;
        order->_kind = kind;
        order->addRay(start, end);
        {
            igVec3f leftStart(start);
            igVec3f leftEnd(end);
            igVec3f rightStart(start);
            igVec3f rightEnd(end);
            float half = reach / 2.0f;
            {
                igVec3f offset(0.0f, 0.0f, 0.0f);
                offset.addScaled(half, side);
                leftStart += offset;
                leftEnd += offset;
            }
            order->addRay(leftStart, leftEnd);
            {
                igVec3f offset(0.0f, 0.0f, 0.0f);
                offset.addScaled(-half, side);
                rightStart += offset;
                rightEnd += offset;
            }
            order->addRay(rightStart, rightEnd);
            igVec3f max(leftStart);
            updateBound(max.vec, rightStart.vec, false);
            updateBound(max.vec, leftEnd.vec, false);
            updateBound(max.vec, rightEnd.vec, false);
            updateBound(&max.vec[2], &rightStart.vec[2], false);
            updateBound(&max.vec[2], &leftEnd.vec[2], false);
            updateBound(&max.vec[2], &rightEnd.vec[2], false);
            order->_raymax.set(max[0], position[1], max[2]);
            igVec3f min(leftStart);
            updateBound(min.vec, rightStart.vec, true);
            updateBound(min.vec, leftEnd.vec, true);
            updateBound(min.vec, rightEnd.vec, true);
            updateBound(&min.vec[2], &rightStart.vec[2], true);
            updateBound(&min.vec[2], &leftEnd.vec[2], true);
            updateBound(&min.vec[2], &rightEnd.vec[2], true);
            order->_raymin.set(min[0], position[1], min[2]);
            traceOrder(order);
            int count = order->_hitdataCount;
            if (count > 0) {
                float nearest = 0.0f;
                int best = 0;
                for (int i = 0; i < count; i++) {
                    igHit *wall = OrderHit(order, i);
                    if (i == 0) {
                        nearest = wall->_len;
                    } else if (wall->_len < nearest) {
                        nearest = wall->_len;
                        best = i;
                    }
                }
                position.addScaled(-(probeLength - nearest), direction);
                postHit(_messenger, order, best);
                hit = true;
            }
        }
        {
            _order->reset();
            beHitLandModelOrder *order = _order;
            order->_kind = kind;
            igVec3f centre(position[0], height + position[1], position[2]);
            {
                igVec3f offset(0.0f, 0.0f, 0.0f);
                offset.addScaled(3.0f * reach / 4.0f, direction);
                centre += offset;
            }
            igVec3f left(centre);
            left.addScaled(reach, side);
            order->addRay(centre, left);
            igVec3f right(centre);
            right.addScaled(-reach, side);
            order->addRay(centre, right);
            igVec3f max(left);
            updateBound(max.vec, right.vec, false);
            updateBound(&max.vec[2], &right.vec[2], false);
            order->_raymax.set(max[0], position[1], max[2]);
            igVec3f min(left);
            updateBound(min.vec, right.vec, true);
            updateBound(&min.vec[2], &right.vec[2], true);
            order->_raymin.set(min[0], position[1], min[2]);
            traceOrder(order);
            int count = order->_hitdataCount;
            
            if (count > 0) {
                int nearest = nearestHit(order, count);
                pushOut(position, OrderHit(order, nearest), reach);
                postHit(_messenger, order, nearest);
                hit = true;
            }
        }
    }
    _messenger->clearBool();
    _messenger->clearVec3();
    _messenger->appendVec3(igVec3f(position));
    _messenger->appendBool(hit);
}

/* Casts eight horizontal rays 45 degrees apart, 3.5 radii long, from the messenger's position (2.15
 * radii when none hits), takes the nearest wall hit and pushes the position out of the wall along its
 * normal; posts the hit's ram number and info name, the position and whether a wall was hit. */
void beHitLandModel::checkWallFull()
{
    if (_messenger->getBoolCount() != 0) return;
    if (_messenger->getVec3Count() == 0) return;
    if (_messenger->getFloatCount() == 0) return;
    if (_messenger->getIntCount() == 0) return;
    igVec3f position = _messenger->getVec3(0);
    float radius = _messenger->getFloat(0);
    _messenger->getFloat(1);
    float height = _messenger->getFloat(2);
    int kind = _messenger->getInt(0);
    _messenger->getInt(1);
    _messenger->clearInt();
    bool hit = false;
    {
        float reach = 3.5f * radius;
        _order->reset();
        beHitLandModelOrder *order = _order;
        kind &= ~HIT_LAND;
        order->_kind = kind | HIT_FULL_CHECK;
        igVec3f direction(1.0f, 0.0f, 0.0f);
        igMatrix44f rotation;
        rotation.makeRotationRadians(0.0f, 0.25f * IGPIf, 0.0f);
        igVec3f centre(position[0], height + position[1], position[2]);
        igVec3f max(centre);
        igVec3f min(centre);
        for (int i = 0; i < 8; i++) {
            igVec3f end(centre);
            end.addScaled(reach, direction);
            order->addRay(centre, end);
            updateBound(max.vec, end.vec, false);
            updateBound(&max.vec[2], &end.vec[2], false);
            updateBound(min.vec, end.vec, true);
            updateBound(&min.vec[2], &end.vec[2], true);
            if (i >= 7) break;
            direction.transformVector(direction, rotation);
            direction.normalize();
        }
        order->_raymax.set(max[0], position[1], max[2]);
        order->_raymin.set(min[0], position[1], min[2]);
        traceOrder(order);
        int count = order->_hitdataCount;
        if (count > 0) {
            int nearest = nearestHit(order, count);
            pushOut(position, OrderHit(order, nearest), reach);
            postHit(_messenger, order, nearest);
            hit = true;
        }
    }
    if (hit == false) {
        float reach = 2.15f * radius;
        _order->reset();
        beHitLandModelOrder *order = _order;
        order->_kind = kind;
        igVec3f direction(1.0f, 0.0f, 0.0f);
        igMatrix44f rotation;
        rotation.makeRotationRadians(0.0f, 0.25f * IGPIf, 0.0f);
        igVec3f centre(position[0], height + position[1], position[2]);
        igVec3f max(centre);
        igVec3f min(centre);
        for (int i = 0; i < 8; i++) {
            igVec3f end(centre);
            end.addScaled(reach, direction);
            order->addRay(centre, end);
            updateBound(max.vec, end.vec, false);
            updateBound(&max.vec[2], &end.vec[2], false);
            updateBound(min.vec, end.vec, true);
            updateBound(&min.vec[2], &end.vec[2], true);
            if (i >= 7) break;
            direction.transformVector(direction, rotation);
            direction.normalize();
        }
        order->_raymax.set(max[0], position[1], max[2]);
        order->_raymin.set(min[0], position[1], min[2]);
        traceOrder(order);
        int count = order->_hitdataCount;
        if (count > 0) {
            int nearest = nearestHit(order, count);
            pushOut(position, OrderHit(order, nearest), reach);
            postHit(_messenger, order, nearest);
            hit = true;
        }
    }
    _messenger->clearBool();
    _messenger->clearVec3();
    _messenger->appendVec3(igVec3f(position));
    _messenger->appendBool(hit);
}

/* The heights a landing ray runs between. */
#define LAND_RAY_TOP 1000.0f
#define LAND_RAY_BOTTOM -100.0f

/* Casts four vertical probe rays at the corners of the square of half-width radius around the
 * messenger's position, picks the landing hit (the highest one inside the up/down window, else the
 * highest below, else the lowest) and posts the result back to the messenger. */
void beHitLandModel::findLand()
{
    bool found;
    float maxX;
    float minX;
    float maxZ;

    if (_messenger->getBoolCount() != 0) return;
    if (_messenger->getVec3Count() == 0) return;
    if (_messenger->getFloatCount() == 0) return;
    igVec3f position = _messenger->getVec3(0);
    igVec3f start;
    igVec3f end;
    float radius = _messenger->getFloat(0);
    float up = _messenger->getFloat(1);
    float down = _messenger->getFloat(2);
    bool inWindow = false;
    bool grounded = false;
    _order->reset();
    beHitLandModelOrder *order = _order;
    maxX = radius + position[0];
    maxZ = radius + position[2];
    minX = position[0] - radius;
    float minZ = position[2] - radius;

    start.set(maxX, LAND_RAY_TOP, maxZ);
    end.set(maxX, LAND_RAY_BOTTOM, maxZ);
    order->addRay(start, end);
    start.set(minX, LAND_RAY_TOP, maxZ);
    end.set(minX, LAND_RAY_BOTTOM, maxZ);
    order->addRay(start, end);
    start.set(maxX, LAND_RAY_TOP, minZ);
    end.set(maxX, LAND_RAY_BOTTOM, minZ);
    order->addRay(start, end);
    start.set(minX, LAND_RAY_TOP, minZ);
    end.set(minX, LAND_RAY_BOTTOM, minZ);
    order->addRay(start, end);

    start.set(maxX, LAND_RAY_TOP, maxZ);
    order->_raymax = start;
    end.set(minX, LAND_RAY_BOTTOM, minZ);
    order->_raymin = end;
    order->_kind = HIT_LAND;
    traceOrder(order);

    int count = order->_hitdataCount;
    if (count > 0) {
        bool first = true;
        int best = 0;
        float bestHeight = 0.0f;
        float bestDistance = bestHeight;

        for (int i = 0; i < count; i++) {
            igHit *hit = OrderHit(order, i);
            if (up + hit->_pos[1] > position[1] && hit->_pos[1] - down < position[1]) {
                if (first) {
                    bestDistance = hit->_pos[1] - position[1];
                    first = false;
                    best = i;
                    bestHeight = hit->_pos[1];
                } else {
                    float distance = hit->_pos[1] - position[1];
                    if (distance > bestDistance) {
                        bestHeight = hit->_pos[1];
                        best = i;
                        bestDistance = distance;
                    }
                }
            }
        }
        if (first) {
            for (int i = 0; i < count; i++) {
                igHit *hit = OrderHit(order, i);
                float height = hit->_pos[1];
                if (height < position[1]) {
                    if (first) {
                        bestDistance = position[1] - height;
                        first = false;
                        best = i;
                        bestHeight = hit->_pos[1];
                    } else if (position[1] - height < bestDistance) {
                        bestHeight = height;
                        best = i;
                        bestDistance = position[1] - height;
                    }
                }
            }
            if (first) {
                for (int i = 0; i < count; i++) {
                    igHit *hit = OrderHit(order, i);
                    if (i == 0) {
                        bestHeight = hit->_pos[1];
                        best = i;
                        bestDistance = bestHeight;
                    } else if (hit->_pos[1] <= bestDistance) {
                        bestHeight = hit->_pos[1];
                        best = i;
                        bestDistance = hit->_pos[1];
                    }
                }
            }
        }
        if (bestHeight + up > position[1] && bestHeight - down < position[1]) {
            inWindow = true;
        } else {
            inWindow = false;
        }
        if (position[1] - bestHeight <= 0.0f) {
            grounded = true;
        } else {
            grounded = false;
        }
        position[1] = bestHeight;
        _messenger->clearInt();
        beHitLandResultData *result = order->_hitdataList->get(best);
        const char *name = result->_infoName;
        _messenger->appendInt(result->_ramNo);
        _messenger->appendString(name);
        found = true;
    } else {
        position[1] = -1.0f;
        found = false;
    }
    _messenger->clearBool();
    _messenger->clearVec3();
    _messenger->appendBool(inWindow);
    _messenger->appendBool(grounded);
    _messenger->appendBool(found);
    _messenger->appendVec3(igVec3f(position));
}

void beHitLandModel::updateBound(float *bound, float *value, int isMin) {
    float candidate = *value;
    float current = *bound;
    if (current < candidate) {
        if (isMin == 0) {
            *bound = candidate;
        }
    } else if (!(current <= candidate) && isMin == 1) {
        *bound = candidate;
    }
}

bool beHitLandModel::boundsOverlapXZ(float *boundMax, float *rayMax, float *boundMin, float *rayMin) {
    bool overlaps = false;
    if (!(boundMax[0] < rayMin[0]) && boundMin[0] <= rayMax[0] && !(boundMax[2] < rayMin[2]) && boundMin[2] <= rayMax[2]) {
        overlaps = true;
    }
    return overlaps;
}

/* Whether the switch's index-th child is on. */
static inline bool IsChildOn(igSwitch *node, int index)
{
    return node->_childMask->isOn(index) != 0;
}

/* Runs the order's rays through the check switch of every info whose kind the order asks for,
 * visiting only the children whose bounds overlap the rays' XZ extent; the hit callback records
 * the hits into the order. */
void beHitLandModel::traceOrder(beHitLandModelOrder *order)
{
    int rayCount = order->_rayCount;
    if (rayCount > 0) {
        igProbe *probe = _probe;
        probe->_rays->setCount(0);
        probe->_intersectFaceType->setCount(0);
        for (int i = 0; i < rayCount; i++) {
            _probe->appendRay(order->_rayList->get(i));
        }
        _hitTraversal->reset();
        _hitTraversal->_mode = 0;
        _hitTraversal->setOrder(order);
        _hitTraversal->setProbe(_probe);
        _hitTraversal->setHitFunction(hitProc);
        _hitTraversal->setMode(igIntersectTraversal::RAYS_POLYGON);
        igVec3f rayMax(order->_raymax);
        igVec3f rayMin(order->_raymin);
        /* matching construct: kinds and infoCount initialised in either order swap their spill slots or their loads (words 131 to
         * 136), through const accessors too; declared first and set second matches */
        int kinds;
        int infoCount = _infoList->getCount();
        kinds = order->_kind & HIT_KINDS;
        for (int i = 0; i < infoCount; i++) {
            beHitLandModelInfo *info = (beHitLandModelInfo *)_infoList->get(i);
            order->_infoName = info->getName();
            int kind = info->_kind;
            if ((kinds & kind) && (!(kind & HIT_NOT_TOGETHER) || !(order->_kind & HIT_NOT_TOGETHER)) && (!(order->_kind & HIT_FULL_CHECK) || (kind & HIT_FULL_CHECK))) {
                igSwitch *parts = info->_checkSwitch;
                int partCount = parts->getChildCount();
                if (kind & HIT_MOVING_PARTS) {
                    for (int j = 0; j < partCount; j++) {
                        if (IsChildOn(parts, j)) {
                            order->_ramNo = j;
                            beCopyTransform *part = (beCopyTransform *)parts->getChild(j);
                            igVec3f boundMax;
                            igVec3f boundMin;
                            igVec3f translation;
                            part->_m = part->_srcTransform->_m;
                            part->_m.getTranslation(translation);
                            igAABox *bound = (igAABox *)part->getChild(0)->_bound.p;
                            boundMax = bound->_max;
                            boundMin = bound->_min;
                            boundMax += translation;
                            boundMin += translation;
                            if (boundsOverlapXZ(boundMax.vec, rayMax.vec, boundMin.vec, rayMin.vec)) {
                                _hitTraversal->apply(part);
                            }
                        }
                    }
                } else {
                    for (int j = 0; j < partCount; j++) {
                        if (IsChildOn(parts, j)) {
                            order->_ramNo = j;
                            igNode *part = parts->getChild(j);
                            igAABox *bound = (igAABox *)part->_bound.p;
                            if (bound != 0) {
                                if (boundsOverlapXZ(bound->_max.vec, rayMax.vec, bound->_min.vec, rayMin.vec)) {
                                    _hitTraversal->apply(parts->getChild(j));
                                }
                            } else {
                                _hitTraversal->apply(part);
                            }
                        }
                    }
                }
            }
        }
    }
}

void beHitLandModelOrder::addHitResult(igHit *hit) {
    if (_hitdataCount >= _hitdataList->getCount()) {
        igSmartPointer<beHitLandResultData> created = beHitLandResultData::_instantiateRefFromPool(userPool(this));
        _hitdataList->append(created);
    }
    hit->_normal.transformVector(hit->_normal, *hit->_modelMat);
    _hitdataList->get(_hitdataCount)->setHit(*hit);
    beHitLandResultData *result = _hitdataList->get(_hitdataCount);
    result->_infoName = _infoName.p;
    _hitdataList->get(_hitdataCount)->_ramNo = _ramNo;
    _hitdataCount++;
}

void beHitLandModelOrder::addRay(const igVec3f &start, const igVec3f &end) {
    if (_rayCount >= _rayList->getCount()) {
        igSmartPointer<igRay> created = igRay::_instantiateRefFromPool(userPool(this));
        _rayList->append(created);
    }
    _rayList->get(_rayCount)->make(start, end);
    _rayCount++;
}

void beHitLandModelOrder::reset() {
    _kind = 0;
    _rayCount = 0;
    _hitdataCount = 0;
}
}
}
