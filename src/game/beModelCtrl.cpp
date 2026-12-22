#include "dw4/game/beLua.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beMeterCtrlNode.h"
#include "dw4/game/beModelCtrl.h"
#include "dw4/game/beModelCtrlACTION.h"
#include "dw4/game/beModelCtrlAIMAP_Command.h"
#include "dw4/game/beModelCtrlCTRL.h"
#include "dw4/game/beModelCtrlHITBOX.h"
#include "dw4/game/beModelCtrlInfo.h"
#include "dw4/game/beModelCtrlInfoDataAIH.h"
#include "dw4/game/beModelCtrlInfoDataAIM.h"
#include "dw4/game/beModelCtrlInfoDataHit.h"
#include "dw4/game/beModelCtrlInfoDataSeq.h"
#include "dw4/game/beModelCtrlInfoRamData.h"
#include "dw4/game/beModelCtrlInfoRideOn2.h"
#include "dw4/game/beModelCtrlInfoRideOn3.h"
#include "dw4/game/beModelCtrlInfoRideOn4.h"
#include "dw4/game/beModelCtrlJUMP.h"
#include "dw4/game/beModelCtrlLABEL.h"
#include "dw4/game/beModelCtrlLABELCTRL.h"
#include "dw4/game/beModelCtrlLUACALL.h"
#include "dw4/game/beModelCtrlMOVE.h"
#include "dw4/game/beModelCtrlMOVEEX.h"
#include "dw4/game/beModelCtrlMOVERL.h"
#include "dw4/game/beModelCtrlMSGBOX.h"
#include "dw4/game/beModelCtrlMUTEKI.h"
#include "dw4/game/beModelCtrlPDMOVE.h"
#include "dw4/game/beModelCtrlSCHitBox.h"
#include "dw4/game/beModelCtrlWCHECK.h"
#include "dw4/game/beSystem.h"
#include "dw4/game/beTargetObj.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/maths/igMatrix44fMetaField.h"
#include "dw4/scenegraph/igLod.h"
#include "dw4/game/listAppend.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/scenegraph/igTraversal.h"
#include "dw4/scenegraph/igCommonTraversal.h"
#include "dw4/game/be.h"
#include "dw4/game/beTime.h"
#include "dw4/game/stateSteps.h"
#include "dw4/maths/igMath.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* The entries of a work's _moveObjectList: the three axes the model moves along, and its turn about y. */
enum MoveObjectIndex { MOVE_X, MOVE_Y, MOVE_Z, MOVE_TURN };

/* beModelCtrlMoveObject::_mode: how the speed changes, towards the positive side or the negative one. */
enum MoveMode { SPEED_UP, SPEED_UP_BACK, SLOW_DOWN, SLOW_DOWN_BACK, PUSH, PUSH_BACK };

/* What queryMove is asked. */
enum MoveQuery { IS_MOVING, IS_TURNING, IS_MOVING_Y, IS_JUMPING, IS_FALLING, STOP_FALLING };

/* beModelCtrlInfoWork::_ctrlSt0: what the pad does, set by a CTRL command. */
enum ControlState { CTRL_NONE, CTRL_ON_WALK, CTRL_TO_WALK, CTRL_TO_WAIT, CTRL_IS_LIVE };

/* beModelCtrlInfoWork::_ctrlSt1 while the pad walks the model: standing by, getting faster, getting slower. */
enum WalkStep { WALK_BEGIN, WALK_FASTER, WALK_SLOWER };

/* The entries of a work's _pdMoveDataList: how fast the pad's walking begins and ends, set by PDMOVE commands. */
enum WalkSpeedIndex { WALK_STOP_VALUE, WALK_STOP_FRAMES, WALK_START_VALUE, WALK_START_FRAMES, WALK_SPEEDS };

/* beModelCtrlInfoAI::_hStatus: the homing AI turns about y after the first wait, then after each further one, until it has
 * turned often enough. Until then it also keeps its pitch on the target. */
enum HomingState { HOMING_BEGIN, HOMING_FIRST_WAIT, HOMING_AGAIN, HOMING_NEXT_WAIT, HOMING_ENDED };

/* _modelRamNo of the ride-ons that are no model but a floor. */
enum FloorRideOn { FIRST_FLOOR = 100, SLIPPED_FLOOR = 104 };

/* A component of a vector by index, read through the vector's address.
 * matching construct: read with operator[], two float registers change places in beModelCtrl::generate. */
static inline float Component(const igVec3f &vector, int i) { return ((const float *)&vector)[i]; }

namespace Gap {
namespace Bec {

Gap::Sg::IG_TRAVERSAL_RETURN beMeterCtrlNode::traversalFunction(igTraversal *traversal, igObject *node)
{
    beMeterCtrlNode *meter = (beMeterCtrlNode *)node;
    return meter->traverse((igCommonTraversal *)traversal, meter);
}

/* Draws a bar or a number. The node has one model, whose animation goes through all it can show: the bar from empty to
 * full, or the ten digits. The time list says which moments of the animation to show.
 * A bar (_isMeter) is drawn once, at the first time. A number is drawn once for each digit, each at its own time and
 * _numberOffset further along. */
Gap::Sg::IG_TRAVERSAL_RETURN beMeterCtrlNode::traverse(igCommonTraversal *traversal, beMeterCtrlNode *data)
{
    long long time;

    igAttrStackManager *attrs = traversal->_attrStack.p;
    igAttrStack *matrices = attrs->getStacksArray()[attrs->getAttrHandle(igModelViewMatrixAttr::getClassMeta())];
    Gap::Sg::IG_TRAVERSAL_RETURN result = Gap::Sg::IG_TRAVERSAL_CONTINUE;
    if (_isMeter) {
        igLongList *times = _timeList;
        if (times->getCount() != 0) {
            time = times->get(0);
            igTimeAttr *timeAttr = traversal->_timePool->allocate();
            timeAttr->set(time);
            traversal->pushTime(time);
            attrs->fastPushAttr(timeAttr);
            result = igTraverseGroup(traversal, this);
            attrs->fastPopAttr(timeAttr);
            traversal->popTime();
        }
    } else {
        /* the matrix the parents left, which each digit gets with its own translation */
        igVec3f translation;
        igNode *firstChild = data->_childList->get(0);
        igMatrix44f modelView;
        igModelViewMatrixAttr *matrixAttr = traversal->_matrixPool->allocate();
        modelView = ((igModelViewMatrixAttr *)matrices->getTop())->_m;
        modelView.getTranslation(translation);
        igTimeAttr *clock = traversal->_timePool->allocate();
        int count = _timeList->getCount();
        for (int i = 0; i < count; i++) {
            time = _timeList->get(i);
            if (i != 0) {
                translation += getNumberOffset();
            }
            modelView.setTranslation(translation);
            matrixAttr->setMatrix(modelView);
            clock->set(time);
            traversal->pushTime(time);
            attrs->fastPushAttr(matrixAttr);
            /* the digit's own traversal result is dropped, so a prune or abort below a digit never stops the walk */
            traversal->dispatch(firstChild);
            attrs->fastPopAttr(matrixAttr);
            traversal->popTime();
            if (result == Gap::Sg::IG_TRAVERSAL_PRUNE) {
                result = Gap::Sg::IG_TRAVERSAL_CONTINUE;
                break;
            }
            if (result == Gap::Sg::IG_TRAVERSAL_STOP) break;
        }
    }
    if (result == Gap::Sg::IG_TRAVERSAL_STOP) {
        return Gap::Sg::IG_TRAVERSAL_STOP;
    }
    return Gap::Sg::IG_TRAVERSAL_CONTINUE;
}

void beMeterCtrlNode::userRegister()
{
    igMetaObject *meta = getClassTypeSafe();
    igTraversal::_setFunction(igCommonTraversal::_getTraversalFunctions(), meta, traversalFunction);
}

void beModelCtrl::drawDebugHitBox(igNode *node, igAABox *box, float *color)
{
}

/* The model's hit boxes at its place: the info's boxes, moved by the model's matrix but keeping their
 * size. They are worked out once per `time`. */
igAABoxList *beModelCtrlInfoHitBody::getAABoxList(beBaseInfoRam *ram, const igMatrix44f *matrix, long long time)
{
    if (_isFirst) {
        igAABoxList *boxes = ((beModelCtrlInfoDataHit *)ram->_parentInfo->getData("HIT"))->_hitBulletAABoxList;
        _orgAABoxList = boxes;
        _count = boxes->getCount();
        int boxCount = _count;
        for (int i = 0; i < boxCount; i++) {
            igAABox *box = _orgAABoxList->get(i);
            igVec3f center;
            igVec3f below;
            igVec3f above;
            igAABox::igAABoxGetCenter(box, center);
            for (int axis = 0; axis < 3; axis++) {
                float extent = center[axis] - box->_min[axis];
                below[axis] = extent < 0.0f ? -extent : extent;
                extent = box->_max[axis] - center[axis];
                above[axis] = extent < 0.0f ? -extent : extent;
            }
            appendTo((igVec3fList *)_AABoxMinList, below);
            appendTo((igVec3fList *)_AABoxMaxList, above);
            igSmartPointer<igAABox> placed = igAABox::_instantiateRefFromPool(userPool(this));
            _AABoxList->append(placed);
        }
        _isFirst = false;
    }
    if (time != _calcTime) {
        int boxCount;
        int i;
        _calcTime = time;
        boxCount = _count;
        for (i = 0; i < boxCount; i++) {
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
        _luaManager = (beLua *)_insight->getManagerByType(beLua::getClassMeta());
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

    beBaseInfo *info = ram->_parentInfo;
    _messenger->registerReceiverFromInfo(ram, "MODELCTRL");
    beModelCtrlInfoDataHit *hit = (beModelCtrlInfoDataHit *)info->getData("HIT");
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
    beModelCtrlInfoRamData *ramData = (beModelCtrlInfoRamData *)ram->getData("ONE");
    beModelCtrlInfoAI *state = work->_aI;
    igStringRef seqName;
    if (ram->isTimerExpired("AITIMER")) {
        beModelCtrlAIMap *map = aim->_aIMapList->get(state->_mapNo);
        if (map->_targetType == 0) {
            map->setTargetType("NEAR");
        }
        if (strcmp(map->_targetType, "WPOS") == 0) {
            igVec3f pos = work->_aI->_worldPos;
            if (beTargetObj::setTarget(ramData->_node->_m, pos) == 0) {
                return;
            }
        } else {
            if (beTargetObj::selectTarget(ramData->_node->_m, "PLAYER", map->_targetType) == 0) {
                return;
            }
        }
        float distanceSq = beTargetObj::getTargetDistanceSq();
        work->_directionLimiter[1] = map->_rotLimiter;
        beModelCtrlAIDataList *zoneList;
        if (!(map->_x1Square <= distanceSq)) {
            zoneList = map->_zoneA;
        } else if (!(map->_x2Square <= distanceSq)) {
            zoneList = map->_zoneB;
        } else if (!(map->_x3Square <= distanceSq)) {
            zoneList = map->_zoneC;
        } else {
            zoneList = map->_zoneD;
        }
        int roll = _system->_random->getNumber() & 0xf;
        beModelCtrlAIData *zone;
        int count = zoneList->getCount();
        for (int i = 0; i < count; i++) {
            zone = zoneList->get(i);
            if (roll < zone->_limit) break;
        }
        /* A bug of the original: for an empty zone list zone stays unset. */
        work->_targetDirection[1] = beTargetObj::getTargetBearing(zone->_dirRadian);
        seqName = zone->getName();
        ram->startTimer("AITIMER", FramesToTime(zone->_time));
    } else {
        seqName = (const char *)state->_seqName;
    }
    work->_keyInput = strcmp(seqName, "SQ_WALK") == 0;
    work->setKeyEventName(seqName);
    state->setSeqName(seqName);
}

/* Turns the model towards the target while its homing timers run: pitch from the height difference
 * and the distance, yaw from the horizontal offset. */
void beModelCtrl::updateHomingAI(beModelCtrlInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work, beModelCtrlInfoDataAIH *homing)
{
    beModelCtrlInfoRamData *ramData = (beModelCtrlInfoRamData *)ram->getData("ONE");
    beModelCtrlInfoAI *state = work->_aI;
    bool turnX = true;
    bool turnY = false;
    switch (state->_hStatus) {
    case HOMING_BEGIN:
        ram->startTimer("AITIMER", FramesToTime(homing->_firstFrame));
        state->_hStatus = HOMING_FIRST_WAIT;
    case HOMING_FIRST_WAIT:
        if (ram->isTimerExpired("AITIMER") != false) {
            turnY = true;
            state->_hStatus = HOMING_AGAIN;
        }
        break;
    case HOMING_AGAIN:
        ram->startTimer("AITIMER", FramesToTime(homing->_secondFrame));
        state->_hStatus = HOMING_NEXT_WAIT;
    case HOMING_NEXT_WAIT:
        if (ram->isTimerExpired("AITIMER") != false) {
            turnY = true;
            state->_hStatus = HOMING_AGAIN;
        }
        break;
    case HOMING_ENDED:
        turnX = false;
        break;
    }
    if ((turnX && homing->_isXHoming) || (turnY && homing->_isYHoming)) {
        if (turnY) {
            state->_hCount++;
            if (homing->_limitCount <= state->_hCount) {
                state->_hStatus = HOMING_ENDED;
            }
        }
        if (strcmp(info->_kindString, "KIND_EBULLET") == 0) {
            if (beTargetObj::selectTarget(ramData->_node->_m, "PLAYER", "NEAR") == 0) {
                return;
            }
        } else {
            if (beTargetObj::selectTarget(ramData->_node->_m, "ENEMY", "NEAR") == 0) {
                return;
            }
        }
        float distanceSq = beTargetObj::getTargetDistanceSq();
        if (distanceSq <= homing->_areaSquare) {
            const igVec3f *origin = beTargetObj::getOrigin();
            float originX = origin->vec[0], originY = origin->vec[1], originZ = origin->vec[2];
            const igVec3f *target = beTargetObj::getTargetPosition();
            float targetX = target->vec[0], targetY = target->vec[1], targetZ = target->vec[2];
            if (turnX && homing->_isXHoming) {
                work->_directionLimiter[0] = homing->_limitRotX;
                work->_targetDirection[0] = -atan2f(targetY + work->_aIHOffsetY - originY, sqrtf(distanceSq));
            }
            if (turnY && homing->_isYHoming) {
                work->_directionLimiter[1] = homing->_limitRotY;
                work->_targetDirection[1] = atan2f(targetX - originX, targetZ - originZ);
            }
            updateDirection(info, ram, work, false);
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
        work->_ctrlSt1 = WALK_BEGIN;
    } else if (strcmp(name, "toWalk") == 0) {
        work->_ctrlSt0 = CTRL_TO_WALK;
        work->_ctrlSt1 = WALK_BEGIN;
    } else if (strcmp(name, "toWait") == 0) {
        work->_ctrlSt0 = CTRL_TO_WAIT;
        work->_ctrlSt1 = WALK_BEGIN;
    } else if (strcmp(name, "isLive") == 0) {
        work->_ctrlSt0 = CTRL_IS_LIVE;
        work->_ctrlSt1 = WALK_BEGIN;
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
    beBaseInfo *info = ram->_parentInfo;
    beModelCtrlInfoWork *work = ((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work;
    beBaseInfoData *property = info->getData("AIM");
    if (property != 0) {
        if (((beModelCtrlInfoDataAIM *)property)->_aIMapList->getCount() != 0) {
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
            case WALK_BEGIN:
                if (work->_keyInput) {
                    move->start(SPEED_UP, work->_pdMoveDataList->get(WALK_START_VALUE),
                        work->_pdMoveDataList->get(WALK_START_FRAMES), 0.0f);
                    work->_ctrlSt1 = WALK_FASTER;
                } else {
                    move->start(SLOW_DOWN, work->_pdMoveDataList->get(WALK_STOP_VALUE),
                        work->_pdMoveDataList->get(WALK_STOP_FRAMES), 0.0f);
                    work->_ctrlSt1 = WALK_SLOWER;
                }
                break;
            case WALK_FASTER:
                if (!work->_keyInput) {
                    move->start(SLOW_DOWN, work->_pdMoveDataList->get(WALK_STOP_VALUE),
                        work->_pdMoveDataList->get(WALK_STOP_FRAMES), 0.0f);
                    work->_ctrlSt1 = WALK_SLOWER;
                }
                break;
            case WALK_SLOWER:
                if (work->_keyInput == 1) {
                    move->start(SPEED_UP, work->_pdMoveDataList->get(WALK_START_VALUE),
                        work->_pdMoveDataList->get(WALK_START_FRAMES), 0.0f);
                    work->_ctrlSt1 = WALK_FASTER;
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
            if (!work->_keyInput) {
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
    messenger->sendNamed("MODELCTRL", modelName, ramNo, "GETMATRIX");
    beModelCtrlNode2 *node = (beModelCtrlNode2 *)messenger->getObject(0);
    igMatrix44f matrix(node->_m);
    setModelName(modelName);
    _modelRamNo = ramNo;
    _modelNode = node;
    _oldMatrix = matrix;
}

bool beModelCtrlInfoRideOn::isModel(const char *modelName, int ramNo)
{
    if (strcmp(_modelName, modelName) != 0) return false;
    if (ramNo == _modelRamNo) return true;
    return false;
}

/* A conveyor moves its rider by _vector each frame. It is no model, so it acts as one that has just gone from nowhere to _vector:
 * beModelCtrl moves the rider by what lies between _oldMatrix and the node. */
void beModelCtrlInfoRideOn2::move(igMatrix44f *matrix)
{
    _oldMatrix.setTranslation(g_vec3Zero);
    _modelNode->_m.setTranslation(_vector);
}

/* Quicksand pulls its rider towards _worldPosition, by _maxSpeed within _minKyori of it and falling to
 * _minSpeed at _maxKyori. */
void beModelCtrlInfoRideOn3::move(igMatrix44f *matrix)
{
    igVec3f position;
    float speedRange, distanceRange, minSpeed, minDistance, distance, maxDistance, maxSpeed, speed;
    _oldMatrix.setTranslation(g_vec3Zero);
    matrix->getTranslation(position);
    igVec3f pull = _worldPosition;
    pull -= position;
    distance = pull.normalize();
    minSpeed = _minSpeed;
    maxSpeed = _maxSpeed;
    minDistance = _minKyori;
    maxDistance = _maxKyori;
    speedRange = maxSpeed - minSpeed;
    distanceRange = maxDistance - minDistance;
    if (distance < 0.0f) {
        distance = -distance;
    }
    if (!(distance < maxDistance)) {
        speed = minSpeed;
    } else if (distance <= minDistance) {
        speed = maxSpeed;
    } else {
        speed = maxSpeed - (distance - minDistance) / (distanceRange / speedRange);
    }
    pull.scale(speed);
    _modelNode->_m.setTranslation(pull);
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
    _oldMatrix.setTranslation(g_vec3Zero);
    matrix->getTranslation(player);
    float height = player[1];
    player[1] = 0;
    last.set(_oldPlayerPos);
    last[1] = 0;
    delta.subtract(player, last);
    switch (_isFirst) {
    case 0:
        _modelNode->_m.setTranslation(g_vec3Zero);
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
        _modelNode->_m.setTranslation(g_vec3Zero);
        _isFirst = 2;
        break;
    }
    default: {
        igVec3f step;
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
        _modelNode->_m.setTranslation(step);
        step += last;
        last[1] = height;
        matrix->setTranslation(last);
        break;
    }
    }
}

/* Asks the collision for walls and the floor below: the Lua functions of the hits run, a model without a
 * floor falls, and one that lands on a moving model rides on it. */
void beModelCtrl::checkWallAndFloor(beBaseInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work)
{
    int floorRamNo;
    if (work->_isWallCheck) {
        const char *kind = work->_rideOnData == 0 ? "HITWALL" : "HITWALLFULL";
        int ramNo = ram->_ramNo;
        _messenger->sendNamed("HITLANDDELIVER", info->getName(), ramNo, kind);
        if (work->_luaWHit != 0 && _messenger->getBool(1)) {
            callLua(ram, work->_luaWHit, "WHit", info->getName(), 0, 0, 0, 0, 0);
        }
    }
    if (work->_isFloorCheck) {
        if (queryMove(ram, work, IS_JUMPING)) return;
        int ramNo = ram->_ramNo;
        _messenger->sendNamed("HITLANDDELIVER", info->getName(), ramNo, "HITFLOORCHECK");
        if (_messenger->getBoolCount() == 0) return;
        const char *floorModel = 0;
        int hasFloorModel = _messenger->getStringCount();
        if (hasFloorModel != 0) {
            floorModel = _messenger->getString(0);
            if (strcmp(floorModel, "") != 0) {
                floorRamNo = _messenger->getInt(0);
            } else {
                hasFloorModel = 0;
            }
        }
        bool landed = _messenger->getBool(0);
        int floorHit = _messenger->getBool(1);
        bool rideOnChanged = false;
        if (work->_isFallCheck) {
            if (queryMove(ram, work, IS_FALLING)) {
                if (floorHit != 0) {
                    int ramNo = ram->_ramNo;
                    _messenger->sendNamed("HITLANDDELIVER", info->getName(), ramNo, "HITFLOORADJUST");
                    queryMove(ram, work, STOP_FALLING);
                    rideOnChanged = true;
                }
            } else if (landed) {
                int ramNo = ram->_ramNo;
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
                    igSmartPointer<beModelCtrlInfoRideOn> created = beModelCtrlInfoRideOn::_instantiateRefFromPool(userPool(this));
                    created->setModel(floorModel, floorRamNo, _messenger);
                    work->_rideOnData = created;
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
    if (work->_moveObjectList->getCount() == 0) {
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

/* Starts a movement. `value` is its highest speed per frame: a push starts with it and slows down to a stop, the others change their speed
 * from what it is. The change in each frame, value / (frames * frames / 2), is the one that covers the way `value` in `frames` frames from a
 * standing start. When `endTime` frames have passed, if that is not 0, stop() is called. */
void beModelCtrlMoveObject::start(int mode, float value, float frames, float endTime)
{
    _mode = mode;
    _value = value;
    _acc = value / (frames * frames / 2.0f);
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

/* Lets a movement that speeds up slow down to a stop, as fast as _stopValue and _stopFrame say; any other ends at once. */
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

/* A step after a pause or a slow frame counts as at most this many frames. */
#define LONGEST_STEP 3.0f

/* Moves on by `frames` frames and answers the way covered in them. When the time of the movement is over it is stopped first.
 * Then the speed changes by the acceleration: a movement that slows down ends at 0, one that speeds up stays at _value. */
float beModelCtrlMoveObject::step(float frames)
{
    float speed, delta, limit;
    if (!_isRun) { return 0.0f; }
    /* matching construct: `speed` holds the time that is left here; in a variable of its own it takes another register */
    speed = _endTime;
    if (speed != 0.0f) {
        speed -= frames;
        if (speed < 0.0f) {
            stop();
            if (!_isRun) { return 0.0f; }
        } else {
            _endTime = speed;
        }
    }
    if (!(frames <= LONGEST_STEP)) { frames = LONGEST_STEP; }
    speed = _speed;
    delta = frames * _acc;
    switch (_mode) {
    case SLOW_DOWN:
    case PUSH:
        speed -= delta;
        if (speed < 0.0f) { _isRun = false; speed = 0.0f; _speed = 0.0f; }
        break;
    case SLOW_DOWN_BACK:
    case PUSH_BACK:
        speed += delta;
        if (!(speed <= 0.0f)) { _isRun = false; speed = 0.0f; _speed = 0.0f; }
        break;
    case SPEED_UP:
        limit = _value;
        speed += delta;
        if (!(speed <= limit)) { speed = limit; }
        break;
    case SPEED_UP_BACK:
        speed -= delta;
        limit = -_value;
        if (speed < limit) { speed = limit; }
        break;
    }
    _speed = speed;
    return speed * frames;
}

/* How much more than the turn of this frame updateDirection may turn the model. */
#define TURN_ROOM 1.25f

/* Runs the move objects for the frame: the turn goes to the wanted direction, the three axes move the
 * model's matrix, and its bound box follows. */
void beModelCtrl::applyMoves(beBaseInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work)
{

    beModelCtrlMoveObjectList *moves = work->_moveObjectList;
    work->_isHitCheck = false;
    if (moves->getCount() != 0) {
        float frames = ram->getTimerFrameDelta("KEIKATIMER");
        if (moves->get(MOVE_TURN)->_isRun) {
            float turn = igDegreesToRadiansf(work->_moveObjectList->get(MOVE_TURN)->step(frames));
            work->_targetDirection[1] = work->_targetDirection[1] + turn;
            if (turn < 0.0f) {
                turn = -turn;
            }
            /* the limit is for one frame and has room to spare, so that the turn is made at once */
            work->_directionLimiter[1] = TURN_ROOM * turn;
        }
        updateDirection(info, ram, work, false);
        if (moves->get(MOVE_X)->_isRun || moves->get(MOVE_Y)->_isRun || moves->get(MOVE_Z)->_isRun) {
            igVec3f step;
            beModelCtrlInfoRamData *ramData = (beModelCtrlInfoRamData *)ram->getData("ONE");
            igMatrix44f matrix(ramData->_node->_m);
            step[0] = work->_moveObjectList->get(MOVE_X)->step(frames);
            step[1] = work->_moveObjectList->get(MOVE_Y)->step(frames);
            step[2] = work->_moveObjectList->get(MOVE_Z)->step(frames);
            matrix.preTranslation(step);
            ramData->_node->setMatrix(&matrix);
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
    if (ram->hasTimer("KEIKATIMER") == false) {
        ram->startTimer("KEIKATIMER", 0);
    }
    if (work->_isPosLock) {
        igVec3f forward;
        work->_isPosLock = false;
        forward.transformVector(g_vec3ZAxis, ((beModelCtrlInfoRamData *)ram->getData("ONE"))->_node->_m);
        float angle = atan2f(forward[0], forward[2]);
        work->_direction[1] = angle;
        work->_targetDirection[1] = angle;
    }
    if (work->_moveObjectList->getCount() == 0) {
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
        beModelCtrlMOVE *motion = (beModelCtrlMOVE *)command;
        const char *name = motion->getName();
        float value = motion->_value;
        float frame = motion->_frame;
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
        beModelCtrlMOVEEX *motion = (beModelCtrlMOVEEX *)command;
        const char *name = motion->getName();
        float value = motion->_value;
        float frame = motion->_frame;
        float playTime = motion->_playTime;
        bool isSeqStop = motion->_isSeqStop;
        float stopValue = motion->_stopValue;
        float stopFrame = motion->_stopFrame;
        /* TX, TY and TZ are the axes, RY the turn. */
        int base = name[0] == 'T' ? MOVE_X : MOVE_TURN - 1;
        int idx = name[1] - 'X' + base;
        int mode;
        switch (name[3]) {
        case 'A': mode = SPEED_UP; break;
        case 'D': mode = SLOW_DOWN; break;
        case 'T': mode = PUSH; break;
        }
        /* A bug of the original: for any other letter mode stays unset. */
        if (name[2] == 'M') mode += 1;
        beModelCtrlMoveObject *move = work->_moveObjectList->get(idx);
        move->start(mode, value, frame, playTime);
        move->_isSeqStop = isSeqStop;
        move->_stopValue = stopValue;
        move->_stopFrame = stopFrame;
    } else {
        beModelCtrlMOVERL *motion = (beModelCtrlMOVERL *)command;
        if (strcmp(motion->getName(), "JOINT") == 0) {
            _messenger->sendNamed("MODELCTRL", motion->_modelName, ram->_ramNo, "GETTRCDATA");
            if (_messenger->getObjectCount() == 1) {
                work->_isPosLock = true;
                work->_posLockTrc = (beModelCtrlInfoDataTrc *)_messenger->getObject(0);
            }
        } else {
            work->setPosLockModelName(motion->_modelName);
            work->setPosLockBoneName(motion->_boneName);
            work->_isPosLock = true;
        }
    }
    return true;
}

/* PDMOVE command: the speed and frames walking starts (Move) or stops with. */
bool beModelCtrl::runPdMove(beBaseInfoRam *ram, beModelCtrlInfoWork *work, beModelCtrlPDMOVE *command)
{
    const char *name = command->getName();
    /* matching construct: without the casts two registers change places */
    int idx = strcmp(name, "Move") == 0 ? (int)WALK_START_VALUE : (int)WALK_STOP_VALUE;
    if (work->_pdMoveDataList->getCount() == 0) {
        for (int i = 0; i < WALK_SPEEDS; i++) {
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
        work->_labelSeqList = names;
        seqList = names;
        names = igStringRefList::_instantiateRefFromPool(userPool(this));
        work->_labelNameList = names;
        labelList = names;
        offsets = igIntList::_instantiateRefFromPool(userPool(this));
        work->_labelOffsetList = offsets;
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

    beModelCtrlInfoRamData *ramData = (beModelCtrlInfoRamData *)ram->getData("ONE");
    beModelCtrlInfoWork *work = ramData->_work;
    g_mdlEntity = ram;
    g_mdlRamNo = ram->_ramNo;
    g_mdlMatrix = &ramData->_node->_m;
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
    int hpBefore = work->_hp->_data;
    sprintf(chunk, "%s_%s.lua", function, infoName);
    _luaManager->runNamedChunk(chunk, 0);
    beDataObjInt *hp = work->_hp;
    if (hpBefore == hp->_data) {
        hp->_data = g_mdlHp;
    }
}

/* LUACALL command: runs the function now, or keeps it for the hits of its mode: by a bullet, on a wall or
 * on a floor. */
bool beModelCtrl::runLuaCall(beBaseInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work, beModelCtrlLUACALL *command)
{
    bool call = false;
    if (command->_modeName == 0) {
        call = true;
    } else if (strcmp(command->_modeName, "BHit") == 0) {
        work->setLuaBHit(command->getName());
    } else if (strcmp(command->_modeName, "WHit") == 0) {
        work->setLuaWHit(command->getName());
    } else if (strcmp(command->_modeName, "FHit") == 0) {
        work->setLuaFHit(command->getName());
    } else {
        call = true;
    }
    if (call) {
        callLua(ram, command->getName(), command->_modeName, info->getName(), 0, 0, 0, 0, 0);
    }
    return true;
}

/* AIMAP command: the AI map from here on. A WPOS map asks the info's `aim` script for its point. */
bool beModelCtrl::runAiMap(beModelCtrlInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work, beModelCtrlAIMAP *command)
{
    beModelCtrlAIMapList *maps = ((beModelCtrlInfoDataAIM *)info->getData("AIM"))->_aIMapList;
    beModelCtrlAIMap *map = maps->search((igStringMetaField *)igNamedObject::k_name, command->getName());
    int mapNo = maps->find(map, 0);
    beModelCtrlInfoAI *state = work->_aI;
    if (state != 0) {
        state->_mapNo = mapNo;
        if (map->_targetType != 0 && strcmp(map->_targetType, "WPOS") == 0) {
            igVec3f target;
            g_mdlWorldPosTarget = target.vec;
            callLua(ram, "aim", "WPos", info->getName(), 0, 0, 0, 0, 0);
            /* A bug of the original: target stays unset when the script sets no point. */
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
    bool jumped = false;
    const beModelCtrlData *commands = work->_comData;
    int index = work->_comIndex;
    if (index != commands->_comList->getCount()) {
        bool next;
        do {
            next = true;
            igObject *command = commands->_comList->get(index);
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
        } while (!jumped && next != false && index != commands->_comList->getCount());
    }
    if (jumped == false) {
        work->_comIndex = index;
    }
}

const float FULL_CIRCLE = 2.0f * IGPIf;

/* The angle within 0 to a full circle. */
static inline void wrapAngle(float &angle)
{
    while (angle < 0.0f) {
        angle += FULL_CIRCLE;
    }
    while (angle >= FULL_CIRCLE) {
        angle -= FULL_CIRCLE;
    }
}

/* Turns the model towards the wanted direction, by at most _directionLimiter each frame and the shorter way
 * round; with `force` at once. */
void beModelCtrl::updateDirection(beBaseInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work, bool force)
{
    const igVec3f &target = work->_targetDirection;
    igVec3f rotation;
    rotation = target;
    if (force == false) {
        for (int axis = 0; axis < 3; axis++) {
            const igVec3f &direction = work->getDirection();
            if (direction[axis] != target[axis]) {
                const float &limit = work->getDirectionLimiter()[axis];
                if (limit == 0.0f) {
                    rotation[axis] = work->getDirection()[axis];
                } else {
                    float step = limit * ram->getTimerFrameDelta("KEIKATIMER");
                    float from = work->getDirection()[axis];
                    float to = work->getTargetDirection()[axis];
                    wrapAngle(from);
                    wrapAngle(to);
                    float up;
                    float down;
                    if (from <= to) {
                        up = to - from;
                        down = from - (to - FULL_CIRCLE);
                    } else {
                        down = from - to;
                        float wrapped = to;
                        wrapped += FULL_CIRCLE;
                        up = wrapped - from;
                    }
                    float turned;
                    if (up < down) {
                        if (up > step) {
                            turned = from + step;
                        } else {
                            turned = to;
                        }
                    } else {
                        if (down > step) {
                            turned = from - step;
                        } else {
                            turned = to;
                        }
                    }
                    rotation[axis] = turned;
                }
            }
        }
    }
    if (force || rotation != work->getDirection()) {
        igMatrix44f &matrix = ((beModelCtrlInfoRamData *)ram->getData("ONE"))->_node->_m;
        igVec3f translation;
        matrix.getTranslation(translation);
        matrix.makeRotationRadians(rotation[0], rotation[1], rotation[2]);
        matrix.setTranslation(translation);
        work->_direction = rotation;
    }
}

/* A running model's frame: control, movement or position lock, ride-on, wait check, invulnerability,
 * sub-commands, then walls and floor. */
void beModelCtrl::updateRam(beBaseInfoRam *ram)
{
    igVec3f oldPos;
    igVec3f newPos;
    igVec3f delta;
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
                igMatrix44f lockMatrix(work->_posLockNode->_m);
                lockMatrix.preTranslation(work->_posLockOffset);
                ramData->_node->setMatrix(&lockMatrix);
            } else if (work->_posLockTrc != 0) {
                ramData->_node->setMatrix(&((igMatrix44fMetaField *)igTransformRecorder::k_m)->get(work->_posLockTrc->_recorderNode));
            } else if (work->_posLockModelName != 0) {
                _messenger->selectReceivers("ACTION", work->_posLockModelName, ram->_ramNo);
                _messenger->appendString(work->_posLockBoneName);
                _messenger->dispatchSelected("GETBONEMATRIX");
                if (_messenger->getMatrixCount() == 1) {
                    igMatrix44f boneMatrix = _messenger->getMatrix(0);
                    _messenger->sendNamed("MODELCTRL", work->_posLockModelName, ram->_ramNo, "GETMATRIX");
                    if (_messenger->getMatrixCount() == 1) {
                        igMatrix44f modelMatrix = _messenger->getMatrix(0);
                        modelMatrix.multiply(boneMatrix);
                        ramData->_node->setMatrix(&modelMatrix);
                    }
                }
            }
            if (work->_baseAABox != 0) updateBound(ramData->_node, work->_baseAABox);
        }
        rideOn = work->_rideOnData;
        if (rideOn != 0) {
            rideOn->move(&ramData->_node->_m);
            rideOn->_oldMatrix.getTranslation(oldPos);
            ramData->_node->_m.getTranslation(newPos);
            delta[0] = newPos[0] - oldPos[0];
            delta[1] = newPos[1] - oldPos[1];
            delta[2] = newPos[2] - oldPos[2];
            igMatrix44f oldRotation(rideOn->_oldMatrix);
            igMatrix44f offset(ramData->_node->_m);
            oldRotation.setTranslation(g_vec3Zero);
            oldRotation.invert(oldRotation);
            offset.setTranslation(delta);
            igMatrix44f local;
            local.multiply(offset, oldRotation);
            igMatrix44f world;
            world.multiply(local, rideOn->_modelNode->_m);
            ramData->_node->setMatrix(&world);
            rideOn->_oldMatrix = rideOn->_modelNode->_m;
            work->_isHitCheck = true;
        }
        if (work->_wCheckName != 0) updateWaitCheck((beModelCtrlInfo *)info, ram, work);
        updateMuteki(ram, work);
        work->_subCommand->update(ram);
        if (work->_isHitCheck) checkWallAndFloor(info, ram, work);
        rideOn = work->_rideOnData;
        if (rideOn != 0 && rideOn->_modelRamNo == SLIPPED_FLOOR) {
            igVec3f pos;
            ramData->_node->_m.getTranslation(pos);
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
                int count = commands->_comList->getCount();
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
    beModelCtrlInfoRamData *ramData = (beModelCtrlInfoRamData *)ram->getData("ONE");
    beModelCtrlInfoWork *work = ramData->_work.p;
    if (_messenger->getStringCount() == 0) return;
    if (_messenger->getStringCount() == 1) return;
    const char *parentName = _messenger->getString(0);
    int parentRamNo = _messenger->getInt(0);
    igVec3f offset = _messenger->getVec3(0);
    igVec3f rotation = _messenger->getVec3Count() == 2 ? _messenger->getVec3(1) : g_vec3Zero;
    bool posLock = _messenger->getBool(0);
    const char *hitParentName = _messenger->getString(2);
    work->setHitParentName(hitParentName);
    work->_hitParentRamNo = _messenger->getInt(1);
    _messenger->sendNamed("MODELCTRL", parentName, parentRamNo, "GETMATRIX");
    if (posLock) {
        work->_posLockNode = (beModelCtrlNode2 *)_messenger->getObject(0);
        work->_posLockOffset = offset;
        work->_isPosLock = true;
    }
    igMatrix44f matrix;
    igMatrix44f parentMatrix = _messenger->getMatrix(0);
    matrix = parentMatrix;
    matrix.preTranslation(offset);
    if (rotation[0] != 0.0f) matrix.preRotationRadians(rotation[0], g_vec3XAxis);
    if (rotation[1] != 0.0f) matrix.preRotationRadians(rotation[1], g_vec3YAxis);
    if (rotation[2] != 0.0f) matrix.preRotationRadians(rotation[2], g_vec3ZAxis);
    ramData->_node->setMatrix(&matrix);
    work->_aIHOffsetY = offset[1];
}

/* Install the optional placement carried by the generate message: a position (with an optional
 * Euler rotation in degrees) or a full matrix, applied to the model node's matrix. */
void beModelCtrl::generate(beBaseInfoRam *ram)
{
    beModelCtrlInfoRamData *ramData = (beModelCtrlInfoRamData *)ram->getData("ONE");
    if (_messenger->getVec3Count() != 0) {
        igMatrix44f matrix(ramData->_node->_m);
        matrix.setTranslation(_messenger->getVec3(0));
        if (_messenger->getVec3Count() == 2) {
            igVec3f rotation = _messenger->getVec3(1);
            matrix.setRotationRadians(igDegreesToRadiansf(Component(rotation, 0)), igDegreesToRadiansf(Component(rotation, 1)), igDegreesToRadiansf(Component(rotation, 2)));
        }
        ramData->_node->setMatrix(&matrix);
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
        igSmartPointer<igAABox> created = igAABox::_instantiateRefFromPool(userPool(this));
        node->_bound = created;
        bound = created;
    }
    bound->_min = box->_min;
    bound->_max = box->_max;
    bound->transform(node->_m);
}

/* The node that chooses among the model's levels of detail. */
static inline igLod *firstLod(beModelCtrlInfoRamData *ramData) { return (igLod *)ramData->_node->_childList->get(0); }

/* What stands for the record number of whoever hit a model: players have none, and -9 is an enemy that no longer answers. */
enum HitterRecord { HITTER_IS_PLAYER = -1, HITTER_IS_GONE = -9 };

/* The hit points of a model that got none from a database. */
enum { PLAIN_HIT_POINTS = 100 };

/* SETLODHIGH works on models with three levels of detail; the last is the coarsest. */
enum { LOD_LEVELS = 3, COARSEST_LOD = 2 };
/* The distance at which the coarsest level then begins, farther than anything stands, */
#define LOD_NEVER 100000000.0f
/* and what _svLODHighRange holds while the levels are as modelled. */
#define LOD_AS_MODELLED (-1.0f)

/* Passes a message on to the player of the model's animations. */
static inline void tellAction(beModelCtrl *self, beBaseInfo *info, beBaseInfoRam *ram, const char *message)
{
    int id = ram->_ramNo;
    self->_messenger->sendNamed("ACTION", info->getName(), id, message);
}

/* Moves the bound box to where the model now stands. */
static inline void moveBound(beModelCtrl *self, beModelCtrlInfoRamData *ramData, beModelCtrlInfoWork *work)
{
    igAABox *baseBox = work->_baseAABox;
    if (baseBox != 0) self->updateBound(ramData->_node, baseBox);
}

/* Turns the model to where its matrix looks, at once: `forward` is the matrix's z axis. */
static inline void lookAlong(beModelCtrlInfoWork *work, const igVec3f &forward)
{
    float ang = atan2f(forward[0], forward[2]);
    work->_direction[1] = ang;
    work->_targetDirection[1] = ang;
}

/* Ends the movements that last only as long as their sequence, and any turn. */
static inline void endMovements(beModelCtrlInfoWork *work)
{
    int moveCount = work->_moveObjectList->getCount();
    for (int i = 0; i < moveCount; i++) {
        beModelCtrlMoveObject *move = work->_moveObjectList->get(i);
        if (i != MOVE_TURN) {
            if (move->_isSeqStop) move->stop();
        } else {
            move->_isRun = false;
            move->_speed = 0;
        }
    }
}

/* Takes the model out of the picture, with its animation, its effects and its timers. */
static inline void hide(beModelCtrl *self, beBaseInfo *info, beBaseInfoRam *ram, beModelCtrlInfoRamData *ramData, beModelCtrlInfoWork *work)
{
    tellAction(self, info, ram, "NDSP");
    if (work != 0) work->_subCommand->stopAll(ram);
    ramData->_node->setBound(0);
    ram->removeAllTimers();
}

/* Turns the matrix by one angle of a rotation in degrees. */
static inline void turnMatrix(igMatrix44f &matrix, float degrees, const igVec3f &axis)
{
    if (degrees != 0.0f) matrix.preRotationRadians(igDegreesToRadiansf(degrees), axis);
}

/* Whether a hit gets through to an invulnerable model: only if it is a player's and the hit is a player's too. */
static inline bool hitsAnyway(beModelCtrl *self, beBaseInfo *info, beModelCtrlInfoWork *work)
{
    bool ok = false;
    if (*info->getName() == 'p' && *self->_messenger->getString(0) == 'p' && work->_hp != 0) ok = true;
    return ok;
}

/* Asks the enemy that hit a model for its number in the enemy database. */
static inline void hitterRecord(beModelCtrl *self, const char *hitterName, int hitterRamNo, int &recNo)
{
    self->_messenger->sendNamed("MODELCTRL", hitterName, hitterRamNo, "GETRECNO");
    if (self->_messenger->getIntCount() == 1)
        recNo = self->_messenger->getInt(0);
    else
        recNo = HITTER_IS_GONE;
}

/* The messages of a model, by what they are about; -> is what the message answers. Most do nothing for a model that is
 * not running. Derived classes see each message first (onPreMessage).
 *
 * Coming and going
 *   GENERATE [parent,] sequence, place      the model appears and plays the sequence, without one SQ_WAIT. The place is a
 *                                           position [and a rotation in degrees], or a matrix
 *   REMOVE                                  it disappears at once
 *   ISRUN                                   -> whether it is there
 * Sequences
 *   ISSEQNAME name                          -> whether it plays this one
 *   GETSEQNAMELIST                          -> the names of all it has
 *   SETLABEL sequence, label                the sequence starts at this label from now on
 *   SETEFFECT model, sequence, frame, offset [, rotation], whether it ends with the sequence, whether it follows the model
 *   SETSOUND name, frame                    both for the running sequence: at this frame another model or a sound starts
 * Who and where
 *   GETINFONAME, GETINFONAME_RUN            -> its name; the second only while it is there
 *   GETMATRIX                               -> its number, matrix and node
 *   GETMATRIX_ALL                           -> the same, also when it is not there
 *   GETMATRIX_ACTIVE                        -> its matrix, if it can be hit
 *   GETTRCDATA                              -> its recorded movement
 *   SETMATRIX matrix                        puts it there, looking along the matrix
 *   MOVETRANS position, rotation            the same with a rotation in degrees
 * Control
 *   ONCTRL, OFCTRL                          whether the pad or the AI moves it; without control it cannot be hit
 *   ONFREEZE, OFFREEZE                      stops it with its timers and its action, and lets it go on
 *   SETLODHIGH, RESETLODHIGH                leaves out the coarsest of its three levels of detail, and uses it again
 * Hits
 *   CHKBULLET kind, box, matrix, name and number of who hits
 *                                           -> true if the box touches the model; its script `hit` runs then
 *   ONHITBULLETBOX, OFHITBULLETBOX          whether hit boxes are to be drawn; the drawing itself is empty in this version
 *   GETHP                                   -> the hit points, and the records of them and of their maximum
 *   SETHP points                            raises the maximum too, if it is lower
 *   GETRECNO                                -> its number in the enemy database
 *   ACTION1                                 the action button; what it does is up to the derived class
 * Floors: 0 as the first number ends each of them
 *   SETCONVEYOR on, movement for each frame
 *   SETQUICKSAND on, centre, distance of full pull, distance of least pull, least and full speed
 *   SETSLIPPEDFLOOR on, how fast it gives way, smallest movement
 * Any other text is a sequence to change to, also GENERATE_NDSP, which has no case of its own. Two names are no sequences:
 * SQ_ERAS removes the model at its next update, SQ_ERAS2 hides it and ends its effects and timers but leaves it running. */
bool beModelCtrl::onMessageText(beBaseInfoRam *ram, const char *message)
{
    beBaseInfo *info = ram->_parentInfo;
    igVec3f startForward, setForward;
    beModelCtrlInfoRamData *ramData = (beModelCtrlInfoRamData *)ram->getData("ONE");
    beModelCtrlInfoWork *work = ramData->_work;
    if (onPreMessage(ram, message) == true) return true;
    unsigned sel = _messenger->resolveEnumValue(getMsgActionMetaEnum(), message);
    switch (sel) {
    case GENERATE: {
        igStringRef sequence;
        ram->_isRun = true;
        setState(ram, 0);
        /* with two texts the first names the model it starts on, which onGenerate reads */
        if (_messenger->getStringCount() == 1) {
            sequence = _messenger->getString(0);
        } else if (_messenger->getStringCount() >= 2) {
            sequence = _messenger->getString(1);
        }
        onGenerate(ram);
        beModelCtrlInfoWork *started = ramData->_work;
        beDataObjInt *mHp = started->_mHp;
        /* hit points for a model that got none from a database */
        if (mHp->_data == 0) {
            mHp->_data = PLAIN_HIT_POINTS;
            started->_hp->_data = PLAIN_HIT_POINTS;
        }
        /* the box as modelled; updateBound moves a copy of it along with the model */
        started->_baseAABox = (igAABox *)firstLod(ramData)->_bound.p;
        ramData->_node->setBound(0);
        startForward.transformVector(g_vec3ZAxis, ramData->_node->_m);
        lookAlong(started, startForward);
        if (info->getData("AIM") != 0 || info->getData("AIH") != 0) {
            igSmartPointer<beModelCtrlInfoAI> state(beModelCtrlInfoAI::_instantiateRefFromPool(userPool(this)));
            started->_aI = state;
        }
        /* a sequence is a message to the model itself: the default case below */
        if (sequence == 0) {
            onMessageText(ram, "SQ_WAIT");
        } else {
            onMessageText(ram, sequence);
        }
        moveBound(this, ramData, started);
        return true;
    }
    case REMOVE:
        if (ram->_isRun) {
            onRemove(ram);
            _messenger->pushArgContext();
            /* the steps of hide, with the work let go in between */
            tellAction(this, info, ram, "NDSP");
            if (work != 0) work->_subCommand->stopAll(ram);
            ramData->_work = 0;
            ramData->_node->setBound(0);
            ram->removeAllTimers();
            ram->_isRun = false;
            _messenger->popArgContext();
        }
        return true;
    case ISRUN: {
        bool isRun = ram->_isRun;
        _messenger->appendBool(isRun);
        return true;
    }
    case ISSEQNAME:
        if (!ram->_isRun) {
            /* matching construct: with the conditions joined the function is 12 instructions shorter */
            _messenger->appendBool(false);
        } else if (work == 0) {
            _messenger->appendBool(false);
        } else if (strcmp(work->_seqCodeName.p, _messenger->getString(0)) == 0) {
            _messenger->appendBool(true);
        } else {
            _messenger->appendBool(false);
        }
        return true;
    case SETEFFECT:
        if (ram->_isRun && work != 0) {
            work->_subCommand->addEffect(_messenger->getString(0), _messenger->getString(1),
                _messenger->getFloat(0), _messenger->getVec3(0),
                _messenger->getVec3Count() == 2 ? _messenger->getVec3(1) : g_vec3Zero,
                _messenger->getBool(0), _messenger->getBool(1));
        }
        return true;
    case SETSOUND:
        if (ram->_isRun && work != 0) {
            work->_subCommand->addSound(_messenger->getString(0), _messenger->getFloat(0));
        }
        return true;
    case GETSEQNAMELIST: {
        igNamedObjectList *sequences = ((beModelCtrlInfoDataSeq *)info->getData("SEQ"))->_dataList;
        int sequenceCount = sequences->getCount();
        _messenger->appendString("SQ_ERAS"); /* works for every model, but has no commands and so is not in the list */
        for (int i = 0; i < sequenceCount; i++) {
            _messenger->appendString(sequences->get(i)->getName());
        }
        return true;
    }
    case ONHITBULLETBOX:
        _isDebugHitBox = true;
        return true;
    case OFHITBULLETBOX:
        _isDebugHitBox = false;
        return true;
    case GETINFONAME:
        _messenger->appendString(info->getName());
        return true;
    case GETINFONAME_RUN:
        if (ram->_isRun) {
            _messenger->appendString(info->getName());
        }
        return true;
    case SETMATRIX:
        if (ram->_isRun && work != 0 && _messenger->getMatrixCount() != 0) {
            igMatrix44f setMatrix = _messenger->getMatrix(0);
            ramData->_node->setMatrix(&setMatrix);
            if (work != 0) { /* tested twice in the original */
                setForward.transformVector(g_vec3ZAxis, setMatrix);
                lookAlong(work, setForward);
            }
            moveBound(this, ramData, work);
        }
        return true;
    case GETMATRIX:
        if (!ram->_isRun) return true;
        /* fall through */
    case GETMATRIX_ALL:
        _messenger->appendInt(ram->_ramNo);
        _messenger->appendMatrix(ramData->_node->_m);
        _messenger->appendObject(ramData->_node);
        return true;
    case GETMATRIX_ACTIVE:
        if (ram->_isRun && work != 0 && work->_mutekiCount == 0.0f)
            _messenger->appendMatrix(ramData->_node->_m);
        return true;
    case GETTRCDATA:
        if (ram->_isRun) {
            beBaseInfoData *trc = ram->getData("TRC");
            if (trc != 0) _messenger->appendObject(trc);
        }
        return true;
    case ONCTRL:
        if (ram->_isRun && work != 0) work->_isOnCtrl = true;
        return true;
    case OFCTRL:
        if (ram->_isRun && work != 0) {
            work->_isOnCtrl = false;
            onControlOff(ram);
        }
        return true;
    case ONFREEZE:
        if (ram->_isRun && work != 0) {
            ram->setAllTimerScales(0.0f);
            tellAction(this, info, ram, "ONFREEZE");
            work->_isOnFreeze = true;
            onFreeze(ram);
        }
        return true;
    case OFFREEZE:
        if (ram->_isRun && work != 0) {
            ram->setAllTimerScales(1.0f);
            tellAction(this, info, ram, "OFFREEZE");
            work->_isOnFreeze = false;
        }
        return true;
    case SETLODHIGH:
        if (ram->_isRun && work != 0 && work->_svLODHighRange == LOD_AS_MODELLED) {
            igMetaObject *lodMeta = igLod::getClassMeta();
            igLod *lod = firstLod(ramData);
            if (lodMeta == lod->getMeta()) {
                if (lod->getChildCount() == LOD_LEVELS) {
                    igFloatList *ranges = lod->_rangeList;
                    work->_svLODHighRange = ranges->get(COARSEST_LOD);
                    ranges->set(COARSEST_LOD, LOD_NEVER);
                    lod->reset();
                }
            }
        }
        return true;
    case RESETLODHIGH:
        if (ram->_isRun && work != 0) {
            float range = work->_svLODHighRange;
            if (range != LOD_AS_MODELLED) {
                igLod *lod = firstLod(ramData);
                lod->_rangeList->set(COARSEST_LOD, range);
                work->_svLODHighRange = LOD_AS_MODELLED;
                lod->reset();
            }
        }
        return true;
    case MOVETRANS:
        if (ram->_isRun && work != 0) {
            igVec3f movePosition = _messenger->getVec3(0);
            igVec3f moveRotation = _messenger->getVec3(1);
            igMatrix44f moveMatrix;
            moveMatrix.makeTranslation(movePosition);
            turnMatrix(moveMatrix, moveRotation[0], g_vec3XAxis);
            turnMatrix(moveMatrix, moveRotation[1], g_vec3YAxis);
            turnMatrix(moveMatrix, moveRotation[2], g_vec3ZAxis);
            ramData->_node->setMatrix(&moveMatrix);
            work->_targetDirection[1] = igDegreesToRadiansf(moveRotation[1]);
            updateDirection(info, ram, work, true);
            moveBound(this, ramData, work);
        }
        return true;
    case SETLABEL:
        if (ram->_isRun && work != 0) {
            const char *seqName = _messenger->getString(0);
            setSeqLabel(ram, work, seqName, _messenger->getString(1));
        }
        return true;
    case GETHP:
        if (!ram->_isRun) {
            /* matching construct: with the conditions joined the function is 4 instructions shorter */
            _messenger->appendInt(0);
        } else if (work == 0) {
            _messenger->appendInt(0);
        } else {
            _messenger->appendInt(work->_hp->_data);
            _messenger->appendObject(work->_hp);
            _messenger->appendObject(work->_mHp);
        }
        return true;
    case SETHP:
        if (ram->_isRun && work != 0) {
            int hp = _messenger->getInt(0);
            work->_hp->_data = hp;
            beDataObjInt *mHp = work->_mHp;
            if (mHp->_data < hp) mHp->_data = hp;
        }
        return true;
    case GETRECNO:
        if (ram->_isRun && work != 0) _messenger->appendInt(work->_recNo);
        return true;
    case CHKBULLET:
        /* while it is invulnerable a model can be hit only if it is a player's and the hit is a player's too */
        if (work->_mutekiCount != 0.0f) {
            if (hitsAnyway(this, info, work) == false) return true;
        }
        if (!work->_isOnCtrl || strcmp(work->_seqCodeName, "SQ_ERAS") == 0) return true;
        {
            beModelCtrlInfoHitBody *hitBody = work->_hitBody;
            if (hitBody == 0) {
                igSmartPointer<beModelCtrlInfoHitBody> created(beModelCtrlInfoHitBody::_instantiateRefFromPool(userPool(this)));
                work->_hitBody = created;
                hitBody = created;
            }
            /* which of its boxes the hit box touches first */
            igAABox *bullet = (igAABox *)_messenger->getObject(0);
            igAABoxList *boxes = hitBody->getAABoxList(ram, &ramData->_node->_m, _insight->_worldTime);
            bool found = false;
            int hitBox;
            int boxCount = boxes->getCount();
            for (int idx = 0; idx < boxCount; idx++) {
                if (igAABox::igAABoxIntersectAABox(boxes->get(idx), bullet)) {
                    hitBox = idx;
                    found = true;
                    break;
                }
            }
            if (found) {
                int bulletKind = _messenger->getInt(0);
                igMatrix44f bulletMatrix = _messenger->getMatrix(0);
                const char *hitterName = _messenger->getString(0);
                int hitterRamNo = _messenger->getInt(1);
                int hitterRecNo = HITTER_IS_PLAYER;
                igVec3f bulletPos, modelPos;
                bulletMatrix.getTranslation(bulletPos);
                ramData->_node->_m.getTranslation(modelPos);
                /* the script sends messages of its own, so what this one brought is put aside until it is through */
                _messenger->pushArgContext();
                if (*hitterName != 'p') hitterRecord(this, hitterName, hitterRamNo, hitterRecNo);
                if (hitterRecNo != HITTER_IS_GONE) {
                    callLua(ram, "hit", "Hit", info->getName(), bulletKind, hitBox, hitterName, hitterRamNo, hitterRecNo);
                    /* the script leaves this on if the model is to turn towards the hit */
                    if (g_mdlDmgTurn[0] != 0) {
                        work->_targetDirection[1] = atan2f(bulletPos[0] - modelPos[0], bulletPos[2] - modelPos[2]);
                        updateDirection(info, ram, work, true);
                    }
                }
                _messenger->popArgContext();
                /* one yes is enough, however many models it hits */
                if (_messenger->getBoolCount() == 0) _messenger->appendBool(true);
            }
        }
        return true;
    case GENERATE_NDSP:
    default:
        if (ram->_isRun) {
            if (strcmp(message, "SQ_ERAS") == 0) {
                onErase(ram);
                work->setSeqCodeName("SQ_ERAS");
            } else if (strcmp(message, "SQ_ERAS2") == 0) {
                _messenger->pushArgContext();
                hide(this, info, ram, ramData, work);
                _messenger->popArgContext();
            } else {
                beModelCtrlInfoDataSeq *sequences = (beModelCtrlInfoDataSeq *)info->getData("SEQ");
                /* the new commands, from the label set for this sequence on */
                igNamedObject *commands = sequences->_dataList->search((igStringMetaField *)igNamedObject::k_name, message);
                work->setSeqCodeName(message);
                work->_comData = (beModelCtrlData *)commands;
                work->_comIndex = findSeqLabel(work);
                work->_comLabelCount = 0;
                /* what the commands of the last one had set is taken back: control, speeds, waiting, effects, scripts for hits,
                 * and the tests they had switched off */
                work->_ctrlSt0 = CTRL_NONE;
                work->_ctrlSt1 = 0;
                work->_ctrlSt1 = 0; /* twice in the original */
                work->_pdMoveDataList->removeAll();
                work->setWCheckName(0);
                work->_subCommand->stopAll(ram);
                work->setLuaBHit(0);
                work->setLuaWHit(0);
                work->setLuaFHit(0);
                work->_isWallCheck = true; work->_isFloorCheck = true; work->_isFallCheck = true;
                if (work->_mutekiCount < 0.0f) work->_mutekiCount = 0.0f;
                endMovements(work);
                runCommands((beModelCtrlInfo *)info, ram, work);
                onSequenceChange(ram);
            }
        }
        return true;
    case ACTION1:
        onAction1(ram);
        return true;
    /* The three floors differ in what they are told. Each gets a node of its own at the model's place, and only a model that
     * nothing carries yet gets one.
     * matching construct: with the node made in a function of their own, the stack slots of 37 instructions differ. */
    case SETCONVEYOR:
        if (work != 0) {
            if (_messenger->getInt(0) != 0) {
                if (work->_rideOnData == 0) {
                    igSmartPointer<beModelCtrlInfoRideOn2> conveyor(beModelCtrlInfoRideOn2::_instantiateRefFromPool(userPool(this)));
                    igMatrix44f *matrix = &ramData->_node->_m;
                    {
                        igSmartPointer<beModelCtrlNode2> node(beModelCtrlNode2::_instantiateRefFromPool(userPool(this)));
                        node->setMatrix(matrix);
                        conveyor->setModelNode(node);
                    }
                    conveyor->_oldMatrix = *matrix;
                    conveyor->_vector = _messenger->getVec3(0);
                    work->_rideOnData = conveyor;
                }
            } else {
                work->_rideOnData = 0;
            }
        }
        return true;
    case SETQUICKSAND:
        if (work != 0) {
            if (_messenger->getInt(0) != 0) {
                if (work->_rideOnData == 0) {
                    igSmartPointer<beModelCtrlInfoRideOn3> quicksand(beModelCtrlInfoRideOn3::_instantiateRefFromPool(userPool(this)));
                    igVec3f quicksandPos;
                    ramData->_node->_m.getTranslation(quicksandPos);
                    igMatrix44f quicksandMatrix(g_matrix44Identity);
                    quicksandMatrix.setTranslation(quicksandPos);
                    {
                        igSmartPointer<beModelCtrlNode2> node(beModelCtrlNode2::_instantiateRefFromPool(userPool(this)));
                        node->setMatrix(&quicksandMatrix);
                        quicksand->setModelNode(node);
                    }
                    quicksand->_oldMatrix = quicksandMatrix;
                    quicksand->_worldPosition = _messenger->getVec3(0);
                    quicksand.p->_minKyori = _messenger->getFloat(0);
                    quicksand.p->_maxKyori = _messenger->getFloat(1);
                    quicksand.p->_minSpeed = _messenger->getFloat(2);
                    quicksand.p->_maxSpeed = _messenger->getFloat(3);
                    work->_rideOnData = quicksand;
                }
            } else {
                work->_rideOnData = 0;
            }
        }
        return true;
    case SETSLIPPEDFLOOR:
        if (work != 0) {
            if (_messenger->getInt(0) != 0) {
                if (work->_rideOnData == 0) {
                    igSmartPointer<beModelCtrlInfoRideOn4> floor(beModelCtrlInfoRideOn4::_instantiateRefFromPool(userPool(this)));
                    igVec3f floorPos;
                    ramData->_node->_m.getTranslation(floorPos);
                    igMatrix44f floorMatrix(g_matrix44Identity);
                    floorMatrix.setTranslation(floorPos);
                    {
                        igSmartPointer<beModelCtrlNode2> node(beModelCtrlNode2::_instantiateRefFromPool(userPool(this)));
                        node->setMatrix(&floorMatrix);
                        floor->setModelNode(node);
                    }
                    floor->_oldMatrix = floorMatrix;
                    floorPos[1] = 0;
                    floor->_oldPlayerPos = floorPos;
                    floor->_vector = g_vec3Zero;
                    floor.p->_scalar = _messenger->getFloat(0);
                    floor.p->_limitter = _messenger->getFloat(1);
                    work->_rideOnData = floor;
                }
            } else {
                work->_rideOnData = 0;
            }
        }
        return true;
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
