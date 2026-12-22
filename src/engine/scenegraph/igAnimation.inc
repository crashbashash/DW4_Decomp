namespace Gap {
namespace Sg {

int igAnimation::getTrackIndex(const char *name) {
    int trackCount = _trackList->getCount();
    for (int i = 0; i < trackCount; i++) {
        if (strcmp(_trackList->get(i)->getName(), name) == 0) {
            return i;
        }
    }
    return -1;
}

/* Binds the animation's tracks to the hierarchy's bones by name. The binding is kept when at least one bone has a
 * track; the count of those is returned. */
int igAnimation::createAndAppendNewBinding(igAnimationHierarchy *hierarchy, igAnimationBinding *&bindRet) {
    igAnimationBinding *binding = igAnimationBinding::_instantiateFromPool(getMemoryPool());
    binding->configure(hierarchy);
    int i;
    int boneCount = hierarchy->getBoneCount();
    int bindCount = 0;
    for (i = 0; i < boneCount; i++) {
        int trackIndex = getTrackIndex(hierarchy->getBoneName(i));
        if (trackIndex != -1) {
            bindCount++;
        }
        binding->setBoneTrackIndex(i, trackIndex);
    }
    if (bindCount != 0) {
        binding->setBindCount(bindCount);
        _bindingList->append(binding);
        bindRet = binding;
    } else {
        bindRet = 0;
    }
    binding->release();
    return bindCount;
}

int igAnimation::bind(igAnimationHierarchy *hierarchy, igAnimationBinding *&bindRet) {
    igAnimationBinding *binding = 0;
    getBinding(hierarchy, binding);
    if (binding != 0) {
        bindRet = binding;
        return binding->getBindCount();
    }
    return createAndAppendNewBinding(hierarchy, bindRet);
}

/* The unreflected binding to the hierarchy. */
int igAnimation::getBinding(const igAnimationHierarchy *hierarchy, igAnimationBinding *&bind) const {
    int bindCount = _bindingList->getCount();
    for (int i = 0; i < bindCount; i++) {
        igAnimationBinding *binding = _bindingList->get(i);
        if (!binding->isReflected() && binding->getHierarchy() == hierarchy) {
            bind = binding;
            return i;
        }
    }
    bind = 0;
    return -1;
}

void igTransformSequence1_5::removeScaleChannel() {
    _drivenChannels &= (unsigned char)~IG_MATH_TRANSFORM_SCALE;
    _scaleList = (igVec3fList *)0;
}

/* The keys of a channel the sequence does not drive are null. */
const igVec3f *igTransformSequence1_5::getScale(int i) const {
    if (_drivenChannels & IG_MATH_TRANSFORM_SCALE) {
        return &_scaleList->get(i);
    }
    return 0;
}

void igTransformSequence1_5::removeTranslationChannel() {
    _drivenChannels &= (unsigned char)~IG_MATH_TRANSFORM_TRANSLATION;
    _xlateList = (igVec3fList *)0;
}

long long igTransformSequence1_5::getDuration() {
    return _animationDuration;
}

long long igTransformSequence1_5::getTimeAsLong(int i) const {
    return _timeListLong->get(i);
}

const igVec3f *igTransformSequence1_5::getTranslation(int i) const {
    if (_drivenChannels & IG_MATH_TRANSFORM_TRANSLATION) {
        return &_xlateList->get(i);
    }
    return 0;
}

int igTransformSequence1_5::getTranslationCount() const {
    if (_drivenChannels & IG_MATH_TRANSFORM_TRANSLATION) {
        return _xlateList->getCount();
    }
    return 0;
}

int igTransformSequence1_5::getScaleCount() const {
    if (_drivenChannels & IG_MATH_TRANSFORM_SCALE) {
        return _scaleList->getCount();
    }
    return 0;
}

unsigned char igTransformSequence1_5::getComponentChannels() const {
    return _drivenChannels;
}
}
}
