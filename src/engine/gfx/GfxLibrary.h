#ifndef DW4_GFX_LIBRARY_H
#define DW4_GFX_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/support/typecast.h"
#include "dw4/core/igobject_release.h"
#include "dw4/core/igTDataList.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/support/ClassRegistration.h"
#include "dw4/core/igDirEntry.h"
#include "dw4/gfx/png.h"
#include "dw4/gfx/igParticleArray.h"
#include "dw4/gfx/igPsx2VisualContext.h"
#include "dw4/gfx/igVertexArray.h"
#include "dw4/gfx/GfxMetaEnums.h"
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
#include "dw4/core/igObjectSystem.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igMetaField.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igDataLists.h"
#include "dw4/p2/dmaChannel.h"
#include "dw4/cri/sndf.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/core/StringPool.h"
#include "dw4/core/igStringRef.h"
#include <math.h>
#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/core/igCompoundMetaField.h"
#include "dw4/maths/igVec3f.h"

typedef void (*igMetaObjectCallback)();
#include "dw4/core/igBoolArrayMetaField.h"
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igCharMetaField.h"
#include "dw4/core/igEnumArrayMetaField.h"
#include "dw4/core/igEnumMetaField.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIntArrayMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igLongMetaField.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igObjectRefArrayMetaField.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igRawRefMetaField.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/core/igStructMetaField.h"
#include "dw4/core/igUnsignedCharMetaField.h"
#include "dw4/core/igUnsignedIntArrayMetaField.h"
#include "dw4/core/igUnsignedIntMetaField.h"
#include "dw4/core/igUnsignedLongMetaField.h"
#include "dw4/support/emptyString.h"
#include "dw4/maths/igVec4f.h"
#include "dw4/core/igCharList.h"
#include "dw4/core/igFile.h"
#include "dw4/core/igFloatList.h"
#include "dw4/core/igResource.h"
#include "dw4/core/igShortList.h"
#include "dw4/core/igUnsignedCharList.h"
#include "dw4/core/igUnsignedShortList.h"
#include "dw4/maths/igVec3fList.h"
#include "dw4/maths/igVec3ucList.h"
#include "dw4/maths/igVec4fList.h"
#include "dw4/maths/igVec3uc.h"
#include "dw4/maths/igVec4uc.h"
#include "dw4/gfx/igVertexData.h"
#include "dw4/gfx/igComponentEditInfo.h"
#include "dw4/core/igMemoryPool.h"
#include "dw4/core/igPointerList.h"
#include "dw4/core/igReport.h"
#include "dw4/core/igDriverDatabase.h"
#include "dw4/runtime/New.h"
#include "dw4/p2/p2textureCalls.h"
#include "dw4/gfx/igTrackedElement.h"
#include "dw4/support/eekernel.h"
#include "dw4/newlib/newlib_mallinfo.h"

extern "C" int IG_GFX_INDEX_DATA_SIZE_GetMetaEnum(void);
extern "C" int IG_GFX_SCISSOR_TYPE_GetMetaEnum(void);
extern "C" int IG_GFX_STENCIL_OPERATION_GetMetaEnum(void);
extern "C" int IG_GFX_STENCIL_FUNCTION_GetMetaEnum(void);
extern "C" int IG_GFX_FOG_MODE_GetMetaEnum(void);
extern "C" int IG_GFX_RENDER_MODE_GetMetaEnum(void);
extern "C" int IG_GFX_CULL_FACE_MODE_GetMetaEnum(void);
extern "C" int IG_GFX_SHADING_MODE_GetMetaEnum(void);
extern "C" int IG_GFX_ALPHA_FUNCTION_GetMetaEnum(void);
extern "C" int IG_GFX_BLENDING_FUNCTION_GetMetaEnum(void);
extern "C" int IG_GFX_TEXTURE_COORD_SOURCE_GetMetaEnum(void);
extern "C" int IG_GFX_PIXEL_PIPELINE_MODE_GetMetaEnum(void);
extern "C" int IG_GFX_TEXTURE_MODE_GetMetaEnum(void);
extern "C" int IG_GFX_TEXTURE_SOURCE_GetMetaEnum(void);
extern "C" int IG_GFX_TEXTURE_WRAP_GetMetaEnum(void);
extern "C" int IG_GFX_LIGHT_TYPE_GetMetaEnum(void);
extern "C" int IG_GFX_DRAW_GetMetaEnum(void);
extern "C" int IG_GFX_RENDERDESTINATION_TYPE_GetMetaEnum(void);
extern "C" int IG_GFX_STATISTIC_GetMetaEnum(void);
extern "C" void GfxLibrary_MarkRegistered(void);

extern "C" int IG_GFX_SPRITE_TYPE_GetMetaEnum(void);
extern "C" int IG_GFX_SPRITE_SIZE_SPACE_GetMetaEnum(void);
extern "C" int IG_GFX_PARTICLE_ARRAY_LIFE_CONTROL_GetMetaEnum(void);
extern "C" int IG_GFX_PARTICLE_COORD_GetMetaEnum(void);
extern "C" int TEXTURE_ARGUMENT_GetMetaEnum(void);
extern "C" int TEXTURE_STAGE_TYPE_GetMetaEnum(void);
extern "C" int TEXTURE_FUNCTION_TYPE_GetMetaEnum(void);
extern "C" igSmartPointer<igObject> *igSmartPointer_igObjectStringMap_Destruct(igSmartPointer<igObject> *self, short deleteFlag);
extern "C" int CONTEXT_TRACKABLE_GetMetaEnum(void);

extern "C" int IG_GFX_CLEARRENDERDESTINATION_TYPE_PSX2_GetMetaEnum(void);
extern "C" int IG_GFX_CLIPPING_TYPE_PSX2_GetMetaEnum(void);

extern "C" int text_igImageDirectory[4];

/* `name` in lower case without its underscores, as the custom states are looked up. */
struct NamedValue { const char *name; int value; };
static inline igMemoryPoolView *poolOf(igObject *object, const igMemoryPoolHandle &handle) {
    igMemoryPoolView *pool = ((Gap::Core::igObject *)object)->getMemoryPool();
    return (g_useOwnerAllocator != 0) ? pool : Memory_GetAllocatorBySelector(handle);
}
static inline igMemoryPoolView *poolOf(const Gap::Core::igObject *object, const igMemoryPoolHandle &handle) {
    igMemoryPoolView *pool = object->getMemoryPool();
    return (g_useOwnerAllocator != 0) ? pool : Memory_GetAllocatorBySelector(handle);
}

struct ImageBlock16 { long long low; long long high; };

/* Clears `record`; the second corner's texture coordinates become (1, 1). */

/* The metaobjects custom vertex data may hold: none. */
extern "C" igMetaObject *g_customListMetaObjects[4];
typedef igTDataList<Gap::Gfx::igVisualContext *> LiveContextList;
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
extern "C" Gap::Core::igObject *g_pngMemoryOwner;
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

typedef struct ImagePalette {
    char pad0[12];
    int lastIndex;
    char pad10[4];
    unsigned int *colors;
    char pad18[4];
    unsigned char used;
} ImagePalette;
extern igMatrix44f g_gfxIdentityMatrix;

#include "dw4/p2/psx2ParticleFormat.h"

/* The particle igPsx2ParticleArray's getParticle hands out, decoded from the PS2 block. */
extern "C" igParticleRecord g_decodedParticle;

#define TICKS_PER_SECOND 9216000

extern "C" int igPsx2TextureFormat_GetP2Format(int format);

#endif
