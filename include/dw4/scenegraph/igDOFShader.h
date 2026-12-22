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

/* The attributes and the quad of the blur. Nothing in the game creates them; they are named by what the drawing does
 * with them. */
extern igProjectionMatrixAttr *g_depthOfFieldNearProjectionAttr;
extern igProjectionMatrixAttr *g_depthOfFieldFarProjectionAttr;
extern igClearAttr *g_depthOfFieldClearAttr;
extern igAttr *g_depthOfFieldFarPassAttr0;
extern igAttr *g_depthOfFieldFarPassAttr1;
extern igGeometry *g_depthOfFieldBlurQuad;
extern igAttr *g_depthOfFieldBlurAttr0;
extern igAttr *g_depthOfFieldBlurAttr1;
extern igAttr *g_depthOfFieldBlurAttr2;
extern igAttr *g_depthOfFieldFixedFunctionAttr;
extern igAttr *g_depthOfFieldPixelShaderAttr;
extern igAttr *g_depthOfFieldBlurPassAttr0;
extern igAttr *g_depthOfFieldBlurAttr3;
extern igAttr *g_depthOfFieldBlurPassAttr1;
extern igAttr *g_depthOfFieldBlurPassAttr2;
extern igAttr *g_depthOfFieldBlurAttr4;
/* Whether isSupported has still to be asked, and its answer. */
extern bool g_depthOfFieldCheckSupport;
extern bool g_depthOfFieldSupported;

#endif
