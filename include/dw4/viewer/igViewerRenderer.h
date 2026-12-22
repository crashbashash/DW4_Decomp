#ifndef DW4_VIEWER_IGVIEWERRENDERER_H
#define DW4_VIEWER_IGVIEWERRENDERER_H

#include "dw4/gui/igRenderer.h"
#include "dw4/attrs/igAlphaStateAttr.h"
#include "dw4/attrs/igCullFaceAttr.h"
#include "dw4/attrs/igDisplayListAttr.h"
#include "dw4/attrs/igLightAttr.h"
#include "dw4/attrs/igLightList.h"
#include "dw4/attrs/igLightStateAttr.h"
#include "dw4/attrs/igLightStateAttrList.h"
#include "dw4/attrs/igLightingStateAttr.h"
#include "dw4/attrs/igPolygonModeAttr.h"
#include "dw4/attrs/igShadeModelAttr.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igDisableExt.h"
#include "dw4/scenegraph/igAttrSet.h"
#include "dw4/scenegraph/igCommonTraversal.h"
#include "dw4/scenegraph/igLightSet.h"
#include "dw4/scenegraph/igOverrideAttrSet.h"
#include "dw4/scenegraph/igTransform.h"
#include "dw4/viewer/igViewerParameters.h"

namespace Gap {
namespace Viewer {
/* Draws the scene with the viewer's settings. 92 bytes. */
class igViewerRenderer : public igRenderer {
public:
    igSmartPointer<igViewerParameters> _parameters; /* +12 */
    igSmartPointer<igCullFaceAttr> _backFaceCullingAttr; /* +16 */
    igSmartPointer<igAlphaStateAttr> _alphaTestAttr; /* +20 */
    igSmartPointer<igShadeModelAttr> _shadeModelAttr; /* +24 */
    igSmartPointer<igPolygonModeAttr> _polygonModeAttr; /* +28 */
    igSmartPointer<igLightingStateAttr> _lightingAttr; /* +32 */
    igSmartPointer<igLightAttr> _headlightAttr;    /* +36 */
    igSmartPointer<igLightStateAttr> _headlightStateAttr; /* +40 */
    igSmartPointer<igAttrSet> _attrSet;            /* +44 */
    igSmartPointer<igOverrideAttrSet> _attrSetOverride; /* +48 */
    igSmartPointer<igTransform> _headlightTransform; /* +52 */
    igSmartPointer<igLightSet> _headlightSet;      /* +56 */
    igSmartPointer<igLightList> _lightList;        /* +60 */
    igSmartPointer<igLightStateAttrList> _lightStateList; /* +64 */
    bool _lightingState;                           /* +68 */
    char _pad69[3];
    igSmartPointer<igCommonTraversal> _lightTraversal; /* +72 */
    igSmartPointer<igDisplayListAttr> _lightOutput; /* +76 */
    igSmartPointer<igCommonTraversal> _sceneTraversal; /* +80 */
    igSmartPointer<igDisplayListAttr> _sceneOutput; /* +84 */
    igSmartPointer<igDisableExt> _disableExtension; /* +88 */
    IG_OBJECT_DEFINE(igViewerRenderer)
    inline igCommonTraversal *getSceneTraversal() const { return _sceneTraversal; }
    inline igDisplayListAttr *getSceneOutput() const { return _sceneOutput; }
    static igMetaField *k_parameters;
    static igMetaField *k_backFaceCullingAttr;
    static igMetaField *k_alphaTestAttr;
    static igMetaField *k_shadeModelAttr;
    static igMetaField *k_polygonModeAttr;
    static igMetaField *k_lightingAttr;
    static igMetaField *k_headlightAttr;
    static igMetaField *k_headlightStateAttr;
    static igMetaField *k_attrSet;
    static igMetaField *k_attrSetOverride;
    static igMetaField *k_headlightTransform;
    static igMetaField *k_headlightSet;
    static igMetaField *k_lightList;
    static igMetaField *k_lightStateList;
    static igMetaField *k_lightingState;
    static igMetaField *k_lightTraversal;
    static igMetaField *k_lightOutput;
    static igMetaField *k_sceneTraversal;
    static igMetaField *k_sceneOutput;
    static igMetaField *k_disableExtension;
    virtual void userResetFields(bool resetPersistent);
    virtual void initializeDrawing();
    virtual void terminateDrawing();
    virtual void traverse();
    virtual void draw();
    void resetParameters();
    void updatePerspective();
    void updateViewMatrix();
    void updateSorterParameters();
    void updateLightState();
    void updateLocalAttrs();
    void updateScene();
    void viewportResized(igMessage *message);
    void findLights(igNode *node);
    void pushLightStates();
    void popLightStates();
    void updateAttr(igAttr *attribute);
    void setOverride(igAttr *attr, bool override_);
    inline void setParameters(igViewerParameters *parameters) { _parameters = parameters; }
};
}
}

#endif
