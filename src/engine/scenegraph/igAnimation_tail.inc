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
}
}
