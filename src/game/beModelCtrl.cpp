#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include "dw4/datapump/igRandomNumberDispatchView.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/scenegraph/igTraversal.h"
#include "dw4/scenegraph/igCommonTraversal.h"
#include "dw4/game/be.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beModelCtrl.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/beTargetObj.h"
#include "dw4/game/beTime.h"
#include "dw4/support/emptyString.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
/* The messages a beModelCtrl answers, in the order of its message enum (beModelCtrl_GetMessageEnum). */
enum beModelCtrlMessage {
    MSG_GENERATE,
    MSG_GENERATE_NDSP,
    MSG_REMOVE,
    MSG_GETINFONAME,
    MSG_GETINFONAME_RUN,
    MSG_SETMATRIX,
    MSG_CHKBULLET,
    MSG_SETLABEL,
    MSG_SETEFFECT,
    MSG_SETSOUND,
    MSG_GETMATRIX,
    MSG_GETMATRIX_ALL,
    MSG_GETMATRIX_ACTIVE,
    MSG_GETTRCDATA,
    MSG_GETHP,
    MSG_SETHP,
    MSG_GETRECNO,
    MSG_ACTION1,
    MSG_ONCTRL,
    MSG_OFCTRL,
    MSG_ONFREEZE,
    MSG_OFFREEZE,
    MSG_SETLODHIGH,
    MSG_RESETLODHIGH,
    MSG_MOVETRANS,
    MSG_SETCONVEYOR,
    MSG_SETQUICKSAND,
    MSG_SETSLIPPEDFLOOR,
    MSG_ISRUN,
    MSG_ISSEQNAME,
    MSG_ONHITBULLETBOX,
    MSG_OFHITBULLETBOX,
    MSG_GETSEQNAMELIST,
};

/* The entries of a work's _moveObjectList: the three axes the model moves along, and its turn about y. */
enum MoveObjectIndex { MOVE_X, MOVE_Y, MOVE_Z, MOVE_TURN };

/* beModelCtrlMoveObject::_mode: how the speed changes, towards the positive side or the negative one. */
enum MoveMode { SPEED_UP, SPEED_UP_BACK, SLOW_DOWN, SLOW_DOWN_BACK, PUSH, PUSH_BACK };

/* What queryMove is asked. */
enum MoveQuery { IS_MOVING, IS_TURNING, IS_MOVING_Y, IS_JUMPING, IS_FALLING, STOP_FALLING };

/* beModelCtrlInfoWork::_ctrlSt0: what the pad does, set by a CTRL command. */
enum ControlState { CTRL_NONE, CTRL_ON_WALK, CTRL_TO_WALK, CTRL_TO_WAIT, CTRL_IS_LIVE };

/* _modelRamNo of the ride-ons that are no model but a floor. */
enum FloorRideOn { FIRST_FLOOR = 100, SLIPPED_FLOOR = 104 };

/* A component of a vector by index, read through the vector's address.
 * matching construct: only this inline read gives the generate handler retail's float registers (the degree
 * factor in $f2, x in $f3); .x/.y/.z, igVec3f::operator[] and the same cast written in place exchange the two.
 * operator[] written this way matches here too, but beWaterPlain_UpdateRam needs its (&x)[i] form. */
static inline float Component(const igVec3f &v, int i) { return ((const float *)&v)[i]; }

extern "C" int beMeterCtrlNode_TraversalFunction(igCommonTraversal *traversal, void *node);

int beMeterCtrlNode_TraversalFunction(igCommonTraversal *traversal, void *node)
{
    Gap::Bec::beMeterCtrlNode *meter = (Gap::Bec::beMeterCtrlNode *)node;
    return meter->traverse((Gap::Sg::igCommonTraversal *)traversal, meter);
}

namespace Gap {
namespace Bec {

/* Pops the attribute pushed for a subtree and the traversal time, and passes the subtree's result on. */
static inline int popSubtree(igCommonTraversal *traversal, igAttrStackManager *attrs, igAttr *pushed, const int result)
{
    attrs->fastPopAttr(pushed);
    traversal->popTime();
    return result;
}

/* Meter nodes run their children once per entry of the time list, each time with the matrix
 * translated by the node's number offset; a plain node pushes the first time only. */
int beMeterCtrlNode::traverse(igCommonTraversal *traversal, beMeterCtrlNode *data)
{
    igTimeAttr *clock;
    igLongList *times;
    float modelView[16];
    igAttrStack *matrices;
    long long time;
    igVec3f translation;
    int result;
    igAttrStackManager *attrs;
    igModelViewMatrixAttr *matrixAttr;
    igNode *firstChild;
    igTimeAttr *timeAttr;
    int count;
    int i;

    attrs = traversal->_attrStack.p;
    matrices = attrs->getStacksArray()[attrs->getAttrHandle(igModelViewMatrixAttr::getClassMeta())];
    result = 0;
    if (_isMeter) {
        times = _timeList;
        if (times->_count != 0) {
            time = times->get(0);
            timeAttr = traversal->_timePool->allocate();
            timeAttr->set(time);
            traversal->pushTime(time);
            attrs->fastPushAttr(timeAttr);
            result = igTraverseGroup(traversal, this);
            attrs->fastPopAttr(timeAttr);
            traversal->popTime();
        }
    } else {
        firstChild = data->_childList->get(0);
        igMatrix44f_MakeIdentity(modelView);
        matrixAttr = traversal->_matrixPool->allocate();
        igMatrix44f_CopyMatrix(modelView, ((igModelViewMatrixAttr *)matrices->getTop())->_m.m);
        igMatrix44f_GetTranslation(modelView, translation.vec);
        clock = traversal->_timePool->allocate();
        count = _timeList->getCount();
        for (i = 0; i < count; i++) {
            time = _timeList->get(i);
            if (i != 0) {
                /* matching construct: the offset through a named const reference; `translation +=` the
                 * field itself moves the x load of translation behind the offset's */
                const igVec3f &offset = _numberOffset;
                translation += offset;
            }
            igMatrix44f_SetTranslation(modelView, translation.vec);
            matrixAttr->setMatrix((const igMatrix44f &)modelView);
            clock->set(time);
            traversal->pushTime(time);
            attrs->fastPushAttr(matrixAttr);
            /* the digit's own traversal result is dropped, so a prune or abort below a digit never stops the walk */
            traversal->dispatch(firstChild);
            result = popSubtree(traversal, attrs, matrixAttr, result);
            if (result == 1) {
                result = 0;
                break;
            }
            if (result == 2) break;
        }
    }
    if (result == 2) {
        return 2;
    }
    return 0;
}

void beMeterCtrlNode::userRegister()
{
    igMetaObject *meta = getClassTypeSafe();
    igTraversal::_setFunction(igCommonTraversal::_getTraversalFunctions(), meta, (igTraversalFunction *)beMeterCtrlNode_TraversalFunction);
}

void beModelCtrl::drawDebugHitBox(igNode *node, igAABox *box, float *color)
{
}

/* igTDataList's append for a vector.
 * matching construct: retail adds one to the count it has; the list's own append reads the count again */
static inline void appendVector(igVec3fList *list, const igVec3f &vector)
{
    const int count = list->_count;
    if (count < list->_capacity) {
        list->_count = count + 1;
    } else {
        list->resizeAndSetCount(count + 1, sizeof(igVec3f));
    }
    list->get(count) = vector;
}

/* The model's hit boxes at its place: the info's boxes, moved by the model's matrix but keeping their
 * size. They are worked out once per `time`. */
igAABoxList *beModelCtrlInfoHitBody::getAABoxList(beBaseInfoRam *ram, const igMatrix44f *matrix, long long time)
{
    if (_isFirst) {
        igAABoxList *boxes = ((beModelCtrlInfoDataHit *)ram->_parentInfo->getData("HIT"))->_hitBulletAABoxList;
        _orgAABoxList = boxes;
        _count = boxes->_count;
        int n = _count;
        for (int i = 0; i < n; i++) {
            igAABox *box = _orgAABoxList->get(i);
            igVec3f center;
            igVec3f below;
            igVec3f above;
            igAABox::igAABoxGetCenter(box, center);
            for (int j = 0; j < 3; j++) {
                float d = center[j] - box->_min[j];
                below[j] = d < 0.0f ? -d : d;
                d = box->_max[j] - center[j];
                above[j] = d < 0.0f ? -d : d;
            }
            appendVector(_AABoxMinList, below);
            appendVector(_AABoxMaxList, above);
            igSmartPointer<igAABox> placed(igAABox::_instantiateFromPool(userPool(this)));
            _AABoxList->append(placed);
        }
        _isFirst = false;
    }
    if (time != _calcTime) {
        int n;
        int i;
        _calcTime = time;
        n = _count;
        for (i = 0; i < n; i++) {
            igAABox *src = _orgAABoxList->get(i);
            igAABox *dst = _AABoxList->get(i);
            igVec3f center;
            igVec3f below;
            igVec3f above;
            int k;
            for (k = 0; k < 3; k++) {
                dst->_min[k] = src->_min[k];
                dst->_max[k] = src->_max[k];
            }
            igAABox::igAABoxTransform(dst, *matrix);
            center.combine(0.5f, dst->_min, 0.5f, dst->_max);
            below = _AABoxMinList->get(i);
            above = _AABoxMaxList->get(i);
            for (k = 0; k < 3; k++) {
                dst->_min[k] = center[k] - below[k];
                dst->_max[k] = center[k] + above[k];
            }
        }
    }
    return _AABoxList;
}

void beModelCtrl::prepare()
{
    if (_luaManager == 0) {
        _luaManager = (beLua *)_insight->getManagerByType(g_beLua_metaObject);
    }
    if (_targetObj == 0) {
        _targetObj = (beTargetObj *)_insight->getManagerByType(beTargetObj::getClassMeta());
    }
}

igMetaObject *beModelCtrl::getInfoMeta()
{
    return beModelCtrlInfo::getClassMeta();
}

/* Takes the infos of its own class and kind. */
bool beModelCtrl::appendInfo(igInfo *info)
{
    igMetaObject *infoMeta = getInfoMeta();
    if (infoMeta == info->getMeta() && isKind(((beModelCtrlInfo *)info)->_kindString) == true) {
        beBaseInfoManager::appendInfo(info);
        return true;
    }
    return false;
}

/* Registers the row for the messages its hit data asks for. */
void beModelCtrl::onAddRam(beBaseInfoRam *ram)
{
    beBaseInfo *info;
    beModelCtrlInfoDataHit *hit;

    info = ram->_parentInfo;
    _messenger->registerReceiverFromInfo(ram, "MODELCTRL");
    hit = (beModelCtrlInfoDataHit *)info->getData("HIT");
    if (hit != 0) {
        if (hit->_isHitPlayerBullet) {
            _messenger->registerReceiverFromInfo(ram, "HITPLAYERBULLET");
        }
        if (hit->_isHitPlayerTalk) {
            _messenger->registerReceiverFromInfo(ram, "HITPLAYERTALK");
        }
        if (hit->_isHitEnemyBullet) {
            _messenger->registerReceiverFromInfo(ram, "HITENEMYBULLET");
        }
    }
    registerReceiver(ram);
}

void beModelCtrl::registerReceiver(beBaseInfoRam *ram)
{
}

/* Steers by the AI map the script chose: when the AI timer has run out, picks an entry of the zone the
 * target's distance falls in, by a roll of 16, and turns towards it; the entry's sequence becomes the
 * key input. */
void beModelCtrl::updateMapAI(void *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work, beModelCtrlInfoDataAIM *aim)
{
    igVec3f pos;
    beModelCtrlInfoRamData *ramData;
    beModelCtrlAIData *zone;
    beModelCtrlInfoAI *ai;
    beModelCtrlAIMap *map;
    beModelCtrlAIDataList *zoneList;
    int roll;
    int i;
    int count;
    float distance;
    ramData = (beModelCtrlInfoRamData *)ram->getData("ONE");
    ai = work->_aI;
    igStringRef seqName;
    if (ram->isTimerExpired("AITIMER")) {
        map = aim->_aIMapList->get(ai->_mapNo);
        if (map->_targetType == 0) {
            map->setTargetType("NEAR");
        }
        if (strcmp(map->_targetType, "WPOS") == 0) {
            pos = work->_aI->_worldPos;
            if (beTargetObj::setTarget(ramData->_node->_m.m, pos.vec) == 0) {
                return;
            }
        } else {
            if (beTargetObj::selectTarget(ramData->_node->_m.m, "PLAYER", map->_targetType) == 0) {
                return;
            }
        }
        distance = beTargetObj::getTargetDistanceSq();
        work->_directionLimiter[1] = map->_rotLimiter;
        if (!(map->_x1Square <= distance)) {
            zoneList = map->_zoneA;
        } else if (!(map->_x2Square <= distance)) {
            zoneList = map->_zoneB;
        } else if (!(map->_x3Square <= distance)) {
            zoneList = map->_zoneC;
        } else {
            zoneList = map->_zoneD;
        }
        roll = _system->_random->getNumber() & 0xf;
        count = zoneList->_count;
        for (i = 0; i < count; i++) {
            zone = zoneList->get(i);
            if (roll < zone->_limit) break;
        }
        /* the original leaves zone unset for an empty zone list */
        work->_targetDirection[1] = beTargetObj::getTargetBearing(zone->_dirRadian);
        seqName = zone->getName();
        ram->startTimer("AITIMER", FramesToTime(zone->_time));
    } else {
        seqName = (const char *)ai->_seqName;
    }
    work->_keyInput = strcmp(seqName, "SQ_WALK") == 0;
    work->setKeyEventName(seqName);
    ai->setSeqName(seqName);
}

/* Turns the model towards the target while its homing timers run: pitch from the height difference
 * and the distance, yaw from the horizontal offset. */
void beModelCtrl::updateHomingAI(beModelCtrlInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work, beModelCtrlInfoDataAIH *homing)
{
    beModelCtrlInfoRamData *ramData;
    unsigned char turnX;
    unsigned char turnY;
    beModelCtrlInfoAI *ai;
    float distanceSq;
    ramData = (beModelCtrlInfoRamData *)ram->getData("ONE");
    ai = work->_aI;
    turnX = 1;
    turnY = 0;
    switch (ai->_hStatus) {
    case 0:
        ram->startTimer("AITIMER", FramesToTime(homing->_firstFrame));
        ai->_hStatus = 1;
    case 1:
        if (ram->isTimerExpired("AITIMER") != false) {
            turnY = 1;
            ai->_hStatus = 2;
        }
        break;
    case 2:
        ram->startTimer("AITIMER", FramesToTime(homing->_secondFrame));
        ai->_hStatus = 3;
    case 3:
        if (ram->isTimerExpired("AITIMER") != false) {
            turnY = 1;
            ai->_hStatus = 2;
        }
        break;
    case 4:
        turnX = 0;
        break;
    }
    if ((turnX && homing->_isXHoming) || (turnY && homing->_isYHoming)) {
        if (turnY) {
            ai->_hCount++;
            if (homing->_limitCount <= ai->_hCount) {
                ai->_hStatus = 4;
            }
        }
        if (strcmp(info->_kindString, "KIND_EBULLET") == 0) {
            if (beTargetObj::selectTarget(ramData->_node->_m.m, "PLAYER", "NEAR") == 0) {
                return;
            }
        } else {
            if (beTargetObj::selectTarget(ramData->_node->_m.m, "ENEMY", "NEAR") == 0) {
                return;
            }
        }
        distanceSq = beTargetObj::getTargetDistanceSq();
        if (distanceSq <= homing->_areaSquare) {
            const igVec3f *o = beTargetObj::getOrigin();
            float originX = o->vec[0], originY = o->vec[1], originZ = o->vec[2];
            const igVec3f *t = beTargetObj::getTargetPosition();
            float targetX = t->vec[0], targetY = t->vec[1], targetZ = t->vec[2];
            if (turnX && homing->_isXHoming) {
                work->_directionLimiter[0] = homing->_limitRotX;
                work->_targetDirection[0] = -atan2f(targetY + work->_aIHOffsetY - originY, sqrtf(distanceSq));
            }
            if (turnY && homing->_isYHoming) {
                work->_directionLimiter[1] = homing->_limitRotY;
                work->_targetDirection[1] = atan2f(targetX - originX, targetZ - originZ);
            }
            updateDirection(info, ram, work, 0);
            work->_targetDirection[1] = work->_direction[1];
        }
    }
}

/* CTRL command: what the pad does from here on, and whether the model falls. */
bool beModelCtrl::runCtrl(beModelCtrlInfoWork *work, beModelCtrlCTRL *command)
{
    const char *name = command->getName();
    if (strcmp(name, "onWalk") == 0) {
        work->_ctrlSt0 = CTRL_ON_WALK;
        work->_ctrlSt1 = 0;
    } else if (strcmp(name, "toWalk") == 0) {
        work->_ctrlSt0 = CTRL_TO_WALK;
        work->_ctrlSt1 = 0;
    } else if (strcmp(name, "toWait") == 0) {
        work->_ctrlSt0 = CTRL_TO_WAIT;
        work->_ctrlSt1 = 0;
    } else if (strcmp(name, "isLive") == 0) {
        work->_ctrlSt0 = CTRL_IS_LIVE;
        work->_ctrlSt1 = 0;
    } else if (strcmp(name, "onFall") == 0) {
        work->_isFallCheck = true;
    } else if (strcmp(name, "noFall") == 0) {
        work->_isFallCheck = false;
    }
    return true;
}

/* The AI of the model's kind stands in for the pad: map AI when the info has one, homing AI otherwise. */
void beModelCtrl::updateControl(beBaseInfoRam *ram)
{
    beBaseInfo *info;
    beModelCtrlInfoWork *work;
    beBaseInfoData *property;
    info = ram->_parentInfo;
    work = ((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work;
    property = info->getData("AIM");
    if (property != 0) {
        if (((beModelCtrlInfoDataAIM *)property)->_aIMapList->_count != 0) {
            updateMapAI(info, ram, work, (beModelCtrlInfoDataAIM *)property);
        }
    } else {
        property = info->getData("AIH");
        if (property != 0) {
            updateHomingAI((beModelCtrlInfo *)info, ram, work, (beModelCtrlInfoDataAIH *)property);
        }
    }
}

/* Reads the control and answers it: walking speeds up or slows down along z, or the model changes to its
 * walk or wait sequence. */
void beModelCtrl::updateKeyCtrl(beBaseInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work)
{
    if (work->_isOnCtrl) updateControl(ram);
    if (strcmp(work->_keyEventName, "SQ_NONE") == 0) {
        switch (work->_ctrlSt0) {
        case CTRL_ON_WALK: {
            int state = work->_ctrlSt1;
            beModelCtrlMoveObject *move = work->_moveObjectList->get(MOVE_Z);
            switch (state) {
            case 0:
                if (work->_keyInput != 0) {
                    move->start(SPEED_UP, work->_pdMoveDataList->get(2), work->_pdMoveDataList->get(3), 0.0f);
                    work->_ctrlSt1 = 1;
                } else {
                    move->start(SLOW_DOWN, work->_pdMoveDataList->get(0), work->_pdMoveDataList->get(1), 0.0f);
                    work->_ctrlSt1 = 2;
                }
                break;
            case 1:
                if (work->_keyInput == 0) {
                    move->start(SLOW_DOWN, work->_pdMoveDataList->get(0), work->_pdMoveDataList->get(1), 0.0f);
                    work->_ctrlSt1 = 2;
                }
                break;
            case 2:
                if (work->_keyInput == 1) {
                    move->start(SPEED_UP, work->_pdMoveDataList->get(2), work->_pdMoveDataList->get(3), 0.0f);
                    work->_ctrlSt1 = 1;
                }
                break;
            }
            break;
        }
        case CTRL_TO_WALK:
            if (work->_keyInput == 1) {
                work->setKeyEventName("SQ_WALK");
            }
            break;
        case CTRL_TO_WAIT:
            if (work->_keyInput == 0) {
                work->setKeyEventName("SQ_WAIT");
            }
            break;
        }
    }
    if (strcmp(work->_keyEventName, "SQ_NONE") != 0 && strcmp(work->_keyEventName, work->_seqCodeName) != 0) {
        onMessageText(ram, work->_keyEventName);
    }
}

/* ACTION command: passes its name on to the model's action player. */
bool beModelCtrl::runAction(beModelCtrlInfo *info, beBaseInfoRam *ram, beModelCtrlACTION *command)
{
    const char *action = command->getName();
    int ramNo = ram->_ramNo;
    _messenger->sendNamed("ACTION", info->getName(), ramNo, action);
    return true;
}

/* Rides on another model: its node, name and row number, and its matrix as it stands. */
void beModelCtrlInfoRideOn::setModel(const char *modelName, int ramNo, beMessenger *messenger)
{
    float matrix[16];
    messenger->sendNamed("MODELCTRL", modelName, ramNo, "GETMATRIX");
    beModelCtrlNode2 *node = (beModelCtrlNode2 *)messenger->getObject(0);
    igMatrix44f_CopyMatrix(matrix, node->_m.m);
    setModelName(modelName);
    _modelRamNo = ramNo;
    _modelNode = node;
    igMatrix44f_CopyMatrix(_oldMatrix.m, matrix);
}

bool beModelCtrlInfoRideOn::isModel(const char *modelName, int ramNo)
{
    if (strcmp(_modelName, modelName) != 0) return false;
    if (ramNo == _modelRamNo) return true;
    return false;
}

/* A conveyor moves its rider by _vector each frame. */
void beModelCtrlInfoRideOn2::move(igMatrix44f *matrix)
{
    igMatrix44f_SetTranslation(_oldMatrix.m, g_vec3Zero.vec);
    igMatrix44f_SetTranslation(_modelNode->_m.m, _vector.vec);
}

/* Quicksand pulls its rider towards _worldPosition, by _maxSpeed within _minKyori of it and falling to
 * _minSpeed at _maxKyori. */
void beModelCtrlInfoRideOn3::move(igMatrix44f *matrix)
{
    igVec3f position;
    igVec3f pull;
    float e, x, g, k, b, z, len, y, c, a, speed;
    igMatrix44f_SetTranslation(_oldMatrix.m, g_vec3Zero.vec);
    igMatrix44f_GetTranslation(matrix->m, position.vec);
    pull = _worldPosition;
    pull -= position;
    len = pull.normalize();
    k = _minSpeed;
    a = _maxSpeed;
    b = _minKyori;
    c = _maxKyori;
    e = a - k;
    g = c - b;
    if (len < 0.0f) {
        len = -len;
    }
    if (!(len < c)) {
        speed = k;
    } else if (len <= b) {
        speed = a;
    } else {
        speed = a - (len - b) / (g / e);
    }
    pull.scale(speed);
    igMatrix44f_SetTranslation(_modelNode->_m.m, pull.vec);
}

/* A slippery floor moves with its rider: the rider's horizontal offset from _oldPlayerPos. The first call
 * clears the model node's offset; the second stores the offset, cut to at most 0.6 long, as `_vector`; every
 * later call lerps `_vector` towards it by `_scalar`, snaps the step to zero when its x and z both lie
 * within `_limitter`, moves the model node by it and puts the rider back over `_oldPlayerPos` at its own
 * height. */
void beModelCtrlInfoRideOn4::move(igMatrix44f *matrix)
{
    igVec3f player;
    igVec3f last;
    igVec3f delta;
    igVec3f step;
    float height;
    igMatrix44f_SetTranslation(_oldMatrix.m, g_vec3Zero.vec);
    igMatrix44f_GetTranslation(matrix->m, player.vec);
    height = player[1];
    player[1] = 0;
    last.set(_oldPlayerPos);
    last[1] = 0;
    delta.subtract(player, last);
    switch (_isFirst) {
    case 0:
        igMatrix44f_SetTranslation(_modelNode->_m.m, g_vec3Zero.vec);
        _isFirst = 1;
        break;
    case 1: {
        float lengthSq;
        delta[1] = 0;
        lengthSq = delta.length2();
        if (!(lengthSq < 0.6f * 0.6f)) {
            delta.scale(1.0f / sqrtf(lengthSq));
            delta.scale(0.6f);
        }
        _vector = delta;
        igMatrix44f_SetTranslation(_modelNode->_m.m, g_vec3Zero.vec);
        _isFirst = 2;
        break;
    }
    default: {
        int i;
        igVec3f zero;
        step.lerp(_scalar, _vector, delta);
        zero = g_vec3Zero;
        for (i = 0; i < 3; i++) {
            if (i == 1) {
                step[i] = 0;
            }
            if (!(step[i] <= _limitter)) break;
            if (step[i] < -_limitter) break;
            if (i == 2) {
                step = zero;
            }
        }
        _vector = step;
        igMatrix44f_SetTranslation(_modelNode->_m.m, step.vec);
        step += last;
        last[1] = height;
        igMatrix44f_SetTranslation(matrix->m, last.vec);
        break;
    }
    }
}

/* Asks the collision for walls and the floor below: the Lua functions of the hits run, a model without a
 * floor falls, and one that lands on a moving model rides on it. */
void beModelCtrl::checkWallAndFloor(beBaseInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work)
{
    unsigned char landed;
    bool rideOnChanged;
    int floorHit;
    int ramNo;
    int hasFloorModel;
    int floorRamNo;
    const char *floorModel;
    rideOnChanged = false;
    if (work->_isWallCheck) {
        const char *kind;
        if (work->_rideOnData == 0) kind = "HITWALL"; else kind = "HITWALLFULL";
        ramNo = ram->_ramNo;
        _messenger->sendNamed("HITLANDDELIVER", info->getName(), ramNo, kind);
        if (work->_luaWHit != 0 && _messenger->getBool(1)) {
            callLua(ram, work->_luaWHit, "WHit", info->getName(), 0, 0, 0, 0, 0);
        }
    }
    if (work->_isFloorCheck) {
        if (queryMove(ram, work, IS_JUMPING)) return;
        ramNo = ram->_ramNo;
        _messenger->sendNamed("HITLANDDELIVER", info->getName(), ramNo, "HITFLOORCHECK");
        if (_messenger->getBoolCount() == 0) return;
        floorModel = 0;
        hasFloorModel = _messenger->getStringCount();
        if (hasFloorModel != 0) {
            floorModel = _messenger->getString(0);
            if (strcmp(floorModel, "") != 0) {
                floorRamNo = _messenger->getInt(0);
            } else {
                hasFloorModel = 0;
            }
        }
        landed = _messenger->getBool(0);
        floorHit = _messenger->getBool(1);
        rideOnChanged = false;
        if (work->_isFallCheck) {
            if (queryMove(ram, work, IS_FALLING)) {
                if (floorHit != 0) {
                    ramNo = ram->_ramNo;
                    _messenger->sendNamed("HITLANDDELIVER", info->getName(), ramNo, "HITFLOORADJUST");
                    queryMove(ram, work, STOP_FALLING);
                    rideOnChanged = true;
                }
            } else if (landed) {
                ramNo = ram->_ramNo;
                _messenger->sendNamed("HITLANDDELIVER", info->getName(), ramNo, "HITFLOORADJUST");
                queryMove(ram, work, STOP_FALLING);
                return;
            } else {
                if (strcmp(work->_seqCodeName, "SQ_SLEP") == 0) return;
                onMessageText(ram, "SQ_FALL");
                return;
            }
        }
        if (work->_luaFHit != 0 && floorHit != 0) {
            callLua(ram, work->_luaFHit, "FHit", info->getName(), 0, 0, 0, 0, 0);
        }
        if (rideOnChanged) {
            beModelCtrlInfoRideOn *rideOn = work->getRideOnData();
            if (rideOn == 0 || rideOn->_modelRamNo < FIRST_FLOOR) {
                if (hasFloorModel == 0) {
                    if (rideOn != 0) {
                        work->_rideOnData = 0;
                    }
                } else if (rideOn == 0) {
                    igSmartPointer<beModelCtrlInfoRideOn> created(beModelCtrlInfoRideOn::_instantiateFromPool(userPool(this)));
                    created->setModel(floorModel, floorRamNo, _messenger);
                    work->_rideOnData = created.p;
                } else if (rideOn->isModel(floorModel, floorRamNo) == false) {
                    work->_rideOnData->setModel(floorModel, floorRamNo, _messenger);
                }
            }
        }
    }
}

/* Asks the move objects what the model does (a MoveQuery); STOP_FALLING ends the movement along y. No
 * list, no movement. */
bool beModelCtrl::queryMove(beBaseInfoRam *ram, beModelCtrlInfoWork *work, unsigned int query)
{
    beModelCtrlMoveObject *move;
    if (work->_moveObjectList->_count == 0) {
        return false;
    }
    switch (query) {
    case IS_MOVING:
        if (work->_moveObjectList->get(MOVE_X)->_isRun) {
            return true;
        }
        if (work->_moveObjectList->get(MOVE_Y)->_isRun) {
            return true;
        }
        if (work->_moveObjectList->get(MOVE_Z)->_isRun) {
            return true;
        }
        return false;
    case IS_TURNING:
        return work->_moveObjectList->get(MOVE_TURN)->_isRun;
    case IS_MOVING_Y:
        return work->_moveObjectList->get(MOVE_Y)->_isRun;
    case IS_JUMPING:
        move = work->_moveObjectList->get(MOVE_Y);
        if (move->_isRun && move->_mode == PUSH) {
            return true;
        }
        return false;
    case IS_FALLING:
        move = work->_moveObjectList->get(MOVE_Y);
        if (move->_isRun && move->_mode == SPEED_UP_BACK) {
            return true;
        }
        return false;
    case STOP_FALLING:
        move = work->_moveObjectList->get(MOVE_Y);
        move->_isRun = false;
        move->_speed = 0;
    default:
        return true;
    }
}

/* Moves by `value` in `frames` frames from here on (a push starts at full speed and slows down); it slows down
 * when `endTime` frames have passed, if that is not 0. */
void beModelCtrlMoveObject::start(int mode, float value, float frames, float endTime)
{
    _mode = mode;
    _value = value;
    _acc = value / ((frames * frames) / 2.0f);
    _endTime = endTime;
    _isSeqStop = false;
    switch (mode) {
    case PUSH:
        _speed = value;
        break;
    case PUSH_BACK:
        _speed = -value;
        break;
    }
    _isRun = true;
}

/* Slows the movement down by _stopValue in _stopFrame frames; a movement not speeding up ends at once. */
void beModelCtrlMoveObject::stop()
{
    float zero = 0.0f;
    _endTime = zero;
    if (_mode == SPEED_UP) {
        start(SLOW_DOWN, _stopValue, _stopFrame, zero);
    } else if (_mode == SPEED_UP_BACK) {
        start(SLOW_DOWN_BACK, _stopValue, _stopFrame, zero);
    } else {
        _isRun = false;
        _speed = zero;
    }
    _isSeqStop = false;
}

/* The way covered in `frames` frames. */
float beModelCtrlMoveObject::step(float frames)
{
    float speed, delta, limit;
    if (!_isRun) { return 0.0f; }
    speed = _endTime;
    if (speed != 0.0f) {
        speed = speed - frames;
        if (speed < 0.0f) {
            stop();
            if (!_isRun) { return 0.0f; }
        } else {
            _endTime = speed;
        }
    }
    if (!(frames <= 3.0f)) { frames = 3.0f; }
    speed = _speed;
    delta = frames * _acc;
    switch (_mode) {
    case SLOW_DOWN:
    case PUSH:
        speed = speed - delta;
        if (speed < 0.0f) { _isRun = false; speed = 0.0f; _speed = 0.0f; }
        break;
    case SLOW_DOWN_BACK:
    case PUSH_BACK:
        speed = speed + delta;
        if (!(speed <= 0.0f)) { _isRun = false; speed = 0.0f; _speed = 0.0f; }
        break;
    case SPEED_UP:
        limit = _value;
        speed = speed + delta;
        if (!(speed <= limit)) { speed = limit; }
        break;
    case SPEED_UP_BACK:
        speed = speed - delta;
        limit = -_value;
        if (speed < limit) { speed = limit; }
        break;
    }
    _speed = speed;
    return speed * frames;
}

/* Runs the move objects for the frame: the turn goes to the wanted direction, the three axes move the
 * model's matrix, and its bound box follows. */
void beModelCtrl::applyMoves(beBaseInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work)
{
    igVec3f step;
    float matrix[16];
    float frames;
    float turn;
    beModelCtrlMoveObjectList *moves;
    beModelCtrlInfoRamData *ramData;

    moves = work->_moveObjectList;
    work->_isHitCheck = false;
    if (moves->_count != 0) {
        frames = ram->getTimerFrameDelta("KEIKATIMER");
        if (moves->get(MOVE_TURN)->_isRun) {
            turn = 0.017453292f * work->_moveObjectList->get(MOVE_TURN)->step(frames);
            work->_targetDirection[1] = work->_targetDirection[1] + turn;
            if (turn < 0.0f) {
                turn = -turn;
            }
            work->_directionLimiter[1] = 1.25f * turn;
        }
        updateDirection(info, ram, work, 0);
        if (moves->get(MOVE_X)->_isRun || moves->get(MOVE_Y)->_isRun || moves->get(MOVE_Z)->_isRun) {
            ramData = (beModelCtrlInfoRamData *)ram->getData("ONE");
            igMatrix44f_CopyMatrix(matrix, ramData->_node->_m.m);
            step[0] = work->_moveObjectList->get(MOVE_X)->step(frames);
            step[1] = work->_moveObjectList->get(MOVE_Y)->step(frames);
            step[2] = work->_moveObjectList->get(MOVE_Z)->step(frames);
            ((igMatrix44f *)matrix)->preTranslation(step);
            ramData->_node->setMatrix((igMatrix44f *)matrix);
            work->_isHitCheck = true;
            if (work->_baseAABox != 0) {
                updateBound(ramData->_node, work->_baseAABox);
            }
        }
    }
}

/* MOVE, MOVEEX and MOVERL commands. MOVE names a movement along y or z. MOVEEX spells it out: T or R for
 * translation or turn, the axis, P or M for the side, and A, D or T for speeding up, slowing down or a push.
 * MOVERL locks the model to a joint: the transform recorder of a model, or a bone of its action player. */
bool beModelCtrl::runMove(beBaseInfoRam *ram, beModelCtrlInfoWork *work, igObject *command)
{
    igVec3f forward;
    if (ram->hasTimer("KEIKATIMER") == false) {
        ram->startTimer("KEIKATIMER", 0);
    }
    if (work->_isPosLock) {
        work->_isPosLock = false;
        igVec3f_TransformVector(forward.vec, g_vec3ZAxis.vec, ((beModelCtrlInfoRamData *)ram->getData("ONE"))->_node->_m.m);
        float angle = atan2f(forward[0], forward[2]);
        work->_direction[1] = angle;
        work->_targetDirection[1] = angle;
    }
    if (work->_moveObjectList->_count == 0) {
        igSmartPointer<beModelCtrlMoveObject> object;
        object = beModelCtrlMoveObject::_instantiateRefFromPool(userPool(this));
        work->_moveObjectList->append(object);
        object = beModelCtrlMoveObject::_instantiateRefFromPool(userPool(this));
        work->_moveObjectList->append(object);
        object = beModelCtrlMoveObject::_instantiateRefFromPool(userPool(this));
        work->_moveObjectList->append(object);
        object = beModelCtrlMoveObject::_instantiateRefFromPool(userPool(this));
        work->_moveObjectList->append(object);
    }
    if (beModelCtrlMOVE::getClassMeta() == command->getMeta()) {
        beModelCtrlMOVE *m = (beModelCtrlMOVE *)command;
        const char *name = m->getName();
        float value = m->_value;
        float frame = m->_frame;
        if (strcmp(name, "Stop") == 0) {
            work->_moveObjectList->get(MOVE_Z)->start(SLOW_DOWN, value, frame, 0.0f);
        } else if (strcmp(name, "Move") == 0) {
            work->_moveObjectList->get(MOVE_Z)->start(SPEED_UP, value, frame, 0.0f);
        } else if (strcmp(name, "Push") == 0) {
            work->_moveObjectList->get(MOVE_Z)->start(PUSH, value, frame, 0.0f);
        } else if (strcmp(name, "Back") == 0) {
            work->_moveObjectList->get(MOVE_Z)->start(PUSH_BACK, value, frame, 0.0f);
        } else if (strcmp(name, "Jump") == 0) {
            work->_moveObjectList->get(MOVE_Y)->start(PUSH, value, frame, 0.0f);
        } else if (strcmp(name, "Fall") == 0) {
            work->_moveObjectList->get(MOVE_Y)->start(SPEED_UP_BACK, value, frame, 0.0f);
        }
    } else if (beModelCtrlMOVEEX::getClassMeta() == command->getMeta()) {
        const char *name;
        int idx, mode, base;
        bool isSeqStop;
        float value, frame, playTime, stopValue, stopFrame;
        beModelCtrlMoveObject *move;
        beModelCtrlMOVEEX *m = (beModelCtrlMOVEEX *)command;
        name = m->getName();
        value = m->_value;
        frame = m->_frame;
        playTime = m->_playTime;
        isSeqStop = m->_isSeqStop;
        stopValue = m->_stopValue;
        stopFrame = m->_stopFrame;
        base = (name[0] == 'T') ? 0 : 2;
        idx = name[1] - 'X' + base;
        switch (name[3]) {
        case 'A': mode = SPEED_UP; break;
        case 'D': mode = SLOW_DOWN; break;
        case 'T': mode = PUSH; break;
        }
        /* the original leaves mode unset for any other letter */
        if (name[2] == 'M') mode += 1;
        move = work->_moveObjectList->get(idx);
        move->start(mode, value, frame, playTime);
        move->_isSeqStop = isSeqStop;
        move->_stopValue = stopValue;
        move->_stopFrame = stopFrame;
    } else {
        beModelCtrlMOVERL *m = (beModelCtrlMOVERL *)command;
        if (strcmp(m->getName(), "JOINT") == 0) {
            _messenger->sendNamed("MODELCTRL", m->_modelName, ram->_ramNo, "GETTRCDATA");
            if (_messenger->getObjectCount() == 1) {
                work->_isPosLock = true;
                work->_posLockTrc = (beModelCtrlInfoDataTrc *)_messenger->getObject(0);
            }
        } else {
            work->setPosLockModelName(m->_modelName);
            work->setPosLockBoneName(m->_boneName);
            work->_isPosLock = true;
        }
    }
    return true;
}

/* PDMOVE command: the speed and frames walking starts (Move) or stops with. */
bool beModelCtrl::runPdMove(beBaseInfoRam *ram, beModelCtrlInfoWork *work, beModelCtrlPDMOVE *command)
{
    const char *name = command->getName();
    int idx = strcmp(name, "Move") == 0 ? 2 : 0;
    if (work->_pdMoveDataList->_count == 0) {
        for (int i = 0; i < 4; i++) {
            work->_pdMoveDataList->append(0.0f);
        }
    }
    float value = command->_value;
    work->_pdMoveDataList->set(idx, value);
    float frame = command->_frame;
    work->_pdMoveDataList->set(idx + 1, frame);
    return true;
}

/* Has the sequence start at a label: its command index is looked up when the sequence first starts. */
void beModelCtrl::setSeqLabel(beBaseInfoRam *ram, beModelCtrlInfoWork *work, const char *seqName, const char *labelName)
{
    igStringRefList *seqList = work->_labelSeqList;
    igStringRefList *labelList = work->_labelNameList;
    igIntList *offsetList = work->_labelOffsetList;
    if (seqList == 0) {
        igSmartPointer<igStringRefList> names;
        igSmartPointer<igIntList> offsets;
        names = igStringRefList::_instantiateRefFromPool(userPool(this));
        work->_labelSeqList = names.p;
        seqList = names;
        names = igStringRefList::_instantiateRefFromPool(userPool(this));
        work->_labelNameList = names.p;
        labelList = names;
        offsets = igIntList::_instantiateRefFromPool(userPool(this));
        work->_labelOffsetList = offsets.p;
        offsetList = offsets;
    }
    int idx = seqList->find(seqName);
    if (idx != -1) {
        seqList->set(idx, igStringRef(seqName));
        labelList->set(idx, igStringRef(labelName));
        offsetList->set(idx, -1);
    } else {
        seqList->append(igStringRef(seqName));
        labelList->append(igStringRef(labelName));
        offsetList->append(-1);
    }
}

bool beModelCtrl::runLabelCtrl(beBaseInfoRam *ram, beModelCtrlInfoWork *work, beModelCtrlLABELCTRL *command)
{
    setSeqLabel(ram, work, command->_seqName, command->getName());
    return true;
}

/* Runs a function of the info's Lua script with the model, and the hit if any, in the script globals; the
 * script's hit points come back unless it changed the model's own. */
void beModelCtrl::callLua(beBaseInfoRam *ram, const char *function, const char *callName, const char *infoName, int bulletKind, int bulletBoxNo, const char *hitterName, int hitterRamNo, int hitterRecNo)
{
    char chunk[44];
    beModelCtrlInfoRamData *ramData;
    beModelCtrlInfoWork *work;
    int hpBefore;
    beDataObjInt *hp;

    ramData = (beModelCtrlInfoRamData *)ram->getData("ONE");
    work = ramData->_work.p;
    g_mdlEntity = (::beBaseInfoRam *)ram;
    g_mdlRamNo = ram->_ramNo;
    g_mdlMatrix = ramData->_node->_m.m;
    g_mdlMaxHp = work->_mHp->_data;
    g_mdlHp = work->_hp->_data;
    g_mdlRecNo = work->_recNo;
    g_mdlInfoName = infoName;
    g_mdlBulletKind = bulletKind;
    g_mdlBulletBoxNo = bulletBoxNo;
    g_hitterInfoName = hitterName;
    g_bltShootRamNo = hitterRamNo;
    g_hitterRecNo = hitterRecNo;
    g_mdlDmgTurn[0] = 1;
    g_mdlCallName = callName;
    hpBefore = work->_hp->_data;
    sprintf(chunk, "%s_%s.lua", function, infoName);
    beLua__RunNamedChunk(_luaManager, chunk, 0);
    hp = work->_hp;
    if (hpBefore == hp->_data) {
        hp->_data = g_mdlHp;
    }
}

/* LUACALL command: runs the function now, or keeps it for the hits of its mode: by a bullet, on a wall or
 * on a floor. */
bool beModelCtrl::runLuaCall(beBaseInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work, beModelCtrlLUACALL *command)
{
    unsigned char call = 0;
    if (command->_modeName == 0) {
        call = 1;
    } else if (strcmp(command->_modeName, "BHit") == 0) {
        work->setLuaBHit(command->getName());
    } else if (strcmp(command->_modeName, "WHit") == 0) {
        work->setLuaWHit(command->getName());
    } else if (strcmp(command->_modeName, "FHit") == 0) {
        work->setLuaFHit(command->getName());
    } else {
        call = 1;
    }
    if (call) {
        callLua(ram, command->getName(), command->_modeName, info->getName(), 0, 0, 0, 0, 0);
    }
    return true;
}

/* AIMAP command: the AI map from here on. A WPOS map asks the info's `aim` script for its point. */
bool beModelCtrl::runAiMap(beModelCtrlInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work, beModelCtrlAIMAP *command)
{
    igVec3f target;
    int idx;
    beModelCtrlAIMapList *maps;
    beModelCtrlInfoAI *ai;
    beModelCtrlAIMap *map;
    maps = ((beModelCtrlInfoDataAIM *)info->getData("AIM"))->_aIMapList;
    map = maps->search((igStringMetaField *)igNamedObject::k_name, command->getName());
    idx = maps->find(map, 0);
    ai = work->_aI;
    if (ai != 0) {
        ai->_mapNo = idx;
        if (map->_targetType != 0 && strcmp(map->_targetType, "WPOS") == 0) {
            g_mdlWorldPosTarget = target.vec;
            callLua(ram, "aim", "WPos", info->getName(), 0, 0, 0, 0, 0);
            /* the original leaves target unset when the script sets no point */
            work->_aI->_worldPos = target;
            g_mdlWorldPosTarget = 0;
        }
    }
    ram->removeTimer("AITIMER");
    return true;
}

bool beModelCtrl::runMsgBox(beModelCtrlInfo *info, beModelCtrlInfoWork *work, beModelCtrlMSGBOX *command)
{
    return true;
}

/* JUMP command: changes to the sequence it names. */
bool beModelCtrl::runJump(beBaseInfoRam *ram, beModelCtrlJUMP *command)
{
    onMessageText(ram, command->getName());
    return true;
}

/* WCHECK command: the commands wait until what it names is over. */
bool beModelCtrl::startWaitCheck(beModelCtrlInfoWork *work, beModelCtrlWCHECK *command)
{
    work->setWCheckName(command->getName());
    return false;
}

/* Runs the commands on when the awaited movement, turn or action is over; other waits are the model's own. */
void beModelCtrl::updateWaitCheck(beModelCtrlInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work)
{
    if (strcmp(work->_wCheckName, "TurnY") == 0 || strcmp(work->_wCheckName, "Landing") == 0) {
        if (queryMove(ram, work, IS_MOVING_Y) == false) {
            work->setWCheckName(0);
            runCommands(info, ram, work);
        }
    } else if (strcmp(work->_wCheckName, "Action") == 0) {
        int ramNo = ram->_ramNo;
        _messenger->sendNamed("ACTION", info->getName(), ramNo, "ISCOMEND");
        if (_messenger->getBool(0)) {
            work->setWCheckName(0);
            runCommands(info, ram, work);
        }
    } else if (strcmp(work->_wCheckName, "Moving") == 0) {
        if (queryMove(ram, work, IS_MOVING) == false) {
            work->setWCheckName(0);
            runCommands(info, ram, work);
        }
    } else if (strcmp(work->_wCheckName, "Rotation") == 0) {
        if (queryMove(ram, work, IS_TURNING) == false) {
            work->setWCheckName(0);
            runCommands(info, ram, work);
        }
    } else {
        onWaitCheck(ram);
    }
}

void beModelCtrl::onWaitCheck(beBaseInfoRam *ram)
{
}

/* HITBOX command: sets a hit box or clears them all. */
bool beModelCtrl::runHitBox(beBaseInfoRam *ram, beModelCtrlInfoWork *work, beModelCtrlHITBOX *command)
{
    if (strcmp(command->getName(), "AllClear") == 0) {
        work->_subCommand->stopType(ram, beModelCtrlSCHitBox::getClassMeta());
    } else if (strcmp(command->getName(), "Set") == 0) {
        work->_subCommand->addHitBox(command);
    }
    return true;
}

/* MUTEKI command: turns the wall or floor check on or off, or makes the model invulnerable for some frames. */
bool beModelCtrl::runMuteki(beBaseInfoRam *ram, beModelCtrlInfoWork *work, beModelCtrlMUTEKI *command)
{
    if (ram->hasTimer("KEIKATIMER") == false) {
        ram->startTimer("KEIKATIMER", 0);
    }
    if (strcmp(command->getName(), "OFFWALL") == 0) {
        work->_isWallCheck = false;
    } else if (strcmp(command->getName(), "ONWALL") == 0) {
        work->_isWallCheck = true;
    } else if (strcmp(command->getName(), "OFFFLOOR") == 0) {
        work->_isFloorCheck = false;
    } else if (strcmp(command->getName(), "ONFLOOR") == 0) {
        work->_isFloorCheck = true;
    } else {
        work->_mutekiCount = command->_frame;
    }
    return true;
}

/* Counts the invulnerable frames down. */
void beModelCtrl::updateMuteki(beBaseInfoRam *ram, beModelCtrlInfoWork *work)
{
    float count = work->_mutekiCount;
    if (!(count <= 0.0f)) {
        float left = count - ram->getTimerFrameDelta("KEIKATIMER");
        if (left < 0.0f) left = 0.0f;
        work->_mutekiCount = left;
    }
}

/* Runs the sequence's commands from where it stands until one waits, the second label or the end. A JUMP
 * has started another sequence, whose index stays. */
void beModelCtrl::runCommands(beModelCtrlInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work)
{
    int jumped;
    const beModelCtrlData *commands;
    int index;
    unsigned char next;
    igObject *command;
    jumped = 0;
    commands = work->_comData;
    index = work->_comIndex;
    if (index != commands->_comList->_count) {
        do {
            next = 1;
            command = commands->_comList->get(index);
            if (beModelCtrlCTRL::getClassMeta() == command->getMeta()) {
                next = runCtrl(work, (beModelCtrlCTRL *)command);
                index += 1;
            } else if (beModelCtrlACTION::getClassMeta() == command->getMeta()) {
                next = runAction(info, ram, (beModelCtrlACTION *)command);
                index += 1;
            } else if (beModelCtrlMOVE::getClassMeta() == command->getMeta()) {
                next = runMove(ram, work, command);
                index += 1;
            } else if (beModelCtrlMOVEEX::getClassMeta() == command->getMeta()) {
                next = runMove(ram, work, command);
                index += 1;
            } else if (beModelCtrlMOVERL::getClassMeta() == command->getMeta()) {
                next = runMove(ram, work, command);
                index += 1;
            } else if (beModelCtrlPDMOVE::getClassMeta() == command->getMeta()) {
                next = runPdMove(ram, work, (beModelCtrlPDMOVE *)command);
                index += 1;
            } else if (beModelCtrlWCHECK::getClassMeta() == command->getMeta()) {
                next = startWaitCheck(work, (beModelCtrlWCHECK *)command);
                index += 1;
            } else if (beModelCtrlHITBOX::getClassMeta() == command->getMeta()) {
                next = runHitBox(ram, work, (beModelCtrlHITBOX *)command);
                index += 1;
            } else if (beModelCtrlMUTEKI::getClassMeta() == command->getMeta()) {
                next = runMuteki(ram, work, (beModelCtrlMUTEKI *)command);
                index += 1;
            } else if (beModelCtrlLABELCTRL::getClassMeta() == command->getMeta()) {
                next = runLabelCtrl(ram, work, (beModelCtrlLABELCTRL *)command);
                index += 1;
            } else if (beModelCtrlLUACALL::getClassMeta() == command->getMeta()) {
                next = runLuaCall(info, ram, work, (beModelCtrlLUACALL *)command);
                index += 1;
            } else if (beModelCtrlAIMAP::getClassMeta() == command->getMeta()) {
                next = runAiMap(info, ram, work, (beModelCtrlAIMAP *)command);
                index += 1;
            } else if (beModelCtrlMSGBOX::getClassMeta() == command->getMeta()) {
                next = runMsgBox(info, work, (beModelCtrlMSGBOX *)command);
                index += 1;
            } else if (beModelCtrlLABEL::getClassMeta() == command->getMeta()) {
                if (work->_comLabelCount != 0) {
                    next = 0;
                } else {
                    work->_comLabelCount = 1;
                    index += 1;
                }
            } else if (beModelCtrlJUMP::getClassMeta() == command->getMeta()) {
                jumped = runJump(ram, (beModelCtrlJUMP *)command);
            }
        } while (jumped == 0 && next != 0 && index != commands->_comList->_count);
    }
    if (!(jumped & 0xFF)) {
        work->_comIndex = index;
    }
}

/* Turns the model towards the wanted direction, by at most _directionLimiter each frame and the shorter way
 * round; with `force` at once. */
void beModelCtrl::updateDirection(beBaseInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work, int force)
{
    igVec3f rotation;
    igVec3f translation;
    int axis;
    const float *target;
    const float *current;
    const float *limit;
    int offset;
    float *next;
    igMatrix44f *matrix;
    float step;
    float from;
    float to;
    float turned;
    float up;
    float down;
    float wrapped;
    target = work->_targetDirection.vec;
    rotation = work->_targetDirection;
    if (!(force & 0xff)) {
        axis = 0;
        /* matching construct: retail sets the walk over the three axes up behind the function's end; no loop tried
         * puts it there */
        goto begin;
    turn:
        if (*current != *target) {
            limit = (const float *)((const char *)work->_directionLimiter.vec + offset);
            if (*limit == 0.0f) {
                *next = *(const float *)((const char *)work->_direction.vec + offset);
            } else {
                step = *limit * ram->getTimerFrameDelta("KEIKATIMER");
                from = *(const float *)((const char *)work->_direction.vec + offset);
                to = *(const float *)((const char *)work->_targetDirection.vec + offset);
                while (from < 0.0f) from += 6.2831855f;
                while (from >= 6.2831855f) from -= 6.2831855f;
                while (to < 0.0f) to += 6.2831855f;
                while (to >= 6.2831855f) to -= 6.2831855f;
                if (from <= to) {
                    up = to - from;
                    down = from - (to - 6.2831855f);
                } else {
                    down = from - to;
                    wrapped = to;
                    wrapped += 6.2831855f;
                    up = wrapped - from;
                }
                if (up < down) {
                    if (up > step) turned = from + step;
                    else turned = to;
                } else {
                    if (down > step) turned = from - step;
                    else turned = to;
                }
                *next = turned;
            }
        }
        target++;
        current++;
        offset += sizeof(float);
        next++;
        axis++;
    test:
        if (axis < 3) goto turn;
    }
    if (force == 0) {
        const igVec3f *direction = &work->_direction;
        bool changed = rotation != *direction;
        if (!changed) goto done;
    }
    matrix = &((beModelCtrlInfoRamData *)ram->getData("ONE"))->_node->_m;
    igMatrix44f_GetTranslation(matrix->m, translation.vec);
    matrix->makeRotationRadians(rotation[0], rotation[1], rotation[2]);
    igMatrix44f_SetTranslation(matrix->m, translation.vec);
    work->_direction = rotation;
done:
    return;
begin:
    current = work->_direction.vec;
    offset = 0;
    next = rotation.vec;
    goto test;
}

/* A running model's frame: control, movement or position lock, ride-on, wait check, invulnerability,
 * sub-commands, then walls and floor. */
void beModelCtrl::updateRam(beBaseInfoRam *ram)
{
    igVec3f oldPos;
    igVec3f newPos;
    igVec3f delta;
    igVec3f pos;
    float lockMatrix[16];
    beBaseInfo *info = ram->_parentInfo;
    beModelCtrlInfoRamData *ramData = (beModelCtrlInfoRamData *)ram->getData("ONE");
    beModelCtrlInfoWork *work = ramData->_work.p;
    if (ram->_isRun && !work->_isOnFreeze) {
        beModelCtrlInfoRideOn *rideOn;
        if (strcmp(work->_seqCodeName, "SQ_ERAS") == 0) {
            onMessageText(ram, "REMOVE");
            return;
        }
        work->_keyInput = 0;
        work->setKeyEventName("SQ_NONE");
        if (work->_ctrlSt0 != CTRL_NONE) {
            updateKeyCtrl(info, ram, work);
        } else if (work->_aI != 0) {
            ram->removeTimer("AITIMER");
        }
        onUpdateRam(ram);
        if (!work->_isPosLock) {
            applyMoves(info, ram, work);
        } else {
            if (work->_posLockNode != 0) {
                igMatrix44f_CopyMatrix(lockMatrix, work->_posLockNode->_m.m);
                ((igMatrix44f *)lockMatrix)->preTranslation(work->_posLockOffset);
                ramData->_node->setMatrix((igMatrix44f *)lockMatrix);
            } else if (work->_posLockTrc != 0) {
                ramData->_node->setMatrix((igMatrix44f *)((char *)work->_posLockTrc->_recorderNode.p + igTransformRecorder::k_m->_offset));
            } else if (work->_posLockModelName != 0) {
                _messenger->selectReceivers("ACTION", work->_posLockModelName, ram->_ramNo);
                _messenger->appendString(work->_posLockBoneName);
                _messenger->dispatchSelected("GETBONEMATRIX");
                if (_messenger->getMatrixCount() == 1) {
                    igMatrix44f boneMatrix = _messenger->getMatrix(0);
                    _messenger->sendNamed("MODELCTRL", work->_posLockModelName, ram->_ramNo, "GETMATRIX");
                    if (_messenger->getMatrixCount() == 1) {
                        igMatrix44f modelMatrix = _messenger->getMatrix(0);
                        igMatrix44f_PreMultiply(modelMatrix.m, boneMatrix.m);
                        ramData->_node->setMatrix(&modelMatrix);
                    }
                }
            }
            if (work->_baseAABox != 0) updateBound(ramData->_node, work->_baseAABox);
        }
        rideOn = work->_rideOnData;
        if (rideOn != 0) {
            rideOn->move(&ramData->_node->_m);
            igMatrix44f_GetTranslation(rideOn->_oldMatrix.m, oldPos.vec);
            igMatrix44f_GetTranslation(ramData->_node->_m.m, newPos.vec);
            delta[0] = newPos[0] - oldPos[0];
            delta[1] = newPos[1] - oldPos[1];
            delta[2] = newPos[2] - oldPos[2];
            float oldRotation[16];
            float offset[16];
            float local[16];
            float world[16];
            igMatrix44f_CopyMatrix(oldRotation, rideOn->_oldMatrix.m);
            igMatrix44f_CopyMatrix(offset, ramData->_node->_m.m);
            igMatrix44f_SetTranslation(oldRotation, g_vec3Zero.vec);
            igMatrix44f_Invert(oldRotation, oldRotation);
            igMatrix44f_SetTranslation(offset, delta.vec);
            igMatrix44f_MakeIdentity(local);
            igMatrix44f_Multiply(local, offset, oldRotation);
            igMatrix44f_MakeIdentity(world);
            igMatrix44f_Multiply(world, local, rideOn->_modelNode->_m.m);
            ramData->_node->setMatrix((igMatrix44f *)world);
            igMatrix44f_CopyMatrix(rideOn->_oldMatrix.m, rideOn->_modelNode->_m.m);
            work->_isHitCheck = true;
        }
        if (work->_wCheckName != 0) updateWaitCheck((beModelCtrlInfo *)info, ram, work);
        updateMuteki(ram, work);
        work->_subCommand->update(ram);
        if (work->_isHitCheck) checkWallAndFloor(info, ram, work);
        rideOn = work->_rideOnData;
        if (rideOn != 0 && rideOn->_modelRamNo == SLIPPED_FLOOR) {
            igMatrix44f_GetTranslation(ramData->_node->_m.m, pos.vec);
            ((beModelCtrlInfoRideOn4 *)rideOn)->_oldPlayerPos = pos;
        }
    }
}

void beModelCtrl::onUpdateRam(beBaseInfoRam *ram)
{
}

/* The command the sequence starts at: that of its label, if setSeqLabel gave it one, else the first. */
int beModelCtrl::findSeqLabel(beModelCtrlInfoWork *work)
{
    int index = 0;
    if (work->_labelSeqList != 0) {
        int slot = work->_labelSeqList->find((const char *)work->_seqCodeName);
        if (slot != -1) {
            index = work->_labelOffsetList->get(slot);
            if (index == -1) {
                /* the copied token is a temporary: only the pointer outlives it (the list keeps its share) */
                const char *labelName = work->_labelNameList->get(slot);
                beModelCtrlData *commands = work->_comData.p;
                int count = commands->_comList->_count;
                for (int i = 0; i < count; i++) {
                    igNamedObject *label = commands->_comList->get(i);
                    if (beModelCtrlLABEL::getClassMeta() == label->getMeta()) {
                        if (strcmp(label->getName(), labelName) == 0) {
                            index = i;
                            work->_labelOffsetList->set(slot, i);
                            break;
                        }
                    }
                }
            }
        }
    }
    return index;
}

/* Generate for models that start on another model (bullets, effects): the message names the parent
 * model and its ram number, an offset and an optional rotation in radians from the parent's matrix, whether
 * the model stays locked to the parent, and the parent the hits are credited to. */
void beModelCtrl::generateFromParent(beBaseInfoRam *ram)
{
    float matrix[16];
    beModelCtrlInfoRamData *ramData;
    beModelCtrlInfoWork *work;
    const char *parentName;
    int parentRamNo;
    unsigned char posLock;
    const char *hitParentName;
    ramData = (beModelCtrlInfoRamData *)ram->getData("ONE");
    work = ramData->_work.p;
    if (_messenger->getStringCount() == 0) return;
    if (_messenger->getStringCount() == 1) return;
    parentName = _messenger->getString(0);
    parentRamNo = _messenger->getInt(0);
    igVec3f offset = _messenger->getVec3(0);
    igVec3f rotation = _messenger->getVec3Count() == 2 ? _messenger->getVec3(1) : g_vec3Zero;
    posLock = _messenger->getBool(0);
    hitParentName = _messenger->getString(2);
    work->setHitParentName(hitParentName);
    work->_hitParentRamNo = _messenger->getInt(1);
    _messenger->sendNamed("MODELCTRL", parentName, parentRamNo, "GETMATRIX");
    if (posLock) {
        work->_posLockNode = (beModelCtrlNode2 *)_messenger->getObject(0);
        work->_posLockOffset = offset;
        work->_isPosLock = true;
    }
    igMatrix44f_MakeIdentity(matrix);
    igMatrix44f parentMatrix = _messenger->getMatrix(0);
    igMatrix44f_CopyMatrix(matrix, parentMatrix.m);
    ((igMatrix44f *)matrix)->preTranslation(offset);
    if (rotation[0] != 0.0f) ((igMatrix44f *)matrix)->preRotationRadians(rotation[0], g_vec3XAxis);
    if (rotation[1] != 0.0f) ((igMatrix44f *)matrix)->preRotationRadians(rotation[1], g_vec3YAxis);
    if (rotation[2] != 0.0f) ((igMatrix44f *)matrix)->preRotationRadians(rotation[2], g_vec3ZAxis);
    ramData->_node->setMatrix((igMatrix44f *)matrix);
    work->_aIHOffsetY = offset[1];
}

/* Install the optional placement carried by the generate message: a position (with an optional
 * Euler rotation in degrees) or a full matrix, applied to the model node's matrix. */
void beModelCtrl::generate(beBaseInfoRam *ram)
{
    float matrix[16];
    beModelCtrlInfoRamData *ramData = (beModelCtrlInfoRamData *)ram->getData("ONE");
    if (_messenger->getVec3Count() != 0) {
        igMatrix44f_CopyMatrix(matrix, ramData->_node->_m.m);
        igMatrix44f_SetTranslation(matrix, _messenger->getVec3(0).vec);
        if (_messenger->getVec3Count() == 2) {
            igVec3f rotation = _messenger->getVec3(1);
            ((igMatrix44f *)matrix)->setRotationRadians(0.017453292f * Component(rotation, 0), 0.017453292f * Component(rotation, 1), 0.017453292f * Component(rotation, 2));
        }
        ramData->_node->setMatrix((igMatrix44f *)matrix);
        return;
    }
    if (_messenger->getMatrixCount() != 0) {
        igMatrix44f given = _messenger->getMatrix(0);
        ramData->_node->setMatrix(&given);
    }
}

/* Gives the node the model's bound box at its place. */
void beModelCtrl::updateBound(beModelCtrlNode2 *node, igAABox *box)
{
    igAABox *bound = (igAABox *)node->_bound.p;
    if (bound == 0) {
        igSmartPointer<igAABox> created(igAABox::_instantiateFromPool(userPool(this)));
        node->_bound = created.p;
        bound = created;
    }
    bound->_min = box->_min;
    bound->_max = box->_max;
    bound->transform(node->_m);
}

/* The model's highest level of detail. */
static inline igLod *firstLod(beModelCtrlInfoRamData *ramData) { return (igLod *)ramData->_node->_childList->get(0); }

/* Answers the model's messages (beModelCtrlMessage); any other text is a sequence to change to. */
int beModelCtrl::onMessageText(beBaseInfoRam *ram, const char *message)
{
    beBaseInfo *info = ram->_parentInfo;
    igVec3f startForward, setForward;
    beModelCtrlInfoRamData *ramData = (beModelCtrlInfoRamData *)ram->getData("ONE");
    beModelCtrlInfoWork *work = ramData->_work.p;
    if (onPreMessage(ram, message) == true) return 1;
    unsigned sel = _messenger->resolveEnumValue((igMetaEnum *)beModelCtrl_GetMessageEnum(), message);
    switch (sel) {
    case MSG_GENERATE: {
        igStringRef sequence;
        ram->_isRun = true;
        ram->_st0 = 0; ram->_st3 = 0; ram->_st2 = 0; ram->_st1 = 0;
        if (_messenger->getStringCount() == 1) {
            sequence = _messenger->getString(0);
        } else if (_messenger->getStringCount() >= 2) {
            sequence = _messenger->getString(1);
        }
        onGenerate(ram);
        beModelCtrlInfoWork *started = ramData->_work;
        beDataObjInt *mHp = started->_mHp;
        if (mHp->_data == 0) {
            mHp->_data = 100;
            started->_hp->_data = 100;
        }
        started->_baseAABox = (igAABox *)firstLod(ramData)->_bound.p;
        ramData->_node->setBound(0);
        igVec3f_TransformVector(startForward.vec, g_vec3ZAxis.vec, ramData->_node->_m.m);
        float ang = atan2f(startForward[0], startForward[2]);
        started->_direction[1] = ang;
        started->_targetDirection[1] = ang;
        if (info->getData("AIM") != 0 || info->getData("AIH") != 0) {
            igSmartPointer<beModelCtrlInfoAI> ai(beModelCtrlInfoAI::_instantiateFromPool(userPool(this)));
            started->_aI = ai.p;
        }
        if (sequence == 0) {
            onMessageText(ram, "SQ_WAIT");
        } else {
            onMessageText(ram, sequence);
        }
        igAABox *baseBox = started->_baseAABox;
        if (baseBox != 0) updateBound(ramData->_node, baseBox);
        return 1;
    }
    case MSG_REMOVE:
        if (ram->_isRun) {
            onRemove(ram);
            _messenger->pushArgContext();
            int id = ram->_ramNo;
            _messenger->sendNamed("ACTION", info->getName(), id, "NDSP");
            if (work != 0) work->_subCommand->stopAll(ram);
            ramData->_work = 0;
            ramData->_node->setBound(0);
            ram->removeAllTimers();
            ram->_isRun = false;
            _messenger->popArgContext();
        }
        return 1;
    case MSG_ISRUN: {
        unsigned char f = ram->_isRun;
        _messenger->appendBool(f);
        return 1;
    }
    case MSG_ISSEQNAME:
        if (!ram->_isRun) {
            _messenger->appendBool(0);
        } else if (work == 0) {
            _messenger->appendBool(0);
        } else if (strcmp(work->_seqCodeName.p, _messenger->getString(0)) == 0) {
            _messenger->appendBool(1);
        } else {
            _messenger->appendBool(0);
        }
        return 1;
    case MSG_SETEFFECT:
        if (ram->_isRun && work != 0) {
            work->_subCommand->addEffect(_messenger->getString(0), _messenger->getString(1),
                _messenger->getFloat(0), _messenger->getVec3(0),
                _messenger->getVec3Count() == 2 ? _messenger->getVec3(1) : g_vec3Zero,
                _messenger->getBool(0), _messenger->getBool(1));
        }
        return 1;
    case MSG_SETSOUND:
        if (ram->_isRun && work != 0) {
            work->_subCommand->addSound(_messenger->getString(0), _messenger->getFloat(0));
        }
        return 1;
    case MSG_GETSEQNAMELIST: {
        igNamedObjectList *sequences = ((beModelCtrlInfoDataSeq *)info->getData("SEQ"))->_dataList;
        int n = sequences->_count;
        _messenger->appendString("SQ_ERAS");
        for (int i = 0; i < n; i++) {
            _messenger->appendString(sequences->get(i)->getName());
        }
        return 1;
    }
    case MSG_ONHITBULLETBOX:
        _isDebugHitBox = true;
        return 1;
    case MSG_OFHITBULLETBOX:
        _isDebugHitBox = false;
        return 1;
    case MSG_GETINFONAME:
        _messenger->appendString(info->getName());
        return 1;
    case MSG_GETINFONAME_RUN:
        if (ram->_isRun) {
            _messenger->appendString(info->getName());
        }
        return 1;
    case MSG_SETMATRIX:
        if (ram->_isRun && work != 0 && _messenger->getMatrixCount() != 0) {
            igMatrix44f setMatrix = _messenger->getMatrix(0);
            ramData->_node->setMatrix(&setMatrix);
            if (work != 0) {
                igVec3f_TransformVector(setForward.vec, g_vec3ZAxis.vec, setMatrix.m);
                float ang = atan2f(setForward[0], setForward[2]);
                work->_direction[1] = ang;
                work->_targetDirection[1] = ang;
            }
            igAABox *baseBox = work->_baseAABox;
            if (baseBox != 0) updateBound(ramData->_node, baseBox);
        }
        return 1;
    case MSG_GETMATRIX:
        if (!ram->_isRun) return 1;
    case MSG_GETMATRIX_ALL:
        _messenger->appendInt(ram->_ramNo);
        _messenger->appendMatrix(ramData->_node->_m);
        _messenger->appendObject(ramData->_node.p);
        return 1;
    case MSG_GETMATRIX_ACTIVE:
        if (ram->_isRun && work != 0 && work->_mutekiCount == 0.0f)
            _messenger->appendMatrix(ramData->_node->_m);
        return 1;
    case MSG_GETTRCDATA:
        if (ram->_isRun) {
            beBaseInfoData *trc = ram->getData("TRC");
            if (trc != 0) _messenger->appendObject(trc);
        }
        return 1;
    case MSG_ONCTRL:
        if (ram->_isRun && work != 0) work->_isOnCtrl = true;
        return 1;
    case MSG_OFCTRL:
        if (ram->_isRun && work != 0) {
            work->_isOnCtrl = false;
            onControlOff(ram);
        }
        return 1;
    case MSG_ONFREEZE:
        if (ram->_isRun && work != 0) {
            ram->setAllTimerScales(0.0f);
            int id = ram->_ramNo;
            _messenger->sendNamed("ACTION", info->getName(), id, "ONFREEZE");
            work->_isOnFreeze = true;
            onFreeze(ram);
        }
        return 1;
    case MSG_OFFREEZE:
        if (ram->_isRun && work != 0) {
            ram->setAllTimerScales(1.0f);
            int id = ram->_ramNo;
            _messenger->sendNamed("ACTION", info->getName(), id, "OFFREEZE");
            work->_isOnFreeze = false;
        }
        return 1;
    case MSG_SETLODHIGH:
        if (ram->_isRun && work != 0 && work->_svLODHighRange == -1.0f) {
            igMetaObject *lodMeta = igLod::getClassMeta();
            igLod *lod = firstLod(ramData);
            if (lodMeta == lod->getMeta()) {
                if (lod->getChildCount() == 3) {
                    igFloatList *ranges = lod->_rangeList;
                    work->_svLODHighRange = ranges->get(2);
                    ranges->set(2, 100000000.0f);
                    lod->reset();
                }
            }
        }
        return 1;
    case MSG_RESETLODHIGH:
        if (ram->_isRun && work != 0) {
            float range = work->_svLODHighRange;
            if (range != -1.0f) {
                igLod *lod = firstLod(ramData);
                lod->_rangeList->set(2, range);
                work->_svLODHighRange = -1.0f;
                lod->reset();
            }
        }
        return 1;
    case MSG_MOVETRANS:
        if (ram->_isRun && work != 0) {
            igVec3f movePosition = _messenger->getVec3(0);
            igVec3f moveRotation = _messenger->getVec3(1);
            float moveMatrix[16];
            igMatrix44f_MakeIdentity(moveMatrix);
            ((igMatrix44f *)moveMatrix)->makeTranslation(movePosition);
            if (moveRotation[0] != 0.0f) ((igMatrix44f *)moveMatrix)->preRotationRadians(0.017453292f * moveRotation[0], g_vec3XAxis);
            if (moveRotation[1] != 0.0f) ((igMatrix44f *)moveMatrix)->preRotationRadians(0.017453292f * moveRotation[1], g_vec3YAxis);
            if (moveRotation[2] != 0.0f) ((igMatrix44f *)moveMatrix)->preRotationRadians(0.017453292f * moveRotation[2], g_vec3ZAxis);
            ramData->_node->setMatrix((igMatrix44f *)moveMatrix);
            work->_targetDirection[1] = 0.017453292f * moveRotation[1];
            updateDirection(info, ram, work, 1);
            igAABox *baseBox = work->_baseAABox;
            if (baseBox != 0) updateBound(ramData->_node, baseBox);
        }
        return 1;
    case MSG_SETLABEL:
        if (ram->_isRun && work != 0) {
            const char *seqName = _messenger->getString(0);
            setSeqLabel(ram, work, seqName, _messenger->getString(1));
        }
        return 1;
    case MSG_GETHP:
        if (!ram->_isRun) {
            _messenger->appendInt(0);
        } else if (work == 0) {
            _messenger->appendInt(0);
        } else {
            _messenger->appendInt(work->_hp->_data);
            _messenger->appendObject(work->_hp.p);
            _messenger->appendObject(work->_mHp.p);
        }
        return 1;
    case MSG_SETHP:
        if (ram->_isRun && work != 0) {
            int hp = _messenger->getInt(0);
            work->_hp->_data = hp;
            beDataObjInt *mHp = work->_mHp;
            if (mHp->_data < hp) mHp->_data = hp;
        }
        return 1;
    case MSG_GETRECNO:
        if (ram->_isRun && work != 0) _messenger->appendInt(work->_recNo);
        return 1;
    case MSG_CHKBULLET:
        if (work->_mutekiCount != 0.0f) {
            unsigned char ok = 0;
            if (*info->getName() == 'p' && *_messenger->getString(0) == 'p' && work->_hp != 0) ok = 1;
            if (!(ok & 0xFF)) return 1;
        }
        if (!work->_isOnCtrl || strcmp(work->_seqCodeName, "SQ_ERAS") == 0) return 1;
        {
            beModelCtrlInfoHitBody *hitBody = work->_hitBody;
            if (hitBody == 0) {
                igSmartPointer<beModelCtrlInfoHitBody> created(beModelCtrlInfoHitBody::_instantiateFromPool(userPool(this)));
                work->_hitBody = created.p;
                hitBody = created;
            }
            igAABox *bullet = (igAABox *)_messenger->getObject(0);
            igAABoxList *boxes = hitBody->getAABoxList(ram, &ramData->_node->_m, _insight->_worldTime);
            unsigned char found = 0;
            int hitBox;
            int cnt = boxes->_count;
            for (int idx = 0; idx < cnt; idx++) {
                if (!igAABox::igAABoxIntersectAABox(boxes->get(idx), bullet)) continue;
                hitBox = idx;
                found = 1;
                break;
            }
            if (found) {
                int bulletKind = _messenger->getInt(0);
                igMatrix44f bulletMatrix = _messenger->getMatrix(0);
                const char *hitterName = _messenger->getString(0);
                int hitterRamNo = _messenger->getInt(1);
                int hitterRecNo = -1;
                igVec3f bulletPos, modelPos;
                igMatrix44f_GetTranslation(bulletMatrix.m, bulletPos.vec);
                igMatrix44f_GetTranslation(ramData->_node->_m.m, modelPos.vec);
                _messenger->pushArgContext();
                if (*hitterName != 'p') {
                    _messenger->sendNamed("MODELCTRL", hitterName, hitterRamNo, "GETRECNO");
                    if (_messenger->getIntCount() == 1)
                        hitterRecNo = _messenger->getInt(0);
                    else
                        hitterRecNo = -9;
                }
                if (hitterRecNo != -9) {
                    callLua(ram, "hit", "Hit", info->getName(), bulletKind, hitBox, hitterName, hitterRamNo, hitterRecNo);
                    if (g_mdlDmgTurn[0] != 0) {
                        work->_targetDirection[1] = atan2f(bulletPos[0] - modelPos[0], bulletPos[2] - modelPos[2]);
                        updateDirection(info, ram, work, 1);
                    }
                }
                _messenger->popArgContext();
                if (_messenger->getBoolCount() == 0) _messenger->appendBool(1);
            }
        }
        return 1;
    case MSG_GENERATE_NDSP:
    default:
        if (ram->_isRun) {
            if (strcmp(message, "SQ_ERAS") == 0) {
                onErase(ram);
                work->setSeqCodeName("SQ_ERAS");
            } else if (strcmp(message, "SQ_ERAS2") == 0) {
                _messenger->pushArgContext();
                int id = ram->_ramNo;
                _messenger->sendNamed("ACTION", info->getName(), id, "NDSP");
                if (work != 0) work->_subCommand->stopAll(ram);
                ramData->_node->setBound(0);
                ram->removeAllTimers();
                _messenger->popArgContext();
            } else {
                beModelCtrlInfoDataSeq *sequences = (beModelCtrlInfoDataSeq *)info->getData("SEQ");
                igNamedObject *commands = sequences->_dataList->search((igStringMetaField *)igNamedObject::k_name, message);
                work->setSeqCodeName(message);
                work->_comData = (beModelCtrlData *)commands;
                work->_comIndex = findSeqLabel(work);
                work->_comLabelCount = 0;
                work->_ctrlSt0 = CTRL_NONE;
                work->_ctrlSt1 = 0;
                work->_ctrlSt1 = 0;
                work->_pdMoveDataList->removeAll();
                work->setWCheckName(0);
                work->_subCommand->stopAll(ram);
                work->setLuaBHit(0);
                work->setLuaWHit(0);
                work->setLuaFHit(0);
                work->_isWallCheck = true; work->_isFloorCheck = true; work->_isFallCheck = true;
                if (work->_mutekiCount < 0.0f) work->_mutekiCount = 0.0f;
                int n = work->_moveObjectList->_count;
                for (int i = 0; i < n; i++) {
                    beModelCtrlMoveObject *move = work->_moveObjectList->get(i);
                    if (i != MOVE_TURN) {
                        if (move->_isSeqStop) move->stop();
                    } else {
                        move->_isRun = false;
                        move->_speed = 0;
                    }
                }
                runCommands((beModelCtrlInfo *)info, ram, work);
                onSequenceChange(ram);
            }
        }
        return 1;
    case MSG_ACTION1:
        onAction1(ram);
        return 1;
    case MSG_SETCONVEYOR:
        if (work != 0) {
            if (_messenger->getInt(0) != 0) {
                if (work->_rideOnData == 0) {
                    igSmartPointer<beModelCtrlInfoRideOn2> conveyor(beModelCtrlInfoRideOn2::_instantiateFromPool(userPool(this)));
                    igMatrix44f *matrix = &ramData->_node->_m;
                    {
                        igSmartPointer<beModelCtrlNode2> node(beModelCtrlNode2::_instantiateFromPool(userPool(this)));
                        node->setMatrix(matrix);
                        conveyor->setModelNode(node);
                    }
                    igMatrix44f_CopyMatrix(conveyor->_oldMatrix.m, matrix->m);
                    conveyor->_vector = _messenger->getVec3(0);
                    work->_rideOnData = conveyor.p;
                }
            } else {
                work->_rideOnData = 0;
            }
        }
        return 1;
    case MSG_SETQUICKSAND:
        if (work != 0) {
            if (_messenger->getInt(0) != 0) {
                if (work->_rideOnData == 0) {
                    igSmartPointer<beModelCtrlInfoRideOn3> quicksand(beModelCtrlInfoRideOn3::_instantiateFromPool(userPool(this)));
                    igVec3f quicksandPos;
                    float quicksandMatrix[16];
                    igMatrix44f_GetTranslation(ramData->_node->_m.m, quicksandPos.vec);
                    igMatrix44f_CopyMatrix(quicksandMatrix, g_matrix44Identity.m);
                    igMatrix44f_SetTranslation(quicksandMatrix, quicksandPos.vec);
                    {
                        igSmartPointer<beModelCtrlNode2> node(beModelCtrlNode2::_instantiateFromPool(userPool(this)));
                        node->setMatrix((igMatrix44f *)quicksandMatrix);
                        quicksand->setModelNode(node);
                    }
                    igMatrix44f_CopyMatrix(quicksand->_oldMatrix.m, quicksandMatrix);
                    quicksand->_worldPosition = _messenger->getVec3(0);
                    quicksand.p->_minKyori = _messenger->getFloat(0);
                    quicksand.p->_maxKyori = _messenger->getFloat(1);
                    quicksand.p->_minSpeed = _messenger->getFloat(2);
                    quicksand.p->_maxSpeed = _messenger->getFloat(3);
                    work->_rideOnData = quicksand.p;
                }
            } else {
                work->_rideOnData = 0;
            }
        }
        return 1;
    case MSG_SETSLIPPEDFLOOR:
        if (work != 0) {
            if (_messenger->getInt(0) != 0) {
                if (work->_rideOnData == 0) {
                    igSmartPointer<beModelCtrlInfoRideOn4> floor(beModelCtrlInfoRideOn4::_instantiateFromPool(userPool(this)));
                    igVec3f floorPos;
                    float floorMatrix[16];
                    igMatrix44f_GetTranslation(ramData->_node->_m.m, floorPos.vec);
                    igMatrix44f_CopyMatrix(floorMatrix, g_matrix44Identity.m);
                    igMatrix44f_SetTranslation(floorMatrix, floorPos.vec);
                    {
                        igSmartPointer<beModelCtrlNode2> node(beModelCtrlNode2::_instantiateFromPool(userPool(this)));
                        node->setMatrix((igMatrix44f *)floorMatrix);
                        floor->setModelNode(node);
                    }
                    igMatrix44f_CopyMatrix(floor->_oldMatrix.m, floorMatrix);
                    floorPos[1] = 0;
                    floor->_oldPlayerPos = floorPos;
                    floor->_vector = g_vec3Zero;
                    floor.p->_scalar = _messenger->getFloat(0);
                    floor.p->_limitter = _messenger->getFloat(1);
                    work->_rideOnData = floor.p;
                }
            } else {
                work->_rideOnData = 0;
            }
        }
        return 1;
    }
}

void beModelCtrl::onAction1(beBaseInfoRam *ram)
{
}

void beModelCtrl::onSequenceChange(beBaseInfoRam *ram)
{
}

void beModelCtrl::onErase(beBaseInfoRam *ram)
{
}

void beModelCtrl::onFreeze(beBaseInfoRam *ram)
{
}

void beModelCtrl::onControlOff(beBaseInfoRam *ram)
{
}

void beModelCtrl::onRemove(beBaseInfoRam *ram)
{
}

bool beModelCtrl::onPreMessage(beBaseInfoRam *ram, const char *message)
{
    return false;
}
}
}
