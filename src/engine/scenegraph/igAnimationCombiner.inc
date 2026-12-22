unsigned char g_cleanCombinerStates;

namespace Gap {
namespace Sg {

void igAnimationCombiner::userRegister() {
    igMemoryPoolView *pool = Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem);
    boneInfoPool.release();
    boneInfoPool.p = igAnimationCombinerBoneInfoPool::_instantiateFromPool(pool);
    boneInfoPool->_resetMode = 0;
    pool = Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem);
    statePool.release();
    statePool.p = igAnimationStatePool::_instantiateFromPool(pool);
    pool = Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem);
    pausedDummyAnim.release();
    pausedDummyAnim.p = igAnimation::_instantiateFromPool(pool);
    ((igRegistry *)g_objectSystem->configRegistry)->getValue(7, "cleanCombinerStates", g_cleanCombinerStates, 0, 0);
}

void igAnimationCombiner::userUnregister() {
    boneInfoPool.clear();
    statePool.clear();
    pausedDummyAnim.clear();
}

/* The state `state` blends from: the nearest state under it on any bone whose animation one of its transitions
 * starts from, of the highest bone priority. That transition goes to *definition. */
igAnimationState *igAnimationCombiner::determineBase(igAnimationState *state, igAnimationTransitionDefinition **definition) {
    int i;
    int j;
    int count;
    bool seen;
    igAnimationCombinerBoneInfo *info;
    igAnimationState *base;
    int basePriority;
    bool found;
    bool matched;
    int k;
    igAnimationTransitionDefinitionList *transitions;
    int boneCount;
    igAnimationCombinerBoneInfoList *infos;
    int first;
    igAnimationState *candidate;
    int priority;
    igAnimation *animation;
    int transitionCount;
    igAnimationTransitionDefinition *transition;
    boneCount = getBoneCount();
    base = 0;
    basePriority = 0;
    found = false;
    /* matching construct: variant sweep — the list is read through the pointer word; the accessor takes another register */
    transitions = state->getAnimation()->_transitionList.p;
    for (i = 0; i < boneCount; i++) {
        infos = _boneInfoListList->getArray()[i];
        count = infos->getCount();
        if (count > 0) {
            j = count - 1;
            first = _boneInfoListBase->get(i);
            seen = false;
            while (j >= first) {
                info = infos->get(j);
                candidate = info->getAnimationState();
                if (candidate == state) {
                    seen = true;
                } else if (seen) {
                    priority = info->getPriority();
                    if (!found || basePriority < priority) {
                        matched = false;
                        animation = candidate->getAnimation();
                        transitionCount = transitions->getCount();
                        for (k = 0; k < transitionCount; k++) {
                            transition = transitions->get(k);
                            if (animation == transition->getBaseAnimation()) {
                                matched = true;
                                *definition = transition;
                                basePriority = priority;
                                base = candidate;
                                found = matched;
                                break;
                            }
                        }
                        if (matched) {
                            break;
                        }
                    } else {
                        break;
                    }
                }
                j--;
            }
        }
    }
    return base;
}

/* Ends every state the target covers on some bone; the target overrides from now on. */
void igAnimationCombiner::finishAllBaseStates(igAnimationState *target) {
    int boneCount = getBoneCount();
    int i;
    for (i = 0; i < boneCount; i++) {
        igAnimationCombinerBoneInfoList *infos = _boneInfoListList->get(i);
        int count = infos->getCount();
        if (count > 0) {
            int j;
            bool covered = false;
            for (j = count - 1; j >= 0; j--) {
                igAnimationState *state = infos->get(j)->getAnimationState();
                if (state == target) {
                    covered = true;
                } else if (covered) {
                    state->_status = igAnimationState::kFinished;
                }
            }
        }
    }
    target->_combineMode = igAnimationState::kOverride;
    target->_baseState = (igAnimationState *)0;
    recomputeBoneListBases();
}

/* Starts the state's blend at `time`: its animation plays from _animationStartTime. */
static inline void startBlend(igAnimationState *state, long long time) {
    state->setAnimationTime(state->_animationStartTime, time);
    state->updateLocalTime(time);
    state->_blendStartTime = time;
    state->_status = igAnimationState::kPlaying;
}

static inline void setTransition(igAnimationState *state, igAnimationTransitionParams *params) {
    state->_animationStartTime = params->_targetStartTime;
    state->_blendStartRatio = params->_startRatio;
    state->_blendRatioRange = params->_endRatio - params->_startRatio;
    state->_blendDuration = params->_duration;
}

int igAnimationCombiner::updateAnimStates(long long time)
{
    igAnimationStateList *states = _animationStateList;
    int count = states->getCount();
    if (count == 0) {
        return 0;
    }
    int i;
    for (i = 0; i < count; i++) {
        igAnimationState *state = states->get(i);
        if (state->_status == igAnimationState::kPlaying || state->_new) {
            state->updateLocalTime(time);
        }
    }
    for (i = 0; i < count; i++) {
        igAnimationState *state = states->get(i);
        int combineMode = state->_combineMode;
        int status = state->_status;
        int transitionMode = state->_transitionMode;
        if (combineMode == igAnimationState::kOverride || status == igAnimationState::kFinished) {
            if (status == igAnimationState::kAwaitingTransitionPoint) {
                state->_status = igAnimationState::kPlaying;
            }
            continue;
        }
        if ((combineMode == igAnimationState::kBlend || combineMode == igAnimationState::kTween) &&
            (transitionMode == igAnimationState::kManual || transitionMode == igAnimationState::kNone)) {
            if (status == igAnimationState::kAwaitingTransitionPoint) {
                state->_status = igAnimationState::kPlaying;
            }
            continue;
        }
        if (state->_new) {
            igAnimationTransitionDefinition *definition;
            if (state->_blendStartTime != 0) {
                startBlend(state, time);
                if (combineMode == igAnimationState::kTween) {
                    igAnimationState *base = determineBase(state, &definition);
                    if (base == 0) {
                        state->_combineMode = igAnimationState::kBlend;
                    } else {
                        state->_baseState = base;
                        base->_status = igAnimationState::kPaused;
                    }
                }
            } else {
                igAnimationState *base = determineBase(state, &definition);
                if (base == 0) {
                    state->_animationStartTime = 0;
                    state->_blendStartRatio = 0.0f;
                    state->_blendRatioRange = 1.0f;
                    state->_blendDuration = state->_animation->_duration / 3;
                    state->setAnimationTime(0, time);
                    state->updateLocalTime(time);
                    state->_blendStartTime = time;
                    state->_status = igAnimationState::kPlaying;
                    if (status == igAnimationState::kAwaitingTransitionPoint) {
                        state->_status = igAnimationState::kPlaying;
                    }
                    continue;
                }
                state->_baseState = base;
                long long baseTime = base->_localTime;
                igAnimationTransitionPointList *points = definition->_transitionPointList;
                int pointCount = points->getCount();
                if (pointCount > 0) {
                    state->_status = igAnimationState::kAwaitingTransitionPoint;
                    long long startTime = base->_animation->_startTime;
                    long long cycleLength = base->_animation->getDuration();
                    long long cycleTime;
                    unsigned long long cycles = getCycleTime(baseTime - base->_animation->_keyFrameTimeOffset - startTime, cycleLength, &cycleTime);
                    cycleTime += startTime;
                    long long nearestDelay;
                    long long firstTime;
                    igAnimationTransitionPoint *next = points->get(0);
                    firstTime = next->_transitionTime;
                    nearestDelay = firstTime - cycleTime;
                    for (int k = 1; k < pointCount; k++) {
                        igAnimationTransitionPoint *point = points->get(k);
                        long long delay = point->_transitionTime - cycleTime;
                        if (delay >= 0) {
                            if (delay < nearestDelay) {
                                nearestDelay = delay;
                                next = point;
                                continue;
                            }
                        }
                        if (point->_transitionTime < firstTime) {
                            firstTime = point->_transitionTime;
                            next = point;
                        }
                    }
                    if (nearestDelay < 0) {
                        cycles++;
                    }
                    long long elapsed = cycleLength * cycles;
                    /* matching construct: IR dump — the sum's operand order: MWCC moves an operand holding an inline
                     * call behind one that holds none, so the offset is read through the pointer word */
                    state->_baseTransitionTime = base->_animation.p->_keyFrameTimeOffset + (next->_transitionTime + elapsed);
                    setTransition(state, next->_transitionParams);
                } else {
                    setTransition(state, definition->_params);
                    startBlend(state, time);
                    if (combineMode == igAnimationState::kTween) {
                        state->_baseState->_status = igAnimationState::kPaused;
                    }
                }
            }
        }
        if (state->_status == igAnimationState::kAwaitingTransitionPoint) {
            igAnimationState *base = state->_baseState;
            if (base->_localTime >= state->_baseTransitionTime) {
                startBlend(state, time);
                if (combineMode == igAnimationState::kTween) {
                    base->_status = igAnimationState::kPaused;
                }
            }
        }
        if (state->_status == igAnimationState::kPlaying) {
            float blendTime = (float)(time - state->_blendStartTime) / (float)state->_blendDuration;
            if (!(blendTime <= 1.0f)) {
                blendTime = 1.0f;
            }
            float ratio = state->_blendStartRatio + blendTime * state->_blendRatioRange;
            if (transitionMode == igAnimationState::kEaseOut) {
                ratio = 1.0f - ratio;
                if (ratio <= 0.0f) {
                    state->_status = igAnimationState::kFinished;
                    state->_baseState.clear();
                }
            } else if (!(ratio < 1.0f)) {
                if (transitionMode == igAnimationState::kEaseIn) {
                    state->_combineMode = igAnimationState::kOverride;
                    recomputeBoneListBases();
                    state->_baseState.clear();
                } else if (transitionMode == igAnimationState::kEaseInReplace) {
                    if (state->_baseState != 0) {
                        state->_combineMode = igAnimationState::kOverride;
                        recomputeBoneListBases();
                        state->_baseState->_status = igAnimationState::kFinished;
                        state->_baseState.clear();
                    } else {
                        finishAllBaseStates(state);
                    }
                } else if (transitionMode == igAnimationState::kEaseInReplaceAll) {
                    finishAllBaseStates(state);
                }
            }
            state->_currentBlendRatio = ratio;
        }
    }
    for (i = 0; i < count; i++) {
        igAnimationState *state = states->get(i);
        if (state->_isCycleMatchTarget && !state->_manualCycleMatch) {
            state->_cycleMatchTargetDuration = state->_cycleMatchBaseDuration + (long long)(state->getCurrentBlendRatio() * (float)state->getCycleMatchDurationRange());
        }
    }
    for (i = 0; i < states->getCount();) {
        igAnimationState *state = states->get(i);
        if (state->_status == igAnimationState::kFinished) {
            remove(state);
        } else {
            if (state->_isCycleMatchTarget) {
                state->setPlaySpeed((float)state->_animation->_duration / (float)state->_cycleMatchTargetDuration, time);
            } else {
                igAnimationState *target = state->_cycleMatchTargetState;
                if (target != 0) {
                    state->setPlaySpeed((float)state->_animation->_duration / (float)target->_cycleMatchTargetDuration, time);
                }
            }
            i++;
        }
    }
    return count;
}

/* The time the caller set, else the system timer's. */
long long igAnimationCombiner::getAnimationStateTime() {
    if (_animationStateTime != -1) {
        return _animationStateTime;
    }
    return g_globalTimer->getTimeAsLong();
}

/* Retires the states whose transition ended longer ago than the margin, once every threshold: a combiner that is not
 * drawn does not update its states, which would pile up. */
void igAnimationCombiner::cleanStates() {
    long long last = _lastCleanStatesTime;
    long long now = getAnimationStateTime();
    _lastCleanStatesTime = now;
    if (now - last >= _cleanStatesTimeThreshold) {
        igAnimationStateList *states = _animationStateList;
        int i;
        for (i = states->getCount() - 1; i >= 0; i--) {
            igAnimationState *state = states->get(i);
            long long elapsed = igAnimationState::scaleLongTime(now - state->_timeRequested, state->_timeScale);
            long long past = elapsed - state->_blendDuration;
            if (past > _cleanStatesTransitionMargin) {
                int transitionMode = state->_transitionMode;
                if (transitionMode == igAnimationState::kEaseInReplaceAll) {
                    finishAllBaseStates(state);
                } else if (transitionMode == igAnimationState::kEaseInReplace) {
                    if (state->_baseState != 0) {
                        state->_combineMode = igAnimationState::kOverride;
                        recomputeBoneListBases();
                        state->_baseState->_status = igAnimationState::kFinished;
                        state->_baseState.clear();
                    } else {
                        finishAllBaseStates(state);
                    }
                }
            }
        }
    }
}

/* A reflected bone's rotation is mirrored: its vector part is negated and the component _reflect names kept. */
static inline void reflectRotation(igAnimationCombinerBoneInfo *info) {
    int reflect = info->_reflect;
    if (reflect != -1) {
        info->_constantQuaternion[0] = -info->_constantQuaternion[0];
        info->_constantQuaternion[1] = -info->_constantQuaternion[1];
        info->_constantQuaternion[2] = -info->_constantQuaternion[2];
        info->_constantQuaternion[reflect] = -info->_constantQuaternion[reflect];
    }
}

/* Evaluates the bone's transform source at the state's local time into its quaternion and translation. */
static inline void getBoneValues(igAnimationCombinerBoneInfo *info, igAnimationState *state) {
    if (!info->_useAnimationTranslation) {
        info->_transformSource->evaluateRotation(info->_constantQuaternion.vec, state->_localTime);
    } else {
        info->_transformSource->evaluateRotationAndTranslation(info->_constantQuaternion.vec, info->_constantTranslation.vec, state->_localTime);
    }
    reflectRotation(info);
}

igMatrix44f *igAnimationCombiner::update(igTraversal *traversal, igActor *actor)
{
    int i;
    int count;
    float *x;
    float *y;
    float *z;
    long long time = traversal->getTimeAsLong();
    int boneCount = getBoneCount();
    if (_cacheValid && time == _cacheTime) {
        return _animationCacheMatrixArray;
    }
    if (g_cleanCombinerStates) {
        cleanStates();
    }
    if (updateAnimStates(time) == 0) {
        return _animationCacheMatrixArray;
    }
    if (_animationStateList->getCount() == 1) {
        /* Every bone the one playing state drives has it as its first entry. */
        int bone = 0;
        igAnimationCombinerBoneInfoList *infos;
        do {
            infos = _boneInfoListList->get(bone);
            bone++;
        } while (!infos->getCount());
        igMatrix44f *matrix = _animationCacheMatrixArray;
        igAnimationState *state = infos->get(0)->getAnimationState();
        int status = state->_status;
        if (state->_new || status == igAnimationState::kPlaying) {
            state->preVisit();
            for (i = 0; i < boneCount; i++, matrix++) {
                igAnimationCombinerBoneInfoList *infos = _boneInfoListList->get(i);
                if (infos->getCount() > 0) {
                    igAnimationCombinerBoneInfo *info = infos->get(0);
                    igTransformSource *source = info->_transformSource;
                    if (source != 0) {
                        if (!info->_useAnimationTranslation) {
                            source->evaluateRotation(info->_constantQuaternion.vec, state->_localTime, &info->_lastKeyframe, 0);
                        } else {
                            source->evaluateRotationAndTranslation(info->_constantQuaternion.vec, info->_constantTranslation.vec, state->_localTime, &info->_lastKeyframe, 0);
                        }
                        reflectRotation(info);
                    }
                    ((igQuaternionf &)info->_constantQuaternion).getRotationMatrix(*matrix);
                    matrix->m[12] = info->_constantTranslation[0];
                    matrix->m[13] = info->_constantTranslation[1];
                    matrix->m[14] = info->_constantTranslation[2];
                }
            }
            state->postVisit();
        }
        state->_new = false;
    } else {
        for (i = 0; i < boneCount; i++) {
            igAnimationCombinerBoneInfoList *infos = _boneInfoListList->get(i);
            count = infos->_count;
            if (count > 0) {
                int entry = _boneInfoListBase->get(i);
                igAnimationCombinerBoneInfo *info = infos->get(entry);
                igAnimationState *state = info->_animationState;
                int status = state->_status;
                state->_new = false;
                state->preVisit();
                if (info->_transformSource != 0 && status == igAnimationState::kPlaying) {
                    getBoneValues(info, state);
                }
                state->postVisit();
                _resultQuaternionArray[i] = igVec4f(info->_constantQuaternion);
                igMatrix44f *matrix = &_animationCacheMatrixArray[i];
                x = &matrix->m[12];
                y = &matrix->m[13];
                z = &matrix->m[14];
                *x = info->_constantTranslation[0];
                *y = info->_constantTranslation[1];
                *z = info->_constantTranslation[2];
                for (entry++; entry < count; entry++) {
                    igAnimationCombinerBoneInfo *next = infos->get(entry);
                    igAnimationState *nextState = next->_animationState;
                    int nextStatus = nextState->_status;
                    nextState->preVisit();
                    if (next->_transformSource != 0 && (nextStatus == igAnimationState::kPlaying || (nextState->_new && nextStatus == igAnimationState::kPaused))) {
                        getBoneValues(next, nextState);
                    }
                    if (nextStatus != igAnimationState::kAwaitingTransitionPoint) {
                        float ratio = nextState->_currentBlendRatio;
                        ((igQuaternionf &)_resultQuaternionArray[i]).slerp(ratio, (igQuaternionf &)_resultQuaternionArray[i], (igQuaternionf &)next->_constantQuaternion);
                        *x = *x * (1.0f - ratio) + ratio * next->_constantTranslation.vec[0];
                        *y = *y * (1.0f - ratio) + ratio * next->_constantTranslation.vec[1];
                        *z = *z * (1.0f - ratio) + ratio * next->_constantTranslation.vec[2];
                    }
                    nextState->_new = false;
                    nextState->postVisit();
                }
                ((igQuaternionf &)_resultQuaternionArray[i]).getRotationMatrix(*matrix);
            }
        }
    }
    _cacheTime = time;
    _cacheValid = true;
    setHierarchyUpdated(false);
    return _animationCacheMatrixArray;
}

void igAnimationCombiner::setHierarchyUpdated(bool flag) {
    _hierarchyUpdated = flag;
}

/* One retail copy (0x1ad310) fills slot 28 of both igTransformSequence's and igCompressedAnimationSequenceQS's
 * vtables: the base's own definition, which neither overrides. */
bool igTransformSource::evaluateRotationAndTranslation(float *quaternion, float *translation, long long time, int *cachedLastTimeFrame, int flags) {
    float matrix[16];
    bool result = getMatrix(*(igMatrix44f *)matrix, time, cachedLastTimeFrame, flags);
    ((igQuaternionf *)quaternion)->setMatrix(*(igMatrix44f *)matrix);
    igMatrix44f_GetTranslation(matrix, translation);
    return result;
}

bool igCompressedAnimationSequenceQS::getMatrix(igMatrix44f &matrix, long long time, int *cachedLastTimeFrame, int flags)
{
    return getMatrix(matrix, time);
}

long long igTraversal::getTimeAsLong()
{
    if (!_userTimeState) {
        return g_globalTimer->getTimeAsLong();
    }
    return _timeLong;
}

void igAnimationCombiner::userPostLoad() {
    int bones;
    int i;
    igObject::userPostLoad();
    bones = getBoneCount();
    for (i = 0; i < bones; i++) {
        igAnimationCombinerBoneInfoList *infos = _boneInfoListList->get(i);
        int j;
        for (j = 0; j < infos->getCount(); j++) {
            igAnimationCombinerBoneInfo *info = infos->get(j);
            if (info->_transformSource != 0 && !info->_useAnimationTranslation) {
                const igVec3f *translation = &_animHierarchy->_boneTranslationArray[i];
                info->setConstantTranslation(translation->vec[0], translation->vec[1], translation->vec[2]);
            }
        }
    }
    if (_animHierarchy != 0) {
        int boneCount = getBoneCount();
        int jointCount = getJointCount();
        if (boneCount != 0) {
            if (_boneMatrixArray == 0) {
                igMetaField_AllocateArray((::igMemoryRefMetaField *)k_boneMatrixArray, this, boneCount, getMemoryPool());
                igMatrix44f *matrix = _boneMatrixArray;
                int k;
                for (k = 0; k < boneCount; k++) {
                    igMatrix44f_SetIdentity(matrix->m);
                    matrix++;
                }
            }
            if (jointCount != 0 && _blendMatrixArray == 0) {
                igMetaField_AllocateArray((::igMemoryRefMetaField *)k_blendMatrixArray, this, jointCount, getMemoryPool());
                igMatrix44f *matrix = _blendMatrixArray;
                int k;
                for (k = 0; k < jointCount; k++) {
                    igMatrix44f_SetIdentity(matrix->m);
                    matrix++;
                }
            }
        }
    }
}

/* Files the entry before the bone's first of a higher priority. The bone's base, the entry blending starts from, is the
 * last one whose state overrides. */
void igAnimationCombiner::addBoneInfo(igAnimationCombinerBoneInfo *cbi, int bone) {
    igAnimationCombinerBoneInfoList *infos = _boneInfoListList->get(bone);
    int count = infos->getCount();
    if (count == 0) {
        infos->append(cbi);
        setBoneListBase(bone, 0);
        return;
    }
    int priority = cbi->getPriority();
    int i = 0;
    do {
        if (infos->get(i)->getPriority() > priority) {
            break;
        }
        i++;
    } while (i != count);
    if (i == count) {
        infos->append(cbi);
    } else {
        infos->insert(i, cbi);
        if (i <= getBoneListBase(bone)) {
            setBoneListBase(bone, getBoneListBase(bone) + 1);
        }
    }
    if (cbi->getAnimationState()->_combineMode == igAnimationState::kOverride) {
        if (getBoneListBase(bone) < i) {
            setBoneListBase(bone, i);
        }
    }
}

void igAnimationCombiner::recomputeBoneListBases() {
    int boneCount = _boneInfoListList->_count;
    for (int i = 0; i < boneCount; i++) {
        igAnimationCombinerBoneInfoList *infos = _boneInfoListList->get(i);
        int j = infos->getCount() - 1;
        bool found = false;
        while (j > 0) {
            if (infos->get(j)->getAnimationState()->_combineMode == igAnimationState::kOverride) {
                setBoneListBase(i, j);
                found = true;
                break;
            }
            j--;
        }
        if (!found) {
            setBoneListBase(i, 0);
        }
    }
}

/* Lets go of the target every state under it that follows its cycle. */
bool igAnimationCombiner::endCycleMatchTarget(igAnimationState *target) {
    int boneCount = getBoneCount();
    for (int i = 0; i < boneCount; i++) {
        igAnimationCombinerBoneInfoList *infos = _boneInfoListList->get(i);
        int count = infos->getCount();
        int j = count - 1;
        if (count > 0) {
            bool covered = false;
            for (; j >= 0; j--) {
                igAnimationState *state = infos->get(j)->getAnimationState();
                if (state == target) {
                    covered = true;
                } else if (covered) {
                    if (state->_cycleMatchTargetState == target) {
                        state->_cycleMatchTargetState = (igAnimationState *)0;
                    }
                }
            }
        }
    }
    return true;
}

/* Adds a state playing the animation, with an entry on every bone the binding gives a track. A track without a source
 * holds one constant key. {priorities} is one number, or one to each bound bone when {priorityPerBone}. */
bool igAnimationCombiner::add(igAnimation *animation, int combineMode, int transitionMode, int status, const int *priorities, bool priorityPerBone, igAnimationBinding *binding) {
    int i;
    igAnimationTrack *track;
    int boneCount;
    igAnimationState *state;
    int priorityIndex;
    igTransformSource *source;
    igAnimationCombinerBoneInfo *info;
    priorityIndex = 0;
    setCacheValid(false);
    boneCount = getBoneCount();
    if (_animationStateList->getCount() == 0) {
        combineMode = igAnimationState::kOverride;
    }
    state = statePool->allocate();
    state->configure(animation, combineMode, transitionMode, status);
    state->activate();
    state->_blendStartTime = 0;
    _animationStateList->append(state);
    state->_timeRequested = getAnimationStateTime();
    for (i = 0; i < boneCount; i++) {
        track = animation->getAnimationTrack(binding, i);
        if (track != 0) {
            info = boneInfoPool->allocate();
            source = track->getSource();
            if (source != 0) {
                bool useAnimationTranslation = animation->getUseAnimationTranslationBool(binding->getBoneTrackIndex(i));
                info->configure(state, source, priorities[priorityIndex], useAnimationTranslation);
                int reflect = binding->getBoneReflectionType(i);
                if (reflect != -1) {
                    info->setReflect(reflect);
                }
                if (!useAnimationTranslation) {
                    const igVec3f *translation = &_animHierarchy->_boneTranslationArray[i];
                    info->setConstantTranslation(translation->vec[0], translation->vec[1], translation->vec[2]);
                }
            } else {
                int trackIndex = binding->getBoneTrackIndex(i);
                igVec4f *quaternion = track->getConstantQuaternion();
                const igVec3f *translation;
                igVec4f reflected;
                if (animation->getUseAnimationTranslationBool(trackIndex)) {
                    translation = animation->getAnimationTrack(trackIndex)->getConstantTranslation();
                } else {
                    translation = &_animHierarchy->_boneTranslationArray[i];
                }
                int reflect = binding->getBoneReflectionType(i);
                if (reflect != -1) {
                    reflected = *quaternion;
                    quaternion = &reflected;
                    reflected[0] = -reflected[0];
                    reflected[1] = -reflected[1];
                    reflected[2] = -reflected[2];
                    reflected[reflect] = -reflected[reflect];
                }
                info->configure(state, quaternion, translation, priorities[priorityIndex]);
            }
            if (priorityPerBone) {
                priorityIndex++;
            }
            addBoneInfo(info, i);
        }
    }
    return true;
}

bool igAnimationCombiner::add(igAnimation *animation, int combineMode, int transitionMode, int status, const int *priorities, bool priorityPerBone) {
    igAnimationBinding *binding;

    animation->bind(_animHierarchy, binding);
    if (binding != 0) {
        return add(animation, combineMode, transitionMode, status, priorities, priorityPerBone, binding);
    }
    return false;
}

bool igAnimationCombiner::removeAll() {
    igAnimationStateList *states;
    int bone;
    int stateCount;
    int boneCount;
    int i;
    int count;
    states = _animationStateList;
    stateCount = states->getCount();
    boneCount = getBoneCount();
    if (stateCount == 0) {
        return false;
    }
    setCacheValid(false);
    count = states->getCount();
    for (i = 0; i < count; i++) {
        igAnimationState *state = states->get(0);
        state->deactivate();
        statePool->deallocate(state);
        states->remove(0);
    }
    for (bone = 0; bone < boneCount; bone++) {
        igAnimationCombinerBoneInfoList *infos = _boneInfoListList->get(bone);
        int infoCount = infos->getCount();
        for (i = 0; i < infoCount; i++) {
            igAnimationCombinerBoneInfo *info = infos->get(0);
            info->reset();
            boneInfoPool->deallocate(info);
            infos->remove(0);
        }
    }
    return true;
}

bool igAnimationCombiner::remove(igAnimationState *removalState) {
    igAnimationState *state;
    int boneCount;
    bool found;
    int stateIndex;
    int i;
    int stateCount;
    igAnimationStateList *states;
    states = _animationStateList;
    stateCount = states->getCount();
    state = 0;
    boneCount = getBoneCount();
    found = false;
    for (stateIndex = 0; stateIndex < stateCount; stateIndex++) {
        state = states->get(stateIndex);
        if (state == removalState) {
            found = true;
            break;
        }
    }
    if (!found) {
        return false;
    }
    if (state->_isCycleMatchTarget) {
        endCycleMatchTarget(state);
    }
    setCacheValid(false);
    for (i = 0; i < boneCount; i++) {
        igAnimationCombinerBoneInfoList *infos = _boneInfoListList->get(i);
        int infoCount = infos->getCount();
        int j;
        for (j = 0; j < infoCount; j++) {
            igAnimationCombinerBoneInfo *info = infos->get(j);
            if (info->getAnimationState() == removalState) {
                info->reset();
                boneInfoPool->deallocate(info);
                infos->remove(j);
                if (infoCount - 1 > 0) {
                    bool set;
                    int k;
                    k = infoCount - 2;
                    set = false;
                    for (; k >= 0; k--) {
                        if (infos->get(k)->getAnimationState()->_combineMode == igAnimationState::kOverride) {
                            set = true;
                            setBoneListBase(i, k);
                            break;
                        }
                    }
                    if (!set) {
                        setBoneListBase(i, 0);
                    }
                }
                break;
            }
        }
    }
    state->deactivate();
    statePool->deallocate(state);
    states->remove(stateIndex);
    if (_animationStateList->getCount() == 1) {
        states->get(0)->_combineMode = igAnimationState::kOverride;
    }
    return true;
}

bool igAnimationCombiner::add(igAnimation *animation, int combineMode, int transitionMode, int status, const int *priorities, bool priorityPerBone, long long blendDuration, float startRatio, float endRatio, long long animationStartTime) {
    bool result = add(animation, combineMode, transitionMode, status, priorities, priorityPerBone);
    igAnimationState *state = _animationStateList->get(_animationStateList->getCount() - 1);
    state->_animationStartTime = animationStartTime;
    state->_blendStartRatio = startRatio;
    state->_blendRatioRange = endRatio - startRatio;
    state->_blendDuration = blendDuration;
    state->_blendStartTime = 1;
    return result;
}

void igAnimationCombiner::userDestruct() {
    if (configured()) {
        removeAll();
        igObject::userDestruct();
    }
}

bool igAnimationCombiner::configured() const {
    return _animationCacheMatrixArray != 0;
}

bool igAnimationCombiner::add(igAnimation *animation, int combineMode, int transitionMode, int status) {
    int priority = animation->getPriority();
    return add(animation, combineMode, transitionMode, status, &priority, false);
}

/* Replaces every state by one paused state that holds the pose of the source combiner's cache, or of this one's own. */
bool igAnimationCombiner::addPausedFromCacheMatrix(igAnimationCombiner *srcCmb) {
    if (srcCmb == 0) {
        srcCmb = this;
    }
    igAnimationCombiner *const source = srcCmb;
    int needed = getBoneCount();
    if (needed > source->getBoneCount()) {
        return false;
    }
    removeAll();
    setCacheValid(false);
    int boneCount = getBoneCount();
    igAnimationState *state = statePool->allocate();
    state->configure(pausedDummyAnim, igAnimationState::kOverride, igAnimationState::kNone, igAnimationState::kPaused);
    state->activate();
    state->_blendStartTime = 0;
    _animationStateList->append(state);
    for (int i = 0; i < boneCount; i++) {
        igAnimationCombinerBoneInfo *info = boneInfoPool->allocate();
        info->setTransformSource(0);
        info->setReflect(-1);
        igMatrix44f *matrix = &source->_animationCacheMatrixArray[i];
        igVec3f translation(matrix->m[12], matrix->m[13], matrix->m[14]);
        igVec4f quaternion;
        ((igQuaternionf &)quaternion).setMatrix(*matrix);
        info->configure(state, &quaternion, &translation, 0);
        addBoneInfo(info, i);
    }
    return true;
}
}
}
