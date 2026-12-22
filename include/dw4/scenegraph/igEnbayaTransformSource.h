#ifndef DW4_SCENEGRAPH_IGENBAYATRANSFORMSOURCE_H
#define DW4_SCENEGRAPH_IGENBAYATRANSFORMSOURCE_H

#include "dw4/scenegraph/igTransformSource.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igEnbayaAnimationSource.h"

struct igMatrix44f;

namespace Gap {
namespace Sg {
/* One track of an Enbaya animation. 16 bytes. */
class igEnbayaTransformSource : public igTransformSource {
public:
    int _trackId;                                  /* +8 */
    igSmartPointer<igEnbayaAnimationSource> _enbayaAnimationSource; /* +12 */
    IG_OBJECT_DEFINE(igEnbayaTransformSource)
private:
    static igMetaField *k_trackId;
public:
    static igMetaField *k_enbayaAnimationSource;
    inline void setTrackId(int trackIdParam) { _trackId = trackIdParam; }
    inline int getTrackId() const { return _trackId; }
    inline void setEnbayaAnimationSource(igEnbayaAnimationSource *enbayaAnimationSourceParam) { _enbayaAnimationSource = enbayaAnimationSourceParam; }
    inline igEnbayaAnimationSource *getEnbayaAnimationSource() const { return _enbayaAnimationSource; }
    virtual bool getMatrix(igMatrix44f &matrix, long long time);
    virtual bool getMatrix(igMatrix44f &matrix, long long time, int *cachedLastTimeFrame, int flags);
    virtual bool evaluateRotation(float *quaternion, long long time);
    virtual bool evaluateRotation(float *quaternion, long long time, int *cachedLastTimeFrame, int flags);
    virtual bool evaluateRotationAndTranslation(float *quaternion, float *translation, long long time);
    virtual bool evaluateRotationAndTranslation(float *quaternion, float *translation, long long time, int *cachedLastTimeFrame, int flags);
    virtual long long getFirstFrameTime();
    virtual long long getLastFrameTime();
};
}
}

#endif
