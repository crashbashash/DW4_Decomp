namespace Gap {
namespace Gfx {

void igPsx2DisableExt::setContext(igContext *context)
{
    _context = (igPsx2VisualContext *)context;
}
}
}

/* What the extension has switched off: the visual context's setters read these. */
unsigned char g_igPsx2DisableExt_lightingDisabled;

unsigned char g_igPsx2DisableExt_blendingDisabled;
unsigned char g_igPsx2DisableExt_vertexBlendingDisabled;
unsigned char g_igPsx2DisableExt_alphaTestDisabled;
unsigned char g_igPsx2DisableExt_clippingDisabled;
unsigned char g_igPsx2DisableExt_cullFaceDisabled;
unsigned char g_igPsx2DisableExt_depthTestDisabled;
unsigned char g_igPsx2DisableExt_fogDisabled;
unsigned char g_igPsx2DisableExt_matrixOptimizationDisabled;
unsigned char g_igPsx2DisableExt_particleRenderVu1Disabled;
unsigned char g_igPsx2DisableExt_vertexBlendingVu1Disabled;
unsigned char g_igPsx2DisableExt_textureDisabled;

namespace Gap {
namespace Gfx {

int igPsx2DisableExt::getDisableCapability(IG_GFX_DISABLE_STATE state)
{
    int disabled = -1;

    switch (state) {
    case IG_GFX_DISABLE_TEXTURE:
        disabled = g_igPsx2DisableExt_textureDisabled;
        break;
    case IG_GFX_DISABLE_LIGHTING:
        disabled = g_igPsx2DisableExt_lightingDisabled;
        break;
    case IG_GFX_DISABLE_BLENDING:
        disabled = g_igPsx2DisableExt_blendingDisabled;
        break;
    case IG_GFX_DISABLE_FOG:
        disabled = g_igPsx2DisableExt_fogDisabled;
        break;
    case IG_GFX_DISABLE_DEPTHTEST:
        disabled = g_igPsx2DisableExt_depthTestDisabled;
        break;
    case IG_GFX_DISABLE_VERTEXBLENDING:
        disabled = g_igPsx2DisableExt_vertexBlendingDisabled;
        break;
    case IG_GFX_DISABLE_ALPHATEST:
        disabled = g_igPsx2DisableExt_alphaTestDisabled;
        break;
    case IG_GFX_DISABLE_CLIPPING:
        disabled = g_igPsx2DisableExt_clippingDisabled;
        break;
    case IG_GFX_DISABLE_CULLFACE:
        disabled = g_igPsx2DisableExt_cullFaceDisabled;
        break;
    case IG_GFX_DISABLE_VERTEXBLENDING_VU1:
        disabled = g_igPsx2DisableExt_vertexBlendingVu1Disabled;
        break;
    case IG_GFX_DISABLE_MATRIX_OPTIMIZATION:
        disabled = g_igPsx2DisableExt_matrixOptimizationDisabled;
        break;
    case IG_GFX_DISABLE_PARTICLERENDER_VU1:
        disabled = g_igPsx2DisableExt_particleRenderVu1Disabled;
        break;
    }
    return disabled;
}

void igPsx2DisableExt::setDisableCapability(IG_GFX_DISABLE_STATE state, bool force)
{
    switch (state) {
    case IG_GFX_DISABLE_TEXTURE:
        g_igPsx2DisableExt_textureDisabled = force;
        break;
    case IG_GFX_DISABLE_LIGHTING:
        g_igPsx2DisableExt_lightingDisabled = force;
        break;
    case IG_GFX_DISABLE_BLENDING:
        g_igPsx2DisableExt_blendingDisabled = force;
        break;
    case IG_GFX_DISABLE_FOG:
        g_igPsx2DisableExt_fogDisabled = force;
        break;
    case IG_GFX_DISABLE_DEPTHTEST:
        g_igPsx2DisableExt_depthTestDisabled = force;
        break;
    case IG_GFX_DISABLE_VERTEXBLENDING:
        g_igPsx2DisableExt_vertexBlendingDisabled = force;
        break;
    case IG_GFX_DISABLE_ALPHATEST:
        g_igPsx2DisableExt_alphaTestDisabled = force;
        break;
    case IG_GFX_DISABLE_CLIPPING:
        g_igPsx2DisableExt_clippingDisabled = force;
        break;
    case IG_GFX_DISABLE_CULLFACE:
        g_igPsx2DisableExt_cullFaceDisabled = force;
        break;
    case IG_GFX_DISABLE_VERTEXBLENDING_VU1:
        g_igPsx2DisableExt_vertexBlendingVu1Disabled = force;
        break;
    case IG_GFX_DISABLE_MATRIX_OPTIMIZATION:
        g_igPsx2DisableExt_matrixOptimizationDisabled = force;
        break;
    case IG_GFX_DISABLE_PARTICLERENDER_VU1:
        g_igPsx2DisableExt_particleRenderVu1Disabled = force;
        break;
    }
}
}
}
