#ifndef DW4_SCENEGRAPH_IGTRANSFORMSOURCE_H
#define DW4_SCENEGRAPH_IGTRANSFORMSOURCE_H

#include "dw4/maths/igQuaternionf.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMatrix44f.h"

struct igMatrix44f;
namespace Gap {
namespace Sg {
/* Where a moving transform gets its matrix from, by the time. 8 bytes. */
class igTransformSource : public igObject {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igTransformSource)
    virtual bool getMatrix(igMatrix44f &matrix, long long time) = 0;
    inline virtual bool getMatrix(igMatrix44f &matrix, long long time, int *cachedLastTimeFrame, int flags) { return getMatrix(matrix, time); }
    virtual bool evaluateRotation(float *quaternion, long long time) = 0; /* our name */
    virtual bool evaluateRotation(float *quaternion, long long time, int *cachedLastTimeFrame, int flags) = 0; /* our name */
    virtual bool evaluateRotationAndTranslation(float *quaternion, float *translation, long long time) = 0; /* our name */
    inline virtual bool evaluateRotationAndTranslation(float *quaternion, float *translation, long long time, int *cachedLastTimeFrame, int flags) { /* our name */
        igMatrix44f matrix(0);
        bool result = getMatrix(matrix, time, cachedLastTimeFrame, flags);
        ((igQuaternionf *)quaternion)->setMatrix(matrix);
        matrix.getTranslation(*(igVec3f *)translation);
        return result;
    }
    inline virtual bool isTransformable() const { return false; }
    inline virtual void transform(const igMatrix44f &matrix) { }
    inline virtual long long getFirstFrameTime() { return 0; }
    inline virtual long long getLastFrameTime() { return 0; }
    inline virtual void reset() { }
};
}
}

extern "C" {

unsigned int getCycleTime(long long time, long long cycleTime, long long *deltaTime);

}

#endif
