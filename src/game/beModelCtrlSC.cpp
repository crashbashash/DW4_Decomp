#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beModelCtrlNode2.h"
#include "dw4/game/beModelCtrlSubCom.h"
#include "dw4/core/StringPool.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beModelCtrl.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include "dw4/scenegraph/igTraversal.h"
#include "dw4/scenegraph/igCommonTraversal.h"
#include "dw4/support/softfloat.h"
#include "dw4/support/emptyString.h"
#include "dw4/game/beMemoryPool.h"
#pragma push
#pragma readonly_strings on

extern "C" int beModelCtrlNode2_TraversalFunction(Gap::Sg::igCommonTraversal *trav, Gap::Bec::beModelCtrlNode2 *node);

#define CLOCK_TICK_SHIFT 18

int beModelCtrlNode2_TraversalFunction(Gap::Sg::igCommonTraversal *trav, Gap::Bec::beModelCtrlNode2 *node)
{
    return node->traverse(trav);
}

namespace Gap {
namespace Bec {

/* The node's clock: the traversal time scaled by _timeScale, in units of 2^18 ns, plus _timeBias. */
long long beModelCtrlNode2::localTime(long long now)
{
    unsigned int ticks = (unsigned int)(now >> CLOCK_TICK_SHIFT);
    float scaled = (float)ticks;
    long long time;
    scaled = scaled * _timeScale;
    time = __fixsfdi(scaled) << CLOCK_TICK_SHIFT;
    return time + _timeBias;
}

/* matching construct: the first look at the count goes through this accessor, or the list is read once for it and the
 * first attribute */
static inline igAttrList *overrides(const beModelCtrlNode2 *node) { return node->_overrideAttrList; }

/* Pushes the node's matrix (times the current model-view top) and its local time, then the
 * override attributes, traverses the children and pops everything in reverse. */
int beModelCtrlNode2::traverse(igCommonTraversal *trav)
{
    igAttrStackManager *manager = trav->_attrStack;
    igAttrStack *stack = manager->getStack(igModelViewMatrixAttr::getClassMeta());
    long long time = localTime(trav->getTime());
    float matrix[16];
    float identity[16];
    _time = time;
    igMatrix44f_MakeIdentity(matrix);
    if (!stack->isEmpty()) {
        igMatrix44f_Multiply(matrix, _m.m, ((igModelViewMatrixAttr *)stack->getTop())->_m.m);
    } else {
        igMatrix44f_MakeIdentity(identity);
        igMatrix44f_Multiply(matrix, _m.m, identity);
    }
    igModelViewMatrixAttr *matrixAttr = trav->_matrixPool->allocate();
    matrixAttr->setMatrix((const igMatrix44f &)matrix);
    igTimeAttr *timeAttr = trav->_timePool->allocate();
    timeAttr->set(time);
    trav->pushTime(time);
    manager->fastPushAttr(matrixAttr);
    manager->fastPushAttr(timeAttr);
    int i = 0;
    if (i < overrides(this)->_count) {
        do {
            manager->pushOverride(_overrideAttrList->get(i));
            i++;
        } while (i < _overrideAttrList->_count);
    }
    int result = igTraversal_TraverseChildren(trav, this);
    for (int j = _overrideAttrList->_count - 1; j >= 0; j--) {
        manager->popOverride(_overrideAttrList->get(j));
    }
    manager->fastPopAttr(timeAttr);
    manager->fastPopAttr(matrixAttr);
    trav->popTime();
    if (result == 2) {
        return 2;
    }
    return 0;
}

void beModelCtrlNode2::userRegister()
{
    igMetaObject *meta = getClassTypeSafe();
    igTraversal::_setFunction(igCommonTraversal::_getTraversalFunctions(), meta, (igTraversalFunction *)beModelCtrlNode2_TraversalFunction);
}

/* Builds the hit box around the owner's node (offset, sized by _boxSize, moved into the node's
 * matrix), draws it in debug mode, and sends it to the bullet group of _bulletMode. When a receiver
 * reports a hit, the owner's BHit Lua function runs. */
bool beModelCtrlSCHitBox::start(beBaseInfoRam *ram, int frames)
{
    igVec3f center;
    igAABox *box;
    float offsetY;
    beModelCtrlInfoRamData *ramData;
    beModelCtrlInfoWork *work;
    ::beModelCtrl *ctrl;
    beBaseInfo *info;
    info = ram->_parentInfo;
    if (ram->_dataList == 0) {
        createDataList(ram);
    }
    ramData = (beModelCtrlInfoRamData *)ram->_dataList->search((igStringMetaField *)igNamedObject::k_name, "ONE");
    work = ramData->_work.p;
    ctrl = (::beModelCtrl *)ram->_parentManager;
    igSmartPointer<igAABox> hitBox(igAABox::_instantiateFromPool(userPool(this)));
    /* matching construct: retail keeps the box's two set-up blocks behind the function's end; no loop or inline
     * function tried puts them there */
    goto placeAtOffset;
toNodeSpace:
    igAABox::igAABoxTransform(hitBox, ramData->_node->_m);
    box = hitBox;
    center.combine(0.5f, box->_min, 0.5f, box->_max);
    goto sizeAroundCenter;
send:
    if (ctrl->_isDebugHitBox && work != 0) {
        ::igNode *debugNode = (::igNode *)work->_debugHitBoxNode;
        if (debugNode != 0) {
            /* RGBA for each bullet mode */
            static igVec4f debugColors[3] = { igVec4f(0.0f, 0.0f, 1.0f, 0.5f), igVec4f(1.0f, 1.0f, 0.0f, 0.5f), igVec4f(1.0f, 0.0f, 0.0f, 0.5f) };
            igVec4f color = debugColors[_bulletMode];
            beModelCtrl_DrawDebugHitBox(ctrl, debugNode, (::igAABox *)hitBox.p, color.vec);
        }
    }
    switch (_bulletMode) {
    case 0:
        beMessenger_SelectGroup((::beMessenger *)ctrl->_messenger, "HITPLAYERBULLET");
        break;
    case 1:
        beMessenger_SelectGroup((::beMessenger *)ctrl->_messenger, "HITPLAYERTALK");
        break;
    default:
        beMessenger_SelectGroup((::beMessenger *)ctrl->_messenger, "HITENEMYBULLET");
        break;
    }
    beMessenger_AppendInt((::beMessenger *)ctrl->_messenger, _kind);
    beMessenger_AppendObject((::beMessenger *)ctrl->_messenger, (::igObject *)hitBox.p);
    beMessenger_AppendMatrix((::beMessenger *)ctrl->_messenger, ramData->_node->_m.m);
    if (work->_hitParentName == 0) {
        beMessenger_AppendString((::beMessenger *)ctrl->_messenger, info->getName());
        beMessenger_AppendInt((::beMessenger *)ctrl->_messenger, ram->_ramNo);
    } else {
        beMessenger_AppendString((::beMessenger *)ctrl->_messenger, (const char *)work->_hitParentName);
        beMessenger_AppendInt((::beMessenger *)ctrl->_messenger, work->_hitParentRamNo);
    }
    beMessenger_SetRunCheck((::beMessenger *)ctrl->_messenger, 1);
    beMessenger_DispatchSelected((::beMessenger *)ctrl->_messenger, "CHKBULLET");
    if (beMessenger_GetBoolCount((::beMessenger *)ctrl->_messenger) != 0) {
        const char *luaBHit = (const char *)ramData->_work->_luaBHit;
        if (luaBHit != 0) {
            beModelCtrl_CallLua(ctrl, (::beBaseInfoRam *)ram, luaBHit, "BHit", info->getName(), 0, 0, 0, 0, 0);
        }
    }
    return true;
sizeAroundCenter:
    for (int i = 0; i < 3; i++) {
        float size = _boxSize[i];
        hitBox->_min[i] = center[i] - size / 2.0f;
        hitBox->_max[i] = size / 2.0f + center[i];
    }
    goto send;
placeAtOffset:
    hitBox->_min[0] = hitBox->_max[0] = _offset[0];
    offsetY = _offset[1];
    box = hitBox;
    box->_max[1] = offsetY;
    box->_min[1] = offsetY;
    hitBox->_min[2] = hitBox->_max[2] = _offset[2];
    goto toNodeSpace;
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
 * lock. A sequence that dies by itself ends the sub-command at once. */
bool beModelCtrlSCEffect::start(beBaseInfoRam *ram, int frames)
{
    beBaseInfo *info;
    beBaseInfoManager *manager;
    manager = ram->_parentManager;
    info = ram->_parentInfo;
    beMessenger_SendNamed((::beMessenger *)manager->_messenger, "MODELCTRL", _modelName, -1, "FIND_SPACE");
    if (beMessenger_GetObjectCount((::beMessenger *)manager->_messenger) != 0) {
        _geneRamNo = ((beBaseInfoRam *)beMessenger_GetObject((::beMessenger *)manager->_messenger, 0))->_ramNo;
        beMessenger_SelectReceivers((::beMessenger *)manager->_messenger, "MODELCTRL", _modelName, _geneRamNo);
        beMessenger_AppendInt((::beMessenger *)manager->_messenger, ram->_ramNo);
        beMessenger_AppendString((::beMessenger *)manager->_messenger, info->getName());
        beMessenger_AppendString((::beMessenger *)manager->_messenger, _seqName);
        if (ram->_dataList == 0) {
            createDataList(ram);
        }
        beModelCtrlInfoWork *work = ((beModelCtrlInfoRamData *)ram->_dataList->search((igStringMetaField *)igNamedObject::k_name, "ONE"))->_work;
        if (work->_hitParentName == 0) {
            beMessenger_AppendString((::beMessenger *)manager->_messenger, info->getName());
            beMessenger_AppendInt((::beMessenger *)manager->_messenger, ram->_ramNo);
        } else {
            beMessenger_AppendString((::beMessenger *)manager->_messenger, (const char *)work->_hitParentName);
            beMessenger_AppendInt((::beMessenger *)manager->_messenger, work->_hitParentRamNo);
        }
        beMessenger_AppendVec3((::beMessenger *)manager->_messenger, igVec3f(_offset).vec);
        beMessenger_AppendVec3((::beMessenger *)manager->_messenger, igVec3f(_rotation).vec);
        beMessenger_AppendBool((::beMessenger *)manager->_messenger, _isPositionLock);
        beMessenger_DispatchSelected((::beMessenger *)manager->_messenger, "GENERATE");
    } else {
        return false;
    }
    return _isSeqDead != 0;
}

/* Erases the sequence on the gene model once it has started. */
void beModelCtrlSCEffect::stop(beBaseInfoRam *ram)
{
    if (_isOneSet && _geneRamNo != -1) {
        beMessenger_SendNamed((::beMessenger *)ram->_parentManager->_messenger, "MODELCTRL", _modelName, _geneRamNo, "SQ_ERAS");
    }
}

/* Plays _sndName; the sub-command lives on while the sound handle is valid. */
bool beModelCtrlSCSound::start(beBaseInfoRam *ram, int frames)
{
    beBaseInfoManager *manager = ram->_parentManager;
    beMessenger_SelectGroup((::beMessenger *)manager->_messenger, "SOUND");
    beMessenger_AppendString((::beMessenger *)manager->_messenger, _sndName);
    beMessenger_DispatchSelected((::beMessenger *)manager->_messenger, "PLAY");
    long long handle = beMessenger_GetLong((::beMessenger *)manager->_messenger, 0);
    if (handle == -1) {
        return false;
    }
    if (handle == 0) {
        return false;
    }
    if (beMessenger_GetInt((::beMessenger *)manager->_messenger, 0) != 4) {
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
        beMessenger_SelectGroup((::beMessenger *)manager->_messenger, "SOUND");
        beMessenger_AppendString((::beMessenger *)manager->_messenger, "DOWN");
        beMessenger_AppendLong((::beMessenger *)manager->_messenger, _sndHandle);
        beMessenger_DispatchSelected((::beMessenger *)manager->_messenger, "VOLUMECTL");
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
    int count = _comList->_count;
    for (int i = 0; i < count; i++) {
        if (((beModelCtrlSubComBase *)_comList->get(i))->advance(ram) == false) {
            _comList->remove(i);
            i--;
            count--;
        }
    }
}

/* Stops every sub-command (an effect only when its sequence dies by itself) and empties the list. */
void beModelCtrlSubCom::stopAll(beBaseInfoRam *ram)
{
    int i;
    beModelCtrlSubComBase *command;
    int count;
    count = _comList->_count;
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
    int count = _comList->_count;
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
void beModelCtrlSubCom::addEffect(const char *modelName, const char *seqName, float startFrame, const igVec3f &offset, igVec3f rotation, unsigned char isSeqDead, unsigned char isPositionLock)
{
    igSmartPointer<beModelCtrlSCEffect> effect(beModelCtrlSCEffect::_instantiateFromPool(userPool(this)));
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

/* Appends a hit-box sub-command built from a HITBOX command; a length of -1 never ends. The bullet
 * mode (0 HITPLAYERBULLET, 1 HITPLAYERTALK, 2 HITENEMYBULLET) comes from the kind's ten-thousands
 * digit: 6 is mode 1, 7 and 8 are mode 2, and below 10000 a kind from 1000 on is mode 2. */
void beModelCtrlSubCom::addHitBox(beModelCtrlHITBOX *hitBox)
{
    igSmartPointer<beModelCtrlSCHitBox> command(beModelCtrlSCHitBox::_instantiateFromPool(userPool(this)));
    command->_startFrame = hitBox->_start;
    command->_endFrame = hitBox->_length == -1.0f ? 100000000.0f : hitBox->_start + hitBox->_length;
    command->_offset = hitBox->_offset;
    command->_boxSize = hitBox->_boxSize;
    switch (hitBox->_kind / 10000) {
    case 0:
        if (hitBox->_kind < 1000) {
            command->_bulletMode = 0;
        } else {
            command->_bulletMode = 2;
        }
        break;
    case 6:
        command->_bulletMode = 1;
        break;
    case 7:
    case 8:
        command->_bulletMode = 2;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 9:
    default:
        command->_bulletMode = 0;
        break;
    }
    command->_kind = hitBox->_kind;
    _comList->append(command);
}

/* Appends a sound sub-command. */
void beModelCtrlSubCom::addSound(const char *sndName, float startFrame)
{
    igSmartPointer<beModelCtrlSCSound> command(beModelCtrlSCSound::_instantiateFromPool(userPool(this)));
    command->setSndName(sndName);
    command->_startFrame = startFrame;
    _comList->append(command);
}
}
}

#pragma pop
