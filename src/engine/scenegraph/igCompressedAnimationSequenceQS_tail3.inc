#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Sg {

const igVec3f *igCompressedAnimationSequenceQS::getTranslation(int index) const
{
    static igVec3f translation;
    const unsigned short *p = _compressedTranslationList->getArray() + index * 3;
    float *out = translation.vec;
    *out++ = _translationBase + (float)(unsigned int)*p++ * _translationRangeOverMaxUShort;
    *out++ = _translationBase + (float)(unsigned int)*p++ * _translationRangeOverMaxUShort;
    *out++ = _translationBase + (float)(unsigned int)*p++ * _translationRangeOverMaxUShort;
    return &translation;
}

void igCompressedAnimationSequenceQS::getQuaternion(int index, igVec4f &quat) const
{
    float *out = quat.vec;
    const unsigned short *p = _compressedQuaternionList->getArray() + index * 4;
    *out++ = _quaternionBase + (float)(unsigned int)*p++ * _quaternionRangeOverMaxUShort;
    *out++ = _quaternionBase + (float)(unsigned int)*p++ * _quaternionRangeOverMaxUShort;
    *out++ = _quaternionBase + (float)(unsigned int)*p++ * _quaternionRangeOverMaxUShort;
    *out++ = _quaternionBase + (float)(unsigned int)*p++ * _quaternionRangeOverMaxUShort;
}

void igCompressedAnimationSequenceQS::getTranslation(int index, igVec3f &vec) const
{
    float *out = vec.vec;
    const unsigned short *p = _compressedTranslationList->getArray() + index * 3;
    *out++ = _translationBase + (float)(unsigned int)*p++ * _translationRangeOverMaxUShort;
    *out++ = _translationBase + (float)(unsigned int)*p++ * _translationRangeOverMaxUShort;
    *out++ = _translationBase + (float)(unsigned int)*p++ * _translationRangeOverMaxUShort;
}

/* A stored time is a sign bit and a 15-bit magnitude in units of 2^23 ns. */
long long igCompressedAnimationSequenceQS::getTimeAsLong(int index) const
{
    const unsigned short *times = _compressedTimeList->getArray();
    long long time = times[index];
    if (time & 0x8000) {
        time &= 0x7FFF;
        time <<= 0x17;
        time = -time;
    } else {
        time <<= 0x17;
    }
    return time;
}

/* Wraps {time} by the play mode and finds the keys around it. {first} or {last} is set when the time lies outside the
 * keys and that key's own value holds; else the two keys come back with the time past the lower one and the time
 * between the two. */
void igCompressedAnimationSequenceQS::computeKeyframe(bool &first, bool &last, int &lowerBoundKey, int &upperBoundKey, float &partialCycleFloat, float &cycleLengthFloat, long long time)
{
    long long partialCycleTime;
    long long endTime;
    long long firstTime;
    long long lastTime;
    first = false;
    last = false;
    firstTime = getTimeAsLong(0);
    lastTime = getTimeAsLong(_compressedTimeList->getCount() - 1);
    endTime = firstTime + (long long)_animationDuration;
    if (endTime < time) {
        switch (_playMode) {
        case IG_UTILS_PLAY_MODE_CLAMP:
            last = true;
            return;
        case IG_UTILS_PLAY_MODE_LOOP:
        case IG_UTILS_PLAY_MODE_REPEAT:
            getCycleTime(time - firstTime, _animationDuration, &partialCycleTime);
            time = firstTime + partialCycleTime;
            if (_lastTime != 1 && time < getTimeAsLong(_lastTime - 1)) {
                _lastTime = 1;
            }
            break;
        case IG_UTILS_PLAY_MODE_BOUNCE: {
            unsigned long long cycle = getCycleTime(time - firstTime, _animationDuration, &partialCycleTime);
            if ((int)cycle & 1) {
                time = endTime - partialCycleTime;
            } else {
                time = firstTime + partialCycleTime;
            }
        } break;
        default:
            first = true;
            return;
        }
    } else if (time < firstTime) {
        first = true;
        return;
    }
    if (lastTime < time) {
        if (_playMode == IG_UTILS_PLAY_MODE_LOOP) {
            int units;
            units = (int)((time - lastTime) >> IG_UTILS_LONG_TIME_PRECISION_DROP);
            lowerBoundKey = _compressedTimeList->getCount() - 1;
            upperBoundKey = 0;
            partialCycleFloat = (float)(unsigned int)units;
            units = (int)((endTime - lastTime) >> IG_UTILS_LONG_TIME_PRECISION_DROP);
            cycleLengthFloat = (float)(unsigned int)units;
            return;
        }
        last = true;
        return;
    }
    findKeyframe(time, lowerBoundKey, upperBoundKey, partialCycleFloat, cycleLengthFloat);
}

bool igCompressedAnimationSequenceQS::getMatrix(igMatrix44f &matrix, long long time)
{
    bool first;
    bool last;
    int lowerBound;
    int upperBound;
    float elapsed;
    float span;
    igVec3f translation;
    igVec4f quaternion;
    float ratio;
    computeKeyframe(first, last, lowerBound, upperBound, elapsed, span, time);
    igMatrix44f_SetIdentity(matrix.m);
    if (first) {
        if (_channels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) {
            getQuaternion(0, quaternion);
            ((igQuaternionf &)quaternion).getMatrix(matrix);
        }
        if (_channels & IG_MATH_TRANSFORM_TRANSLATION) {
            getTranslation(0, translation);
            igMatrix44f_SetTranslation(matrix.m, translation.vec);
        }
    } else if (last) {
        if (_channels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) {
            getQuaternion(_compressedTimeList->getCount() - 1, quaternion);
            ((igQuaternionf &)quaternion).getMatrix(matrix);
        }
        if (_channels & IG_MATH_TRANSFORM_TRANSLATION) {
            getTranslation(getTimeCount() - 1, translation);
            igMatrix44f_SetTranslation(matrix.m, translation.vec);
        }
    } else {
        if (span < 1e-6f) {
            ratio = 0.0f;
        } else {
            ratio = elapsed / span;
        }
        if (_channels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) {
            constructInterpolatedQuaternion(quaternion, lowerBound, upperBound, ratio);
            ((igQuaternionf &)quaternion).getMatrix(matrix);
        }
        if (_channels & IG_MATH_TRANSFORM_TRANSLATION) {
            constructInterpolatedTranslation(translation, lowerBound, upperBound, ratio);
            igMatrix44f_SetTranslation(matrix.m, translation.vec);
        }
    }
    return true;
}

int igCompressedAnimationSequenceQS::getTimeCount() const
{
    return _compressedTimeList->getCount();
}

/* Walks from the key the last search ended on, kept in _lastTime. */
void igCompressedAnimationSequenceQS::findKeyframe(long long partialCycleTime, int &lowerBoundKey, int &upperBoundKey, float &partialCycleFloat, float &cycleLengthFloat)
{
    int key = _lastTime;
    if (getTimeAsLong(key) < partialCycleTime) {
        do {
            key++;
        } while (getTimeAsLong(key) < partialCycleTime && key < _compressedTimeList->getCount());
    } else if (partialCycleTime < getTimeAsLong(key - 1)) {
        do {
            key--;
        } while (partialCycleTime < getTimeAsLong(key - 1) && key > 0);
    }
    int count = _compressedTimeList->getCount();
    if (key >= count) {
        key = count - 1;
    } else if (key <= 0) {
        key = 1;
    }
    _lastTime = key;
    upperBoundKey = key;
    lowerBoundKey = key - 1;
    if (lowerBoundKey < 0) {
        lowerBoundKey = 0;
    }
    partialCycleFloat = (float)(unsigned int)((partialCycleTime - getTimeAsLong(lowerBoundKey)) >> IG_UTILS_LONG_TIME_PRECISION_DROP);
    long long lowerTime = getTimeAsLong(lowerBoundKey);
    cycleLengthFloat = (float)(unsigned int)((getTimeAsLong(upperBoundKey) - lowerTime) >> IG_UTILS_LONG_TIME_PRECISION_DROP);
}

void igCompressedAnimationSequenceQS::constructInterpolatedQuaternion(igVec4f &interpolatedQuaternion, int lowerBound, int upperBound, float ratio) const
{
    igVec4f slerpFrom;
    igVec4f slerpTo;
    igVec4f lerpFrom;
    igVec4f lerpTo;
    unsigned char method = _interpolationMethod[1];
    if (method == IG_MATH_INTERPOLATION_NONE) {
        getQuaternion(lowerBound, interpolatedQuaternion);
        return;
    }
    if (method == IG_MATH_INTERPOLATION_SLERP) {
        getQuaternion(lowerBound, slerpFrom);
        getQuaternion(upperBound, slerpTo);
        ((igQuaternionf &)interpolatedQuaternion).slerp(ratio, ((igQuaternionf &)slerpFrom), ((igQuaternionf &)slerpTo));
        return;
    }
    getQuaternion(lowerBound, lerpFrom);
    getQuaternion(upperBound, lerpTo);
    ((igQuaternionf &)interpolatedQuaternion).lerp(ratio, ((igQuaternionf &)lerpFrom), ((igQuaternionf &)lerpTo));
}

void igCompressedAnimationSequenceQS::constructInterpolatedTranslation(igVec3f &translation, int lowerBound, int upperBound, float ratio) const
{
    igVec3f from;
    igVec3f to;

    if (_interpolationMethod[0] == IG_MATH_INTERPOLATION_NONE) {
        getTranslation(lowerBound, translation);
        return;
    }
    getTranslation(lowerBound, from);
    getTranslation(upperBound, to);
    translation.lerp(ratio, from, to);
}

bool igCompressedAnimationSequenceQS::evaluateRotation(float *quaternion, long long time)
{
    bool first;
    bool last;
    int lowerBound;
    int upperBound;
    float elapsed;
    float span;

    computeKeyframe(first, last, lowerBound, upperBound, elapsed, span, time);
    if (first) {
        getQuaternion(0, *(igVec4f *)quaternion);
    } else if (last) {
        getQuaternion(_compressedTimeList->getCount() - 1, *(igVec4f *)quaternion);
    } else {
        constructInterpolatedQuaternion(*(igVec4f *)quaternion, lowerBound, upperBound, elapsed / span);
    }
    return true;
}

bool igCompressedAnimationSequenceQS::evaluateRotationAndTranslation(float *quaternion, float *translation, long long time)
{
    bool first;
    bool last;
    int lowerBound;
    int upperBound;
    float elapsed;
    float span;
    float ratio;
    computeKeyframe(first, last, lowerBound, upperBound, elapsed, span, time);
    if (first) {
        getQuaternion(0, *(igVec4f *)quaternion);
        getTranslation(0, *(igVec3f *)translation);
    } else if (last) {
        getQuaternion(_compressedTimeList->getCount() - 1, *(igVec4f *)quaternion);
        getTranslation(getTimeCount() - 1, *(igVec3f *)translation);
    } else {
        if (span < 1e-6f) {
            ratio = 0.0f;
        } else {
            ratio = elapsed / span;
        }
        constructInterpolatedQuaternion(*(igVec4f *)quaternion, lowerBound, upperBound, ratio);
        constructInterpolatedTranslation(*(igVec3f *)translation, lowerBound, upperBound, ratio);
    }
    return true;
}

igVec3fList *igTransformSequence::getScaleList() {
    return _scaleList;
}
}
}

static inline float aspectOf(const Gap::Sg::igDOFShader &dof) { return dof._fHFOV / dof._fVFOV; }
/* The far edge of the in-focus region: the focus range pushed out by _fBlurriness percent of its distance from the near
 * plane. */
static inline float nearRegionFar(const Gap::Sg::igDOFShader &dof) { return dof._fFocusRange + dof._fBlurriness * (0.01f * (dof._fFocusRange - dof._fNearClip)); }

Gap::Attrs::igProjectionMatrixAttr *g_depthOfFieldNearProjectionAttr;

Gap::Attrs::igProjectionMatrixAttr *g_depthOfFieldFarProjectionAttr;

namespace Gap {
namespace Sg {

/* Completes the field of view from the aspect ratio and rebuilds the near-pass and far-pass projections. */
void igDOFShader::updateProjections()
{
    if (_fHFOV == -1.0f) {
        _fHFOV = _fVFOV * _fAspectRatio;
    } else if (_fVFOV == -1.0f) {
        _fVFOV = _fHFOV / _fAspectRatio;
    }
    igMatrix44f nearProjection;
    igMatrix44f_MakePerspective(nearProjection.m, degToRad(_fHFOV), degToRad(_fVFOV), aspectOf(*this), _fNearClip, nearRegionFar(*this));
    g_depthOfFieldNearProjectionAttr->setMatrix(nearProjection);
    igMatrix44f farProjection;
    igMatrix44f_MakePerspective(farProjection.m, degToRad(_fHFOV), degToRad(_fVFOV), aspectOf(*this), _fFocusRange, _fFarClip);
    g_depthOfFieldFarProjectionAttr->setMatrix(farProjection);
}

bool igDOFShader::isSupported(igCapabilityManager *capabilityManager)
{
    return false;
}

/* Draws what lies past the focus range, blurs it on a quad over the viewport and draws the near part over that; without
 * the hardware for it, or when switched off, only the children. */
void igDOFShader::shade(igCommonTraversal *ct)
{
    igVec4f color;
    float depth;
    igVisualContext *vc;
    igAttrStackManager *manager;
    if (getChildCount() != 0) {
        if (_bEnabled && !(_fBlurriness <= 1.0f)) {
            vc = ct->_vc;
            if (g_depthOfFieldCheckSupport) {
                if (isSupported(ct->_capabilityManager) == true) {
                    g_depthOfFieldSupported = true;
                } else {
                    g_depthOfFieldSupported = false;
                }
                g_depthOfFieldCheckSupport = false;
            }
            if (g_depthOfFieldSupported) {
                manager = ct->_attrStack;
                if (_bChanged) {
                    updateProjections();
                    _bChanged = false;
                }
                vc->getClearColor(color);
                depth = vc->getClearDepth();
                g_depthOfFieldClearAttr->setColor(color);
                g_depthOfFieldClearAttr->setDepth(depth);
                ct->_sorter->beginCompoundRenderPackage(false);
                manager->pushOverride(g_depthOfFieldFarPassAttr0);
                manager->pushOverride(g_depthOfFieldFarPassAttr1);
                ct->_sorter->closeDisplayList(manager);
                manager->pushOverride(g_depthOfFieldClearAttr);
                manager->pushOverride(g_depthOfFieldFarProjectionAttr);
                igTraversal_TraverseChildren((::igTraversal *)ct, (::igNode *)this);
                manager->popOverride(g_depthOfFieldFarProjectionAttr);
                manager->popOverride(g_depthOfFieldClearAttr);
                manager->popOverride(g_depthOfFieldFarPassAttr1);
                manager->popOverride(g_depthOfFieldFarPassAttr0);
                ct->_sorter->closeDisplayList(manager);
                manager->pushOverride(g_depthOfFieldNearPassAttr1);
                manager->pushOverride(g_depthOfFieldNearPassAttr0);
                manager->pushOverride(g_depthOfFieldNearPassAttr2);
                ct->_sorter->closeDisplayList(manager);
                manager->pushOverride(g_depthOfFieldBlurAttr0);
                manager->pushOverride(g_depthOfFieldBlurAttr1);
                if (vc->getCapability(IG_GFX_CAPABILITY_HARDWARE_PIXEL_SHADER_SUPPORT) != 0) {
                    manager->pushOverride(g_depthOfFieldPixelShaderAttr);
                } else {
                    manager->pushOverride(g_depthOfFieldFixedFunctionAttr);
                }
                manager->pushOverride(g_depthOfFieldBlurAttr2);
                manager->pushOverride(g_depthOfFieldBlurAttr3);
                manager->pushOverride(g_depthOfFieldBlurAttr4);
                ct->_sorter->addGeometry(g_depthOfFieldBlurQuad, manager);
                manager->popOverride(g_depthOfFieldBlurAttr4);
                manager->popOverride(g_depthOfFieldBlurAttr3);
                manager->popOverride(g_depthOfFieldBlurAttr2);
                if (vc->getCapability(IG_GFX_CAPABILITY_HARDWARE_PIXEL_SHADER_SUPPORT) != 0) {
                    manager->popOverride(g_depthOfFieldPixelShaderAttr);
                } else {
                    manager->popOverride(g_depthOfFieldFixedFunctionAttr);
                }
                manager->popOverride(g_depthOfFieldBlurAttr1);
                manager->popOverride(g_depthOfFieldBlurAttr0);
                manager->popOverride(g_depthOfFieldNearPassAttr2);
                manager->popOverride(g_depthOfFieldNearPassAttr0);
                manager->popOverride(g_depthOfFieldNearPassAttr1);
                ct->_sorter->closeDisplayList(manager);
                manager->pushOverride(g_depthOfFieldNearProjectionAttr);
                igTraversal_TraverseChildren((::igTraversal *)ct, (::igNode *)this);
                manager->popOverride(g_depthOfFieldNearProjectionAttr);
                ct->_sorter->closeDisplayList(manager);
                ct->_sorter->endCompoundRenderPackage();
                return;
            }
        }
        ct->_sorter->beginCompoundRenderPackage(false);
        igTraversal_TraverseChildren((::igTraversal *)ct, (::igNode *)this);
        ct->_sorter->endCompoundRenderPackage();
    }
}
}
}

