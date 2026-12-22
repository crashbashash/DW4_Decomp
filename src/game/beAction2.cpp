#include "dw4/support/reflected.h"
#include "dw4/core/igobject_release.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igObject.h"
#include "dw4/game/beAction2.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/scenegraph/igActor.h"
#include "dw4/core/igDataLists.h"
#include "dw4/scenegraph/igEnbayaAnimationSource.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include "dw4/scenegraph/igTransformSource.h"
#include "dw4/support/softfloat.h"
#include <string.h>

/* Clears or sets bit n of a bit mask, ignoring a word outside the mask. */
static inline void ClearMaskBit(igBitMask *mask, unsigned int n) {
    unsigned int word = n >> 5;
    int bit = 1 << (n & 0x1F);
    int *pw = (int *)mask->_data + word;
    int count = mask->_count;
    int next = ~bit & *pw;
    if (count != 0 && (int)word >= 0 && (int)word < count) {
        *pw = next;
    }
}

static inline void SetMaskBit(igBitMask *mask, unsigned int n) {
    unsigned int word = n >> 5;
    int bit = 1 << (n & 0x1F);
    int *pw = (int *)mask->_data + word;
    int count = mask->_count;
    int next = bit | *pw;
    if (count != 0 && (int)word >= 0 && (int)word < count) {
        *pw = next;
    }
}

#include "dw4/support/emptyString.h"
#include "dw4/maths/igVec4f.h"
extern "C" {
float g_randomWaitMinimum;
}

namespace Gap {
namespace Bec {

/* Called before the manager starts and before it drops its infos: nothing to do here. */
void beAction2::prepare()
{
}

igMetaObject *beAction2::getInfoMeta()
{
    return beAction2Info::getClassMeta();
}

/* Registers the ram as the receiver of ACTION messages and clears its running flag. */
void beAction2::onAddRam(beBaseInfoRam *ramArg) {
    beAction2InfoRam *ram = (beAction2InfoRam *)ramArg;
    _messenger->registerReceiverFromInfo(ram, "ACTION");
    ram->_isRun = 0;
    g_enbayaPlayOnceEndOffset = -1.0f / 30.0f;
}

/* When the FLASH timer runs out, takes the flash's override attributes back off the node. */
void beAction2::updateFlashSet(beAction2InfoRam *ram) {
    beAction2InfoWork *work;
    igAttrList *list;
    igObject *attr;
    work = ram->_work;
    switch (work->_flashSt0) {
    case 0:
        break;
    case 1:
        if (ram->isTimerExpired("FLASH")) {
            list = ram->_node->_overrideAttrList;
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
    ram->startTimer("FLASH", 66666668);
    return 1;
}

/* Waits for the pending WAITCHECK condition (1 the WAIT timer, 2 the motion's end, 3 the JOINTSET
 * end), then clears it and resumes the component list. */
void beAction2::updateWaitCheck(beAction2InfoRam *ram) {
    unsigned long long duration;
    beAction2InfoWork *work;
    igAnimationState *state;
    long long startTime;
    long long offset;
    igAnimation *animation;
    beAction2Info *info;
    igAnimationStateList *states;
    work = ram->_work.p;
    info = (beAction2Info *)ram->_parentInfo;
    switch (work->_waitSt0) {
    case 1:
        if (ram->isTimerExpired("WAIT")) {
            work->_waitSt0 = 0;
            startComponents(ram);
        }
        break;
    case 2:
        states = info->_animationDatabase->_combinerList->get(ram->_ramNo)->_animationStateList;
        if (states->_count == 1) {
            state = states->getArray()[0];
            animation = state->_animation;
            offset = state->_localTime - animation->_keyFrameTimeOffset;
            duration = animation->_duration;
            startTime = animation->_startTime;
            if (duration != 0) {
                long long remainder;
                getCycleTime(offset - startTime, duration, &remainder);
                remainder += startTime;
            }
            state->updateLocalTime(ram->_node->localTime(_insight->_worldTime));
            if (duration <= state->_localTime) {
                work->_waitSt0 = 0;
                startComponents(ram);
            }
        }
        break;
    case 3:
        if (work->_jointIsEnd != 0) {
            work->_waitSt0 = 0;
            startComponents(ram);
        }
        break;
    }
}

/* Arms the wait the component's type names: Frame (a WAIT timer of the given frames), Motion, Joint,
 * or Random (a timer of a random length between the stored minimum and the given frames; RandomSet
 * stores the minimum and lets the list continue). */
bool beAction2::startWaitCheck(beAction2InfoRam *ram, beAction2WAITCHECK *component) {
    beAction2InfoWork *work = ram->_work;
    float frames = component->_waitTime;
    switch (*component->getName()) {
    case 'R': {
        unsigned r, range;
        if (component->getName()[3] == 'S') {
            g_randomWaitMinimum = frames;
            return 1;
        }
        range = (int)(100.0f * frames - 100.0f * g_randomWaitMinimum);
        r = _system->_random->getNumber() % range;
        frames = g_randomWaitMinimum + (float)r / 100.0f;
    }
    case 'F':
        ram->startTimer("WAIT", __fixsfdi(1e9f * frames / 60.0f));
        work->_waitSt0 = 1;
        break;
    case 'M':
        work->_waitSt0 = 2;
        break;
    case 'J':
        work->_waitSt0 = 3;
        break;
    default:
        break;
    }
    return 0;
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
        ClearMaskBit(mask, ram->_ramNo);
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
    return 1;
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
            beModelCtrlNode2 *node = ram->_node;
            float ticks = (float)(unsigned int)(int)(_insight->_worldTime >> 18);
            ticks = ticks * node->_timeScale;
            node->_timeBias = now - (__fixsfdi(ticks) << 18);
            work->_jointIsEnd = 1;
        }
        break;
    }
    }
}

/* Converts the component's frame range to nanoseconds, picks loop (L) or one-shot, and rebases the
 * node clock so it reads the start of the range now. */
bool beAction2::startJointSet(beAction2InfoRam *ram, beAction2JOINTSET *component) {
    long long start;
    beAction2InfoWork *work;
    beModelCtrlNode2 *node;
    long long clockTicks;
    float ticks;

    work = ram->_work;
    if (*component->_loopMode == 'L') {
        work->_jointSt0 = 1;
    } else {
        work->_jointSt0 = 2;
    }
    float seconds = component->_startTime;
    float scaled = 1e9f * seconds;
    work->_jointStartTimeL = __fixsfdi(scaled / 60.0f);
    seconds = component->_endTime;
    scaled = 1e9f * seconds;
    seconds = scaled / 60.0f;
    work->_jointEndTimeL = __fixsfdi(seconds);
    clockTicks = (int)(_insight->_worldTime >> 18);
    node = ram->_node;
    ticks = (float)(unsigned int)(int)clockTicks;
    ticks = ticks * node->_timeScale;
    start = work->_jointStartTimeL;
    node->_timeBias = start - (__fixsfdi(ticks) << 18);
    work->_jointIsEnd = 0;
    return 1;
}

/* State 1 waits one frame. State 2 brings the combiner up to the node's time while the transition
 * has more than one state, then, with one state left, moves that state onto the node's time scale
 * without a jump and ends. */
void beAction2::updateMotionSet(beAction2InfoRam *ram) {
    igAnimationCombiner *combiner;
    int count;
    int i;
    beAction2InfoWork *work;
    igAnimationStateList *states;
    igAnimationState *first;
    float ticks;
    float scale;
    beModelCtrlNode2 *node;
    long long now;
    long long scaled;
    long bias;

    work = ram->_work.p;
    switch (work->_motionSt0) {
    case 1:
        work->_motionSt0 = 2;
        return;
    case 2:
        combiner = ((beAction2Info *)ram->_parentInfo)->_animationDatabase->_combinerList->get(ram->_ramNo);
        states = combiner->_animationStateList;
        if (states->_count != 1) {
            now = ram->_node->localTime(_insight->_worldTime);
            combiner->updateAnimStates(now);
            count = combiner->_animationStateList->_count;
            i = 0;
            while (i < count) {
                combiner->_animationStateList->get(i)->_new = 0;
                i++;
            }
        }
        if (states->_count == 1) {
            if (states->get(0)->_timeScale != ram->_node->_timeScale) {
                now = ram->_node->localTime(_insight->_worldTime);
                node = ram->_node;
                scale = node->_timeScale;
                first = states->get(0);
                ticks = (float)(unsigned int)(int)(now >> 18);
                scaled = __fixsfdi(ticks * first->_timeScale);
                bias = first->_timeBias;
                first->_timeBias = (scaled << 18) + bias;
                first->_timeBias = first->_timeBias - (__fixsfdi(ticks * scale) << 18);
                first->_timeScale = scale;
            }
            work->_motionSt0 = 0;
        }
        break;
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
    long biasOld; /* matching construct: decomp-permuter (found on beAction2MOTIONSET_Update) — the saved time bias is a `long` (igLong, 64-bit under mwccps2), not `long long` */
    float zero = 0.0f;
    float blend;
    long long transitionTime;
    if (work->_isNoHokan != 0 || component->_hokanTime == 0.0f) {
        blend = 1.0f;
        work->_isNoHokan = 0;
        transitionTime = 1;
    } else {
        transitionTime = __fixsfdi(1e9f * component->_hokanTime / 60.0f);
        blend = 0.0f;
    }
    if (combiner->_animationStateList->_count >= 2) combiner->addPausedFromCacheMatrix(0);
    int priority = animation->_priority;
    combiner->add(animation, 1, 1, 1, &priority, 0, transitionTime, blend, 1.0f, 0);
    long long now = ram->_node->localTime(_insight->_worldTime);
    combiner->updateAnimStates(now);
    if (component->_hokanMode[0] == 'S') {
        igAnimationState *state = combiner->_animationStateList->get(0);
        float ticks = (float)(unsigned int)(int)(_insight->_worldTime >> 18);
        long long scaled = __fixsfdi(ticks * state->_timeScale);
        biasOld = state->_timeBias;
        state->_timeBias = (scaled << 18) + biasOld;
        state->_timeBias -= __fixsfdi(ticks * zero) << 18;
        state->_timeScale = zero;
    }
    if (component->_hokanMode[1] == 'S') {
        igAnimationStateList *states = combiner->_animationStateList;
        int last = states->_count - 1;
        igAnimationState *state = states->get(last);
        float ticks = (float)(unsigned int)(int)(_insight->_worldTime >> 18);
        long long scaled = __fixsfdi(ticks * state->_timeScale);
        biasOld = state->_timeBias;
        state->_timeBias = (scaled << 18) + biasOld;
        state->_timeBias -= __fixsfdi(ticks * zero) << 18;
        state->_timeScale = zero;
    }
    igAnimationTrackList *tracks = animation->_trackList;
    int isLoop = component->_loopMode[0] == 'L';
    int j;
    for (j = 0; j < tracks->_count; j++) {
        igTransformSource *source = tracks->get(j)->_source;
        if (source != 0) {
            if (source->isOfType(igEnbayaTransformSource::getClassMeta())) {
                igEnbayaAnimationSource *enbaya = ((igEnbayaTransformSource *)source)->_enbayaAnimationSource;
                if (isLoop) enbaya->_playMode = 0; else enbaya->_playMode = 4;
                break;
            } else if (isLoop) {
                igCompressedAnimationSequenceQS *sequence = (igCompressedAnimationSequenceQS *)source;
                if (sequence->_playMode == 3) break;
                sequence->_playMode = 3;
            } else {
                igCompressedAnimationSequenceQS *sequence = (igCompressedAnimationSequenceQS *)source;
                if (sequence->_playMode == 1) break;
                sequence->_playMode = 1;
            }
        }
    }
    work->_motionSt0 = 1;
    work->_isMotion = 1;
    return 1;
}

/* Resumes at work._comIndex and starts components until one handler returns false or the list is
 * exhausted, then saves the position back into work._comIndex. The component kind is identified by
 * comparing its class with the one each start function takes. */
void beAction2::startComponents(beAction2InfoRam *ram)
{
    beAction2Data *data;
    beAction2InfoWork *work;
    int index;
    bool keepGoing;
    igNamedObject *component;

    work = ram->_work;
    data = work->_comData;
    index = work->_comIndex;
    if (index != data->_comList->_count) {
        do {
            keepGoing = true;
            component = data->_comList->get(index);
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
            /* matching construct: masked to its byte, as retail tests it */
        } while ((keepGoing & 0xFF) && index != data->_comList->_count);
    }
    work->_comIndex = index;
}

/* Slot 31, per frame for each running, unfrozen ram: updates each active component kind. */
void beAction2::updateRam(beBaseInfoRam *ramArg) {
    beAction2InfoRam *ram = (beAction2InfoRam *)ramArg;
    beAction2InfoWork *work;

    if (ram->_isRun == 0) {
        return;
    }
    work = ram->_work;
    if (work->_isFreeze != 0) {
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
    if (work->_waitSt0 != 0) {
        updateWaitCheck(ram);
    }
    if (work->_flashSt0 != 0) {
        updateFlashSet(ram);
    }
}

/* Slot 33: answers ISCOMEND, ISRUN, GETNAMELIST, GETAPPEARANCELIST and GETBONEMATRIX, freezes and
 * unfreezes the action on ONFREEZE and OFFREEZE, stops it on NDSP and starts any other name as the
 * action's data. */
bool beAction2::onMessageText(beBaseInfoRam *ramArg, const char *messageArg)
{
    beAction2InfoRam *ram = (beAction2InfoRam *)ramArg;
    void *name = (void *)messageArg;
    beAction2Info *info;
    unsigned int ramNo;
    igBitMask *mask;

    igSmartPointer<beAction2InfoWork> workRef(ram->_work);
    info = (beAction2Info *)ram->_parentInfo;
    ramNo = ram->_ramNo;
    switch (_messenger->resolveEnumValue(getMsgActionMetaEnum(), (const char *)name)) {
    case ISRUN:
        _messenger->appendBool(ram->_isRun);
        break;
    case ISCOMEND: {
        beAction2InfoWork *work = workRef.p;
        beAction2Data *data = work->_comData.p;
        int index = work->_comIndex;
        if (work->_waitSt0 == 0 && index == ((igObjectList *)data->_comList.p)->_count) {
            _messenger->appendBool(1);
        } else {
            _messenger->appendBool(0);
        }
        break;
    }
    case GETAPPEARANCELIST:
        if (ram->_isRun != 0) {
            _messenger->appendObject((igObject *)ram->_appearanceList.p);
            _messenger->appendObject((igObject *)(((int *)((igObjectList *)info->_animationDatabase.p->_skeletonList.p)->_data)[0]));
        }
        break;
    case GETBONEMATRIX:
        if (ram->_isRun != 0) {
            int boneName = (int)(_messenger->getString(0));
            igActor *actor = (igActor *)((int *)((igObjectList *)ram->_actorList.p)->_data)[0];
            int bone = ((igSkeleton *)((igAnimationCombiner *)actor->_animationSystem.p)->_animHierarchy.p)->findBoneIndex((const char *)boneName);
            int matrix;
            if (actor->_actorCacheUsed != 0) {
                matrix = (int)actor->_boneMatrixCacheArray + (bone << 6);
            } else {
                matrix = (int)actor->_animationSystem->getBoneMatrix(bone);
            }
            _messenger->appendMatrix(*(igMatrix44f *)matrix);
        }
        break;
    case GETNAMELIST: {
        igObjectList *list = (igObjectList *)info->_dataList_.p;
        int count = list->_count;
        int i;
        for (i = 0; i < count; i++) {
            void *dataName = (void *)((beAction2Data *)((int *)list->_data)[i])->_name.p;
            void *text;
            if (dataName != 0) text = dataName; else text = &emptyString[0];
            _messenger->appendString((const char *)text);
        }
        break;
    }
    case ONFREEZE:
        if (workRef.p != 0) {
            beModelCtrlNode2 *node;
            float ticks;
            int clockTicks;
            float scale = 0.0f;
            ram->setAllTimerScales(scale);
            clockTicks = (int)(_insight->_worldTime >> 0x12);
            node = ram->_node;
            ticks = (float)(unsigned int)clockTicks;
            {
                long long bias = __fixsfdi(ticks * node->_timeScale);
                bias <<= 18;
                bias += node->_timeBias;
                node->_timeBias = bias;
            }
            node->_timeBias -= __fixsfdi(ticks * scale) << 18;
            node->_timeScale = scale;
            workRef.p->_isFreeze = 1;
        }
        break;
    case OFFREEZE:
        if (workRef.p != 0) {
            beModelCtrlNode2 *node;
            float ticks;
            int clockTicks;
            float scale = 1.0f;
            ram->setAllTimerScales(scale);
            clockTicks = (int)(_insight->_worldTime >> 0x12);
            node = ram->_node;
            ticks = (float)(unsigned int)clockTicks;
            {
                long long bias = __fixsfdi(ticks * node->_timeScale);
                bias <<= 18;
                bias += node->_timeBias;
                node->_timeBias = bias;
            }
            node->_timeBias -= __fixsfdi(ticks * scale) << 18;
            node->_timeScale = scale;
            workRef.p->_isFreeze = 0;
        }
        break;
    default:
        mask = info->_switch.p->_childMask.p;
        if (strcmp((const char *)name, "NDSP") == 0) {
            igObjectList *list = (igObjectList *)ram->_node->_overrideAttrList.p;
            int count = list->_count;
            int i;
            int count2;
            int j;
            for (i = 0; i < count; i++) {
                { igObject *held = (igObject *)((int *)list->_data)[i]; IG_OBJECT_RELEASE(held); }
            }
            j = 0;
            count2 = list->_count;
            for (; j < count2; j++) {
                ((int *)list->_data)[j] = 0;
            }
            list->_count = 0;
            int nonEmpty = ((igObjectList *)ram->_node->_overrideAttrList.p)->_count > 0;
            if (!nonEmpty) {
                ((igDataList *)((void *)ram->_node->_overrideAttrList.p))->setCapacity(0, 4);
            }
            ClearMaskBit(mask, ramNo);
            ram->_work = 0;
            ram->removeAllTimers();
            ram->_isRun = 0;
            if (info->_animationDatabase.p != 0) {
                igObjectList *combiners = (igObjectList *)info->_animationDatabase.p->_combinerList.p;
                int actorCount;
                int k;
                igMetaField *field;
                igMetaField *field2;
                igObject *actor;
                int buffer;
                int buffer2;
                if (combiners != 0) {
                    ((igAnimationCombiner *)((int *)combiners->_data)[ram->_ramNo])->removeAll();
                }
                actorCount = ((igObjectList *)ram->_actorList.p)->_count;
                for (k = 0; k < actorCount; k++) {
                    actor = (igObject *)((int *)((igObjectList *)ram->_actorList.p)->_data)[k];
                    field = actor->getMeta()->getMetaField("_boneMatrixCacheArray");
                    buffer = *(int *)((char *)actor + field->_offset);
                    if (buffer != 0) {
                        Gap::Core::igMemory::igFree((Gap::igMemoryRef)buffer);
                        *(int *)((char *)actor + field->_offset) = 0;
                    }
                    field2 = actor->getMeta()->getMetaField("_blendMatrixCacheArray");
                    buffer2 = *(int *)((char *)actor + field2->_offset);
                    if (buffer2 != 0) {
                        Gap::Core::igMemory::igFree((Gap::igMemoryRef)buffer2);
                        *(int *)((char *)actor + field2->_offset) = 0;
                    }
                }
            }
            return 1;
        }
        if (workRef.p == 0) {
            void *allocator = ((void *)getMemoryPool());
            allocator = g_useOwnerAllocator ? allocator : ((void *)igGetMemoryPool(kIGMemoryPoolHandleUser1));
            workRef = beAction2InfoWork::_instantiateRefFromPool((igMemoryPool *)allocator);
            ram->_work = workRef;
        }
        if (ram->_isRun == 0) {
            ram->_isRun = 1;
            workRef.p->_motionSt0 = 0;
            workRef.p->_fadeSt0 = 0;
            workRef.p->_waitSt0 = 0;
            SetMaskBit(mask, ramNo);
            workRef.p->_isNoHokan = 1;
            if (info->_animationDatabase.p != 0) {
                igObjectList *combiners = (igObjectList *)info->_animationDatabase.p->_combinerList.p;
                if (combiners != 0) {
                    igAnimationCombiner *combiner = (igAnimationCombiner *)((int *)combiners->_data)[ram->_ramNo];
                    int actorCount;
                    int k;
                    combiner->_animationStateTime = 100000000;
                    actorCount = ((igObjectList *)ram->_actorList.p)->_count;
                    for (k = 0; k < actorCount; k++) {
                        igActor *actor = (igActor *)((int *)((igObjectList *)ram->_actorList.p)->_data)[k];
                        int hasCache = actor->_boneMatrixCacheArray != 0;
                        if (hasCache) break;
                        Gap::setAnimationSystem(actor, combiner);
                    }
                    combiner->add((igAnimation *)(((int *)((igObjectList *)info->_animationDatabase.p->_animationList.p)->_data)[0]), 0, 4, 0);
                }
            }
        } else {
            SetMaskBit(mask, ramNo);
            workRef.p->_isNoHokan = 0;
        }
        {
            int data = (int)((igObjectList *)info->_dataList_.p)->search((igStringMetaField *)igNamedObject::k_name, (const char *)name);
            beAction2InfoWork *work = workRef.p;
            if ((int)work->_comData.p != data) {
                if (data != 0) ((igObject *)data)->ref();
                { igObject *held = work->_comData.p; IG_OBJECT_RELEASE(held); }
                work->_comData.p = (beAction2Data *)data;
                workRef.p->_comIndex = 0;
                startComponents(ram);
                int ramNumber = ram->_ramNo;
                void *infoName;
                if (info->_name.p != 0) infoName = (void *)info->_name.p; else infoName = &emptyString[0];
                _messenger->sendNamed("ACTION_BROADCAST", (const char *)infoName, ramNumber, (const char *)name);
            }
        }
        break;
    }
    return 1;
}
}
}

/* Shared default virtual slots that almost every class inherits, so most are empty or return a
 * constant. The slot number is the only name evidence, so the bodies are documented by what they
 * do. */

namespace Gap {
namespace Bec {

/* Slot 28 default: empty. */
void beBaseInfoManager::onAddInfo(beBaseInfo *info)
{
}

/* Slot 34 default: always 0. */
bool beBaseInfoManager::onMessage(beBaseInfoRam *ram, beMessengerWork *work) {
    return 0;
}
}
}
