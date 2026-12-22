#include "dw4/game/beMessenger.h"
#include "dw4/game/beModelCtrl.h"
#include "dw4/game/beModelCtrlHITBOX.h"
#include "dw4/game/beModelCtrlInfoRamData.h"
#include "dw4/game/beModelCtrlSCEffect.h"
#include "dw4/game/beModelCtrlSCHitBox.h"
#include "dw4/game/beModelCtrlSCSound.h"
#include "dw4/game/beSystem.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include "dw4/scenegraph/igTraversal.h"
#include "dw4/scenegraph/igCommonTraversal.h"
#include "dw4/support/softfloat.h"
#include "dw4/support/emptyString.h"
#include "dw4/game/beMemoryPool.h"

#define CLOCK_TICK_SHIFT 18

namespace Gap {
namespace Bec {

/* What a hit box strikes, named after the message group it is sent to. */
enum { HIT_PLAYER_BULLET, HIT_PLAYER_TALK, HIT_ENEMY_BULLET };

Gap::Sg::IG_TRAVERSAL_RETURN beModelCtrlNode2TraversalFunction(igTraversal *trav, igObject *object)
{
    return ((beModelCtrlNode2 *)object)->traverse((igCommonTraversal *)trav);
}

/* The node's clock: the traversal time scaled by _timeScale, in units of 2^18 ns, plus _timeBias. */
long long beModelCtrlNode2::localTime(long long now)
{
    unsigned int ticks = (unsigned int)(now >> CLOCK_TICK_SHIFT);
    float scaled = (float)ticks;
    scaled *= _timeScale;
    long long time = __fixsfdi(scaled) << CLOCK_TICK_SHIFT;
    return time + _timeBias;
}

/* Pushes the node's matrix (times the current model-view top) and its local time, then the
 * override attributes, traverses the children and pops everything in reverse. */
Gap::Sg::IG_TRAVERSAL_RETURN beModelCtrlNode2::traverse(igCommonTraversal *trav)
{
    igAttrStackManager *manager = trav->_attrStack;
    igAttrStack *stack = manager->getStack(igModelViewMatrixAttr::getClassMeta());
    long long time = localTime(trav->getTime());
    _time = time;
    igMatrix44f matrix;
    if (!stack->isEmpty()) {
        matrix.multiply(_m, ((igModelViewMatrixAttr *)stack->getTop())->_m);
    } else {
        igMatrix44f identity;
        matrix.multiply(_m, identity);
    }
    igModelViewMatrixAttr *matrixAttr = trav->_matrixPool->allocate();
    matrixAttr->setMatrix(matrix);
    igTimeAttr *timeAttr = trav->_timePool->allocate();
    timeAttr->set(time);
    trav->pushTime(time);
    manager->fastPushAttr(matrixAttr);
    manager->fastPushAttr(timeAttr);
    for (int i = 0; i < getOverrideAttrList()->getCount(); i++) {
        manager->pushOverride(getOverrideAttrList()->get(i));
    }
    const Gap::Sg::IG_TRAVERSAL_RETURN result = Gap::Sg::igTraverseGroup(trav, this);
    for (int i = getOverrideAttrList()->getCount() - 1; i >= 0; i--) {
        manager->popOverride(getOverrideAttrList()->get(i));
    }
    manager->fastPopAttr(timeAttr);
    manager->fastPopAttr(matrixAttr);
    trav->popTime();
    if (result == Gap::Sg::IG_TRAVERSAL_STOP) {
        return Gap::Sg::IG_TRAVERSAL_STOP;
    }
    return Gap::Sg::IG_TRAVERSAL_CONTINUE;
}

void beModelCtrlNode2::userRegister()
{
    igMetaObject *meta = getClassTypeSafe();
    igTraversal::_setFunction(igCommonTraversal::_getTraversalFunctions(), meta, beModelCtrlNode2TraversalFunction);
}

/* Builds the hit box around the owner's node (offset, sized by _boxSize, moved into the node's
 * matrix), draws it in debug mode, and sends it to the bullet group of _bulletMode. When a receiver
 * reports a hit, the owner's BHit Lua function runs. */
bool beModelCtrlSCHitBox::start(beBaseInfoRam *ram, int frames)
{
    beBaseInfo *info = ram->_parentInfo;
    beModelCtrlInfoRamData *ramData = (beModelCtrlInfoRamData *)ram->getData("ONE");
    beModelCtrlInfoWork *work = ramData->_work.p;
    beModelCtrl *ctrl = (beModelCtrl *)ram->_parentManager;
    igSmartPointer<igAABox> hitBox = igAABox::_instantiateRefFromPool(userPool(this));
    for (int i = 0; i < 3; i++) {
        hitBox->_min[i] = hitBox->_max[i] = getOffset()[i];
    }
    igAABox::igAABoxTransform(hitBox, ramData->_node->_m);
    igVec3f center;
    hitBox->getCenter(center);
    for (int i = 0; i < 3; i++) {
        float size = getBoxSize()[i];
        hitBox->_min[i] = center[i] - size / 2.0f;
        hitBox->_max[i] = center[i] + size / 2.0f;
    }
    if (ctrl->_isDebugHitBox && work != 0) {
        igNode *debugNode = work->_debugHitBoxNode;
        if (debugNode != 0) {
            /* RGBA for each bullet mode */
            static igVec4f debugColors[3] = { igVec4f(0.0f, 0.0f, 1.0f, 0.5f), igVec4f(1.0f, 1.0f, 0.0f, 0.5f), igVec4f(1.0f, 0.0f, 0.0f, 0.5f) };
            igVec4f color = debugColors[_bulletMode];
            ctrl->drawDebugHitBox(debugNode, hitBox, color.vec);
        }
    }
    switch (_bulletMode) {
    case HIT_PLAYER_BULLET:
        ctrl->_messenger->selectGroup("HITPLAYERBULLET");
        break;
    case HIT_PLAYER_TALK:
        ctrl->_messenger->selectGroup("HITPLAYERTALK");
        break;
    default:
        ctrl->_messenger->selectGroup("HITENEMYBULLET");
        break;
    }
    ctrl->_messenger->appendInt(_kind);
    ctrl->_messenger->appendObject(hitBox);
    ctrl->_messenger->appendMatrix(ramData->_node->_m);
    if (work->_hitParentName == 0) {
        ctrl->_messenger->appendString(info->getName());
        ctrl->_messenger->appendInt(ram->_ramNo);
    } else {
        ctrl->_messenger->appendString(work->_hitParentName);
        ctrl->_messenger->appendInt(work->_hitParentRamNo);
    }
    ctrl->_messenger->setRunCheck(true);
    ctrl->_messenger->dispatchSelected("CHKBULLET");
    if (ctrl->_messenger->getBoolCount() != 0) {
        const char *luaBHit = ramData->_work->_luaBHit;
        if (luaBHit != 0) {
            ctrl->callLua(ram, luaBHit, "BHit", info->getName(), 0, 0, 0, 0, 0);
        }
    }
    return true;
}

/* The hit box is sent again every frame until _endFrame. */
bool beModelCtrlSCHitBox::update(beBaseInfoRam *ram, int frames)
{
    if (!(_runFrame < _endFrame)) {
        return false;
    }
    start(ram, frames);
    return true;
}

/* Finds a free gene model (_geneRamNo) for _modelName and has it generate _seqName at the
 * owner, or at the hit parent named by the owner's work, with the offset, rotation and position
 * lock. With _isSeqDead the sub-command lives on, so that stop() erases the effect together with the owner's
 * sequence; without it the effect is on its own from here. */
bool beModelCtrlSCEffect::start(beBaseInfoRam *ram, int frames)
{
    beBaseInfo *info = ram->_parentInfo;
    beBaseInfoManager *manager = ram->_parentManager;
    manager->_messenger->sendNamed("MODELCTRL", _modelName, -1, "FIND_SPACE");
    if (manager->_messenger->getObjectCount() != 0) {
        _geneRamNo = ((beBaseInfoRam *)manager->_messenger->getObject(0))->_ramNo;
        manager->_messenger->selectReceivers("MODELCTRL", _modelName, _geneRamNo);
        manager->_messenger->appendInt(ram->_ramNo);
        manager->_messenger->appendString(info->getName());
        manager->_messenger->appendString(_seqName);
        beModelCtrlInfoWork *work = ((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work;
        if (work->_hitParentName == 0) {
            manager->_messenger->appendString(info->getName());
            manager->_messenger->appendInt(ram->_ramNo);
        } else {
            manager->_messenger->appendString(work->_hitParentName);
            manager->_messenger->appendInt(work->_hitParentRamNo);
        }
        manager->_messenger->appendVec3(igVec3f(_offset));
        manager->_messenger->appendVec3(igVec3f(_rotation));
        manager->_messenger->appendBool(_isPositionLock);
        manager->_messenger->dispatchSelected("GENERATE");
    } else {
        return false;
    }
    return _isSeqDead != 0;
}

/* Erases the sequence on the gene model once it has started. */
void beModelCtrlSCEffect::stop(beBaseInfoRam *ram)
{
    if (_isOneSet && _geneRamNo != -1) {
        ram->_parentManager->_messenger->sendNamed("MODELCTRL", _modelName, _geneRamNo, "SQ_ERAS");
    }
}

/* Plays _sndName; the sub-command lives on while the sound handle is valid. */
bool beModelCtrlSCSound::start(beBaseInfoRam *ram, int frames)
{
    beBaseInfoManager *manager = ram->_parentManager;
    manager->_messenger->selectGroup("SOUND");
    manager->_messenger->appendString(_sndName);
    manager->_messenger->dispatchSelected("PLAY");
    long long handle = manager->_messenger->getLong(0);
    if (handle == -1) {
        return false;
    }
    if (handle == 0) {
        return false;
    }
    if (manager->_messenger->getInt(0) != 4) {
        return false;
    }
    _sndHandle = handle;
    return true;
}

/* Fades the playing sound down. */
void beModelCtrlSCSound::stop(beBaseInfoRam *ram)
{
    beBaseInfoManager *manager = ram->_parentManager;
    if (_sndHandle != 0) {
        manager->_messenger->selectGroup("SOUND");
        manager->_messenger->appendString("DOWN");
        manager->_messenger->appendLong(_sndHandle);
        manager->_messenger->dispatchSelected("VOLUMECTL");
    }
}

/* Advances the run frame; starts the sub-command once it reaches _startFrame and updates it after.
 * False when the sub-command has finished. */
bool beModelCtrlSubComBase::advance(beBaseInfoRam *ram)
{
    const float runFrame = _runFrame + ram->_parentManager->_system->_frameTimeF;
    _runFrame = runFrame;
    bool alive = true;
    if (!_isOneSet) {
        if (!(runFrame < _startFrame)) {
            _isOneSet = true;
            alive = start(ram, 1);
        }
    } else {
        alive = update(ram, 1);
    }
    return alive;
}

/* Updates every sub-command and drops the finished ones. */
void beModelCtrlSubCom::update(beBaseInfoRam *ram)
{
    int count = _comList->getCount();
    for (int i = 0; i < count; i++) {
        if (((beModelCtrlSubComBase *)_comList->get(i))->advance(ram) == false) {
            _comList->remove(i);
            i--;
            count--;
        }
    }
}

/* Stops every sub-command (an effect only when it is to end with the sequence) and empties the list. */
void beModelCtrlSubCom::stopAll(beBaseInfoRam *ram)
{
    int i;
    beModelCtrlSubComBase *command;
    int count = _comList->getCount();
    for (i = 0; i < count; i++) {
        command = (beModelCtrlSubComBase *)_comList->get(i);
        if (beModelCtrlSCEffect::getClassMeta() != command->getMeta() || ((beModelCtrlSCEffect *)command)->_isSeqDead) {
            command->stop(ram);
        }
    }
    _comList->removeAll();
}

/* Stops and drops every sub-command of one class. */
void beModelCtrlSubCom::stopType(beBaseInfoRam *ram, igMetaObject *metaObject)
{
    int count = _comList->getCount();
    for (int i = 0; i < count; i++) {
        beModelCtrlSubComBase *command = (beModelCtrlSubComBase *)_comList->get(i);
        if (metaObject == command->getMeta()) {
            command->stop(ram);
            _comList->remove(i);
            i--;
            count--;
        }
    }
}

/* Appends an effect sub-command. */
void beModelCtrlSubCom::addEffect(const char *modelName, const char *seqName, float startFrame, const igVec3f &offset, igVec3f rotation, bool isSeqDead, bool isPositionLock)
{
    igSmartPointer<beModelCtrlSCEffect> effect = beModelCtrlSCEffect::_instantiateRefFromPool(userPool(this));
    effect->setModelName(modelName);
    effect->_geneRamNo = -1;
    effect->setSeqName(seqName);
    effect->_startFrame = startFrame;
    effect->_offset = offset;
    effect->_rotation = rotation;
    effect->_isSeqDead = isSeqDead;
    effect->_isPositionLock = isPositionLock;
    _comList->append(effect);
}

/* Appends a hit-box sub-command built from a HITBOX command; a length of -1 never ends. What the box
 * strikes follows from the kind's ten-thousands digit. */
void beModelCtrlSubCom::addHitBox(beModelCtrlHITBOX *hitBox)
{
    igSmartPointer<beModelCtrlSCHitBox> command = beModelCtrlSCHitBox::_instantiateRefFromPool(userPool(this));
    command->_startFrame = hitBox->_start;
    command->_endFrame = hitBox->_length == -1.0f ? 100000000.0f : hitBox->_start + hitBox->_length;
    command->_offset = hitBox->_offset;
    command->_boxSize = hitBox->_boxSize;
    switch (hitBox->_kind / 10000) {
    case 0:
        if (hitBox->_kind < 1000) {
            command->_bulletMode = HIT_PLAYER_BULLET;
        } else {
            command->_bulletMode = HIT_ENEMY_BULLET;
        }
        break;
    case 6:
        command->_bulletMode = HIT_PLAYER_TALK;
        break;
    case 7:
    case 8:
        command->_bulletMode = HIT_ENEMY_BULLET;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 9:
    default:
        command->_bulletMode = HIT_PLAYER_BULLET;
        break;
    }
    command->_kind = hitBox->_kind;
    _comList->append(command);
}

/* Appends a sound sub-command. */
void beModelCtrlSubCom::addSound(const char *sndName, float startFrame)
{
    igSmartPointer<beModelCtrlSCSound> command = beModelCtrlSCSound::_instantiateRefFromPool(userPool(this));
    command->setSndName(sndName);
    command->_startFrame = startFrame;
    _comList->append(command);
}
}
}
