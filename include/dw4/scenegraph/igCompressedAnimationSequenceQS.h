#ifndef DW4_SCENEGRAPH_IGCOMPRESSEDANIMATIONSEQUENCEQS_H
#define DW4_SCENEGRAPH_IGCOMPRESSEDANIMATIONSEQUENCEQS_H

#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igUnsignedShortList.h"
#include "dw4/maths/igMath.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igQuaternionf.h"
#include "dw4/scenegraph/igAnimationSequence.h"

class igVec3f;
class igVec4f;
struct igMatrix44f;

namespace Gap {
namespace Sg {
/* Key frames of rotation and translation packed into 16 bits a value. 64 bytes. */
class igCompressedAnimationSequenceQS : public igAnimationSequence {
public:
    igSmartPointer<igUnsignedShortList> _compressedTranslationList; /* +8 */
    igSmartPointer<igUnsignedShortList> _compressedQuaternionList; /* +12 */
    igSmartPointer<igUnsignedShortList> _compressedTimeList; /* +16 */
    float _translationBase;                        /* +20 */
    float _translationRangeOverMaxUShort;          /* +24 */
    float _quaternionBase;                         /* +28 */
    float _quaternionRangeOverMaxUShort;           /* +32 */
    char _pad36[4];
    unsigned long long _animationDuration;         /* +40 */
    int _playMode;                                 /* +48 */
    int _lastTime;                                 /* +52 */
    unsigned char _channels;                       /* +56 */
    unsigned char _interpolationMethod[7];         /* +57 */
    IG_OBJECT_DEFINE(igCompressedAnimationSequenceQS)
protected:
    static igMetaField *k_compressedTranslationList;
public:
    static igMetaField *k_compressedQuaternionList;
    static igMetaField *k_compressedTimeList;
    static igMetaField *k_translationBase;
    static igMetaField *k_translationRangeOverMaxUShort;
    static igMetaField *k_quaternionBase;
    static igMetaField *k_quaternionRangeOverMaxUShort;
    static igMetaField *k_animationDuration;
    static igMetaField *k_playMode;
    static igMetaField *k_lastTime;
    static igMetaField *k_channels;
    static igMetaField *k_interpolationMethod;
    inline void setCompressedTranslationList(igUnsignedShortList *compressedTranslationListParam) { _compressedTranslationList = compressedTranslationListParam; }
    inline const igUnsignedShortList *getCompressedTranslationList() const { return _compressedTranslationList; }
    inline void setCompressedQuaternionList(igUnsignedShortList *compressedQuaternionListParam) { _compressedQuaternionList = compressedQuaternionListParam; }
    inline const igUnsignedShortList *getCompressedQuaternionList() const { return _compressedQuaternionList; }
    inline void setCompressedTimeList(igUnsignedShortList *compressedTimeListParam) { _compressedTimeList = compressedTimeListParam; }
    inline const igUnsignedShortList *getCompressedTimeList() const { return _compressedTimeList; }
    inline void setPlayMode(int playModeParam) { _playMode = playModeParam; }
    inline int getPlayMode() const { return _playMode; }
    inline void setChannels(unsigned char channelsParam) { _channels = channelsParam; }
    inline unsigned char getChannels() const { return _channels; }
    virtual bool getMatrix(igMatrix44f &matrix, long long time);
    virtual bool evaluateRotation(float *quaternion, long long time);
    virtual bool evaluateRotationAndTranslation(float *quaternion, float *translation, long long time);
    inline virtual unsigned char getComponentChannels() const { return _channels; }
    virtual int getTimeCount() const;
    virtual const igVec3f *getTranslation(int i) const;
    inline virtual void removeTranslationChannel() {
        _channels &= (unsigned char)~IG_MATH_TRANSFORM_TRANSLATION;
        _compressedTranslationList = 0;
    }
    inline virtual int getScaleCount() const { return 0; }
    inline virtual const igVec3f *getScale(int i) const { return 0; }
    inline virtual void removeScaleChannel() {}
    inline virtual long long getKeyframeTimeOffset() { return 0; }
    virtual long long getTimeAsLong(int index) const;
    inline virtual unsigned long long getDuration() { return _animationDuration; }
    virtual void configure(igTransformSequence1_5 *transSeq);
    inline virtual void setDuration(unsigned long long duration) { _animationDuration = duration; }
    virtual void getTranslation(int i, igVec3f &vec) const;
    virtual void constructInterpolatedTranslation(igVec3f &translation, int lowerBound, int upperBound, float ratio) const;
    virtual void constructInterpolatedQuaternion(igVec4f &interpolatedQuaternion, int lowerBound, int upperBound, float ratio) const;
    void setTimeAsLong(int i, long long time);
    void getQuaternion(int index, igVec4f &quat) const;
protected:
    void findKeyframe(long long partialCycleTime, int &lowerBoundKey, int &upperBoundKey, float &partialCycleFloat, float &cycleLengthFloat);
public:
    void computeKeyframe(bool &first, bool &last, int &lowerBoundKey, int &upperBoundKey, float &partialCycleFloat, float &cycleLengthFloat, long long time);
};
}
}

#endif
