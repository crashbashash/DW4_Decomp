#ifndef DW4_SCENEGRAPH_IGTRANSFORMRECORDER_H
#define DW4_SCENEGRAPH_IGTRANSFORMRECORDER_H

#include "dw4/scenegraph/igGroup.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMatrix44f.h"

namespace Gap {
namespace Sg {
/* Notes the matrices in force where it stands, each time it is drawn. 160 bytes. */
class igTransformRecorder : public igGroup {
public:
    igMatrix44f _m;                                /* +32 */
    igMatrix44f _mvm;                              /* +96 */
    IG_OBJECT_DEFINE(igTransformRecorder)
    static igMetaField *k_m;
private:
    static igMetaField *k_mvm;
public:
    inline virtual void setMatrix(const igMatrix44f *matrix) { _m = *matrix; }
    inline virtual void setMvmMatrix(const igMatrix44f *matrix) { _mvm = *matrix; }
    inline igMatrix44f *getMatrix() { return &_m; }
    inline const igMatrix44f *getMatrix() const { return &_m; }
    inline igMatrix44f *getMvm() { return &_mvm; }
    inline const igMatrix44f *getMvm() const { return &_mvm; }
};
}
}

#endif
