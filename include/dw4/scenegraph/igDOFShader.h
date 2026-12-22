#ifndef DW4_IGDOFSHADER_H
#define DW4_IGDOFSHADER_H

#include "dw4/support/reflected.h"

namespace Gap {
namespace Sg {

/* Alchemy's depth of field shader (alchemy-kit_202309 igSg/igDOFShader.h): it draws its children in focus over a
 * blurred copy of what lies farther. The game does not register the class; the scene graph keeps its drawing code. */
class igDOFShader : public Gap::Sg::igGroup {
public:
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

/* The attributes and the quad of the blur. Nothing in the game creates them; they are named by what the drawing does
 * with them. */
extern Gap::Attrs::igProjectionMatrixAttr *g_depthOfFieldNearProjectionAttr;
extern Gap::Attrs::igProjectionMatrixAttr *g_depthOfFieldFarProjectionAttr;
extern Gap::Attrs::igClearAttr *g_depthOfFieldClearAttr;
extern Gap::Attrs::igAttr *g_depthOfFieldFarPassAttr0;
extern Gap::Attrs::igAttr *g_depthOfFieldFarPassAttr1;
extern Gap::Sg::igGeometry *g_depthOfFieldBlurQuad;
extern Gap::Attrs::igAttr *g_depthOfFieldBlurAttr0;
extern Gap::Attrs::igAttr *g_depthOfFieldBlurAttr1;
extern Gap::Attrs::igAttr *g_depthOfFieldBlurAttr2;
extern Gap::Attrs::igAttr *g_depthOfFieldFixedFunctionAttr;
extern Gap::Attrs::igAttr *g_depthOfFieldPixelShaderAttr;
extern Gap::Attrs::igAttr *g_depthOfFieldNearPassAttr0;
extern Gap::Attrs::igAttr *g_depthOfFieldBlurAttr3;
extern Gap::Attrs::igAttr *g_depthOfFieldNearPassAttr1;
extern Gap::Attrs::igAttr *g_depthOfFieldNearPassAttr2;
extern Gap::Attrs::igAttr *g_depthOfFieldBlurAttr4;
/* Whether isSupported has still to be asked, and its answer. */
extern bool g_depthOfFieldCheckSupport;
extern bool g_depthOfFieldSupported;

#endif
