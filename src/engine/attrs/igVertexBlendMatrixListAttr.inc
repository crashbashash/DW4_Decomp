static inline bool InRange(float x, float lo, float hi) {
    return x >= lo && x <= hi;
}

namespace Gap {
namespace Attrs {

void igVertexBlendMatrixListAttr::setSkeletonTransform(const igMatrix44f &transform, const igMatrix44f &inverseTransform) {
    if (InRange(transform.m[0], 0.999999f, 1.000001f) &&
        InRange(transform.m[1], -0.000001f, 0.000001f) &&
        InRange(transform.m[2], -0.000001f, 0.000001f) &&
        InRange(transform.m[3], -0.000001f, 0.000001f) &&
        InRange(transform.m[4], -0.000001f, 0.000001f) &&
        InRange(transform.m[5], 0.999999f, 1.000001f) &&
        InRange(transform.m[6], -0.000001f, 0.000001f) &&
        InRange(transform.m[7], -0.000001f, 0.000001f) &&
        InRange(transform.m[8], -0.000001f, 0.000001f) &&
        InRange(transform.m[9], -0.000001f, 0.000001f) &&
        InRange(transform.m[10], 0.999999f, 1.000001f) &&
        InRange(transform.m[11], -0.000001f, 0.000001f) &&
        InRange(transform.m[12], -0.000001f, 0.000001f) &&
        InRange(transform.m[13], -0.000001f, 0.000001f) &&
        InRange(transform.m[14], -0.000001f, 0.000001f) &&
        InRange(transform.m[15], 0.999999f, 1.000001f)) {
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
    ((igPsx2VisualContext *)vc)->igPsx2VisualContext::setBlendingMatrices(count, _matrixCache);
}

void igVertexBlendMatrixListAttr::synchronizeDefault(igVisualContext *vc)
{

}

void igVertexBlendMatrixListAttr::releaseDefaults() {
    free(_matrixCache);
    Gap::Core::igObject::releaseDefaults();
}
}
}
