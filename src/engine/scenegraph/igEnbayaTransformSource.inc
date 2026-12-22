namespace Gap {
namespace Sg {

bool igEnbayaTransformSource::getMatrix(igMatrix44f &matrix, long long time)
{
    _enbayaAnimationSource->getMatrix(matrix, time, _trackId);
    return true;
}

bool igEnbayaTransformSource::getMatrix(igMatrix44f &matrix, long long time, int *cachedLastTimeFrame, int flags)
{
    _enbayaAnimationSource->getMatrix(matrix, time, cachedLastTimeFrame, flags, _trackId);
    return true;
}

bool igEnbayaTransformSource::evaluateRotation(float *quaternion, long long time)
{
    return _enbayaAnimationSource->evaluateRotation(quaternion, time, _trackId);
}

bool igEnbayaTransformSource::evaluateRotation(float *quaternion, long long time, int *cachedLastTimeFrame, int flags)
{
    return _enbayaAnimationSource->evaluateRotation(quaternion, time, cachedLastTimeFrame, flags, _trackId);
}

bool igEnbayaTransformSource::evaluateRotationAndTranslation(float *quaternion, float *translation, long long time)
{
    return _enbayaAnimationSource->evaluateRotationAndTranslation(quaternion, translation, time, _trackId);
}

bool igEnbayaTransformSource::evaluateRotationAndTranslation(float *quaternion, float *translation, long long time, int *cachedLastTimeFrame, int flags)
{
    return _enbayaAnimationSource->evaluateRotationAndTranslation(quaternion, translation, time, cachedLastTimeFrame, flags, _trackId);
}

long long igEnbayaTransformSource::getFirstFrameTime()
{
    return 0;
}

long long igEnbayaTransformSource::getLastFrameTime()
{
    return _enbayaAnimationSource->getLastFrameTime();
}
}
}
