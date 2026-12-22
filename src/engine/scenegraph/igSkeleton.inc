namespace Gap {
namespace Sg {

void igSkeleton::update(igCommonTraversal *traversal, igActor *actor, const igMatrix44f *animResultArray, igMatrix44f *boneMatrixResultArray, igMatrix44f *blendMatrixResultArray, igAnimationModifierList *modifierList)
{
    igMatrix44f *invJoint;
    int boneCount;
    int modifierCount;
    int i;
    int j;
    igVec3f translation;
    igMatrix44f combined(0);

    boneCount = ((igAnimationHierarchy *)this)->getBoneCount();
    invJoint = _invJointArray;
    if (modifierList == 0 || (modifierCount = modifierList->getCount()) == 0) {
        for (i = 1; i < boneCount; i++) {
            igSkeletonBoneInfo *info = _boneInfoList->get(i);
            igMatrix44f *global;
            int parent = info->_parentIdx;
            if (parent == 0) {
                global = &boneMatrixResultArray[i];
                *global = animResultArray[i];
            } else {
                global = &boneMatrixResultArray[i];
                global->multiplyAlignedPs2(animResultArray[i], boneMatrixResultArray[parent]);
            }
            if (info->_bmIdx != -1) {
                blendMatrixResultArray[info->_bmIdx].multiplyAlignedPs2(*invJoint, *global);
                invJoint++;
            }
        }
        return;
    }
    for (i = 1; i < boneCount; i++) {
        int offset;
        igSkeletonBoneInfo *info;
        igMatrix44f *global;
        info = _boneInfoList->get(i);
        offset = i << 6;
        combined = *(const igMatrix44f *)((char *)animResultArray + offset);
        for (j = 0; j < modifierCount; j++) {
            igAnimationModifier *modifier = modifierList->getArray()[j];
            if (i == modifier->_boneIndex) {
                igTransform *transform = modifier->getTransform();
                igMatrix44f *source;
                ((igTransformUpdateView *)transform)->update(((igCommonTraversalDispatchView *)traversal)->getTime());
                source = modifier->getTransform()->getMatrix();
                if (modifier->_type == igAnimationModifier::kOverride) {
                    combined = *source;
                }
                if (modifier->_type == igAnimationModifier::kOverrideOrientation) {
                    combined.getTranslation(translation);
                    combined = *source;
                    combined.setTranslation(translation);
                } else if (modifier->_type == igAnimationModifier::kPre) {
                    combined.multiply(*source);
                } else if (modifier->_type == igAnimationModifier::kPost) {
                    combined.multiply(combined, *source);
                }
            }
        }
        if (info->_parentIdx != 0) {
            global = (igMatrix44f *)((char *)boneMatrixResultArray + offset);
            global->multiply(combined, boneMatrixResultArray[info->_parentIdx]);
        } else {
            global = (igMatrix44f *)((char *)boneMatrixResultArray + offset);
            *global = combined;
        }
        if (info->_bmIdx != -1) {
            blendMatrixResultArray[info->_bmIdx].multiply(*invJoint, *global);
            invJoint++;
        }
    }
}

int igSkeleton::getBoneCount() const
{
    return _boneInfoList->getCount();
}

int igSkeleton::findBoneIndex(const char *boneName) const
{
    int i;

    for (i = 0; i < _boneInfoList->getCount(); i++) {
        if (strcasecmp(_boneInfoList->get(i)->getName(), boneName) == 0) {
            return i;
        }
    }
    return -1;
}

int igSkeleton::getChild(int parentIndex, int &startIndex) const
{
    while (startIndex < getBoneCount()) {
        igSkeletonBoneInfo *info = _boneInfoList->get(startIndex);
        startIndex++;
        if (info->_parentIdx == parentIndex) {
            return startIndex - 1;
        }
    }
    return -1;
}

int igSkeleton::getSpecifiedChild(int boneIndex, int number) const
{
    int startIndex = 0;
    int count = 0;
    int child;

    do {
        child = getChild(boneIndex, startIndex);
        if (child != -1 && count == number) {
            return child;
        }
        count++;
    } while (child != -1);
    return -1;
}

int igSkeleton::getChildCount(int boneIndex) const
{
    int startIndex = 0;
    int count = 0;
    int child;

    do {
        child = getChild(boneIndex, startIndex);
        if (child != -1) {
            count++;
        }
    } while (child != -1);
    return count;
}
}
}
