#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/game/beAction2.h"
#include "dw4/game/beAction2FADESET.h"
#include "dw4/game/beAction2FLASHSET.h"
#include "dw4/game/beAction2Info.h"
#include "dw4/game/beAction2InfoRam.h"
#include "dw4/game/beAction2JOINTSET.h"
#include "dw4/game/beAction2MOTIONSET.h"
#include "dw4/game/beAction2WAITCHECK.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beSystem.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/datapump/igUtils.h"
#include "dw4/scenegraph/igCompressedAnimationSequenceQS.h"
#include "dw4/scenegraph/igEnbayaTransformSource.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igObject.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/game/beTime.h"
#include "dw4/scenegraph/igActor.h"
#include "dw4/scenegraph/igEnbayaAnimationSource.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/scenegraph/igTransformSource.h"
#include <string.h>

#include "dw4/maths/igVec4f.h"
extern "C" {
float g_randomWaitMinimum;
}

namespace Gap {
namespace Bec {

/* beAction2InfoWork::_waitSt0: what the action's components wait for. */
enum WaitFor { WAIT_NOTHING, WAIT_TIMER, WAIT_MOTION, WAIT_JOINT };

/* Four frames at 60 a second, in nanoseconds. */
#define FLASH_TIME 66666668

/* Called before the manager starts and before it drops its infos: nothing to do here. */
void beAction2::prepare()
{
}

igMetaObject *beAction2::getInfoMeta()
{
    return beAction2Info::getClassMeta();
}

/* An animation that is played once ends this much before its last key, in seconds: one key, at 30 a second. */
#define LAST_KEY_OFF (-1.0f / 30.0f)

/* Registers the ram as the receiver of ACTION messages and clears its running flag. */
void beAction2::onAddRam(beBaseInfoRam *ramArg) {
    beAction2InfoRam *ram = (beAction2InfoRam *)ramArg;
    _messenger->registerReceiverFromInfo(ram, "ACTION");
    ram->_isRun = 0;
    g_enbayaPlayOnceEndOffset = LAST_KEY_OFF;
}

/* When the FLASH timer runs out, takes the flash's override attributes back off the node. */
void beAction2::updateFlashSet(beAction2InfoRam *ram) {
    beAction2InfoWork *work = ram->_work;
    switch (work->_flashSt0) {
    case 0:
        break;
    case 1:
        if (ram->isTimerExpired("FLASH")) {
            igAttrList *list = ram->_node->_overrideAttrList;
            if (work->_blendStateAttr == 0) {
                list->removeByValue(work->_colorAttr, 0);
                work->_colorAttr = 0;
                list->removeByValue(work->_lightingStateAttr, 0);
                work->_lightingStateAttr = 0;
            }
            list->removeByValue(work->_textureStateAttr, 0);
            work->_textureStateAttr = 0;
            ram->removeTimer("FLASH");
            work->_flashSt0 = 0;
        }
    }
}

/* Puts colour, texture-state and lighting-state overrides on the node (creating the missing ones),
 * sets the colour's red and green to full with texturing and lighting off, and flashes for four
 * frames. */
bool beAction2::startFlashSet(beAction2InfoRam *ram, beAction2FLASHSET *component) {
    beAction2InfoWork *work = ram->_work.p;
    igAttrList *list = ram->_node->_overrideAttrList.p;
    if (work->_colorAttr == 0) {
        igSmartPointer<igColorAttr> created = igColorAttr::_instantiateRefFromPool(userPool(this));
        list->append(created);
        work->_colorAttr = created;
    }
    if (work->_textureStateAttr == 0) {
        igSmartPointer<igTextureStateAttr> created = igTextureStateAttr::_instantiateRefFromPool(userPool(this));
        list->append(created);
        work->_textureStateAttr = created;
    }
    if (work->_lightingStateAttr == 0) {
        igSmartPointer<igLightingStateAttr> created = igLightingStateAttr::_instantiateRefFromPool(userPool(this));
        list->append(created);
        work->_lightingStateAttr = created;
    }
    igVec4f color;
    color.unpackColor(IG_MATH_COLORSPACE_FORMAT_RGBA, work->_colorAttr->_colorPacked);
    color[1] = 1.0f;
    color[0] = 1.0f;
    work->_colorAttr->set(color);
    work->_textureStateAttr->setState(false);
    work->_lightingStateAttr->setState(false);
    work->_flashSt0 = 1;
    ram->startTimer("FLASH", FLASH_TIME);
    return true;
}

/* Looks whether what the last WAITCHECK waits for has come: the timer has run out, the motion has played to its end, or
 * the joint has reached its place. Then the action goes on with its next component. */
void beAction2::updateWaitCheck(beAction2InfoRam *ram) {
    unsigned long long duration;
    beAction2InfoWork *work;
    igAnimationState *state;
    igAnimationStateList *states;
    work = ram->_work.p;
    beAction2Info *info = (beAction2Info *)ram->_parentInfo;
    switch (work->_waitSt0) {
    case WAIT_TIMER:
        if (ram->isTimerExpired("WAIT")) {
            work->_waitSt0 = WAIT_NOTHING;
            startComponents(ram);
        }
        break;
    case WAIT_MOTION:
        /* two states are there while one motion blends into the next: that one has not ended yet */
        states = info->_animationDatabase->_combinerList->get(ram->_ramNo)->_animationStateList;
        if (states->getCount() == 1) {
            state = states->getArray()[0];
            igAnimation *animation = state->_animation;
            long long offset = state->_localTime - animation->_keyFrameTimeOffset;
            duration = animation->_duration;
            long long startTime = animation->_startTime;
            if (duration != 0) {
                /* the place within a repeating motion; the original works it out and does not use it */
                long long remainder;
                getCycleTime(offset - startTime, duration, &remainder);
                remainder += startTime;
            }
            state->updateLocalTime(ram->_node->localTime(_insight->_worldTime));
            if (duration <= state->_localTime) {
                work->_waitSt0 = WAIT_NOTHING;
                startComponents(ram);
            }
        }
        break;
    case WAIT_JOINT:
        if (work->_jointIsEnd) {
            work->_waitSt0 = WAIT_NOTHING;
            startComponents(ram);
        }
        break;
    }
}

/* Arms the wait the component's type names: Frame (a WAIT timer of the given frames), Motion, Joint,
 * or Random (a timer of a random length between the stored minimum and the given frames). A name with R whose
 * fourth letter is S only stores the minimum and lets the list go on. */
bool beAction2::startWaitCheck(beAction2InfoRam *ram, beAction2WAITCHECK *component) {
    beAction2InfoWork *work = ram->_work;
    float frames = component->_waitTime;
    switch (*component->getName()) {
    case 'R': {
        unsigned roll, range;
        if (component->getName()[3] == 'S') {
            g_randomWaitMinimum = frames;
            return true;
        }
        /* drawn in hundredths of a frame */
        range = (int)(100.0f * frames - 100.0f * g_randomWaitMinimum);
        roll = _system->_random->getNumber() % range;
        frames = g_randomWaitMinimum + (float)roll / 100.0f;
    }
    case 'F':
        ram->startTimer("WAIT", FramesToTime(frames));
        work->_waitSt0 = WAIT_TIMER;
        break;
    case 'M':
        work->_waitSt0 = WAIT_MOTION;
        break;
    case 'J':
        work->_waitSt0 = WAIT_JOINT;
        break;
    default:
        break;
    }
    return false;
}
}
}

/* The work record's fade limit, read as its class's const getter reads it. Converting work to a
 * pointer to const makes the limit an operand the compiler evaluates before the faded alpha, which
 * gives retail's register order for the comparison. */
static inline float fadeLimit(const beAction2InfoWork *work) { return work->_fadeLimitValue; }

namespace Gap {
namespace Bec {

/* Steps the fade by the frames the FADE timer advanced: state 1 fades in up to the limit, then
 * takes the override attributes off the node; state 2 fades out to zero. Both end in state 3. */
void beAction2::updateFadeSet(beAction2InfoRam *ram) {
    beAction2InfoWork *work = ram->_work;
    switch (work->_fadeSt0) {
    case 1: {
        float frames;
        igVec4f color;
        igAttrList *list;
        frames = ram->getTimerFrameDelta("FADE");
        if (frames != 0.0f) {
            color.unpackColor(IG_MATH_COLORSPACE_FORMAT_RGBA, work->_colorAttr->_colorPacked);
            color[3] = work->_fadeValue + frames * work->_fadeAddValue;
            work->_colorAttr->set(color);
            work->_fadeValue = color[3];
            if (color[3] >= fadeLimit(work)) {
                list = ram->_node->_overrideAttrList;
                if (work->_textureStateAttr == 0) {
                    list->removeByValue(work->_colorAttr, 0);
                    work->_colorAttr = 0;
                    list->removeByValue(work->_lightingStateAttr, 0);
                    work->_lightingStateAttr = 0;
                }
                list->removeByValue(work->_blendStateAttr, 0);
                work->_blendStateAttr = 0;
                ram->removeTimer("FADE");
                work->_fadeSt0 = 3;
            }
        }
        break;
    }
    case 2: {
        float frames;
        igVec4f color;
        float next;
        frames = ram->getTimerFrameDelta("FADE");
        if (frames != 0.0f) {
            color.unpackColor(IG_MATH_COLORSPACE_FORMAT_RGBA, work->_colorAttr->_colorPacked);
            next = work->_fadeValue - frames * work->_fadeAddValue;
            color[3] = next;
            if (next < 0.0f) color[3] = 0.0f;
            work->_colorAttr->set(color);
            work->_fadeValue = color[3];
            if (color[3] <= 0.0f) {
                ram->removeTimer("FADE");
                work->_fadeSt0 = 3;
            }
        }
        break;
    }
    }
}

/* A name starting with H hides the ram's child of the info's switch. Otherwise puts colour,
 * blend-state and lighting-state overrides on the node and starts a fade over the given frames:
 * In fades the alpha up from zero to the given value, anything else fades it down from it. */
bool beAction2::startFadeSet(beAction2InfoRam *ram, beAction2FADESET *component) {
    beAction2InfoWork *work = ram->_work.p;
    igAttrList *list = ram->_node->_overrideAttrList;
    if (*component->getName() == 'H') {
        beAction2Info *info = (beAction2Info *)ram->_parentInfo;
        igBitMask *mask = info->_switch->_childMask;
        mask->clearBit(ram->_ramNo);
    } else {
        if (work->_colorAttr == 0) {
            igSmartPointer<igColorAttr> created = igColorAttr::_instantiateRefFromPool(userPool(this));
            list->append(created);
            work->_colorAttr = created;
        }
        if (work->_blendStateAttr == 0) {
            igSmartPointer<igBlendStateAttr> created = igBlendStateAttr::_instantiateRefFromPool(userPool(this));
            list->append(created);
            work->_blendStateAttr = created;
        }
        if (work->_lightingStateAttr == 0) {
            igSmartPointer<igLightingStateAttr> created = igLightingStateAttr::_instantiateRefFromPool(userPool(this));
            list->append(created);
            work->_lightingStateAttr = created;
        }
        if (*component->getName() == 'I') {
            igVec4f color;
            color.unpackColor(IG_MATH_COLORSPACE_FORMAT_RGBA, work->_colorAttr->_colorPacked);
            color[3] = 0.0f;
            work->_colorAttr->set(color);
            work->_blendStateAttr->setState(true);
            work->_lightingStateAttr->setState(false);
            work->_fadeValue = 0.0f;
            work->_fadeLimitValue = component->_fadeValue;
            work->_fadeAddValue = component->_fadeValue / component->_fadeTime;
            work->_fadeSt0 = 1;
        } else {
            igVec4f color;
            color.unpackColor(IG_MATH_COLORSPACE_FORMAT_RGBA, work->_colorAttr->_colorPacked);
            color[3] = component->_fadeValue;
            work->_colorAttr->set(color);
            work->_blendStateAttr->setState(true);
            work->_lightingStateAttr->setState(false);
            work->_fadeValue = component->_fadeValue;
            work->_fadeLimitValue = component->_fadeValue;
            work->_fadeAddValue = component->_fadeValue / component->_fadeTime;
            work->_fadeSt0 = 2;
        }
        ram->startTimer("FADE", 0);
    }
    return true;
}

/* Past the end of the joint range, loops back by the range (state 1) or holds at its end (state 2),
 * rebasing the node clock to the new time and flagging the end. */
void beAction2::updateJointSet(beAction2InfoRam *ram) {
    beAction2InfoWork *work = ram->_work;
    switch (work->_jointSt0) {
    case 0:
        break;
    case 1:
    case 2: {
        long long now = ram->_node->localTime(_insight->_worldTime);
        long long end = work->_jointEndTimeL;
        bool changed = false;
        while (now > end) {
            switch (work->_jointSt0) {
            case 1:
                changed = true;
                now += work->_jointStartTimeL - end;
                break;
            case 2:
                now = end;
                changed = true;
                break;
            }
        }
        if (changed) {
            ram->_node->setAnimationTime(now, _insight->_worldTime);
            work->_jointIsEnd = true;
        }
        break;
    }
    }
}

/* Converts the component's frame range to nanoseconds, picks loop (L) or one-shot, and rebases the
 * node clock so it reads the start of the range now. */
bool beAction2::startJointSet(beAction2InfoRam *ram, beAction2JOINTSET *component) {
    beAction2InfoWork *work = ram->_work;
    if (*component->_loopMode == 'L') {
        work->_jointSt0 = 1;
    } else {
        work->_jointSt0 = 2;
    }
    work->_jointStartTimeL = FramesToTime(component->_startTime);
    work->_jointEndTimeL = FramesToTime(component->_endTime);
    ram->_node->setAnimationTime(work->_jointStartTimeL, _insight->_worldTime);
    work->_jointIsEnd = false;
    return true;
}

/* State 1 waits one frame. State 2 brings the combiner up to the node's time while the transition
 * has more than one state, then, with one state left, moves that state onto the node's time scale
 * without a jump and ends. */
void beAction2::updateMotionSet(beAction2InfoRam *ram) {
    beAction2InfoWork *work = ram->_work;
    switch (work->_motionSt0) {
    case 1:
        work->_motionSt0 = 2;
        return;
    case 2: {
        igAnimationCombiner *combiner = ((beAction2Info *)ram->_parentInfo)->_animationDatabase->_combinerList->get(ram->_ramNo);
        igAnimationStateList *states = combiner->_animationStateList;
        if (states->getCount() != 1) {
            combiner->updateAnimStates(ram->_node->localTime(_insight->_worldTime));
            int count = combiner->_animationStateList->getCount();
            for (int i = 0; i < count; i++) {
                combiner->_animationStateList->get(i)->_new = false;
            }
        }
        if (states->getCount() == 1) {
            if (states->get(0)->_timeScale != ram->_node->_timeScale) {
                states->get(0)->setPlaySpeed(ram->_node->getPlaySpeed(), ram->_node->localTime(_insight->_worldTime));
            }
            work->_motionSt0 = 0;
        }
        break;
    }
    }
}

/* Plays the named animation on the ram's combiner, blending in over the hokan (transition) frames
 * unless the ram asked for no transition. Hokan mode S at [0]/[1] freezes the outgoing/incoming
 * state; loop mode L loops the animation's sources, anything else plays them once. */
bool beAction2::startMotionSet(beAction2InfoRam *ram, beAction2MOTIONSET *component) {
    beAction2Info *info = (beAction2Info *)ram->_parentInfo;
    beAction2InfoWork *work = ram->_work.p;
    igAnimationList *animations = info->_animationDatabase->_animationList;
    igAnimation *animation = animations->search((igStringMetaField *)igNamedObject::k_name, component->getName());
    igAnimationCombiner *combiner = info->_animationDatabase->_combinerList->get(ram->_ramNo);
    float blend;
    long long transitionTime;
    if (work->_isNoHokan || component->_hokanTime == 0.0f) {
        blend = 1.0f;
        work->_isNoHokan = false;
        transitionTime = 1;
    } else {
        transitionTime = FramesToTime(component->_hokanTime);
        blend = 0.0f;
    }
    if (combiner->_animationStateList->getCount() >= 2) combiner->addPausedFromCacheMatrix(0);
    int priority = animation->_priority;
    combiner->add(animation, igAnimationState::kBlend, igAnimationState::kEaseInReplace, igAnimationState::kPaused, &priority, 0, transitionTime, blend, 1.0f, 0);
    long long now = ram->_node->localTime(_insight->_worldTime);
    combiner->updateAnimStates(now);
    if (component->_hokanMode[0] == 'S') {
        combiner->_animationStateList->get(0)->setPlaySpeed(0.0f, _insight->_worldTime);
    }
    if (component->_hokanMode[1] == 'S') {
        igAnimationStateList *states = combiner->_animationStateList;
        states->get(states->getCount() - 1)->setPlaySpeed(0.0f, _insight->_worldTime);
    }
    igAnimationTrackList *tracks = animation->_trackList;
    int isLoop = component->_loopMode[0] == 'L';
    for (int j = 0; j < tracks->getCount(); j++) {
        igTransformSource *source = tracks->get(j)->_source;
        if (source != 0) {
            if (source->isOfType(igEnbayaTransformSource::getClassMeta())) {
                igEnbayaAnimationSource *enbaya = ((igEnbayaTransformSource *)source)->_enbayaAnimationSource;
                if (isLoop) enbaya->_playMode = igEnbayaAnimationSource::REPEAT; else enbaya->_playMode = igEnbayaAnimationSource::OFFSET_CLAMP;
                break;
            } else if (isLoop) {
                igCompressedAnimationSequenceQS *sequence = (igCompressedAnimationSequenceQS *)source;
                if (sequence->_playMode == IG_UTILS_PLAY_MODE_LOOP) break;
                sequence->_playMode = IG_UTILS_PLAY_MODE_LOOP;
            } else {
                igCompressedAnimationSequenceQS *sequence = (igCompressedAnimationSequenceQS *)source;
                if (sequence->_playMode == IG_UTILS_PLAY_MODE_CLAMP) break;
                sequence->_playMode = IG_UTILS_PLAY_MODE_CLAMP;
            }
        }
    }
    work->_motionSt0 = 1;
    work->_isMotion = true;
    return true;
}

/* Resumes at work._comIndex and starts components until one handler returns false or the list is
 * exhausted, then saves the position back into work._comIndex. The component kind is identified by
 * comparing its class with the one each start function takes. */
void beAction2::startComponents(beAction2InfoRam *ram)
{
    beAction2InfoWork *work = ram->_work;
    beAction2Data *data = work->_comData;
    int index = work->_comIndex;
    bool keepGoing;
    if (index != data->_comList->getCount()) {
        do {
            keepGoing = true;
            igNamedObject *component = data->_comList->get(index);
            if (beAction2MOTIONSET::getClassMeta() == component->getMeta()) {
                keepGoing = startMotionSet(ram, (beAction2MOTIONSET *)component);
                index++;
            } else if (beAction2JOINTSET::getClassMeta() == component->getMeta()) {
                keepGoing = startJointSet(ram, (beAction2JOINTSET *)component);
                index++;
            } else if (beAction2FADESET::getClassMeta() == component->getMeta()) {
                keepGoing = startFadeSet(ram, (beAction2FADESET *)component);
                index++;
            } else if (beAction2WAITCHECK::getClassMeta() == component->getMeta()) {
                keepGoing = startWaitCheck(ram, (beAction2WAITCHECK *)component);
                index++;
            } else if (beAction2FLASHSET::getClassMeta() == component->getMeta()) {
                keepGoing = startFlashSet(ram, (beAction2FLASHSET *)component);
                index++;
            }
        } while (keepGoing != false && index != data->_comList->getCount());
    }
    work->_comIndex = index;
}

/* Updates each active kind of component of a running ram that is not frozen. */
void beAction2::updateRam(beBaseInfoRam *ramArg) {
    beAction2InfoRam *ram = (beAction2InfoRam *)ramArg;

    if (!ram->_isRun) {
        return;
    }
    beAction2InfoWork *work = ram->_work;
    if (work->_isFreeze) {
        return;
    }
    if (work->_motionSt0 != 0) {
        updateMotionSet(ram);
    }
    if (work->_jointSt0 != 0) {
        updateJointSet(ram);
    }
    if (work->_fadeSt0 != 0) {
        updateFadeSet(ram);
    }
    if (work->_waitSt0 != WAIT_NOTHING) {
        updateWaitCheck(ram);
    }
    if (work->_flashSt0 != 0) {
        updateFlashSet(ram);
    }
}

/* The time, in nanoseconds, at which every motion of the player counts as asked for, instead of the system's timer. */
#define FIXED_STATE_TIME 100000000

/* The messages of a model's action player; -> is what the message answers.
 *   ISRUN                       -> whether the model is shown
 *   ISCOMEND                    -> whether the action has come to its end and waits for nothing
 *   GETAPPEARANCELIST           -> the model's appearances and its skeleton
 *   GETBONEMATRIX bone          -> where the bone is
 *   GETNAMELIST                 -> the names of all actions it has
 *   ONFREEZE, OFFREEZE          stops the motion and the timers, and lets them go on
 *   NDSP                        hides the model and gives back the memory of its bone matrices
 * Any other text is an action to play: it shows the model if need be and tells the group ACTION_BROADCAST, unless that
 * action is on already. */
bool beAction2::onMessageText(beBaseInfoRam *ramArg, const char *message)
{
    beAction2InfoRam *ram = (beAction2InfoRam *)ramArg;
    igSmartPointer<beAction2InfoWork> work(ram->_work);
    beAction2Info *info = (beAction2Info *)ram->_parentInfo;
    unsigned int ramNo = ram->_ramNo;
    switch (_messenger->resolveEnumValue(getMsgActionMetaEnum(), message)) {
    case ISRUN:
        _messenger->appendBool(ram->_isRun);
        break;
    case ISCOMEND: {
        beAction2Data *data = work->_comData.p;
        int index = work->_comIndex;
        if (work->_waitSt0 == WAIT_NOTHING && index == data->_comList->getCount()) {
            _messenger->appendBool(true);
        } else {
            _messenger->appendBool(false);
        }
        break;
    }
    case GETAPPEARANCELIST:
        if (ram->_isRun) {
            _messenger->appendObject(ram->_appearanceList);
            _messenger->appendObject(info->_animationDatabase->_skeletonList->get(0));
        }
        break;
    case GETBONEMATRIX:
        if (ram->_isRun) {
            const char *boneName = _messenger->getString(0);
            igActor *actor = ram->_actorList->get(0);
            int bone = actor->_animationSystem.p->_animHierarchy->findBoneIndex(boneName);
            igMatrix44f *matrix;
            if (actor->_actorCacheUsed) {
                matrix = &actor->_boneMatrixCacheArray[bone];
            } else {
                matrix = actor->_animationSystem->getBoneMatrix(bone);
            }
            _messenger->appendMatrix(*matrix);
        }
        break;
    case GETNAMELIST: {
        beAction2DataList *list = info->_dataList_;
        int count = list->getCount();
        for (int i = 0; i < count; i++) {
            _messenger->appendString(list->get(i)->getName());
        }
        break;
    }
    case ONFREEZE:
        if (work != 0) {
            ram->setAllTimerScales(0.0f);
            ram->_node->setPlaySpeed(0.0f, _insight->_worldTime);
            work->_isFreeze = true;
        }
        break;
    case OFFREEZE:
        if (work != 0) {
            ram->setAllTimerScales(1.0f);
            ram->_node->setPlaySpeed(1.0f, _insight->_worldTime);
            work->_isFreeze = false;
        }
        break;
    default: {
        igBitMask *mask = info->_switch->_childMask;
        /* each of the models that share the info is one child of its switch */
        if (strcmp(message, "NDSP") == 0) {
            ram->_node->_overrideAttrList->removeAll();
            ram->_node->_overrideAttrList->setCapacity(0);
            mask->clearBit(ramNo);
            ram->_work = 0;
            ram->removeAllTimers();
            ram->_isRun = false;
            if (info->_animationDatabase != 0) {
                igAnimationCombinerList *combiners = info->_animationDatabase->_combinerList;
                if (combiners != 0) {
                    combiners->get(ram->_ramNo)->removeAll();
                }
                int actorCount = ram->_actorList->getCount();
                for (int k = 0; k < actorCount; k++) {
                    igActor *actor = ram->_actorList->get(k);
                    {
                        igMemoryRefMetaField *field =
                            (igMemoryRefMetaField *)actor->getMeta()->getMetaField("_boneMatrixCacheArray");
                        void *buffer = field->get(actor);
                        if (buffer != 0) {
                            Gap::Core::igMemory::igFree((Gap::igMemoryRef)buffer);
                            field->set(actor, 0);
                        }
                    }
                    {
                        igMemoryRefMetaField *field =
                            (igMemoryRefMetaField *)actor->getMeta()->getMetaField("_blendMatrixCacheArray");
                        void *buffer = field->get(actor);
                        if (buffer != 0) {
                            Gap::Core::igMemory::igFree((Gap::igMemoryRef)buffer);
                            field->set(actor, 0);
                        }
                    }
                }
            }
            return true;
        }
        if (work == 0) {
            work = beAction2InfoWork::_instantiateRefFromPool(userPool(this));
            ram->_work = work;
        }
        if (!ram->_isRun) {
            ram->_isRun = true;
            work->_motionSt0 = 0;
            work->_fadeSt0 = 0;
            work->_waitSt0 = WAIT_NOTHING;
            mask->setBit(ramNo);
            work->_isNoHokan = true; /* nothing to blend from: the model was not shown */
            if (info->_animationDatabase != 0) {
                igAnimationCombinerList *combiners = info->_animationDatabase->_combinerList;
                if (combiners != 0) {
                    igAnimationCombiner *combiner = combiners->get(ram->_ramNo);
                    combiner->_animationStateTime = FIXED_STATE_TIME;
                    int actorCount = ram->_actorList->getCount();
                    for (int k = 0; k < actorCount; k++) {
                        igActor *actor = ram->_actorList->get(k);
                        int hasCache = actor->_boneMatrixCacheArray != 0; /* matching construct: tested in place, 9 words differ */
                        if (hasCache) break;
                        Gap::setAnimationSystem(actor, combiner);
                    }
                    combiner->add(info->_animationDatabase->_animationList->get(0), igAnimationState::kOverride, igAnimationState::kNone, igAnimationState::kPlaying);
                }
            }
        } else {
            mask->setBit(ramNo);
            work->_isNoHokan = false;
        }
        beAction2Data *data = info->_dataList_->search((igStringMetaField *)igNamedObject::k_name, message);
        beAction2InfoWork *current = work; /* matching construct: through `work` itself, 13 words differ */
        if (current->_comData != data) {
            current->_comData = data;
            work->_comIndex = 0;
            startComponents(ram);
            int ramNumber = ram->_ramNo; /* matching construct: passed in place, 8 bytes longer */
            _messenger->sendNamed("ACTION_BROADCAST", info->getName(), ramNumber, message);
        }
        break;
    }
    }
    return true;
}
}
}

namespace Gap {
namespace Bec {

/* The defaults of a manager: it takes no notice of a new info and answers no message. */
void beBaseInfoManager::onAddInfo(beBaseInfo *info)
{
}

bool beBaseInfoManager::onMessage(beBaseInfoRam *ram, beMessengerWork *work) {
    return false;
}
}
}
