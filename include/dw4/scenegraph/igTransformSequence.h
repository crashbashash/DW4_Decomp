#ifndef DW4_SCENEGRAPH_IGTRANSFORMSEQUENCE_H
#define DW4_SCENEGRAPH_IGTRANSFORMSEQUENCE_H

#include "dw4/core/igDoubleList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/datapump/igUtils.h"
#include "dw4/maths/igMath.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igQuaternionf.h"
#include "dw4/maths/igQuaternionfList.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igVec3fList.h"
#include "dw4/scenegraph/igTransformSource.h"

class igVec4f;
struct igMatrix44f;

namespace Gap {
namespace Sg {
/* A motion as key frames of translation, rotation and scale. 56 bytes. */
class igTransformSequence : public igTransformSource {
public:
    /* Only its description uses it; the fields have IG_UTILS_PLAY_MODE. */
    enum PLAY_MODE { REPEAT, CLAMP, BOUNCE, LOOP };
    igSmartPointer<igVec3fList> _xlateList;        /* +8 */
    igSmartPointer<igQuaternionfList> _quatList;   /* +12 */
    igSmartPointer<igVec3fList> _scaleList;        /* +16 */
    igSmartPointer<igDoubleList> _timeList;        /* +20 */
    double _startTime;                             /* +24 */
    bool _uniformTimeEnabled;                      /* +32 */
    char _pad33[3];
    IG_UTILS_PLAY_MODE _playMode;                  /* +36 */
    int _lastTime;                                 /* +40 */
    igVec3f _centerOfRotation;                     /* +44 */
    IG_ABSTRACT_OBJECT_DEFINE(igTransformSequence)
    static igMetaEnum *getPLAY_MODEMetaEnum();
    static igMetaEnum *PLAY_MODE_Meta;
protected:
    static igMetaField *k_xlateList;
public:
    static igMetaField *k_quatList;
    static igMetaField *k_scaleList;
    static igMetaField *k_timeList;
    static igMetaField *k_startTime;
    static igMetaField *k_uniformTimeEnabled;
    static igMetaField *k_playMode;
    static igMetaField *k_lastTime;
    static igMetaField *k_centerOfRotation;
    virtual void setMatrix(int i, const igMatrix44f *matrix);
    virtual void getMatrix(int i, igMatrix44f *matrix) const;
    inline virtual bool getMatrix(igMatrix44f &matrix, long long time, int *cachedLastTimeFrame, int flags) { return ((igTransformSource *)this)->getMatrix(matrix, time); }
    inline virtual bool evaluateRotation(float *quaternion, long long time, int *cachedLastTimeFrame, int flags) {
        igMatrix44f matrix(0);
        bool result = ((igTransformSource *)this)->getMatrix(matrix, time, cachedLastTimeFrame, flags);
        ((igQuaternionf *)quaternion)->setMatrix(matrix);
        return result;
    }
    virtual void removeKeyFrame(int n) = 0;
    virtual void insertKeyFrame(int index) = 0;
    virtual void setKeyFrameCount(int n) = 0;
    virtual int getKeyFrameCount() const = 0;
    virtual void setTranslation(int i, const igVec3f *xlate) = 0;
    virtual int getTranslationCount() const = 0;
    virtual const igVec3f *getTranslation(int i) const = 0;
    virtual igVec3fList *getTranslationList() = 0;
    virtual void setQuaternion(int i, const igVec4f *q) = 0;
    virtual const igVec4f *getQuaternion(int i) const = 0;
    inline virtual igQuaternionfList *getQuaternionList() { return _quatList; }
    virtual void setEulerRotation(int i, const igVec3f *euler) = 0;
    virtual const igVec3f *getEulerRotation(int i) const = 0;
    virtual void setScale(int i, const igVec3f *scale) = 0;
    virtual const igVec3f *getScale(int i) const = 0;
    inline virtual igVec3fList *getScaleList() { return _scaleList; }
    inline virtual void setUniformTimeState(bool enabled) { _uniformTimeEnabled = enabled; }
    inline virtual bool getRotation(float *quaternion, long long time) { return ((igTransformSource *)this)->evaluateRotation(quaternion, time); }
    inline virtual bool getRotationAndTranslation(float *quaternion, float *translation, long long time) { return ((igTransformSource *)this)->evaluateRotationAndTranslation(quaternion, translation, time); } /* our name */
    virtual void setTimeAsLong(int i, long long time) = 0;
    virtual long long getTimeAsLong(int i) const = 0;
    virtual void setInterpolationMethod(IG_MATH_TRANSFORM channel, IG_MATH_INTERPOLATION method) = 0;
    virtual void setComponentChannels(unsigned char channels) = 0;
    virtual IG_MATH_INTERPOLATION getInterpolationMethod(IG_MATH_TRANSFORM channel) const = 0;
    virtual unsigned char getComponentChannels() const = 0;
    virtual void setInterpolationData(int index, IG_MATH_TRANSFORM channel, const igVec3f *bezierControlPoint1, const igVec3f *bezierControlPoint2) = 0;
    virtual void setKeyFrameTimeOffset(long long keyframeTimeOffset) = 0;
    virtual long long getKeyFrameTimeOffset() const = 0;
    virtual void setDuration(long long duration) = 0;
    virtual long long getDuration() = 0;
    virtual bool isTransformable() const;
    virtual void transform(const igMatrix44f &matrix);
    inline virtual void reset() { _lastTime = 1; }
};
}
}

#endif
