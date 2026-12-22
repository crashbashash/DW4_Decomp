#ifndef DW4_SCENEGRAPH_IGSELFSHADOWSHADER_H
#define DW4_SCENEGRAPH_IGSELFSHADOWSHADER_H

#include "dw4/attrs/igColorAttr.h"
#include "dw4/attrs/igCopyRenderDestinationAttr.h"
#include "dw4/attrs/igLightAttr.h"
#include "dw4/attrs/igModelViewMatrixAttr.h"
#include "dw4/attrs/igProjectionMatrixAttr.h"
#include "dw4/attrs/igSetRenderDestinationAttr.h"
#include "dw4/attrs/igTexGenMatrixAttr.h"
#include "dw4/attrs/igTextureBindAttr.h"
#include "dw4/attrs/igTextureMatrixAttr.h"
#include "dw4/attrs/igViewportAttr.h"
#include "dw4/scenegraph/igGroup.h"
#include "dw4/maths/igMatrix44f.h"

namespace Gap {
namespace Sg {

/* A shader that casts the shadows of its casters on its own children: it renders the light's depth into a texture,
 * marks in the stencil buffer what lies behind it and darkens that. The game does not register the class and no kit
 * header has it; the names of its fields are from the game's GameCube version, which registers it. Those of the shared
 * attributes follow igProjectiveShadowShader's, and their classes are inferred from the calls made on them: nothing in the
 * game creates them. Nothing here reads the receivers, _shadowColorPixelConstant or _shadowEnvironmentColor; the class of the
 * last two is not known. */
class igSelfShadowShader : public igGroup {
public:
    IG_OBJECT_DEFINE(igSelfShadowShader)
    static igMetaField *k_inited;
    static igMetaField *k_lightPosition;
    static igMetaField *k_lightDirection;
    static igMetaField *k_cutoffAngle;
    static igMetaField *k_zNear;
    static igMetaField *k_zFar;
    static igMetaField *k_upVector;
    static igMetaField *k_shadowCasters;
    static igMetaField *k_shadowReceivers;
    static igMetaField *k_lightMVMAttr;
    static igMetaField *k_lightProjAttr;
    static igMetaField *k_viewToProjectedLightTextureMatrix;
    static igMetaField *k_depthTextureMatrix;
    static igMetaField *k_zBias;
    static igMetaField *k_shadowColor;
    static igMetaField *k_shadowTexW;
    static igMetaField *k_shadowTexH;
    static igMetaField *k_depthIndex;
    static igMetaField *k_updateDepthMap;
    static igMetaField *k_pShadowTexRD;
    static igMetaField *k_pSetShadowTexRD;
    static igMetaField *k_pShadowTex;
    static igMetaField *k_pShadowTexBind0;
    static igMetaField *k_pShadowTexBind1;
    static igMetaField *k_pShadowTexBind2;
    static igMetaField *k_shadowCopyBack;
    static igMetaField *k_shadowCopyBackImage;
    static igMetaField *k_shadowViewport;
    static igMetaField *k_shadowColorPixelConstant;
    static igMetaField *k_rampTexBind1;
    static igMetaField *k_shadowEnvironmentColor;
    static igMetaField *k_light;
    static igMetaField *k_depthToAlphaMatrix;
    static igMetaField *k_depthToAlphaMatrixBiased;
    static igMetaField *k_shadowColorAttr;
    static igMetaField *k_useOrthographic;
    static igMetaField *k_top;
    static igMetaField *k_bottom;
    static igMetaField *k_right;
    static igMetaField *k_left;
    static igMetaField *k_shadowInnerViewport;
    bool _inited;                                                                          /* +32 */
    igVec3f _lightPosition;                                                                /* +36 */
    igVec3f _lightDirection;                                                               /* +48 */
    float _cutoffAngle;                                                                    /* +60 */
    float _zNear;                                                                          /* +64 */
    float _zFar;                                                                           /* +68 */
    igVec3f _upVector;                                                                     /* +72 */
    igSmartPointer<igNodeList> _shadowCasters;                                             /* +84 */
    igSmartPointer<igNodeList> _shadowReceivers;                                           /* +88 */
    igSmartPointer<igModelViewMatrixAttr> _lightMVMAttr;                                   /* +92 */
    igSmartPointer<igProjectionMatrixAttr> _lightProjAttr;                                 /* +96 */
    igSmartPointer<igTextureMatrixAttr> _viewToProjectedLightTextureMatrix;                /* +100 */
    igSmartPointer<igTextureMatrixAttr> _depthTextureMatrix;                               /* +104 */
    float _zBias;                                                                          /* +108 */
    igVec4f _shadowColor;                                                                  /* +112 */
    int _shadowTexW;                                                                       /* +128 */
    int _shadowTexH;                                                                       /* +132 */
    int _depthIndex;                                                                       /* +136 */
    bool _updateDepthMap;                                                                  /* +140 */
    igSmartPointer<igRenderDestinationAttr> _pShadowTexRD;                                 /* +144 */
    igSmartPointer<igSetRenderDestinationAttr> _pSetShadowTexRD;                           /* +148 */
    igSmartPointer<igTextureAttr> _pShadowTex;                                             /* +152 */
    igSmartPointer<igTextureBindAttr> _pShadowTexBind0;                                    /* +156 */
    igSmartPointer<igTextureBindAttr> _pShadowTexBind1;                                    /* +160 */
    igSmartPointer<igTextureBindAttr> _pShadowTexBind2;                                    /* +164 */
    igSmartPointer<igCopyRenderDestinationAttr> _shadowCopyBack;                           /* +168 */
    igSmartPointer<igImage> _shadowCopyBackImage;                                          /* +172 */
    igSmartPointer<igViewportAttr> _shadowViewport;                                        /* +176 */
    igObject *_shadowColorPixelConstant;                                                   /* +180 */
    igSmartPointer<igTextureBindAttr> _rampTexBind1;                                       /* +184 */
    igObject *_shadowEnvironmentColor;                                                     /* +188 */
    igSmartPointer<igLightAttr> _light;                                                    /* +192 */
    igSmartPointer<igTexGenMatrixAttr> _depthToAlphaMatrix;                                /* +196 */
    igSmartPointer<igTexGenMatrixAttr> _depthToAlphaMatrixBiased;                          /* +200 */
    igSmartPointer<igColorAttr> _shadowColorAttr;                                          /* +204 */
    bool _useOrthographic;                                                                 /* +208 */
    float _top;                                                                            /* +212 */
    float _bottom;                                                                         /* +216 */
    float _right;                                                                          /* +220 */
    float _left;                                                                           /* +224 */
    igSmartPointer<igViewportAttr> _shadowInnerViewport;                                   /* +228 */

    void shade(igCommonTraversal *ct);
    void updateMatrices(const igMatrix44f &inverseViewMatrix);
    void setShadowColor(const igVec4f &color);

private:
    void initAttrs();
    static void initStaticAttrs();
    /* The functions of the two passes: casters without the effects of other shaders and lights, receivers with the
     * shaders that draw several passes left out. */
    static void initTraversalFunctions();

    static igTraversalFunctionList *_casterFunctions;
    static igTraversalFunctionList *_receiverFunctions;
    static igRenderDestinationAttr *_frameBufferRD;
    static igLightingStateAttr *_lightingDisable;
    static igClearAttr *_depthClear;
    static igTextureStateAttr *_pTexStage0On;
    static igTextureStateAttr *_pTexStage0Off;
    static igTextureStateAttr *_pTexStage1On;
    static igTextureStateAttr *_pTexStage2On;
    static igTextureStateAttr *_pTexStage3On;
    static igTextureStateAttr *_pTexStage4On;
    static igTextureFunctionAttr *_textureFunction0;
    static igClearAttr *_pOneClear;
    static igTextureCoordSourceAttr *_texgenCameraXYZ0;
    static igTextureMatrixStateAttr *_texGenMatrixEnable0;
    static igTextureMatrixStateAttr *_texGenMatrixEnable1;
    static igTextureMatrixStateAttr *_texGenMatrixEnable2;
    static igTextureMatrixStateAttr *_textureMatrixEnable0;
    static igTextureMatrixStateAttr *_textureMatrixEnable1;
    static igTextureMatrixStateAttr *_textureMatrixEnable2;
    static igColorMaskAttr *_colorMaskNone;
    static igColorMaskAttr *_colorMaskAlpha;
    static igColorMaskAttr *_colorMaskRGB;
    static igFogStateAttr *_fogDisable;
    static igGeometry *_quadGeom;
    static igProjectionMatrixAttr *_quadProjAttr;
    static igModelViewMatrixAttr *_quadMVMAttr;
    static igDepthStateAttr *_pDepthOff;
    static igDepthWriteStateAttr *_pDepthWriteOff;
    static igColorAttr *_opaqueBlack;
    static igCullFaceAttr *_cullFrontFaces;
    static igStencilFunctionAttr *_stencilFunction;
    static igStencilStateAttr *_stencilOn;
    static igBlendStateAttr *_pBlendOn;
    static igBlendFunctionAttr *_pBlendFunc;
};
}
}

#endif
