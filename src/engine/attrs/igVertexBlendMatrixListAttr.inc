static inline bool InRange(float x, float lo, float hi) {
    return x >= lo && x <= hi;
}

namespace Gap {
namespace Attrs {

void igVertexBlendMatrixListAttr::setSkeletonTransform(const igMatrix44f &transform, const igMatrix44f &inverseTransform) {
    if (InRange(transform.mat[0][0], 0.999999f, 1.000001f) &&
        InRange(transform.mat[0][1], -0.000001f, 0.000001f) &&
        InRange(transform.mat[0][2], -0.000001f, 0.000001f) &&
        InRange(transform.mat[0][3], -0.000001f, 0.000001f) &&
        InRange(transform.mat[1][0], -0.000001f, 0.000001f) &&
        InRange(transform.mat[1][1], 0.999999f, 1.000001f) &&
        InRange(transform.mat[1][2], -0.000001f, 0.000001f) &&
        InRange(transform.mat[1][3], -0.000001f, 0.000001f) &&
        InRange(transform.mat[2][0], -0.000001f, 0.000001f) &&
        InRange(transform.mat[2][1], -0.000001f, 0.000001f) &&
        InRange(transform.mat[2][2], 0.999999f, 1.000001f) &&
        InRange(transform.mat[2][3], -0.000001f, 0.000001f) &&
        InRange(transform.mat[3][0], -0.000001f, 0.000001f) &&
        InRange(transform.mat[3][1], -0.000001f, 0.000001f) &&
        InRange(transform.mat[3][2], -0.000001f, 0.000001f) &&
        InRange(transform.mat[3][3], 0.999999f, 1.000001f)) {
        _isSkeletonTransformIdentity = true;
    } else {
        _isSkeletonTransformIdentity = false;
    }
    _skeletonTransform = transform;
    _skeletonInverseTransform = inverseTransform;
    _isSkeletonTransformSet = true;
}

void igVertexBlendMatrixListAttr::apply(igVisualContext *vc) {
    int i;
    int count = _matrixList->getCount();
    if (!_isSkeletonTransformSet) {
        setSkeletonTransform(_skeletonTransform, _skeletonInverseTransform);
    }
    if (_matrixCache == 0 && count > 0) {
        _matrixCache = (igMatrix44f *)mallocAligned(count << 6, 0x10);
        _currentMatrixCount = count;
    }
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
