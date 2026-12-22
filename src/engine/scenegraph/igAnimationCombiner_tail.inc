int FUN_001abc20(int *arg0, int arg1) {
    int r;
    int *t;
    unsigned int idx;
    int *bits;

    t = (int *)arg0[6];
    idx = arg1 * 2;
    if (t == 0) {
        return -1;
    }
    bits = (int *)t[4];
    r = 0;
    if ((1 << (idx & 0x1F)) & bits[idx >> 5]) {
        r |= 1;
    }
    idx = idx + 1;
    if ((1 << (idx & 0x1F)) & bits[idx >> 5]) {
        r |= 2;
    }
    return r - 1;
}

unsigned char g_cleanCombinerStates;

void FUN_001abca0(void) {
    int allocator = (int)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem);
    g_igAnimationCombinerBoneInfoPool_instance.release();
    g_igAnimationCombinerBoneInfoPool_instance.p = (igAnimationCombinerBoneInfoPool *)Gap::Sg::igAnimationCombinerBoneInfoPool::_instantiateFromPool((igMemoryPoolView *)allocator);
    g_igAnimationCombinerBoneInfoPool_instance->_resetMode = 0;
    allocator = (int)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem);
    g_igAnimationStatePool_instance.release();
    g_igAnimationStatePool_instance.p = (igAnimationStatePool *)Gap::Sg::igAnimationStatePool::_instantiateFromPool((igMemoryPoolView *)allocator);
    allocator = (int)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem);
    g_igAnimation_instance.release();
    g_igAnimation_instance.p = (igAnimation *)Gap::Sg::igAnimation::_instantiateFromPool((igMemoryPoolView *)allocator);
    ((Gap::Core::igRegistry *)(*(int *)((char *)g_objectSystem + 56)))->getValue(7, "cleanCombinerStates", g_cleanCombinerStates, 0, 0);
}

void FUN_001abdf0(void) {
    g_igAnimationCombinerBoneInfoPool_instance.clear();
    g_igAnimationStatePool_instance.clear();
    g_igAnimation_instance.clear();
}

/* The state `state` blends from: the nearest state under it on any bone whose animation one of its transitions
 * starts from, of the highest bone priority. That transition goes to *definition. */
Gap::Sg::igAnimationState *igAnimationCombiner_DetermineBase(Gap::Sg::igAnimationCombiner *combiner, Gap::Sg::igAnimationState *state, Gap::Sg::igAnimationTransitionDefinition **definition) {
    int i;
    int j;
    int count;
    bool seen;
    Gap::Sg::igAnimationCombinerBoneInfo *info;
    Gap::Sg::igAnimationState *base;
    int basePriority;
    bool found;
    bool matched;
    int k;
    Gap::Sg::igAnimationTransitionDefinitionList *transitions;
    int boneCount;
    Gap::Sg::igAnimationCombinerBoneInfoList *infos;
    int first;
    Gap::Sg::igAnimationState *candidate;
    int priority;
    Gap::Sg::igAnimation *animation;
    int transitionCount;
    Gap::Sg::igAnimationTransitionDefinition *transition;
    boneCount = combiner->_animHierarchy.p->getBoneCount();
    base = 0;
    basePriority = 0;
    found = false;
    transitions = state->_animation.p->_transitionList.p;
    for (i = 0; i < boneCount; i++) {
        infos = combiner->_boneInfoListList.p->getArray()[i];
        count = infos->_count;
        if (count > 0) {
            j = count - 1;
            first = combiner->_boneInfoListBase.p->getArray()[i];
            seen = false;
            while (j >= first) {
                info = infos->get(j);
                candidate = info->_animationState.p;
                if (candidate == state) {
                    seen = true;
                } else if (seen) {
                    priority = info->_priority;
                    if (!found || basePriority < priority) {
                        matched = false;
                        animation = candidate->_animation.p;
                        transitionCount = transitions->_count;
                        for (k = 0; k < transitionCount; k++) {
                            transition = transitions->get(k);
                            if (animation == transition->_baseAnimation) {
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

/* matching construct: _animHierarchy/_boneInfoListList/_data/_animationState/_baseState are 4-byte reference fields; the casts give the typed views (no layout effect) */
void igAnimationCombiner_FinishAllBaseStates(igAnimationCombiner *arg0, igAnimationState *arg1) {
    int count = ((VC *)arg0->_animHierarchy)->v96();
    int i;
    for (i = 0; i < count; i++) {
        igAnimationCombinerBoneInfoList *l = ((igAnimationCombinerBoneInfoList **)((igAnimationCombinerBoneInfoListList *)arg0->_boneInfoListList)->_data)[i];
        int n = l->_count;
        if (n > 0) {
            int j;
            bool found = false;
            for (j = n - 1; j >= 0; j--) {
                igAnimationState *x = (igAnimationState *)((igAnimationCombinerBoneInfo **)l->_data)[j]->_animationState;
                if (x == arg1) {
                    found = true;
                } else if (found) {
                    x->_status = 3;
                }
            }
        }
    }
    arg1->_combineMode = 0;
    {
        igObject *r = (igObject *)arg1->_baseState;
        if (r != 0) {
            r->_refCount = r->_refCount - 1;
            if (((unsigned long long)((long long)*(int *)&r->_refCount << 0x29) >> 0x29) == 0) {
                igObject_Destroy((igObject *)r);
            }
        }
    }
    arg1->_baseState = 0;
    igAnimationCombiner_RecomputeBoneListBases((igAnimationCombiner *)arg0);
}

namespace Gap {
namespace Sg {

/* Starts the state's blend at `time`: its animation plays from _animationStartTime. */
static inline void startBlend(igAnimationState *state, long long time) {
    state->setAnimationTime(state->_animationStartTime, time);
    igAnimationState_UpdateLocalTime((::igAnimationState *)state, time);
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
            igAnimationState_UpdateLocalTime((::igAnimationState *)state, time);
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
                    igAnimationState *base = igAnimationCombiner_DetermineBase(this, state, &definition);
                    if (base == 0) {
                        state->_combineMode = igAnimationState::kBlend;
                    } else {
                        state->_baseState = base;
                        base->_status = igAnimationState::kPaused;
                    }
                }
            } else {
                igAnimationState *base = igAnimationCombiner_DetermineBase(this, state, &definition);
                if (base == 0) {
                    state->_animationStartTime = 0;
                    state->_blendStartRatio = 0.0f;
                    state->_blendRatioRange = 1.0f;
                    state->_blendDuration = state->_animation->_duration / 3;
                    state->setAnimationTime(0, time);
                    igAnimationState_UpdateLocalTime((::igAnimationState *)state, time);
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
                    unsigned long long cycles = (unsigned int)getCycleTime(baseTime - base->_animation->_keyFrameTimeOffset - startTime, cycleLength, &cycleTime);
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
                    igAnimationCombiner_RecomputeBoneListBases((::igAnimationCombiner *)this);
                    state->_baseState.clear();
                } else if (transitionMode == igAnimationState::kEaseInReplace) {
                    if (state->_baseState != 0) {
                        state->_combineMode = igAnimationState::kOverride;
                        igAnimationCombiner_RecomputeBoneListBases((::igAnimationCombiner *)this);
                        state->_baseState->_status = igAnimationState::kFinished;
                        state->_baseState.clear();
                    } else {
                        igAnimationCombiner_FinishAllBaseStates((::igAnimationCombiner *)this, (::igAnimationState *)state);
                    }
                } else if (transitionMode == igAnimationState::kEaseInReplaceAll) {
                    igAnimationCombiner_FinishAllBaseStates((::igAnimationCombiner *)this, (::igAnimationState *)state);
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
            igAnimationCombiner_Remove((CombinerStateView *)this, (igPoolObject *)state);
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
}
}

long long igAnimationCombiner_GetAnimationStateTime(igTimeView *a) {
    if (a->t != -1) {
        return a->t;
    }
    return g_globalTimer->getTimeAsLong();
}

void igAnimationCombiner_CleanStates(igAnimationCombiner *c) {
    long long last = c->_lastCleanStatesTime;
    long long now = igAnimationCombiner_GetAnimationStateTime((igTimeView *)c);
    c->_lastCleanStatesTime = now;
    if (now - last >= c->_cleanStatesTimeThreshold) {
        CombinerStateList *list = (CombinerStateList *)c->_animationStateList;
        int i;
        for (i = list->_count - 1; i >= 0; i--) {
            igAnimationState *s = list->_data[i];
            float ticks = (float)(unsigned int)(int)((now - s->_timeRequested) >> 18);
            ticks = ticks * s->_timeScale;
            unsigned long long whole = (unsigned int)ticks;
            long long elapsed = whole << 18;
            long long past = elapsed - s->_blendDuration;
            if (past > c->_cleanStatesTransitionMargin) {
                int mode = s->_transitionMode;
                if (mode == 5) {
                    igAnimationCombiner_FinishAllBaseStates(c, s);
                } else if (mode == 1) {
                    if (s->_baseState != 0) {
                        s->_combineMode = 0;
                        igAnimationCombiner_RecomputeBoneListBases(c);
                        ((igAnimationState *)s->_baseState)->_status = 3;
                        {
                            igAnimationState *base = (igAnimationState *)s->_baseState;
                            igObject::release(base);
                        }
                        s->_baseState = 0;
                    } else {
                        igAnimationCombiner_FinishAllBaseStates(c, s);
                    }
                }
            }
        }
    }
}

namespace Gap {
namespace Sg {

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
        igAnimationCombiner_CleanStates((::igAnimationCombiner *)this);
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
}
}

