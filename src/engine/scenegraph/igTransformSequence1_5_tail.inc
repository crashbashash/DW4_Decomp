namespace Gap {
namespace Sg {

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

bool igAnimationBinding::configure(igAnimationHierarchy *hierarchy) {
    int boneCount = hierarchy->getBoneCount();
    if (boneCount == 0 || configured()) {
        return false;
    }
    _hierarchy = hierarchy;
    _boneTrackIdxArray = (int *)malloc(boneCount * sizeof(int));
    return true;
}
}
}
