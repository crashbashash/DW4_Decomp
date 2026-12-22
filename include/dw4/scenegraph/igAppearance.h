#ifndef DW4_SCENEGRAPH_IGAPPEARANCE_H
#define DW4_SCENEGRAPH_IGAPPEARANCE_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringObjList.h"
#include "dw4/scenegraph/igModelViewMatrixBoneSelectList.h"
#include "dw4/scenegraph/igNodeList.h"
#include "dw4/scenegraph/igSg.h"
#include "dw4/scenegraph/igSkin.h"
#include "dw4/scenegraph/igSkinList.h"

namespace Gap {
namespace Sg {
/* What a figure looks like: a skin, further skins and graphs attached to bones, and replacements for named segments.
 * 32 bytes. */
class igAppearance : public igNamedObject {
public:
    igSmartPointer<igSkin> _skin;                  /* +12 */
    igSmartPointer<igSkinList> _attachedSkins;     /* +16 */
    igSmartPointer<igModelViewMatrixBoneSelectList> _attachedGraphs; /* +20 */
    igSmartPointer<igStringObjList> _segmentOverrideNameList; /* +24 */
    igSmartPointer<igNodeList> _segmentOverrideGraphList; /* +28 */
    IG_OBJECT_DEFINE(igAppearance)
private:
    static igMetaField *k_skin;
    static igMetaField *k_attachedSkins;
    static igMetaField *k_attachedGraphs;
    static igMetaField *k_segmentOverrideNameList;
    static igMetaField *k_segmentOverrideGraphList;
public:
    void attachGraph(igModelViewMatrixBoneSelect *graph);
    bool removeAttachedGraph(igModelViewMatrixBoneSelect *graph);
    IG_TRAVERSAL_RETURN traverse(igCommonTraversal *traversal);
};
}
}

#endif
