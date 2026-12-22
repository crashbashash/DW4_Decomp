#ifndef DW4_IGPSX2STATETABLES_H
#define DW4_IGPSX2STATETABLES_H

#include "dw4/gfx/Psx2BlendEquation.h"

/* The p2 renderer's value for each value of an Alchemy state, by the state's enumeration. */
extern "C" {
extern int g_p2AlphaTests[8];                /* IG_GFX_ALPHA_FUNCTION: p2SetAlphaTest's method */
extern int g_p2ColorScalerStates[3];
extern int g_p2ShadingModes[2];              /* IG_GFX_SHADING_MODE: 1 flat, 2 smooth */
extern int g_p2CullFaceCapabilities[2];      /* IG_GFX_CULL_FACE_MODE: the capability that culls the side */
extern int g_p2DepthFunctions[8];
extern int g_p2FogModes[3];                  /* IG_GFX_FOG_MODE */
extern int g_p2DisplayListModes[2];          /* the render-list mode: p2BeginDisplayList's mode */

/* For each source blend function (IG_GFX_BLENDING_FUNCTION), the rows of its destination functions, 0 for none. */
extern Psx2BlendEquation *g_blendEquationTables[11];

extern int g_p2TextureFormats[12];           /* IG_GFX_TEXTURE_FORMAT */
extern int g_p2IndexedTextureFormats[3];     /* the same from IG_GFX_TEXTURE_FORMAT_X_8 on */
extern int g_textureFormatBytesPerPixel[12];
extern unsigned int g_indexedTextureFormatNibblesPerPixel[3];
extern int g_p2TextureWraps[4];              /* IG_GFX_TEXTURE_WRAP */
extern int g_p2TextureFilters[6];            /* IG_GFX_TEXTURE_FILTER */
extern int g_p2TextureFunctions[4];

/* A colour table's layout (igPsx2ClutRecord): p2CreateImage's format, and its colours' GS pixel format. */
extern int g_p2PaletteFormats[2];
extern int g_p2PaletteLayouts[1];

/* The lights the context can switch on, and the p2Light in each p2 light slot (-1 for none). */
extern int g_maxLights;
extern int *g_activeLights;
}

#endif
