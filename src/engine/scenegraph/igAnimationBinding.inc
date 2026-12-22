namespace Gap {
namespace Sg {

bool igAnimationBinding::configure(igAnimationHierarchy *hierarchy) {
    int boneCount = hierarchy->getBoneCount();
    if (boneCount == 0 || configured()) {
        return false;
    }
    _hierarchy = hierarchy;
    _boneTrackIdxArray = (int *)malloc(boneCount * sizeof(int));
    return true;
}

/* Two bits to a bone: 0 for a bone that is not reflected (-1), else the plane plus one. */
int igAnimationBinding::getBoneReflectionType(int boneIndex) const {
    int type;
    igBitMask *reflectTrack = _reflectTrack;
    unsigned int bit = boneIndex * 2;
    if (reflectTrack == 0) {
        return -1;
    }
    type = 0;
    if (reflectTrack->getBit(bit)) {
        type |= 1;
    }
    if (reflectTrack->getBit(bit + 1)) {
        type |= 2;
    }
    return type - 1;
}
}
}
