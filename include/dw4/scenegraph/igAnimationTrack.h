#ifndef DW4_SCENEGRAPH_IGANIMATIONTRACK_H
#define DW4_SCENEGRAPH_IGANIMATIONTRACK_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igVec4f.h"
#include "dw4/scenegraph/igTransformSource.h"

namespace Gap {
namespace Sg {
/* The motion of one bone: a source of transforms, and the values that stay the same without one. 44 bytes. */
class igAnimationTrack : public igNamedObject {
public:
    igSmartPointer<igTransformSource> _source;     /* +12 */
    igVec4f _constantQuaternion;                   /* +16 */
    igVec3f _constantTranslation;                  /* +32 */
    IG_OBJECT_DEFINE(igAnimationTrack)
    static igMetaField *k_source;
    static igMetaField *k_constantQuaternion;
    static igMetaField *k_constantTranslation;
    inline void setSource(igTransformSource *sourceParam) { _source = sourceParam; }
    inline igTransformSource *getSource() const { return _source; }
    inline igVec4f *getConstantQuaternion() { return &_constantQuaternion; }
    inline void setConstantQuaternion(igVec4f *quaternion) { _constantQuaternion = *quaternion; }
    inline igVec3f *getConstantTranslation() { return &_constantTranslation; }
    inline void setConstantTranslation(const igVec3f *translation) { _constantTranslation = *translation; }
};
}
}

#endif
