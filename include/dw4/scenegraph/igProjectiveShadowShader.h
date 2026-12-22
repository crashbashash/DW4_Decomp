#ifndef DW4_SCENEGRAPH_IGPROJECTIVESHADOWSHADER_H
#define DW4_SCENEGRAPH_IGPROJECTIVESHADOWSHADER_H

#include "dw4/scenegraph/igGroup.h"
#include "dw4/attrs/igColorAttr.h"
#include "dw4/attrs/igCopyRenderDestinationAttr.h"
#include "dw4/attrs/igGeometryAttr.h"
#include "dw4/attrs/igLightAttr.h"
#include "dw4/attrs/igModelViewMatrixAttr.h"
#include "dw4/attrs/igNonRefCountedAttrList.h"
#include "dw4/attrs/igProjectionMatrixAttr.h"
#include "dw4/attrs/igRenderDestinationAttr.h"
#include "dw4/attrs/igSetRenderDestinationAttr.h"
#include "dw4/attrs/igTextureAttr.h"
#include "dw4/attrs/igTextureBindAttr.h"
#include "dw4/attrs/igTextureMatrixAttr.h"
#include "dw4/attrs/igTextureUnloadAttr.h"
#include "dw4/attrs/igViewportAttr.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igImage.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/scenegraph/igGeometry.h"
#include "dw4/scenegraph/igNodeList.h"

struct igMatrix44f;

namespace Gap {
namespace Sg {
/* Draws the shadow of some nodes into a texture and projects it onto others. 240 bytes. */
class igProjectiveShadowShader : public igGroup {
public:
    igVec3f _lightPos;                             /* +32 */
    igVec3f _lightDir;                             /* +44 */
    float _cutoff;                                 /* +56 */
    igSmartPointer<igNodeList> _shadowCasters;     /* +60 */
    igSmartPointer<igNodeList> _shadowReceivers;   /* +64 */
    float _shadowFactor;                           /* +68 */
    int _shadowTexW;                               /* +72 */
    int _shadowTexH;                               /* +76 */
    float _shadowLightness;                        /* +80 */
    igSmartPointer<igNonRefCountedAttrList> _viewToProjectedLightTextureMatrixpAttrList; /* +84 */
    igSmartPointer<igModelViewMatrixAttr> _lightMVMAttr; /* +88 */
    igSmartPointer<igProjectionMatrixAttr> _lightProjAttr; /* +92 */
    igSmartPointer<igModelViewMatrixAttr> _blurMVMAttr; /* +96 */
    igSmartPointer<igProjectionMatrixAttr> _blurProjAttr; /* +100 */
    int _inited;                                   /* +104 */
    igSmartPointer<igGeometry> _quadsGeom;         /* +108 */
    igSmartPointer<igGeometryAttr> _unused;        /* +112 */
    igSmartPointer<igColorAttr> _shadowColor;      /* +116 */
    bool _blurState;                               /* +120 */
    char _pad121[3];
    float _zNear;                                  /* +124 */
    float _zFar;                                   /* +128 */
    igVec3f _upVector;                             /* +132 */
    igSmartPointer<igTextureMatrixAttr> _viewToProjectedLightTextureMatrix; /* +144 */
    bool _drawReceiver;                            /* +148 */
    bool _updateShadowMap;                         /* +149 */
    char _pad150[2];
    igSmartPointer<igRenderDestinationAttr> _pShadowTexRD; /* +152 */
    igSmartPointer<igSetRenderDestinationAttr> _pSetShadowTexRD; /* +156 */
    igSmartPointer<igTextureAttr> _pShadowTex;     /* +160 */
    igSmartPointer<igTextureBindAttr> _pShadowTexBind; /* +164 */
    igSmartPointer<igRenderDestinationAttr> _pBlurTexRD; /* +168 */
    igSmartPointer<igSetRenderDestinationAttr> _pSetBlurTexRD; /* +172 */
    igSmartPointer<igTextureAttr> _pBlurTex;       /* +176 */
    igSmartPointer<igTextureBindAttr> _pBlurTexBind; /* +180 */
    igSmartPointer<igCopyRenderDestinationAttr> _shadowCopyBack; /* +184 */
    igSmartPointer<igImage> _shadowCopyBackImage;  /* +188 */
    igSmartPointer<igViewportAttr> _shadowViewport; /* +192 */
    igSmartPointer<igViewportAttr> _shadowInnerViewport; /* +196 */
    igSmartPointer<igLightAttr> _light;            /* +200 */
    igSmartPointer<igTextureBindAttr> _pShadowTexBind1; /* +204 */
    bool _useOrthographic;                         /* +208 */
    char _pad209[3];
    float _top;                                    /* +212 */
    float _bottom;                                 /* +216 */
    float _right;                                  /* +220 */
    float _left;                                   /* +224 */
    igSmartPointer<igTextureUnloadAttr> _unloadShadowTexRD; /* +228 */
    igSmartPointer<igTextureUnloadAttr> _unloadBlurTexRD; /* +232 */
    bool _releaseRenderDestinationAfterDraw;       /* +236 */
    bool _useShadowFactor;                         /* +237 */
    char _pad238[2];
    IG_OBJECT_DEFINE(igProjectiveShadowShader)
private:
    static igMetaField *k_lightPos;
    static igMetaField *k_lightDir;
    static igMetaField *k_cutoff;
    static igMetaField *k_shadowCasters;
    static igMetaField *k_shadowReceivers;
    static igMetaField *k_shadowFactor;
    static igMetaField *k_shadowTexW;
    static igMetaField *k_shadowTexH;
    static igMetaField *k_shadowLightness;
    static igMetaField *k_viewToProjectedLightTextureMatrixpAttrList;
    static igMetaField *k_lightMVMAttr;
    static igMetaField *k_lightProjAttr;
    static igMetaField *k_blurMVMAttr;
    static igMetaField *k_blurProjAttr;
    static igMetaField *k_inited;
    static igMetaField *k_quadsGeom;
    static igMetaField *k_unused;
    static igMetaField *k_shadowColor;
    static igMetaField *k_blurState;
    static igMetaField *k_zNear;
    static igMetaField *k_zFar;
    static igMetaField *k_upVector;
    static igMetaField *k_viewToProjectedLightTextureMatrix;
    static igMetaField *k_drawReceiver;
    static igMetaField *k_updateShadowMap;
    static igMetaField *k_pShadowTexRD;
    static igMetaField *k_pSetShadowTexRD;
    static igMetaField *k_pShadowTex;
    static igMetaField *k_pShadowTexBind;
    static igMetaField *k_pBlurTexRD;
    static igMetaField *k_pSetBlurTexRD;
    static igMetaField *k_pBlurTex;
    static igMetaField *k_pBlurTexBind;
    static igMetaField *k_shadowCopyBack;
    static igMetaField *k_shadowCopyBackImage;
    static igMetaField *k_shadowViewport;
    static igMetaField *k_shadowInnerViewport;
    static igMetaField *k_light;
    static igMetaField *k_pShadowTexBind1;
    static igMetaField *k_useOrthographic;
    static igMetaField *k_top;
    static igMetaField *k_bottom;
    static igMetaField *k_right;
    static igMetaField *k_left;
    static igMetaField *k_unloadShadowTexRD;
    static igMetaField *k_unloadBlurTexRD;
    static igMetaField *k_releaseRenderDestinationAfterDraw;
    static igMetaField *k_useShadowFactor;
public:
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
    virtual void postFileRead();
    virtual void reset();
private:
    static igRenderDestinationAttr *_frameBufferRD;
public:
    static igTextureStateAttr *_pTexStage0On;
    static igTextureStateAttr *_pTexStage1On;
    static igTextureStateAttr *_pTexStage0Off;
    static igBlendFunctionAttr *_pBlendFunc;
    static igBlendFunctionAttr *_pBlendAdd;
    static igBlendStateAttr *_pBlendOn;
    static igBlendStateAttr *_pBlendOff;
    static igLightingStateAttr *_lightingDisable;
    static igAlphaFunctionAttr *_pAlphaFuncGreater;
    static igAlphaStateAttr *_pAlphaOn;
    static igClearAttr *_pOneClear;
    static igClearAttr *_pZeroClear;
    static igClearAttr *_frameBufferClear;
    static igDepthStateAttr *_pDepthOff;
    static igTextureCoordSourceAttr *_texgenCameraXYZ0;
    static igTextureCoordSourceAttr *_texgenCameraXYZ1;
    static igTextureFunctionAttr *_textureFunctionModulate0;
    static igTextureFunctionAttr *_textureFunctionModulate1;
    static igTextureMatrixStateAttr *_textureMatrixEnable0;
    static igTextureMatrixStateAttr *_textureMatrixEnable1;
    static igAlphaStateAttr *_pAlphaOff;
    static igTextureBindAttr *_whiteTexBind; /* our name */
    static void createStatics();
    static void destructStatics();
    static void initStaticAttrs();
    void initAttrs();
    inline igTextureFunctionAttr *getShadowTextureFunctionAttr() { return _textureFunctionModulate0; }
    inline void initializeInternalState() { if (_inited == false) { initStaticAttrs(); initAttrs(); _inited = true; } }
    void shade(igCommonTraversal *pCT);
    void shadeAlphaBlend(igCommonTraversal *pCT);
    igTextureBindAttr *updateShadowMapAlphaBlend(igCommonTraversal *ct);
    void releaseResource(igCommonTraversal *ct);
    void updateMatrices(const igMatrix44f &inverseViewMatrix);
    void dispatchCasters(igCommonTraversal *ct);
    void dispatchReceivers(igCommonTraversal *ct);
    void computeViewToProjectedLight(const igMatrix44f &inverseViewMatrix, const igMatrix44f &lightView, const igMatrix44f &lightProj, igMatrix44f &result);
};
}
}

#endif
