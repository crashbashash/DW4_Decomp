namespace Gap {
namespace Sg {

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
