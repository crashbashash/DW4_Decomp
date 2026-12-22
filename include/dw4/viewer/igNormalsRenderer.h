#ifndef DW4_VIEWER_IGNORMALSRENDERER_H
#define DW4_VIEWER_IGNORMALSRENDERER_H

#include "dw4/gui/igRenderer.h"
#include "dw4/attrs/igAttrList.h"
#include "dw4/attrs/igColorAttr.h"
#include "dw4/attrs/igGeometryAttrList.h"
#include "dw4/attrs/igModelViewMatrixAttr.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igGraphPath.h"
#include "dw4/viewer/igViewerParameters.h"

namespace Gap {
namespace Viewer {
/* For drawing the normals of geometry; in this build it draws nothing. 48 bytes. */
class igNormalsRenderer : public igRenderer {
public:
    igSmartPointer<igViewerParameters> _parameters; /* +12 */
    igSmartPointer<igAttrList> _attrList;          /* +16 */
    igSmartPointer<igAttrList> _defaultAttrList;   /* +20 */
    igSmartPointer<igModelViewMatrixAttr> _modelViewAttr; /* +24 */
    igSmartPointer<igColorAttr> _colorAttr;        /* +28 */
    igSmartPointer<igGeometryAttrList> _normals;   /* +32 */
    bool _invalidStoredNormals;                    /* +36 */
    char _pad37[3];
    igSmartPointer<igGraphPath> _path;             /* +40 */
    bool _draw;                                    /* +44 */
    char _pad45[3];
    IG_OBJECT_DEFINE(igNormalsRenderer)
private:
    static igMetaField *k_parameters;
public:
    static igMetaField *k_attrList;
    static igMetaField *k_defaultAttrList;
    static igMetaField *k_modelViewAttr;
    static igMetaField *k_colorAttr;
    static igMetaField *k_normals;
    static igMetaField *k_invalidStoredNormals;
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
