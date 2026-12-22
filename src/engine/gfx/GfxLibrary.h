#ifndef DW4_GFX_LIBRARY_H
#define DW4_GFX_LIBRARY_H

#include "dw4/core/__internalObjectList.h"
#include "dw4/core/igBoolArrayMetaField.h"
#include "dw4/core/igCharList.h"
#include "dw4/core/igCharMetaField.h"
#include "dw4/core/igContextList.h"
#include "dw4/core/igEnumArrayMetaField.h"
#include "dw4/core/igFloatList.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIntArrayMetaField.h"
#include "dw4/core/igLongMetaField.h"
#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/core/igObjectRefArrayMetaField.h"
#include "dw4/core/igResource.h"
#include "dw4/core/igStructMetaField.h"
#include "dw4/core/igUnsignedCharList.h"
#include "dw4/core/igUnsignedCharMetaField.h"
#include "dw4/core/igUnsignedIntArrayMetaField.h"
#include "dw4/core/igUnsignedIntList.h"
#include "dw4/core/igUnsignedLongMetaField.h"
#include "dw4/core/igUnsignedShortList.h"
#include "dw4/gfx/igExternalImageEntry.h"
#include "dw4/gfx/igFileImagePng.h"
#include "dw4/gfx/igGenericCapabilityManager.h"
#include "dw4/gfx/igLineWidthExt.h"
#include "dw4/gfx/igPrimLengthArray1_1.h"
#include "dw4/gfx/igPsx2BlendEquationExt.h"
#include "dw4/gfx/igPsx2Clut.h"
#include "dw4/gfx/igPsx2DecalExt.h"
#include "dw4/gfx/igPsx2DisableExt.h"
#include "dw4/gfx/igPsx2Image.h"
#include "dw4/gfx/igPsx2ImageConvert.h"
#include "dw4/gfx/igPsx2IndexArray.h"
#include "dw4/gfx/igPsx2MultiTextureExt.h"
#include "dw4/gfx/igPsx2ParticleArray.h"
#include "dw4/gfx/igPsx2PointSpriteExt.h"
#include "dw4/gfx/igPsx2ScissorExt.h"
#include "dw4/gfx/igPsx2UserUCodeExt.h"
#include "dw4/gfx/igPsx2VertexArray2.h"
#include "dw4/gfx/igPsx2VertexStream.h"
#include "dw4/gfx/igTgaLoader.h"
#include "dw4/gfx/igTrackedElementMetaField.h"
#include "dw4/gfx/igVertexArray2Helper.h"
#include "dw4/gfx/igVisualContextCapabilityManager.h"
#include "dw4/gfx/igVisualContextList.h"
#include "dw4/maths/igMatrix44fMetaField.h"
#include "dw4/maths/igVec2fList.h"
#include "dw4/maths/igVec4fMetaField.h"
#include "dw4/maths/igVec4ucList.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/support/typecast.h"
#include "dw4/core/igTDataList.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/gfx/png.h"
#include "dw4/gfx/igParticleArray.h"
#include "dw4/gfx/igPsx2VisualContext.h"
#include "dw4/gfx/igVertexArray.h"
#include "dw4/gfx/igGfx.h"
#include <string.h>
#include <stdio.h>
#include "dw4/support/softfloat.h"
#include "dw4/gfx/igComponentEditInfo2.h"
#include "dw4/p2/p2viewport.h"
#include "dw4/p2/p2texture.h"
#include "dw4/p2/p2swap.h"
#include "dw4/p2/p2pool.h"
#include "dw4/p2/p2multipass.h"
#include "dw4/p2/p2lighting.h"
#include "dw4/gfx/igPsx2StateTables.h"
#include "dw4/gfx/igPsx2Statistics.h"
#include "dw4/gfx/igPsx2HandlePool.h"
#include "dw4/gfx/igPsx2RenderDestination.h"
#include "dw4/gfx/igPsx2RenderList.h"
#include "dw4/gfx/igPsx2ClutRecord.h"
#include "dw4/gfx/igPsx2TextureRecord.h"
typedef igPsx2HandlePool<p2Light> igPsx2LightPool;
#include "dw4/p2/p2gs.h"
#include "dw4/p2/p2draw.h"
#include "dw4/p2/p2core.h"
#include "dw4/core/igTimer.h"
#include "dw4/core/igStringObj.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igRegistry.h"
#include "dw4/datapump/igUtils.h"
#include "dw4/core/igArkCore.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igDataLists.h"
#include "dw4/p2/dmaChannel.h"
#include "dw4/cri/sndf.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/core/igStringRef.h"
#include <math.h>
#include "dw4/maths/igMathConstants.h"

#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/support/emptyString.h"
#include "dw4/maths/igVec4f.h"
#include "dw4/maths/igVec3fList.h"
#include "dw4/maths/igVec3ucList.h"
#include "dw4/maths/igVec4fList.h"
#include "dw4/maths/igVec3uc.h"
#include "dw4/maths/igVec4uc.h"
#include "dw4/gfx/igVertexData.h"
#include "dw4/gfx/igComponentEditInfo.h"
#include "dw4/core/igOutput.h"
#include "dw4/core/igDriverDatabase.h"
#include "dw4/runtime/New.h"
#include "dw4/p2/p2textureCalls.h"
#include "dw4/gfx/igTrackedElement.h"
#include "dw4/support/eekernel.h"
#include "dw4/newlib/newlib_mallinfo.h"

extern "C" igMetaEnum *IG_GFX_INDEX_DATA_SIZE_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_SCISSOR_TYPE_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_STENCIL_OPERATION_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_STENCIL_FUNCTION_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_FOG_MODE_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_RENDER_MODE_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_CULL_FACE_MODE_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_SHADING_MODE_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_ALPHA_FUNCTION_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_BLENDING_FUNCTION_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_TEXTURE_COORD_SOURCE_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_PIXEL_PIPELINE_MODE_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_TEXTURE_MODE_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_TEXTURE_SOURCE_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_TEXTURE_WRAP_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_LIGHT_TYPE_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_DRAW_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_RENDERDESTINATION_TYPE_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_STATISTIC_GetMetaEnum(void);
namespace Gap {
void _libIGGfx_Init();
}

extern "C" igMetaEnum *IG_GFX_SPRITE_TYPE_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_SPRITE_SIZE_SPACE_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_PARTICLE_ARRAY_LIFE_CONTROL_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_PARTICLE_COORD_GetMetaEnum(void);
extern "C" igMetaEnum *TEXTURE_ARGUMENT_GetMetaEnum(void);
extern "C" igMetaEnum *TEXTURE_STAGE_TYPE_GetMetaEnum(void);
extern "C" igMetaEnum *TEXTURE_FUNCTION_TYPE_GetMetaEnum(void);
extern "C" igMetaEnum *CONTEXT_TRACKABLE_GetMetaEnum(void);

extern "C" igMetaEnum *IG_GFX_CLEARRENDERDESTINATION_TYPE_PSX2_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_CLIPPING_TYPE_PSX2_GetMetaEnum(void);

extern "C" int text_igImageDirectory[4];

/* The context keeps a state for each of 16 texture stages, and later ones share the last; the statistics count
 * redundant calls for the first eight. */
enum { TEXTURE_STAGES = 16, LAST_TEXTURE_STAGE = TEXTURE_STAGES - 1, COUNTED_TEXTURE_STAGES = 8 };
/* The vertex arrays a context can have at once (setVertexArray's `stream`). */
#define VERTEX_ARRAY_STREAMS 16

/* The depth of 1 as p2Clear takes it. */
#define GREATEST_CLEAR_DEPTH 2147483648.0f
/* The bit of the depth tests from IG_GFX_DEPTH_TEST_FUNCTION_GREATER on. */
#define DEPTH_TEST_FROM_GREATER 4

/* A name and the number it stands for. */
struct NamedValue { const char *name; int value; };
static inline igMemoryPool *poolOf(igObject *object, const igMemoryPoolHandle &handle) {
    igMemoryPool *pool = object->getMemoryPool();
    return g_useOwnerAllocator ? pool : igGetMemoryPool(handle);
}
static inline igMemoryPool *poolOf(const igObject *object, const igMemoryPoolHandle &handle) {
    igMemoryPool *pool = object->getMemoryPool();
    return g_useOwnerAllocator ? pool : igGetMemoryPool(handle);
}

struct ImageBlock16 { long long low; long long high; };

/* The metaobjects custom vertex data may hold: none. */
extern "C" igMetaObject *g_customListMetaObjects[2];
typedef igTDataList<igVisualContext *> LiveContextList;
/* The visual contexts alive, whose index in the list is their _contextIndex. */
extern "C" LiveContextList *g_visualContexts;

/* updateFrameRateDisplay's running figures, restarted each time it prints them. */
extern "C" float g_minFrameTime;
extern "C" float g_maxFrameTime;
extern "C" float g_frameRateTime;
extern "C" float g_frameRateDrawTime;
extern "C" int g_frameRateFrameCount;
extern "C" float g_framesPerSecond;
extern "C" float g_averageDrawMilliseconds;
extern "C" char g_frameRateText[];

/* The object whose memory pool libpng's callbacks allocate from. */
extern "C" igObject *g_pngMemoryOwner;
extern "C" void *pngAllocate(png_structp png, png_size_t size);
extern "C" void pngFree(png_structp png, void *storage);
extern "C" void pngRead(png_structp png, png_bytep data, png_size_t length);
extern "C" void pngError(png_structp png, png_const_charp message);
extern "C" void pngWarning(png_structp png, png_const_charp message);
extern "C" void pngRowTransform(png_structp png_ptr, png_row_infop row_info, png_bytep data);

/* igTgaLoader's classification of a file: its kind (0 unsupported) by the header's image type and the bytes per
 * pixel, and by kind the flags 1 (colour-mapped), 2 (run-length encoded) and 4 (grey). */
extern "C" unsigned char g_tgaImageKinds[12][4];
extern "C" unsigned char g_tgaKindFlags[13];
/* A five-bit colour component scaled to eight bits. */
extern "C" unsigned char g_tgaExpand5To8[32];
#define MIN(a,b) ((a) < (b) ? (a) : (b))

extern igMatrix44f g_gfxIdentityMatrix;

#include "dw4/p2/psx2ParticleFormat.h"

/* The particle igPsx2ParticleArray's getParticle hands out, decoded from the PS2 block. */
extern "C" igParticleRecord g_decodedParticle;

#define TICKS_PER_SECOND 9216000

extern "C" int igPsx2TextureFormat_GetP2Format(int format);

#endif
