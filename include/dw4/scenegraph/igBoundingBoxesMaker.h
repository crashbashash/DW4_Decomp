#ifndef DW4_SCENEGRAPH_IGBOUNDINGBOXESMAKER_H
#define DW4_SCENEGRAPH_IGBOUNDINGBOXESMAKER_H

#include "dw4/core/igObject.h"
#include "dw4/attrs/igGeometryAttr2.h"
#include "dw4/core/igMetaObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igObjectStringMap.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringObj.h"
#include "dw4/maths/igAABox.h"

namespace Gap {
namespace Sg {
/* Computes the bounds of everything below a node, at one time or over the whole animation. 40 bytes. */
class igBoundingBoxesMaker : public igObject {
public:
    long long _time;                               /* +8 */
    bool _useWholeAnimation;                       /* +16 */
    bool _setBoundingBoxes;                        /* +17 */
    char _pad18[2];
    igSmartPointer<igAABox> _skinnedBox;           /* +20 */
    igSmartPointer<igObjectStringMap> _bboxList;   /* +24 */
    bool _preserveActorBoxes;                      /* +28 */
    char _pad29[3];
    igSmartPointer<igStringObj> _exclusionList;    /* +32 */
    igSmartPointer<igMetaObjectList> _metaObjectList; /* +36 */
    IG_OBJECT_DEFINE(igBoundingBoxesMaker)
private:
    static igMetaField *k_time;
public:
    static igMetaField *k_useWholeAnimation;
    static igMetaField *k_setBoundingBoxes;
    static igMetaField *k_skinnedBox;
    static igMetaField *k_bboxList;
    static igMetaField *k_preserveActorBoxes;
    static igMetaField *k_exclusionList;
    static igMetaField *k_metaObjectList;
    inline void setPreserveActorBoxes(bool preserveActorBoxesParam) { _preserveActorBoxes = preserveActorBoxesParam; }
    inline void setExclusionList(igStringObj *exclusionListParam) { _exclusionList = exclusionListParam; }
    inline void setUseWholeAnimation() { _useWholeAnimation = true; }
    inline void setTime(long long time) { _useWholeAnimation = false; _time = time; }
    static bool extendByBoundsOfSubtree(igAABox *parentBox, igAABox *skinnedBox, igNode *node, igNode *parentNode, bool useWholeAnimation, bool updateBoundingBoxes, long long time);
    igAABox *getBoundingBox(igNode *node);
    void getBoundingBox(igNode *node, igAABox *result);
    static bool computeBound(igVolume *bound, igGeometryAttr *geometry);
    static bool computeBound(igVolume *bound, Gap::Attrs::igGeometryAttr2 *geometry);
    static bool extendByGeometry(igVolume *bound, igGeometry *geometry); /* our name */
    static bool extendByTransform(igAABox *bound, igTransform *transform, long long time); /* our name */
    static bool extendByTransformSequence(igAABox *bound, igTransformSource *source); /* our name */
};
}
}

#endif
