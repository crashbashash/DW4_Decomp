#ifndef DW4_VIEWER_IGBOUNDINGBOXRENDERER_H
#define DW4_VIEWER_IGBOUNDINGBOXRENDERER_H

#include "dw4/gui/igRenderer.h"
#include "dw4/attrs/igAttrList.h"
#include "dw4/attrs/igDisplayListAttr.h"
#include "dw4/attrs/igGeometryAttr.h"
#include "dw4/attrs/igModelViewMatrixAttr.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igGraphPath.h"
#include "dw4/viewer/igViewerParameters.h"

namespace Gap {
namespace Viewer {
/* For drawing a bounding box; in this build it draws nothing. 44 bytes. */
class igBoundingBoxRenderer : public igRenderer {
public:
    igSmartPointer<igViewerParameters> _parameters; /* +12 */
    igSmartPointer<igDisplayListAttr> _displayList; /* +16 */
    igSmartPointer<igAttrList> _attrList;          /* +20 */
    igSmartPointer<igModelViewMatrixAttr> _modelViewAttr; /* +24 */
    igSmartPointer<igGeometryAttr> _box;           /* +28 */
    igSmartPointer<igGeometryAttr> _border;        /* +32 */
    igSmartPointer<igGraphPath> _path;             /* +36 */
    bool _draw;                                    /* +40 */
    char _pad41[3];
    IG_OBJECT_DEFINE(igBoundingBoxRenderer)
private:
    static igMetaField *k_parameters;
public:
    static igMetaField *k_displayList;
    static igMetaField *k_attrList;
    static igMetaField *k_modelViewAttr;
    static igMetaField *k_box;
    static igMetaField *k_border;
    static igMetaField *k_path;
    static igMetaField *k_draw;
    virtual void traverse();
    virtual void initializeDrawing();
    virtual void terminateDrawing();
    virtual void draw();
    inline void setParameters(igViewerParameters *parameters) { _parameters = parameters; }
};
}
}

#endif
