#ifndef DW4_SCENEGRAPH_IGTRANSFORMSEQUENCE1_5_H
#define DW4_SCENEGRAPH_IGTRANSFORMSEQUENCE1_5_H

#include "dw4/scenegraph/igTransformSequence.h"
#include "dw4/core/igLongList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igMath.h"
#include "dw4/maths/igVec3fList.h"
#include "dw4/scenegraph/igCompressedTransformSequence1_5Data.h"

class igVec3f;
class igVec4f;
struct igMatrix44f;

namespace Gap {
namespace Sg {
/* Key frames with their own interpolation for each of translation, rotation and scale. 104 bytes. */
class igTransformSequence1_5 : public igTransformSequence {
public:
    igSmartPointer<igLongList> _timeListLong;      /* +56 */
    igSmartPointer<igVec3fList> _interpolationDataTranslation; /* +60 */
    igSmartPointer<igVec3fList> _interpolationDataRotation; /* +64 */
    igSmartPointer<igVec3fList> _interpolationDataScale; /* +68 */
    unsigned char _drivenChannels;                 /* +72 */
    unsigned char _interpolationMethod[7];         /* +73 */
    long long _keyframeTimeOffset;                 /* +80 */
    long long _animationDuration;                  /* +88 */
    igSmartPointer<igCompressedTransformSequence1_5Data> _compressedDataObject; /* +96 */
    char _pad100[4];
    IG_OBJECT_DEFINE(igTransformSequence1_5)
private:
    static igMetaField *k_timeListLong;
public:
    static igMetaField *k_timeList;
    static igMetaField *k_interpolationDataTranslation;
    static igMetaField *k_interpolationDataRotation;
    static igMetaField *k_interpolationDataScale;
    static igMetaField *k_drivenChannels;
    static igMetaField *k_interpolationMethod;
    static igMetaField *k_keyframeTimeOffset;
    static igMetaField *k_animationDuration;
protected:
    static igMetaField *k_compressedDataObject;
public:
protected:
    virtual void makeConcrete(igMetaObject *sourceObjectType);
public:
    virtual void validateKeyframes();
    virtual bool getMatrix(igMatrix44f &matrix, long long time);
    virtual bool evaluateRotation(float *quaternion, long long time);
    virtual bool evaluateRotation(float *quaternion, long long time, int *cachedLastTimeFrame, int flags);
    virtual bool evaluateRotationAndTranslation(float *quaternion, float *translation, long long time);
    virtual bool evaluateRotationAndTranslation(float *quaternion, float *translation, long long time, int *cachedLastTimeFrame, int flags);
    inline virtual bool getRotation(float *quaternion, long long time) { return evaluateRotation(quaternion, time); }
    inline virtual bool getRotationAndTranslation(float *quaternion, float *translation, long long time) { return evaluateRotationAndTranslation(quaternion, translation, time); }
    inline virtual void removeTranslationChannel() {
        _drivenChannels &= (unsigned char)~IG_MATH_TRANSFORM_TRANSLATION;
        _xlateList = 0;
    }
    inline virtual void removeScaleChannel() {
        _drivenChannels &= (unsigned char)~IG_MATH_TRANSFORM_SCALE;
        _scaleList = 0;
    }
    /* Takes key n out of the times and of every channel the sequence drives. */
    inline virtual void removeKeyFrame(int n) {
        _timeListLong->remove(n);
        if (_drivenChannels & IG_MATH_TRANSFORM_TRANSLATION) {
            _xlateList->remove(n);
        }
        if ((_drivenChannels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) || (_drivenChannels & IG_MATH_TRANSFORM_EULER_ROTATION)) {
            _quatList->remove(n);
        }
        if (_drivenChannels & IG_MATH_TRANSFORM_SCALE) {
            _scaleList->remove(n);
        }
    }
    inline virtual void setKeyFrameCount(int n) {
        _timeListLong->setCount(n);
        if (_drivenChannels & IG_MATH_TRANSFORM_TRANSLATION) {
            _xlateList->setCount(n);
        }
        if ((_drivenChannels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) || (_drivenChannels & IG_MATH_TRANSFORM_EULER_ROTATION)) {
            _quatList->setCount(n);
        }
        if (_drivenChannels & IG_MATH_TRANSFORM_SCALE) {
            _scaleList->setCount(n);
        }
    }
    inline virtual int getKeyFrameCount() const { return _timeListLong->getCount(); }
    inline virtual void setTimeAsLong(int i, long long time) { _timeListLong->set(i, time); }
    inline virtual long long getTimeAsLong(int i) const { return _timeListLong->get(i); }
    /* A key of a channel the sequence does not drive is ignored. */
    inline virtual void setTranslation(int i, const igVec3f *xlate) {
        if (_drivenChannels & IG_MATH_TRANSFORM_TRANSLATION) {
            _xlateList->set(i, *xlate);
        }
    }
    inline virtual const igVec3f *getTranslation(int i) const {
        if (_drivenChannels & IG_MATH_TRANSFORM_TRANSLATION) {
            return &_xlateList->get(i);
        }
        return 0;
    }
    inline virtual int getTranslationCount() const {
        if (_drivenChannels & IG_MATH_TRANSFORM_TRANSLATION) {
            return _xlateList->getCount();
        }
        return 0;
    }
    inline virtual igVec3fList *getTranslationList() { return _xlateList; }
    inline virtual void setQuaternion(int i, const igVec4f *quaternion) {
        if (_drivenChannels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) {
            _quatList->set(i, *quaternion);
        }
    }
    virtual const igVec4f *getQuaternion(int i) const;
    inline virtual void setEulerRotation(int i, const igVec3f *euler) {
        if (_drivenChannels & IG_MATH_TRANSFORM_EULER_ROTATION) {
            igVec4f &key = _quatList->get(i);
            key.set((*euler)[0], (*euler)[1], (*euler)[2], 0.0f);
        }
    }
    virtual const igVec3f *getEulerRotation(int i) const;
    inline virtual void setScale(int i, const igVec3f *scale) {
        if (_drivenChannels & IG_MATH_TRANSFORM_SCALE) {
            _scaleList->set(i, *scale);
        }
    }
    /* The keys of a channel the sequence does not drive are null. */
    inline virtual const igVec3f *getScale(int i) const {
        if (_drivenChannels & IG_MATH_TRANSFORM_SCALE) {
            return &_scaleList->get(i);
        }
        return 0;
    }
    inline virtual int getScaleCount() const {
        if (_drivenChannels & IG_MATH_TRANSFORM_SCALE) {
            return _scaleList->getCount();
        }
        return 0;
    }
    virtual void setMatrix(int i, const igMatrix44f *matrix);
    virtual void getMatrix(int i, igMatrix44f *matrix) const;
    virtual void setInterpolationMethod(IG_MATH_TRANSFORM channel, IG_MATH_INTERPOLATION method);
    virtual void setComponentChannels(unsigned char channels);
    virtual IG_MATH_INTERPOLATION getInterpolationMethod(IG_MATH_TRANSFORM channel) const;
    inline virtual unsigned char getComponentChannels() const { return _drivenChannels; }
    virtual void setInterpolationData(int index, IG_MATH_TRANSFORM channel, const igVec3f *bezierControlPoint1, const igVec3f *bezierControlPoint2);
    virtual void setKeyFrameTimeOffset(long long keyframeTimeOffset);
    inline virtual long long getKeyFrameTimeOffset() const { return _keyframeTimeOffset; }
    inline virtual void setDuration(long long duration) { _animationDuration = duration; }
    inline virtual long long getDuration() { return _animationDuration; }
    /* Caches the span from the first key to the last while the duration is still unset. */
    inline virtual void postFileRead() {
        if (_animationDuration == -1) {
            if (_timeListLong->getCount()) {
                _animationDuration = _timeListLong->getLast() - _timeListLong->get(0);
            } else {
                _animationDuration = 0;
            }
        }
    }
    virtual long long getFirstFrameTime();
    virtual long long getLastFrameTime();
    virtual void insertKeyFrame(int index);
    virtual bool isTransformable() const;
    static void userRegister();
private:
    void findKeyframe(long long partialCycleTime, int &lowerBoundKey, int &upperBoundKey, float &ratio, int &keyframe);
public:
    void findUniformKeyframe(long long partialCycleTime, int &lowerBoundKey, int &upperBoundKey, float &ratio);
    void constructInterpolatedMatrix(igMatrix44f &matrix, int lowerBound, int upperBound, float ratio) const;
    void constructInterpolatedQuaternion(igVec4f &interpolatedQuaternion, int lowerBound, int upperBound, float ratio) const;
    void constructInterpolatedTranslation(igVec3f &interpolatedTranslation, int lowerBound, int upperBound, float ratio) const;
    static void arkRegisterUser();
};
}
}

#endif
