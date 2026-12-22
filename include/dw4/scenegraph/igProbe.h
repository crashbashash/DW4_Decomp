#ifndef DW4_SCENEGRAPH_IGPROBE_H
#define DW4_SCENEGRAPH_IGPROBE_H

#include "dw4/core/igObject.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igRay.h"
#include "dw4/maths/igRayList.h"
#include "dw4/maths/igVolume.h"

namespace Gap {
namespace Sg {
/* What an intersection traversal tests with: a volume and rays. 20 bytes. */
class igProbe : public igObject {
public:
    igSmartPointer<igVolume> _volume;              /* +8 */
    igSmartPointer<igRayList> _rays;               /* +12 */
    igSmartPointer<igIntList> _intersectFaceType;  /* +16 */
    IG_OBJECT_DEFINE(igProbe)
    static igMetaField *k_volume;
    static igMetaField *k_rays;
    static igMetaField *k_intersectFaceType;
    inline void appendRay(igRay *ray, igRay::ISET_SIDES whichFaces = igRay::FRONT_SIDE) {
        ((igObjectList *)_rays.p)->append((igObject *)ray);
        _intersectFaceType->append(whichFaces);
    }
};
}
}

#endif
