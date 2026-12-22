/* Within a millionth of the value. */
static inline bool isNear(float x, float value) {
    return x >= value - 0.000001f && x <= value + 0.000001f;
}

namespace Gap {
namespace Attrs {

void igVertexBlendMatrixListAttr::setSkeletonTransform(const igMatrix44f &transform, const igMatrix44f &inverseTransform) {
    if (isNear(transform.mat[0][0], 1.0f) &&
        isNear(transform.mat[0][1], 0.0f) &&
        isNear(transform.mat[0][2], 0.0f) &&
        isNear(transform.mat[0][3], 0.0f) &&
        isNear(transform.mat[1][0], 0.0f) &&
        isNear(transform.mat[1][1], 1.0f) &&
        isNear(transform.mat[1][2], 0.0f) &&
        isNear(transform.mat[1][3], 0.0f) &&
        isNear(transform.mat[2][0], 0.0f) &&
        isNear(transform.mat[2][1], 0.0f) &&
        isNear(transform.mat[2][2], 1.0f) &&
        isNear(transform.mat[2][3], 0.0f) &&
        isNear(transform.mat[3][0], 0.0f) &&
        isNear(transform.mat[3][1], 0.0f) &&
        isNear(transform.mat[3][2], 0.0f) &&
        isNear(transform.mat[3][3], 1.0f)) {
        _isSkeletonTransformIdentity = true;
    } else {
        _isSkeletonTransformIdentity = false;
    }
    _skeletonTransform = transform;
    _skeletonInverseTransform = inverseTransform;
    _isSkeletonTransformSet = true;
}

void igVertexBlendMatrixListAttr::apply(igVisualContext *vc) {
    int count = _matrixList->getCount();
    if (!_isSkeletonTransformSet) {
        setSkeletonTransform(_skeletonTransform, _skeletonInverseTransform);
    }
    if (_matrixCache == 0 && count > 0) {
        _matrixCache = (igMatrix44f *)mallocAligned(count * sizeof(igMatrix44f), 16);
        _currentMatrixCount = count;
    }
    int i;
    if (!_isSkeletonTransformIdentity) {
        for (i = 0; i < count; i++) {
            _matrixCache[i].multiply(_skeletonTransform, *_matrixList->get(i)->getMatrix());
        }
    } else {
        for (i = 0; i < count; i++) {
            _matrixCache[i] = *_matrixList->get(i)->getMatrix();
        }
    }
    APPLY_TO_VC(vc, setBlendingMatrices(count, _matrixCache));
}

void igVertexBlendMatrixListAttr::synchronizeDefault(igVisualContext *vc)
{
}

void igVertexBlendMatrixListAttr::releaseDefaults() {
    free(_matrixCache);
    igObject::releaseDefaults();
}
}
}
