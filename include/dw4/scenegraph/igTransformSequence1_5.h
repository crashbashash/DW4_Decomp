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
    virtual void postFileRead();
protected:
    virtual void makeConcrete(igMetaObject *sourceObjectType);
public:
    virtual void validateKeyframes();
    virtual bool getMatrix(igMatrix44f &matrix, long long time);
    inline virtual bool evaluateRotation(float *quaternion, long long time) { return evaluateRotation(quaternion, time, &_lastTime, 0); }
    virtual bool evaluateRotation(float *quaternion, long long time, int *cachedLastTimeFrame, int flags);
    inline virtual bool evaluateRotationAndTranslation(float *quaternion, float *translation, long long time) { return evaluateRotationAndTranslation(quaternion, translation, time, &_lastTime, 0); }
    virtual bool evaluateRotationAndTranslation(float *quaternion, float *translation, long long time, int *cachedLastTimeFrame, int flags);
    inline virtual bool getRotation(float *quaternion, long long time) { return evaluateRotation(quaternion, time); }
    inline virtual bool getRotationAndTranslation(float *quaternion, float *translation, long long time) { return evaluateRotationAndTranslation(quaternion, translation, time); }
    virtual void removeTranslationChannel();
    virtual void removeScaleChannel();
    virtual void removeKeyFrame(int n);
    virtual void setKeyFrameCount(int n);
    virtual int getKeyFrameCount() const;
    virtual void setTimeAsLong(int i, long long time);
    virtual long long getTimeAsLong(int i) const;
    virtual void setTranslation(int i, const igVec3f *xlate);
    virtual const igVec3f *getTranslation(int i) const;
    virtual int getTranslationCount() const;
    virtual igVec3fList *getTranslationList();
    virtual void setQuaternion(int i, const igVec4f *q);
    virtual const igVec4f *getQuaternion(int i) const;
    virtual void setEulerRotation(int i, const igVec3f *euler);
    virtual const igVec3f *getEulerRotation(int i) const;
    virtual void setScale(int i, const igVec3f *scale);
    virtual const igVec3f *getScale(int i) const;
    virtual int getScaleCount() const;
    virtual void setMatrix(int i, const igMatrix44f *matrix);
    virtual void getMatrix(int i, igMatrix44f *matrix) const;
    virtual void setInterpolationMethod(IG_MATH_TRANSFORM channel, IG_MATH_INTERPOLATION method);
    virtual void setComponentChannels(unsigned char channels);
    virtual IG_MATH_INTERPOLATION getInterpolationMethod(IG_MATH_TRANSFORM channel) const;
    virtual unsigned char getComponentChannels() const;
    virtual void setInterpolationData(int index, IG_MATH_TRANSFORM channel, const igVec3f *bezierControlPoint1, const igVec3f *bezierControlPoint2);
    virtual void setKeyFrameTimeOffset(long long keyframeTimeOffset);
    virtual long long getKeyFrameTimeOffset() const;
    virtual void setDuration(long long duration);
    virtual long long getDuration();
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
