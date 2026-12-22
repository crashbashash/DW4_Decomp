#ifndef DW4_SCENEGRAPH_IGANIMATIONSEQUENCE_H
#define DW4_SCENEGRAPH_IGANIMATIONSEQUENCE_H

#include "dw4/scenegraph/igTransformSource.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Sg {
/* 8 bytes */
class igAnimationSequence : public igTransformSource {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igAnimationSequence)
    inline virtual bool evaluateRotation(float *quaternion, long long time, int *cachedLastTimeFrame, int flags) {
        igMatrix44f matrix(0);
        bool result = ((igTransformSource *)this)->getMatrix(matrix, time, cachedLastTimeFrame, flags);
        ((igQuaternionf *)quaternion)->setMatrix(matrix);
        return result;
    }
};
}
}

#endif
