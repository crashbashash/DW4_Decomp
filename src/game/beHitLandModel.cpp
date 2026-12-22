#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igobject_release.h"
#include "dw4/core/igObjectDispatchView.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/core/StringPool.h"
#include "dw4/game/beHitLandModel.h"
#include "dw4/game/beHitLandModelInfo.h"
#include "dw4/game/beHitLandResultData.h"
#include "dw4/game/beMessenger.h"
#include "dw4/core/igDataLists.h"
#include "dw4/scenegraph/igIntersectTraversal.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igObject.h"
#include "dw4/scenegraph/igProbe.h"
#include "dw4/scenegraph/igSwitch.h"
#include <math.h>
#include <string.h>
#include "dw4/core/igStringObj.h"
#include "dw4/support/emptyString.h"
#include "dw4/support/list-services.h"
#include "dw4/core/igNamedObjectList.h"
#include "dw4/core/igStringObjList.h"

extern "C" char HITLANDMODEL[];

namespace Gap {
namespace Bec {

/* What the hit-land traversal calls for each hit. */
int beHitLandModel::hitProc(igTraversal *traversal, igNode *node, igHit *hit) {
    ((beHitLandModelTraversal *)traversal)->_order->addHitResult(hit);
    return 0;
}

void beHitLandModel::prepare() {
    if (_order != 0) _order = 0;
    if (_hitTraversal != 0) _hitTraversal = 0;
    if (_probe != 0) _probe = 0;
    _isHitWall = 1;
    _mat90.makeRotationRadians(0.0f, 1.5707964f, 0.0f);
}

igMetaObject *beHitLandModel::getInfoMeta()
{
    return beHitLandModelInfo::getClassMeta();
}

void beHitLandModel::onAddRam(beBaseInfoRam *ram)
{
    beMessenger_RegisterReceiver((::beMessenger *)_messenger, (::beBaseInfoRam *)ram, HITLANDMODEL, 0, -1);
}

void beHitLandModel::updateRam(beBaseInfoRam *ram)
{
}

/* beMessenger_ResolveEnumValue values of the model's message names. */
enum HitLandModelMessage {
    MESSAGE_CHECKWALL, MESSAGE_CHECKWALLFULL, MESSAGE_CHECKLAND, MESSAGE_ONHIT, MESSAGE_OFFHIT
};

/* strcmp of a name against a string object's text, an unset string reading as empty. */
static inline int CompareStringObj(const char *name, igStringObj *string)
{
    const char *text = (const char *)string->_buffer;
    if (text == 0) text = g_stringObjEmptyText;
    return strcmp(name, text);
}

/* The memory pool for an object `owner` creates: its own, or the default one. */
static inline igMemoryPoolView *poolFor(igObject *owner) {
    igMemoryPoolView *pool = owner->getMemoryPool();
    return g_useOwnerAllocator ? pool : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
}

/* Answers a message to one of the model's rams: the wall and land checks, or switching the check
 * switch's child of the sent name on or off. */
int beHitLandModel::onMessage(beBaseInfoRam *ram, beMessengerWork *work)
{
    if (_order == 0) {
        int count = _infoList->getCount();
        for (int i = 0; i < count; i++) {
            igObjectList *names = ((beHitLandModelInfo *)_infoList->get(i))->_nameList;
            if (names != 0) names->getMeta();
        }
    }
    if (_order == 0) _order = beHitLandModelOrder::_instantiateRefFromPool(poolFor(this));
    if (_hitTraversal == 0) _hitTraversal = beHitLandModelTraversal::_instantiateRefFromPool(poolFor(this));
    if (_probe == 0) _probe = igProbe::_instantiateRefFromPool(poolFor(this));
    beHitLandModelInfo *info = (beHitLandModelInfo *)ram->_parentInfo;
    switch (beMessenger_ResolveEnumValue((::beMessenger *)_messenger, beHitLandModel_GetMessageEnum(), work->_message)) {
    case MESSAGE_CHECKWALL:
        if (_isHitWall) {
            checkWall();
        } else {
            beMessenger_ClearBool((::beMessenger *)_messenger);
            beMessenger_AppendBool((::beMessenger *)_messenger, 0);
        }
        break;
    case MESSAGE_CHECKWALLFULL:
        if (_isHitWall) {
            checkWallFull();
        } else {
            beMessenger_ClearBool((::beMessenger *)_messenger);
            beMessenger_AppendBool((::beMessenger *)_messenger, 0);
        }
        break;
    case MESSAGE_CHECKLAND:
        findLand();
        break;
    /* matching construct: register-allocator tracer — i declared before count in each name loop gives retail's i and count registers */
    case MESSAGE_ONHIT:
        if (info->_nameList != 0) {
            if (g_igStringObjList_metaObject == info->_nameList->getMeta()) {
                igStringObjList *names = (igStringObjList *)info->_nameList.p;
                int i;
                int count = names->_count;
                for (i = 0; i < count; i++) {
                    if (CompareStringObj(work->_infoName, ((igStringObj **)names->_data)[i]) == 0) {
                        info->_checkSwitch->activateChild(i);
                        break;
                    }
                }
            } else if (igNamedObjectList::getClassMeta() == info->_nameList->getMeta()) {
                igNamedObjectList *names = (igNamedObjectList *)info->_nameList.p;
                int i;
                int count = names->getCount();
                for (i = 0; i < count; i++) {
                    if (strcmp(work->_infoName, names->get(i)->getName()) == 0) {
                        info->_checkSwitch->activateChild(i);
                        break;
                    }
                }
            }
        }
        break;
    case MESSAGE_OFFHIT:
        if (info->_nameList != 0) {
            if (g_igStringObjList_metaObject == info->_nameList->getMeta()) {
                igStringObjList *names = (igStringObjList *)info->_nameList.p;
                int i;
                int count = names->_count;
                for (i = 0; i < count; i++) {
                    if (CompareStringObj(work->_infoName, ((igStringObj **)names->_data)[i]) == 0) {
                        info->_checkSwitch->deactivateChild(i);
                        break;
                    }
                }
            } else if (igNamedObjectList::getClassMeta() == info->_nameList->getMeta()) {
                igNamedObjectList *names = (igNamedObjectList *)info->_nameList.p;
                int i;
                int count = names->getCount();
                for (i = 0; i < count; i++) {
                    if (strcmp(work->_infoName, names->get(i)->getName()) == 0) {
                        info->_checkSwitch->deactivateChild(i);
                        break;
                    }
                }
            }
        }
        break;
    default:
        beMessenger_ClearBool((::beMessenger *)_messenger);
        beMessenger_AppendBool((::beMessenger *)_messenger, 0);
        return 0;
    }
    return 1;
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* The angle between two vectors. */
static inline float AngleBetween(const igVec3f &a, const igVec3f &b)
{
    float cosine = a.dot(b) / (a.length() * b.length());
    return acosf(MIN(MAX(cosine, -1.0f), 1.0f));
}

static inline igHit *OrderHit(beHitLandModelOrder *order, int index)
{
    return &order->_hitdataList->get(index)->_hit;
}

/* Checks the probe segment of 1.42 radii either side of the messenger's position along its direction
 * for walls, with two more segments beside it a radius away (int 1 set skips that check). On a hit it
 * moves the position back along the direction to the nearest wall the closer side probes find, then
 * probes sideways three quarters of the reach ahead and pushes the position off the nearest wall
 * along the wall's normal. Posts the hit's ram number and info name, the position and whether a wall
 * was hit. */
void beHitLandModel::checkWall()
{
    float radius;
    float height;
    float reach;
    int kind;
    int skipPreCheck;
    bool hit;
    bool wallAhead;

    if (beMessenger_GetBoolCount((::beMessenger *)_messenger) != 0) return;
    if (beMessenger_GetVec3Count((::beMessenger *)_messenger) == 0) return;
    if (beMessenger_GetFloatCount((::beMessenger *)_messenger) == 0) return;
    if (beMessenger_GetIntCount((::beMessenger *)_messenger) == 0) return;
    igVec3f position = beMessenger_GetVec3((::beMessenger *)_messenger, 0);
    igVec3f direction = beMessenger_GetVec3((::beMessenger *)_messenger, 1);
    radius = beMessenger_GetFloat((::beMessenger *)_messenger, 0);
    beMessenger_GetFloat((::beMessenger *)_messenger, 1);
    height = beMessenger_GetFloat((::beMessenger *)_messenger, 2);
    kind = beMessenger_GetInt((::beMessenger *)_messenger, 0);
    skipPreCheck = beMessenger_GetInt((::beMessenger *)_messenger, 1);
    beMessenger_ClearInt((::beMessenger *)_messenger);
    hit = false;
    reach = 1.42f * radius;
    wallAhead = false;
    igVec3f start(position[0], height + position[1], position[2]);
    igVec3f end(start);
    igVec3f side;
    igVec3f_TransformVector(side.vec, direction.vec, _mat90.m);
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
        order->_kind = kind & ~1;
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
        updateBound(max.vec, rightStart.vec, 0);
        updateBound(max.vec, leftEnd.vec, 0);
        updateBound(max.vec, rightEnd.vec, 0);
        updateBound(&max.vec[2], &rightStart.vec[2], 0);
        updateBound(&max.vec[2], &leftEnd.vec[2], 0);
        updateBound(&max.vec[2], &rightEnd.vec[2], 0);
        order->_raymax.set(max[0], position[1], max[2]);
        igVec3f min(leftStart);
        updateBound(min.vec, rightStart.vec, 1);
        updateBound(min.vec, leftEnd.vec, 1);
        updateBound(min.vec, rightEnd.vec, 1);
        updateBound(&min.vec[2], &rightStart.vec[2], 1);
        updateBound(&min.vec[2], &leftEnd.vec[2], 1);
        updateBound(&min.vec[2], &rightEnd.vec[2], 1);
        order->_raymin.set(min[0], position[1], min[2]);
        traceOrder(order);
        if (order->_hitdataCount > 0) wallAhead = true;
    } else {
        wallAhead = true;
    }
    /* matching construct: hand search — the comparison with true is what keeps the andi/li/bne test */
    if (wallAhead == true) {
        _order->reset();
        beHitLandModelOrder *order = _order;
        float probeLength = reach + reach;
        kind &= ~1;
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
            updateBound(max.vec, rightStart.vec, 0);
            updateBound(max.vec, leftEnd.vec, 0);
            updateBound(max.vec, rightEnd.vec, 0);
            updateBound(&max.vec[2], &rightStart.vec[2], 0);
            updateBound(&max.vec[2], &leftEnd.vec[2], 0);
            updateBound(&max.vec[2], &rightEnd.vec[2], 0);
            order->_raymax.set(max[0], position[1], max[2]);
            igVec3f min(leftStart);
            updateBound(min.vec, rightStart.vec, 1);
            updateBound(min.vec, leftEnd.vec, 1);
            updateBound(min.vec, rightEnd.vec, 1);
            updateBound(&min.vec[2], &rightStart.vec[2], 1);
            updateBound(&min.vec[2], &leftEnd.vec[2], 1);
            updateBound(&min.vec[2], &rightEnd.vec[2], 1);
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
                beHitLandResultData *result = order->_hitdataList->get(best);
                const char *name = result->_infoName.p;
                beMessenger_AppendInt((::beMessenger *)_messenger, result->_ramNo);
                beMessenger_AppendString((::beMessenger *)_messenger, (const char *)name);
                hit = true;
            }
        }
        /* matching construct: hand search — this probe's locals in their own scope give its order retail's register */
        {
            _order->reset();
            beHitLandModelOrder *order = _order;
            order->_kind = kind;
            igVec3f centre(position[0], height + position[1], position[2]);
            {
                igVec3f offset(0.0f, 0.0f, 0.0f);
                offset.addScaled((3.0f * reach) / 4.0f, direction);
                centre += offset;
            }
            igVec3f left(centre);
            left.addScaled(reach, side);
            order->addRay(centre, left);
            igVec3f right(centre);
            right.addScaled(-reach, side);
            order->addRay(centre, right);
            igVec3f max(left);
            updateBound(max.vec, right.vec, 0);
            updateBound(&max.vec[2], &right.vec[2], 0);
            order->_raymax.set(max[0], position[1], max[2]);
            igVec3f min(left);
            updateBound(min.vec, right.vec, 1);
            updateBound(&min.vec[2], &right.vec[2], 1);
            order->_raymin.set(min[0], position[1], min[2]);
            traceOrder(order);
            int count = order->_hitdataCount;
            int nearest = 0;
            if (count > 0) {
                for (int j = 1; j < count; j++) {
                    if (OrderHit(order, j)->_len < OrderHit(order, nearest)->_len) nearest = j;
                }
                igHit *wall = OrderHit(order, nearest);
                float push = (reach - wall->_len) * cosf(AngleBetween(wall->_normal, wall->_normal));
                position.addScaled(push, wall->_normal);
                beHitLandResultData *result = order->_hitdataList->get(nearest);
                const char *name = result->_infoName.p;
                beMessenger_AppendInt((::beMessenger *)_messenger, result->_ramNo);
                beMessenger_AppendString((::beMessenger *)_messenger, (const char *)name);
                hit = true;
            }
        }
    }
    beMessenger_ClearBool((::beMessenger *)_messenger);
    beMessenger_ClearVec3((::beMessenger *)_messenger);
    beMessenger_AppendVec3((::beMessenger *)_messenger, position);
    beMessenger_AppendBool((::beMessenger *)_messenger, hit);
}

/* Casts eight horizontal rays 45 degrees apart, 3.5 radii long, from the messenger's position (2.15
 * radii when none hits), takes the nearest wall hit and pushes the position out of the wall along its
 * normal; posts the hit's ram number and info name, the position and whether a wall was hit. */
void beHitLandModel::checkWallFull()
{
    float radius;
    float height;
    int kind;
    bool hit;

    if (beMessenger_GetBoolCount((::beMessenger *)_messenger) != 0) return;
    if (beMessenger_GetVec3Count((::beMessenger *)_messenger) == 0) return;
    if (beMessenger_GetFloatCount((::beMessenger *)_messenger) == 0) return;
    if (beMessenger_GetIntCount((::beMessenger *)_messenger) == 0) return;
    igVec3f position = beMessenger_GetVec3((::beMessenger *)_messenger, 0);
    radius = beMessenger_GetFloat((::beMessenger *)_messenger, 0);
    beMessenger_GetFloat((::beMessenger *)_messenger, 1);
    height = beMessenger_GetFloat((::beMessenger *)_messenger, 2);
    kind = beMessenger_GetInt((::beMessenger *)_messenger, 0);
    beMessenger_GetInt((::beMessenger *)_messenger, 1);
    beMessenger_ClearInt((::beMessenger *)_messenger);
    hit = false;
    {
        float reach = 3.5f * radius;
        _order->reset();
        beHitLandModelOrder *order = _order;
        kind &= ~1;
        order->_kind = kind | 0x1000;
        igVec3f direction(1.0f, 0.0f, 0.0f);
        igMatrix44f rotation;
        rotation.makeRotationRadians(0.0f, 0.7853982f, 0.0f);
        igVec3f centre(position[0], height + position[1], position[2]);
        igVec3f max(centre);
        igVec3f min(centre);
        for (int i = 0; i < 8; i++) {
            igVec3f end(centre);
            end.addScaled(reach, direction);
            order->addRay(centre, end);
            updateBound(max.vec, end.vec, 0);
            updateBound(&max.vec[2], &end.vec[2], 0);
            updateBound(min.vec, end.vec, 1);
            updateBound(&min.vec[2], &end.vec[2], 1);
            if (i >= 7) break;
            igVec3f_TransformVector(direction.vec, (const float *)&direction[0], (const float *)&rotation);
            direction.normalize();
        }
        order->_raymax.set(max[0], position[1], max[2]);
        order->_raymin.set(min[0], position[1], min[2]);
        traceOrder(order);
        int count = order->_hitdataCount;
        int nearest = 0;
        if (count > 0) {
            for (int j = 1; j < count; j++) {
                if (OrderHit(order, j)->_len < OrderHit(order, nearest)->_len) nearest = j;
            }
            igHit *wall = OrderHit(order, nearest);
            float push = (reach - wall->_len) * cosf(AngleBetween(wall->_normal, wall->_normal));
            position.addScaled(push, wall->_normal);
            beHitLandResultData *result = order->_hitdataList->get(nearest);
            const char *name = result->_infoName.p;
            beMessenger_AppendInt((::beMessenger *)_messenger, result->_ramNo);
            beMessenger_AppendString((::beMessenger *)_messenger, (const char *)name);
            hit = true;
        }
    }
    /* matching construct: hand search — the comparison with false is what keeps the lbu/move test */
    if (hit == false) {
        float reach = 2.15f * radius;
        _order->reset();
        beHitLandModelOrder *order = _order;
        order->_kind = kind;
        igVec3f direction(1.0f, 0.0f, 0.0f);
        igMatrix44f rotation;
        rotation.makeRotationRadians(0.0f, 0.7853982f, 0.0f);
        igVec3f centre(position[0], height + position[1], position[2]);
        igVec3f max(centre);
        igVec3f min(centre);
        for (int i = 0; i < 8; i++) {
            igVec3f end(centre);
            end.addScaled(reach, direction);
            order->addRay(centre, end);
            updateBound(max.vec, end.vec, 0);
            updateBound(&max.vec[2], &end.vec[2], 0);
            updateBound(min.vec, end.vec, 1);
            updateBound(&min.vec[2], &end.vec[2], 1);
            if (i >= 7) break;
            igVec3f_TransformVector(direction.vec, (const float *)&direction[0], (const float *)&rotation);
            direction.normalize();
        }
        order->_raymax.set(max[0], position[1], max[2]);
        order->_raymin.set(min[0], position[1], min[2]);
        traceOrder(order);
        int count = order->_hitdataCount;
        int nearest = 0;
        if (count > 0) {
            for (int j = 1; j < count; j++) {
                if (OrderHit(order, j)->_len < OrderHit(order, nearest)->_len) nearest = j;
            }
            igHit *wall = OrderHit(order, nearest);
            float push = (reach - wall->_len) * cosf(AngleBetween(wall->_normal, wall->_normal));
            position.addScaled(push, wall->_normal);
            beHitLandResultData *result = order->_hitdataList->get(nearest);
            const char *name = result->_infoName.p;
            beMessenger_AppendInt((::beMessenger *)_messenger, result->_ramNo);
            beMessenger_AppendString((::beMessenger *)_messenger, (const char *)name);
            hit = true;
        }
    }
    beMessenger_ClearBool((::beMessenger *)_messenger);
    beMessenger_ClearVec3((::beMessenger *)_messenger);
    beMessenger_AppendVec3((::beMessenger *)_messenger, position);
    beMessenger_AppendBool((::beMessenger *)_messenger, hit);
}

/* Height of the landing point of the order's index-th hit. */
/* Casts four vertical probe rays at the corners of the square of half-width radius around the
 * messenger's position, picks the landing hit (the highest one inside the up/down window, else the
 * highest below, else the lowest) and posts the result back to the messenger. */
void beHitLandModel::findLand()
{
    bool inWindow;
    bool grounded;
    bool found;
    float radius;
    float up;
    float down;
    float maxX;
    float minX;
    float maxZ;
    float minZ;
    beHitLandModelOrder *order;
    int count;

    if (beMessenger_GetBoolCount((::beMessenger *)_messenger) != 0) return;
    if (beMessenger_GetVec3Count((::beMessenger *)_messenger) == 0) return;
    if (beMessenger_GetFloatCount((::beMessenger *)_messenger) == 0) return;
    igVec3f position = beMessenger_GetVec3((::beMessenger *)_messenger, 0);
    igVec3f start;
    igVec3f end;
    radius = beMessenger_GetFloat((::beMessenger *)_messenger, 0);
    up = beMessenger_GetFloat((::beMessenger *)_messenger, 1);
    down = beMessenger_GetFloat((::beMessenger *)_messenger, 2);
    inWindow = false;
    grounded = false;
    _order->reset();
    order = _order;
    maxX = radius + position[0];
    maxZ = radius + position[2];
    minX = position[0] - radius;
    minZ = position[2] - radius;

    start[0] = maxX; start[1] = 1000.0f; start[2] = maxZ;
    end[0] = maxX; end[1] = -100.0f; end[2] = maxZ;
    order->addRay(start, end);
    start[0] = minX; start[1] = 1000.0f; start[2] = maxZ;
    end[0] = minX; end[1] = -100.0f; end[2] = maxZ;
    order->addRay(start, end);
    start[0] = maxX; start[1] = 1000.0f; start[2] = minZ;
    end[0] = maxX; end[1] = -100.0f; end[2] = minZ;
    order->addRay(start, end);
    start[0] = minX; start[1] = 1000.0f; start[2] = minZ;
    end[0] = minX; end[1] = -100.0f; end[2] = minZ;
    order->addRay(start, end);

    start[0] = maxX; start[1] = 1000.0f; start[2] = maxZ;
    order->_raymax = start;
    end[0] = minX; end[1] = -100.0f; end[2] = minZ;
    order->_raymin = end;
    order->_kind = 1;
    traceOrder(order);

    count = order->_hitdataCount;
    if (count > 0) {
        bool first = true;
        int best = 0;
        float bestHeight = 0.0f;
        float bestDistance = bestHeight;
        beHitLandResultData *result;
        const char *name;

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
        beMessenger_ClearInt((::beMessenger *)_messenger);
        result = order->_hitdataList->get(best);
        name = result->_infoName.p;
        beMessenger_AppendInt((::beMessenger *)_messenger, result->_ramNo);
        beMessenger_AppendString((::beMessenger *)_messenger, (const char *)name);
        found = true;
    } else {
        position[1] = -1.0f;
        found = false;
    }
    beMessenger_ClearBool((::beMessenger *)_messenger);
    beMessenger_ClearVec3((::beMessenger *)_messenger);
    beMessenger_AppendBool((::beMessenger *)_messenger, inWindow);
    beMessenger_AppendBool((::beMessenger *)_messenger, grounded);
    beMessenger_AppendBool((::beMessenger *)_messenger, found);
    beMessenger_AppendVec3((::beMessenger *)_messenger, position);
}

void beHitLandModel::updateBound(float *bound, float *value, int isMin) {
    float b;
    float a;
    b = *value;
    a = *bound;
    if (a < b) {
        if (isMin == 0) {
            *bound = b;
        }
    } else if (!(a <= b) && (isMin == 1)) {
        *bound = b;
    }
}

bool beHitLandModel::boundsOverlapXZ(float *boundMax, float *rayMax, float *boundMin, float *rayMin) {
    bool overlaps = false;
    if (!(boundMax[0] < rayMin[0]) && (boundMin[0] <= rayMax[0]) && !(boundMax[2] < rayMin[2]) && (boundMin[2] <= rayMax[2])) {
        overlaps = true;
    }
    return overlaps;
}

/* Whether the switch's index-th child is on. */
static inline bool IsChildOn(igSwitch *node, int index)
{
    /* matching construct: hand search — `? true : false` keeps the bool (sltu) ahead of the branch, which isOn folds */
    return ((1 << (index & 31)) & node->_childMask->get((unsigned)index >> 5)) ? true : false;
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
        /* matching construct: hand search — kinds declared before infoCount orders their two spill slots */
        int kinds;
        int infoCount = _infoList->getCount();
        kinds = order->_kind & 0x1FF;
        for (int i = 0; i < infoCount; i++) {
            beHitLandModelInfo *info = (beHitLandModelInfo *)_infoList->get(i);
            order->_infoName = info->getName();
            int kind = info->_kind;
            if ((kinds & kind) && (!(kind & 0x800) || !(order->_kind & 0x800)) && (!(order->_kind & 0x1000) || (kind & 0x1000))) {
                igSwitch *parts = info->_checkSwitch;
                int partCount = parts->getChildCount();
                if (kind & 0x400) {
                    for (int j = 0; j < partCount; j++) {
                        if (IsChildOn(parts, j)) {
                            order->_ramNo = j;
                            beCopyTransform *part = (beCopyTransform *)parts->getChild(j);
                            igVec3f boundMax;
                            igVec3f boundMin;
                            igVec3f translation;
                            part->_m = part->_srcTransform->_m;
                            igMatrix44f_GetTranslation(part->_m.m, translation.vec);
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
        igSmartPointer<beHitLandResultData> created(beHitLandResultData::_instantiateFromPool(poolFor(this)));
        _hitdataList->append(created);
    }
    igVec3f_TransformVector(hit->_normal.vec, hit->_normal.vec, hit->_modelMat->m);
    _hitdataList->get(_hitdataCount)->setHit(*hit);
    beHitLandResultData *result = _hitdataList->get(_hitdataCount);
    result->_infoName = _infoName.p;
    _hitdataList->get(_hitdataCount)->_ramNo = _ramNo;
    _hitdataCount++;
}

void beHitLandModelOrder::addRay(const igVec3f &start, const igVec3f &end) {
    if (_rayCount >= _rayList->getCount()) {
        igSmartPointer<igRay> created(igRay::_instantiateFromPool(poolFor(this)));
        _rayList->append(created);
    }
    _rayList->get(_rayCount)->make(start, end);
    _rayCount = _rayCount + 1;
}

void beHitLandModelOrder::reset() {
    _kind = 0;
    _rayCount = 0;
    _hitdataCount = 0;
}
}
}
