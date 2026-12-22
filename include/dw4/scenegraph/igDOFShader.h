#ifndef DW4_SCENEGRAPH_IGDOFSHADER_H
#define DW4_SCENEGRAPH_IGDOFSHADER_H

#include "dw4/scenegraph/igGroup.h"

namespace Gap {
namespace Sg {

/* Alchemy's depth of field shader (alchemy-kit_202309 igSg/igDOFShader.h): it draws its children in focus over a
 * blurred copy of what lies farther. The game does not register the class; the scene graph keeps its drawing code. */
class igDOFShader : public igGroup {
public:
    static igMetaObject *_Meta;
    static inline igMetaObject *getClassMeta() { return _Meta; }
    bool _bEnabled;                                                                        /* +32 */
    float _fBlurriness;                                                                    /* +36 */
    float _fFocusRange;                                                                    /* +40 */
    float _fHFOV;                                                                          /* +44 */
    float _fVFOV;                                                                          /* +48 */
    float _fNearClip;                                                                      /* +52 */
    float _fFarClip;                                                                       /* +56 */
    float _fAspectRatio;                                                                   /* +60 */
    bool _bChanged;                                                                        /* +64 */

    void updateProjections();
    void shade(igCommonTraversal *ct);
    /* Whether the hardware can blur; this version of the library never can. */
    bool isSupported(igCapabilityManager *capabilityManager);
};
}
}

/* The attributes and the quad the far part is drawn with. Nothing in this version of the game creates them; the GameCube version
 * does, and the Xbox version sets their values too: their classes and uses are from there. */
extern igProjectionMatrixAttr *g_depthOfFieldNearProjectionAttr;
extern igProjectionMatrixAttr *g_depthOfFieldFarProjectionAttr;
extern igClearAttr *g_depthOfFieldClearAttr;
extern igRenderDestinationAttr *g_depthOfFieldFarRenderDestinationAttr;
extern igSetRenderDestinationAttr *g_depthOfFieldSetFarRenderDestinationAttr;
extern igGeometry *g_depthOfFieldQuad;
extern igTextureStateAttr *g_depthOfFieldTextureStateAttr;
extern igTextureCoordSourceAttr *g_depthOfFieldTextureCoordSourceAttr;
extern igTextureFunctionAttr *g_depthOfFieldTextureFunctionAttr;
extern igTextureBindAttr *g_depthOfFieldFarTextureBindAttr;
extern igTextureBindAttr *g_depthOfFieldBlurredTextureBindAttr;
extern igProjectionMatrixAttr *g_depthOfFieldQuadProjectionAttr;
extern igDepthStateAttr *g_depthOfFieldDepthStateAttr;
extern igAlphaStateAttr *g_depthOfFieldAlphaStateAttr;
extern igModelViewMatrixAttr *g_depthOfFieldQuadModelViewAttr;
extern igLightingStateAttr *g_depthOfFieldLightingStateAttr;
/* Whether isSupported has still to be asked, and its answer. */
extern bool g_depthOfFieldCheckSupport;
extern bool g_depthOfFieldSupported;

#endif
