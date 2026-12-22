#ifndef DW4_SCENEGRAPH_IGBILLBOARD_H
#define DW4_SCENEGRAPH_IGBILLBOARD_H

#include "dw4/scenegraph/igGroup.h"
#include "dw4/attrs/igModelViewMatrixAttr.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec3f.h"

struct igMatrix44f;

namespace Gap {
namespace Sg {
/* A group that turns to the camera, about an axis or about a point. 64 bytes. */
class igBillboard : public igGroup {
public:
    enum Mode { ABOUT_UP, ABOUT_AXIS, ABOUT_POINT_WORLD_UP, ABOUT_POINT_EYE_UP };
    int _mode;                                     /* +32 */
    igVec3f _axis;                                 /* +36 */
    igVec3f _origin;                               /* +48 */
    igSmartPointer<igModelViewMatrixAttr> _mvm;    /* +60 */
    IG_OBJECT_DEFINE(igBillboard)
private:
    static igMetaField *k_mode;
public:
    static igMetaField *k_axis;
    static igMetaField *k_origin;
    static igMetaField *k_mvm;
    void computeTransform(igMatrix44f *result, const igMatrix44f *modelMat, const igMatrix44f *viewMatInv);
    inline virtual bool isTransformable() const { return false; }
};
}
}

#endif
