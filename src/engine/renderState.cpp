#include <math.h>
#include "dw4/p2/p2dma.h"
#include "dw4/p2/p2core.h"
#include "dw4/p2/dmaChannel.h"
#include "dw4/p2/p2draw.h"
#include "dw4/p2/p2gs.h"
#include "dw4/p2/p2packet.h"
#include "dw4/p2/renderState.h"
#include "dw4/p2/p2multipass.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/p2/p2lighting.h"
#include "dw4/p2/psx2ParticleFormat.h"
#include "dw4/p2/p2vu0.h"
#include "dw4/p2/p2stateCache.h"

/* The programs that share a feature mask, one per combination of the settings of its features: the
 * combination of the mask's lowest and highest feature indexes the table (the highest shifted by
 * `shift`). A table applies while the vertex arrays have every feature of `key` and none of the
 * `excluded` ones between them. The tables of programs with the same number of features are chained
 * through `next`. */
typedef struct p2VariantTable {
    long long key;
    long long excluded;
    int program;                        /* the program the table was made for */
    struct p2VariantTable *next;
    int shift;
    int count;
    int programs[1];                    /* count entries; -1: no program */
} p2VariantTable;

/* The settings of P2_FEATURE_CALC. */
enum p2CalcSetting {
    P2_CALC_MVP,
    P2_CALC_PS,                         /* projection and viewport scale */
    P2_CALC_MVPS,
    P2_CALC_NORMAL_MATRIX = 4,
    P2_CALC_LIGHTS                      /* from here by P2_LIGHTING_LIGHTS, 1 to 6: CALC_INFINITE_4 ... */
};

/* What P2_CAP_CULL_FRONT and P2_CAP_CULL_BACK make together. */
enum { P2_CULLS_FRONT = 1, P2_CULLS_BACK = 2, P2_CULLS_BOTH = 3 };

/* The settings of P2_FEATURE_CLIPPED. */
enum p2ClippedSetting {
    P2_CLIPPED_KICK,
    P2_CLIPPED_CULL,                    /* plus the culled faces: 1 front, 2 back, 3 both */
    P2_CLIPPED_KICK_LINES = 4,
    P2_CLIPPED_FOG                      /* plus the fog mode */
};

/* The settings of P2_FEATURE_CLIP_TRIVIAL. The first two go before the full clippers, the others with guard band
 * clipping, where a primitive is kept or dropped whole. */
enum p2ClipTrivialSetting {
    P2_CLIP_STANDARD,
    P2_CLIP_COLOUR_TO_FLOAT,
    P2_CLIP_REJECT,
    P2_CLIP_CULL_BOTH,                  /* no program */
    P2_CLIP_REJECT_CULL_FRONT,
    P2_CLIP_REJECT_CULL_BACK,
    P2_CLIP_CULL_FRONT,
    P2_CLIP_CULL_BACK
};

/* p2SpriteSizeMode chooses a sprite's program and p2CurrentPrimitive a primitive's clipper; with these added, the ones
 * for sprites that turn and the ones that drop culled faces. */
enum { P2_SPRITE_ROTATION = 8, P2_CLIP_PRIMITIVE_CULL = 8 };

/* The settings of P2_FEATURE_KICK, a bit each; the merged programs also tell the last two apart. */
#define P2_KICK_STRIPS 0x1
#define P2_KICK_CONVERT 0x2
#define P2_KICK_UNTEXTURED 0x4
#define P2_KICK_COLOUR_UNSEEN 0x8

/* The settings of the features that save vertices for the next pass, a bit each. */
enum p2SaveSetting { P2_SAVE_STRIPS = 1, P2_SAVE_NO_COLOUR = 2, P2_SAVE_NO_NORMALS = 4 };

/* The settings of P2_FEATURE_PASS_OUTPUT. */
enum p2PassOutputSetting { P2_PASS_XGKICK, P2_PASS_GOTO, P2_PASS_XGKICK_UNTEXTURED };

/* p2VuProgram.flags above P2_VU_PROGRAM_*, which p2VuProgramLightingBits and p2VuProgramSpriteBits gather: the
 * matrices the program reads, and what it writes. */
enum {
    P2_LIGHTING_USES_MVP = 0x10,
    P2_LIGHTING_USES_PS = 0x20,
    P2_LIGHTING_MATRICES = 0x30,
    P2_LIGHTING_NORMAL_MATRIX = 0x40,
    P2_LIGHTING_LIGHTS = 0x1C00,        /* p2LightingProgramBits: which program prepares the lights */
    P2_LIGHTING_LIGHTS_SHIFT = 10,
    P2_LIGHTING_BITS = 0x1CC0,          /* the ones besides the matrices; nothing sets 0x80 */
    P2_OUTPUT_UNTEXTURED = 0x100,       /* no texture coordinates */
    P2_OUTPUT_BITS = 0x300
};

/* The features that need normals in eye space, that leave a colour for each vertex, and that keep vertices for the next
 * pass. */
#define P2_EYE_NORMAL_FEATURES \
    (P2_BIT(P2_FEATURE_DIRECTIONAL_LIGHTS) | P2_BIT(P2_FEATURE_LOCAL_LIGHTS) | P2_BIT(P2_FEATURE_SPOT_LIGHTS))
#define P2_VERTEX_COLOUR_FEATURES                                              \
    (P2_LIGHT_FEATURES | P2_BIT(P2_FEATURE_PARTICLES) | P2_BIT(P2_FEATURE_CONVERT_COLOUR) | \
     P2_BIT(P2_FEATURE_VU0_PROGRAM))
#define P2_SAVE_FEATURES \
    (P2_BIT(P2_FEATURE_SAVE_TEXGEN_MODE4) | P2_BIT(P2_FEATURE_SAVE_TEXGEN) | P2_BIT(P2_FEATURE_SAVE))

/* The combinations of a feature's settings. */
#define P2_COUNT(programs) ((int)(sizeof(programs) / sizeof((programs)[0])))

#define P2_VARIANT_LIST_COUNT 6

extern "C" {
void p2SendGifTags(void);
void p2SendPassSetup(void);
void p2SendVuBufferLayout(void);
int p2SelectVariantTables(p2VariantTable *table, long long *out);
int p2GetPassProgramAddress(int pass, int texgenMode);
p2VariantTable *p2FindVariantTable(p2VariantTable *table, long long key);
int p2MaskGaps(long long mask);
p2VariantTable *p2CreateVariantTable(int program);
}

int p2DecompressionPrograms[1];
int p2ParticlePrograms[4];
int p2SetColourPrograms[1];
int p2ConvertColourPrograms[1];
int p2Vu0VariantPrograms[16];
int p2NormalizePrograms[1];
int p2TexgenMode4Programs[1];
int p2ModelViewPrograms[2];
int p2TexgenPrograms[4];
int p2BlendPrograms[8];
int p2InfiniteLightPrograms[11];
int p2DirectionalLightPrograms[2];
int p2LocalObjectLightPrograms[20];
int p2LocalLightPrograms[22];
int p2SpotLightPrograms[16];
int p2ProjectionPrograms[1];
int p2TextureMatrixPrograms[2];
int p2ScaleColourPrograms[1];
int p2FogPrograms[3];
int p2SpritePrograms[14];
int p2ClipPrimitivePrograms[16];
int p2ClipTrivialPrograms[8];
int p2KickPrograms[16];
int p2KickSpritePrograms[2];
int p2ClippedPrograms[8];
int p2ClipSetupPrograms[2];
int p2CalcPrograms[11];
int p2SaveTexgenMode4Programs[8];
int p2SaveTexgenPrograms[8];
int p2SavePrograms[4];
int p2PassOutputPrograms[3];
int p2ControlPrograms[8];
p2VariantTable *p2VariantLists[P2_VARIANT_LIST_COUNT];    /* by the number of features, from two */
long long p2VertexArrayMask;
int p2VuProgramLightingBits;
int p2LightingProgramBits;
int p2VuProgramSpriteBits;
p2VariantSlot p2VariantSlots[33];
long long p2StatStateSends;
long long p2StatFunctionTablesSent;
long long p2StatLightingFunctionsSent;
long long p2StatLightsSent;
long long p2StatGifTagsSent;
long long p2StatVertexFormatsSent;
long long p2StatBlendMatricesSent;
long long p2StatGsRegistersSent;
long long p2StatVuBufferLayoutsSent;
long long p2StatPassSetupsSent;
int p2LightCalcPending;
int p2CachedProgramAddresses[2];
enum p2StateCacheState p2StateCacheStatus; /* what the lookup found, SENT once its packets are recorded */
__int128 p2SentPassSetup[18];
__int128 p2SentVuBufferLayout[3];
p2PacketQuad p2SentGifTags[2];
__int128 p2SentLightingFunctionsCode;
__int128 p2SentLightingFunctions;
__int128 p2SentFunctionTables[19];
int p2SentFunctionTablesQwc;
int p2FunctionTables[72];
int p2LightingFunctions[6];
int p2FunctionTableSizes[3];
p2VifCode p2FunctionTablePad;
p2VifCode p2VuBufferLayoutNop;

/* The state the state cache keeps. */
#define P2_DIRTY_CACHED_STATE                                                                        \
    (P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_LIGHTING_FUNCTIONS | P2_DIRTY_VERTEX_FORMAT | P2_DIRTY_VU_BUFFERS | \
     P2_DIRTY_PASSES)

void p2PrepareRenderState(int mask) {
    int count, usesMvp;
    int dirty = p2DirtyFlags & mask;
    if (dirty != 0) {
        p2StatStateSends += 1;
    }
    if (p2DisplayListMode == 0) {
        if (dirty & P2_DIRTY_LIGHTS) {
            p2StatLightsSent += 1;
            p2RefreshLightState();
            dirty = p2DirtyFlags & mask;
        }
        if (dirty & P2_DIRTY_CACHED_STATE) {
            p2StateCacheStatus = p2LookupStateCacheEntry();
            dirty = p2DirtyFlags & mask;
            if (p2StateCacheStatus == P2_STATE_CACHE_MISS ||
                (p2StateCacheStatus == P2_STATE_CACHE_STALE && (dirty & P2_DIRTY_PASSES))) {
                if (dirty & P2_DIRTY_VERTEX_FORMAT) {
                    p2BuildVertexFormat();
                    dirty |= P2_DIRTY_VU_BUFFERS;
                    p2DirtyFlags |= P2_DIRTY_VU_BUFFERS;
                }
                if (dirty & P2_DIRTY_FUNCTION_TABLES) {
                    p2BuildFunctionTables();
                    dirty = p2DirtyFlags & mask;
                }
                if (dirty & P2_DIRTY_LIGHTING_FUNCTIONS) {
                    if (p2DisplayListMode == 0) {
                        int lightingBits = p2VuProgramLightingBits;
                        usesMvp = lightingBits & P2_LIGHTING_USES_MVP;
                        count = 0;
                        if (usesMvp && (lightingBits & P2_LIGHTING_USES_PS)) {
                            count++;
                            p2LightingFunctions[0] = p2CalcPrograms[P2_CALC_MVPS];
                        } else if (lightingBits & P2_LIGHTING_USES_PS) {
                            count++;
                            p2LightingFunctions[0] = p2CalcPrograms[P2_CALC_PS];
                        } else if (usesMvp) {
                            count++;
                            p2LightingFunctions[0] = p2CalcPrograms[P2_CALC_MVP];
                        }
                        if (lightingBits & P2_LIGHTING_NORMAL_MATRIX) {
                            p2LightingFunctions[count] = p2CalcPrograms[P2_CALC_NORMAL_MATRIX];
                            count++;
                        }
                        if (lightingBits & P2_LIGHTING_LIGHTS) {
                            int lights = (lightingBits & P2_LIGHTING_LIGHTS) >> P2_LIGHTING_LIGHTS_SHIFT;
                            p2LightingFunctions[count] = p2CalcPrograms[P2_CALC_LIGHTS - 1 + lights];
                            count++;
                        }
                        p2LightingFunctions[count] = p2ControlPrograms[P2_CONTROL_PATH];
                        p2FunctionTableSizes[2] = count + 1;
                        if (p2FunctionTableSizes[2] > 1) {
                            p2LightCalcPending = 1;
                        } else {
                            p2LightCalcPending = 0;
                        }
                    }
                }
                if (dirty & P2_DIRTY_VU_BUFFERS) {
                    p2LayoutVuBuffers();
                }
            }
        }
        if (dirty & P2_DIRTY_FUNCTION_TABLES) p2StatFunctionTablesSent += 1;
        if (dirty & P2_DIRTY_LIGHTING_FUNCTIONS) p2StatLightingFunctionsSent += 1;
        if (dirty & P2_DIRTY_VERTEX_FORMAT) p2StatVertexFormatsSent += 1;
        if (dirty & P2_DIRTY_VU_BUFFERS) p2StatVuBufferLayoutsSent += 1;
        if (dirty & P2_DIRTY_GIF_TAGS) p2StatGifTagsSent += 1;
        if (dirty & P2_DIRTY_PASSES) p2StatPassSetupsSent += 1;
        if (dirty & P2_DIRTY_GS_REGISTERS) p2StatGsRegistersSent += 1;
        if (dirty & P2_DIRTY_BLEND_MATRICES) p2StatBlendMatricesSent += 1;
    }
}

/* The GS primitive that draws `prim`: the GS numbers its primitives as P2_PRIM_*, up to P2_PRIM_SPRITE. For 8
 * and 9, a strip and separate triangles, P2_PRIM_* has no name. */
static inline int p2GsPrimitive(int prim) {
    if (prim == 9) {
        return P2_PRIM_TRIANGLE;
    } else if (prim == 8) {
        return P2_PRIM_TRIANGLE_STRIP;
    } else if (prim == P2_PRIM_TRIANGLE_STRIPS) {
        return P2_PRIM_TRIANGLE_STRIP;
    }
    return prim;
}

/* VU1 data memory, in quadwords. Function table 0 starts at 78, and the memory behind its first twelve entries
 * is never given away. A batch buffer holds 39 quadwords besides its vertices: 18 ahead of the components, the
 * others around the GS packet the program builds behind them. */
#define P2_VU1_QUADWORDS 1024
#define P2_VU_BATCH_HEADER 18
#define P2_VU_BATCH_FIXED 39
/* A vertex of that packet: its texture coordinates, colour and position. The packet starts five quadwords behind the arrays. */
#define P2_VU_OUTPUT_VERTEX 3
#define P2_VU_OUTPUT_GAP 5
/* The least room for blend matrices, and for the vertices of a batch behind them. */
#define P2_VU_MIN_BLEND_MATRICES 16
#define P2_VU_MIN_BATCH 16

/* The STMASK pattern that leaves the first word of each lighting-table vector written and the
 * other three unchanged. */
#define P2_LIGHTING_FUNCTIONS_MASK 0xFCFCFCFC

int p2DirtyFlags = P2_DIRTY_ALL;
enum p2Primitive p2CurrentPrimitive = P2_PRIM_NONE;
p2VuBufferLayout p2VuBuffers = { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };

p2DmaTag p2FunctionTablesTag = { 1, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2LightingFunctionsUnpack = { P2_VU_LIGHTING_FUNCTIONS | P2_VIF_UNPACK_UNSIGNED, 0, P2_VIF_UNPACK_S | P2_VIF_UNPACK_MASKED };
p2VifCode p2FunctionTable0Unpack = {
    P2_VU_FUNCTION_TABLE_0 | P2_VIF_UNPACK_UNSIGNED, 0, P2_VIF_UNPACK_S | P2_VIF_UNPACK_HALFWORDS
};
p2VifCode p2FunctionTable1Unpack = { P2_VU_FUNCTION_TABLE_1 | P2_VIF_UNPACK_UNSIGNED, 0, P2_VIF_UNPACK_S | P2_VIF_UNPACK_HALFWORDS };
p2VifCode p2FunctionTablesFlushe = { 0, 0, P2_VIF_FLUSHE };
p2VifCode p2LightingFunctionsStmask = { 0, 0, P2_VIF_STMASK };

static inline unsigned int p2VifCodeWord(const p2VifCode &code) {
    return *(const unsigned int *)&code;
}

/* A function table is sent as halfwords, two of which make up a word of the packet. */
static inline void p2PadTable(p2PacketCursor &data, int size) {
    if (size % 2 != 0) {
        *data.half++ = 0;
    }
}

/* Sends the render state `mask` selects and p2DirtyFlags marks: the VU program addresses of the
 * function tables, the GIF tags, the multipass setup and the VU buffer layout (all skipped when the
 * state cache already holds them), the lights, the blend matrices and the GS registers. Recording a
 * display list sends only the GS registers and keeps everything but them and the vertex format
 * marked. */
int p2SendRenderState(int mask) {
    unsigned int *packet;
    int dirty;
    int lightingCount;
    int i;

    dirty = p2DirtyFlags & mask;
    int tables = dirty;
    int vertexProgramCount = p2FunctionTableSizes[0] + p2FunctionTableSizes[1];
    lightingCount = p2FunctionTableSizes[2];
    int k;
    if (p2DisplayListMode == 0) {
        if (p2StateCacheStatus != P2_STATE_CACHE_SENT) {
            if (dirty & P2_DIRTY_CACHED_STATE) {
                /* The programs must be in VU1 memory before their addresses can be sent. When the memory was full and had to
                 * be emptied, both kinds of tables are sent again. */
                if (dirty & P2_DIRTY_FUNCTION_TABLES) {
                    if (p2LoadVuPrograms(p2FunctionTables, p2LightingFunctions,
                                         vertexProgramCount + 1, lightingCount + 1) == 0) {
                        tables |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_LIGHTING_FUNCTIONS;
                    }
                }
                if (dirty & P2_DIRTY_LIGHTING_FUNCTIONS) {
                    if (p2LoadVuPrograms(p2LightingFunctions, p2FunctionTables,
                                         lightingCount + 1, vertexProgramCount + 1) == 0) {
                        tables |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_LIGHTING_FUNCTIONS;
                    }
                }
                packet = (unsigned int *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
                if (tables & P2_DIRTY_FUNCTION_TABLES) {
                    /* tables 0 and 1 as halfwords, each padded to whole words, the packet to a quadword */
                    p2FunctionTable0Unpack.num = p2FunctionTableSizes[0];
                    if (p2FunctionTableSizes[0] % 2 != 0) {
                        p2FunctionTable0Unpack.num++;
                    }
                    p2PacketCursor data;
                    data.word = packet + 4;
                    *data.code++ = p2FunctionTablesFlushe;
                    *data.code++ = p2FunctionTable0Unpack;
                    for (i = 0; i < p2FunctionTableSizes[0]; i++) {
                        *data.half++ = p2GetVuProgramAddress(p2FunctionTables[i]);
                    }
                    p2PadTable(data, p2FunctionTableSizes[0]);
                    if (p2FunctionTableSizes[1] != 0) {
                        p2FunctionTable1Unpack.num = p2FunctionTableSizes[1];
                        if (p2FunctionTableSizes[1] % 2 != 0) {
                            p2FunctionTable1Unpack.num++;
                        }
                        *data.code++ = p2FunctionTable1Unpack;
                        for (int j = 0; j < p2FunctionTableSizes[1]; j++) {
                            *data.half++ = p2GetVuProgramAddress(p2FunctionTables[i++]);
                        }
                        p2PadTable(data, p2FunctionTableSizes[1]);
                    }
                    while ((unsigned int)data.word & 0xF) {
                        *data.code++ = p2FunctionTablePad;
                    }
                    int qwc = (data.word - (packet + 4)) >> 2;
                    p2FunctionTablesTag.qwc = qwc;
                    *(p2DmaTag *)packet = p2FunctionTablesTag;
                    for (k = 0; k < qwc; k++) {
                        p2SentFunctionTables[k] = ((__int128 *)(packet + 4))[k];
                    }
                    packet = data.word;
                    p2SentFunctionTablesQwc = k;
                }
                if (tables & P2_DIRTY_LIGHTING_FUNCTIONS) {
                    /* table 2 as the first word of four vectors, a missing entry padded */
                    p2FunctionTablesTag.qwc = 2;
                    *(p2DmaTag *)packet = p2FunctionTablesTag;
                    p2LightingFunctionsUnpack.num = p2FunctionTableSizes[2];
                    *(p2VifCode *)&packet[4] = p2FunctionTablesFlushe;
                    *(p2VifCode *)&packet[5] = p2LightingFunctionsStmask;
                    packet[6] = P2_LIGHTING_FUNCTIONS_MASK;
                    *(p2VifCode *)&packet[7] = p2LightingFunctionsUnpack;
                    packet[8] = lightingCount-- > 0 ? p2GetVuProgramAddress(p2LightingFunctions[0]) :
                        p2VifCodeWord(p2FunctionTablePad);
                    __int128 *addresses = (__int128 *)(packet + 8);
                    packet[9] = lightingCount-- > 0 ? p2GetVuProgramAddress(p2LightingFunctions[1]) :
                        p2VifCodeWord(p2FunctionTablePad);
                    packet[10] = lightingCount-- > 0 ? p2GetVuProgramAddress(p2LightingFunctions[2]) :
                        p2VifCodeWord(p2FunctionTablePad);
                    packet[11] = lightingCount > 0 ? p2GetVuProgramAddress(p2LightingFunctions[3]) :
                        p2VifCodeWord(p2FunctionTablePad);
                    p2SentLightingFunctionsCode = ((__int128 *)packet)[1];
                    packet += 12;
                    p2SentLightingFunctions = *addresses;
                }
                p2EndVif1Write(packet);
                if (dirty & P2_DIRTY_GIF_TAGS) {
                    p2SendGifTags();
                    dirty |= P2_DIRTY_PASSES;
                    p2DirtyFlags |= P2_DIRTY_PASSES;
                }
                if (dirty & P2_DIRTY_PASSES) {
                    p2SendPassSetup();
                }
                if (dirty & P2_DIRTY_VU_BUFFERS) {
                    p2SendVuBufferLayout();
                }
                p2StoreStateCacheEntry();
                p2StateCacheStatus = P2_STATE_CACHE_SENT;
            }
        }
        if (dirty & P2_DIRTY_LIGHTS) {
            p2UpdateLights();
        }
        if (dirty & P2_DIRTY_BLEND_MATRICES) {
            p2UploadBlendMatrices();
        }
    } else {
        mask &= ~(P2_DIRTY_ALL & ~(P2_DIRTY_GS_REGISTERS | P2_DIRTY_VERTEX_FORMAT));
    }
    if (dirty & P2_DIRTY_GS_REGISTERS) {
        p2FlushGsRegisters();
    }
    p2DirtyFlags &= ~(mask & P2_DIRTY_ALL);
    return 0;
}

p2DmaTag p2GifTagsDmaTag = { 2, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2GifTagsUnpack = { 0, 1, P2_VIF_UNPACK_V3 };
/* One loop that ends the packet, in packed mode; the registers of a vertex, from the lowest digit: 1 RGBAQ, 2 ST, 4 XYZF2. The
 * first is the clipped polygon's. */
p2PacketQuad p2GifTagTexPrim = { { 1, 1, 0, 0, 1, 0, 0, 3, 0xFFFFFFFFFFFFF412ULL } };
p2PacketQuad p2GifTagPrimColour = { { 1, 1, 0, 0, 1, 0, 0, 2, 0xFFFFFFFFFFFFFF41ULL } };
p2PacketQuad p2GifTagPrimTextured = { { 1, 1, 0, 0, 1, 0, 0, 3, 0xFFFFFFFFFFFFF412ULL } };

/* The PRIM register's fields besides the primitive, which PRMODE has at the same place. */
#define P2_PRIM_ATTRIBUTES 0x7F8

/* Sends the two GIF tags the VU1 programs draw with: the one of a batch's packet, which has the draw's primitive, and the one
 * of a clipped polygon, which is a fan. The PRIM field follows the polygon mode: a polygon drawn as points or lines has the
 * same in both. A sprite that turns is two triangles. */
void p2SendGifTags(void) {
    int prim;

    p2PacketQuad *packet = (p2PacketQuad *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    prim = p2CurrentPrimitive;
    int clippedPrim;
    if (prim == P2_PRIM_POINT) {
        clippedPrim = P2_PRIM_POINT;
        prim = P2_PRIM_POINT;
    } else if (prim == P2_PRIM_LINE || prim == P2_PRIM_LINE_STRIP) {
        clippedPrim = P2_PRIM_LINE;
    } else if (prim == P2_PRIM_SPRITE) {
        if (p2SpriteRotations != 0) {
            prim = P2_PRIM_TRIANGLE;
            clippedPrim = P2_PRIM_TRIANGLE_FAN;
        } else {
            clippedPrim = P2_PRIM_SPRITE;
            prim = P2_PRIM_SPRITE;
        }
    } else if (p2PolygonMode == P2_POLYGON_POINTS) {
        clippedPrim = P2_PRIM_POINT;
        prim = P2_PRIM_POINT;
    } else if (p2PolygonMode == P2_POLYGON_LINES) {
        clippedPrim = P2_PRIM_LINE_STRIP;
        prim = P2_PRIM_LINE_STRIP;
    } else {
        prim = p2GsPrimitive(prim);
        clippedPrim = P2_PRIM_TRIANGLE_FAN;
    }
    int multipass = (p2ProgramFlags[p2CurrentProgram] >> P2_CAP_MULTIPASS) & 1;
    p2GifTagsUnpack.immediate = P2_VU_GIF_TAG_DRAW;
    p2PacketQuad *tag;
    if (p2VuProgramSpriteBits & P2_OUTPUT_UNTEXTURED) {
        tag = &p2GifTagPrimColour;
    } else {
        tag = &p2GifTagPrimTextured;
    }
    /* a multipass draw takes the attributes from PRIM, for each pass has its own; else PRMODE has them */
    if (multipass) {
        int attributes = p2CurrentGsRegisters->prmode.half[0] & P2_PRIM_ATTRIBUTES;
        clippedPrim |= attributes;
        prim |= attributes;
    }
    p2GifTagTexPrim.gif.prim = clippedPrim;
    tag->gif.prim = prim;
    packet->tag = p2GifTagsDmaTag;
    packet[1].code[0] = p2GifTagsUnpack;
    packet[1].word[1] = tag->word[0];
    packet[1].word[2] = tag->word[1];
    packet[1].word[3] = tag->word[2];
    p2GifTagsUnpack.immediate++;
    packet[2].code[0] = p2GifTagsUnpack;
    packet[2].word[1] = p2GifTagTexPrim.word[0];
    packet[2].word[2] = p2GifTagTexPrim.word[1];
    packet[2].word[3] = p2GifTagTexPrim.word[2];
    p2SentGifTags[0].quad = packet[1].quad;
    p2SentGifTags[1].quad = packet[2].quad;
    p2EndVif1Write(packet[3].word);
}

/* The arrays sprites have besides the others: their sizes, their rotations, and in the place of the blend weights the texture
 * corners the _TEXTURED modes bring. Then the features that draw them: a sprite that turns is drawn as triangles, so it takes
 * the programs of a triangle's kick. */
static inline void p2AddSpriteFormat(void) {
    switch (p2SpriteSizeMode) {
    case P2_SPRITE_SIZE_ONE_TEXTURED:
        p2VertexFormat |= P2_FORMAT_BLEND_WEIGHTS;
    case P2_SPRITE_SIZE_ONE:
        p2VertexFormat |= P2_FORMAT_SPRITE_SIZE_MODE0;
        break;
    case P2_SPRITE_SIZE_XY_TEXTURED:
        p2VertexFormat |= P2_FORMAT_BLEND_WEIGHTS;
    case P2_SPRITE_SIZE_XY:
        p2VertexFormat |= P2_FORMAT_SPRITE_SIZE_MODE1;
        break;
    case P2_SPRITE_SIZE_GLOBAL_TEXTURED:
        p2VertexFormat |= P2_FORMAT_BLEND_WEIGHTS;
        break;
    }
    if (p2SpriteRotations != 0) {
        p2VertexFormat |= P2_FORMAT_SPRITE_ROTATIONS;
        p2VertexArrayMask |= P2_BIT(P2_FEATURE_MODEL_VIEW) | P2_BIT(P2_FEATURE_SPRITES) |
                             P2_BIT(P2_FEATURE_KICK) | P2_BIT(P2_FEATURE_CONTROL);
    } else {
        p2VertexArrayMask |= P2_BIT(P2_FEATURE_MODEL_VIEW) | P2_BIT(P2_FEATURE_SPRITES) |
                             P2_BIT(P2_FEATURE_KICK_SPRITES) | P2_BIT(P2_FEATURE_CONTROL);
    }
}

/* The feature that keeps a draw's vertices for the next pass: with generated texture coordinates always, else only when
 * the draw is clipped, culled, a list of strips or has two paletted textures. */
static inline void p2AddSaveFeature(int clipping, int culling) {
    switch (p2GetPassTexgenMode()) {
    case P2_TEXGEN_LINEAR_COMBINED:
        p2VertexArrayMask |= P2_BIT(P2_FEATURE_SAVE_TEXGEN_MODE4);
        break;
    case P2_TEXGEN_LINEAR:
    case P2_TEXGEN_SPHERICAL:
    case P2_TEXGEN_EYE_MTC:
    case P2_TEXGEN_EYE_NORMAL:
        p2VertexArrayMask |= P2_BIT(P2_FEATURE_SAVE_TEXGEN);
        break;
    default:
        if (clipping != 0 || culling != 0 || p2CurrentPrimitive == P2_PRIM_TRIANGLE_STRIPS) {
            p2VertexArrayMask |= P2_BIT(P2_FEATURE_SAVE);
        } else {
            int firstTextured = (p2ProgramFlags[0] >> P2_CAP_TEXTURE) & 1;
            int secondTextured = (p2ProgramFlags[1] >> P2_CAP_TEXTURE) & 1;
            if (firstTextured && secondTextured && p2CurrentPassState.paletted.stages == P2_STAGES_BOTH_PALETTED) {
                p2VertexArrayMask |= P2_BIT(P2_FEATURE_SAVE);
            }
        }
        break;
    }
}

/* The arrays a draw needs that is not recorded. arrayFormat is always clear here, so its pipeline is never chosen. */
static inline void p2ChooseVertexFormat(bool colourArray, int normals, int vertexBlend, int arrayFormat) {
    p2VertexFormat = colourArray ? P2_FORMAT_COLOURS : 0;
    p2VertexFormat |= normals ? P2_FORMAT_NORMALS : 0;
    p2VertexFormat |= !p2StagesTextured(0, 1, 1) ? 0 : P2_FORMAT_TEXCOORDS;
    if (vertexBlend != 0) {
        p2VertexFormat |= P2_FORMAT_BLEND;
        if (p2BlendWeightCount > 1) {
            p2VertexFormat |= P2_FORMAT_BLEND_WEIGHTS;
        }
    }
    if (arrayFormat != 0) {
        p2DrawPipeline = P2_PIPELINE_ARRAY_FORMAT;
    }
}

/* Chooses the vertex format and the VU program feature mask the current program, the bound arrays and the
 * draw state ask for. p2VertexFormat says which arrays the vertex program unpacks; p2VertexArrayMask keeps the
 * lighting features p2RefreshLightState chose and gets the others added. */
void p2BuildVertexFormat(void) {
    int lighting;
    int clipping;
    int culling;
    int vertexBlend;

    unsigned int flags = p2ProgramFlags[p2CurrentProgram];
    lighting = (flags >> P2_CAP_LIGHTING) & 1;
    int textureMatrix = (flags >> P2_CAP_TEXTURE_MATRIX) & 1;
    int textured = p2StagesTextured(0, 1, 0);
    flags = p2ProgramFlags[p2CurrentProgram];
    int sprites = p2CurrentPrimitive == P2_PRIM_SPRITE;
    int lines = p2PolygonMode == P2_POLYGON_LINES;
    int texgen = (flags >> P2_CAP_TEXGEN) & 1;
    int multipass = (flags >> P2_CAP_MULTIPASS) & 1;
    clipping = (flags >> P2_CAP_VIEWPORT_CLIPPING) & 1;
    int fog = (flags >> P2_CAP_FOG) & 1;
    culling = (flags >> P2_CAP_CULL_FRONT) & 3;
    int normalize = (flags >> P2_CAP_NORMALIZE_NORMALS) & 1;
    vertexBlend = (flags >> P2_CAP_VERTEX_BLEND) & 1;
    int arrayFormat = (flags >> P2_CAP_ARRAY_FORMAT) & 1;
    int colourMaterial = (flags >> P2_CAP_COLOUR_MATERIAL) & 1;
    int colourUnseen = p2StagesUseVertexColour(1);
    int vertexColourAny = p2StagesUseVertexColour(0);
    flags = p2ProgramFlags[p2CurrentProgram];
    int guardBandClipping = (flags >> P2_CAP_GUARD_BAND_CLIPPING) & 1;
    int fixedPoint = (flags >> P2_CAP_FIXED_POINT) & 1;
    int normals = lighting || p2StagesUseTexgenNormals(0);
    bool colourArray = !(colourUnseen || (lighting && !colourMaterial));
    if (!(p2VertexFormat & P2_FORMAT_RECORDING) && !arrayFormat) {
        p2ChooseVertexFormat(colourArray, normals, vertexBlend, arrayFormat);
    }
    p2VertexArrayMask &= P2_BIT(P2_FEATURE_CALC) | P2_LIGHT_FEATURES;
    if (sprites) {
        p2AddSpriteFormat();
    } else {
        p2VertexArrayMask |= P2_BIT(P2_FEATURE_MODEL_VIEW) | P2_BIT(P2_FEATURE_PROJECTION) | P2_BIT(P2_FEATURE_KICK) |
                             P2_BIT(P2_FEATURE_CONTROL);
    }
    if (fixedPoint) {
        p2VertexArrayMask |= P2_BIT(P2_FEATURE_DECOMPRESSION);
    }
    /* matching construct: p2ConstantColour is tested twice (natural: 24 bytes less) */
    if ((p2ConstantColour != 0 && (p2VertexFormat & P2_FORMAT_COLOURS)) ||
        (p2ConstantColour != 0 && (p2VertexFormat & P2_FORMAT_RECORDING))) {
        p2VertexArrayMask |= P2_BIT(P2_FEATURE_SET_COLOUR);
    }
    if ((vertexColourAny && p2ColorScalerState == 1) || p2ColorScalerState == 2) {
        p2VertexArrayMask |= P2_BIT(P2_FEATURE_SCALE_COLOURS);
    }
    if (p2DrawPipeline == P2_PIPELINE_PARTICLES) {
        p2VertexArrayMask |= P2_BIT(P2_FEATURE_PARTICLES);
    }
    if ((lighting && colourMaterial) || (p2VertexArrayMask & P2_BIT(P2_FEATURE_SCALE_COLOURS))) {
        if (!(p2VertexArrayMask & P2_BIT(P2_FEATURE_PARTICLES))) {
            p2VertexArrayMask |= P2_BIT(P2_FEATURE_CONVERT_COLOUR);
        }
    }
    if (lighting) {
        p2VertexArrayMask |= p2LightingFeatures;
    }
    if (normalize && normals) {
        p2VertexArrayMask |= P2_BIT(P2_FEATURE_NORMALIZE_NORMALS);
    }
    if (vertexBlend) {
        p2VertexArrayMask |= P2_BIT(P2_FEATURE_VERTEX_BLEND);
    }
    if (texgen && (((p2ProgramFlags[p2CurrentProgram] >> P2_CAP_TEXTURE) & 1) ||
                                p2TexgenMode[p2CurrentProgram] == P2_TEXGEN_EYE_MTC)) {
        if (p2TexgenMode[p2CurrentProgram] == P2_TEXGEN_LINEAR_COMBINED) {
            p2VertexArrayMask |= P2_BIT(P2_FEATURE_TEXGEN_MODE4);
        } else {
            p2VertexArrayMask |= P2_BIT(P2_FEATURE_TEXGEN);
        }
    }
    if (textureMatrix && textured) {
        p2VertexArrayMask |= P2_BIT(P2_FEATURE_TEXTURE_MATRIX);
    }
    if (fog) {
        p2VertexArrayMask |= P2_BIT(P2_FEATURE_FOG);
    }
    if ((culling != 0 && !sprites) || clipping || lines) {
        p2VertexArrayMask |= P2_BIT(P2_FEATURE_CLIP_PRIMITIVE) | P2_BIT(P2_FEATURE_CLIP_TRIVIAL);
        if (!guardBandClipping || lines) {
            p2VertexArrayMask |= P2_BIT(P2_FEATURE_CLIPPED);
        }
    }
    if (arrayFormat) {
        p2VertexArrayMask &= ~(P2_LIGHT_FEATURES | P2_BIT(P2_FEATURE_SET_COLOUR) |
                               P2_BIT(P2_FEATURE_NORMALIZE_NORMALS) |
                               P2_BIT(P2_FEATURE_TEXGEN_MODE4) | P2_BIT(P2_FEATURE_MODEL_VIEW) |
                               P2_BIT(P2_FEATURE_TEXGEN) | P2_BIT(P2_FEATURE_TEXTURE_MATRIX) |
                               P2_BIT(P2_FEATURE_PROJECTION) | P2_BIT(P2_FEATURE_FOG));
        if (p2ConstantColour != 0) {
            p2VertexArrayMask &= ~P2_BIT(P2_FEATURE_CONVERT_COLOUR);
            p2VertexArrayMask |= P2_BIT(P2_FEATURE_VU0_PROGRAM);
        } else {
            p2VertexArrayMask |= P2_BIT(P2_FEATURE_CONVERT_COLOUR) | P2_BIT(P2_FEATURE_VU0_PROGRAM);
        }
    }
    if (colourUnseen) {
        p2VertexArrayMask &= ~(P2_LIGHT_FEATURES | P2_BIT(P2_FEATURE_SET_COLOUR) | P2_BIT(P2_FEATURE_CONVERT_COLOUR));
        if (!p2StagesUseTexgenNormals(0) && !(p2VertexFormat & P2_FORMAT_RECORDING) && !arrayFormat) {
            p2VertexFormat &= ~(P2_FORMAT_NORMALS | P2_FORMAT_COLOURS);
        }
    }
    if (lighting && !colourMaterial) {
        p2VertexArrayMask &= ~(P2_BIT(P2_FEATURE_SET_COLOUR) | P2_BIT(P2_FEATURE_CONVERT_COLOUR));
    }
    if (multipass) {
        p2AddSaveFeature(clipping, culling);
        p2VertexArrayMask |= P2_BIT(P2_FEATURE_PASS_OUTPUT);
    }
}

/* Takes merged programs where the list has them: programs that do the work of several features at once. A table fits when the
 * draw has all its features and none of `excluded`. Its program is found by the settings of its lowest and its highest
 * feature, the others' do not count. The lowest feature then stands for all of them: its slot gets the merged programs, and
 * the bits of the others leave `out`. Returns 1 when one was taken, and the caller goes on with the tables of more features. */
int p2SelectVariantTables(p2VariantTable *table, long long *out) {
    int found = 0;
    int lowestBit;
    for (; table != 0; table = table->next) {
        long long key = table->key;
        if (key == (key & p2VertexArrayMask) && !(table->excluded & p2VertexArrayMask)) {
            for (lowestBit = 0; lowestBit < 32; lowestBit++) {
                if (key & (1LL << lowestBit)) break;
            }
            int highestBit = 32;
            for (; highestBit > 0; highestBit--) {
                if (key & (1LL << highestBit)) break;
            }
            p2VariantSlot *slot = &p2VariantSlots[lowestBit];
            int index = slot->index | (p2VariantSlots[highestBit].index << table->shift);
            int program = table->programs[index];
            if (program != -1) {
                slot->index = index;
                slot->programs = table->programs;
                *out &= ~table->key | (1LL << lowestBit);
                int programFlags = p2VuPrograms[program].flags;
                int lightingBits = programFlags & P2_LIGHTING_MATRICES;
                if (lightingBits != 0) {
                    p2VuProgramLightingBits = (p2VuProgramLightingBits & P2_LIGHTING_BITS) | lightingBits;
                }
                int spriteBits = programFlags & P2_OUTPUT_BITS;
                if (spriteBits != 0) {
                    p2VuProgramSpriteBits = spriteBits;
                }
                found = 1;
            }
        }
    }
    return found;
}

/* STMASK patterns: write only the last three words of each vector, or only the second. */
#define P2_PASS_MASK 0x03030303
#define P2_PALETTE_FLAG_MASK 0xF3F3F3F3
/* The palette flag, the second byte of a V4-8 vector: set when both stages draw paletted textures. */
#define P2_PALETTE_FLAG_BOTH 0xFF00
#define P2_PALETTE_FLAG_OTHER 0x100


/* Selects the program of a feature: the one of `programs` with this setting. */
static inline void p2SelectProgram(int feature, int *programs, int setting) {
    p2VariantSlots[feature].index = setting;
    p2VariantSlots[feature].programs = programs;
}

/* Selects the program that keeps vertices for the next pass, and the end of a pass that goes with it. */
static inline void p2SelectSaveProgram(int feature, int *programs, int colourUnseen, int normals) {
    p2VariantSlots[feature].index = 0;
    p2VariantSlots[feature].programs = programs;
    p2VariantSlots[P2_FEATURE_PASS_OUTPUT].index = P2_PASS_GOTO;
    if (p2CurrentPrimitive == P2_PRIM_TRIANGLE_STRIPS) {
        p2VariantSlots[feature].index |= P2_SAVE_STRIPS;
    }
    if (colourUnseen) {
        p2VariantSlots[feature].index |= P2_SAVE_NO_COLOUR;
    }
    if (!normals) {
        p2VariantSlots[feature].index |= P2_SAVE_NO_NORMALS;
    }
}

/* With guard band clipping nothing is cut: selects the program that drops culled primitives, and with viewport clipping
 * the ones outside. */
static inline void p2SelectGuardBandClipper(int viewportClipping, int culling) {
    if (viewportClipping) {
        if (culling == P2_CULLS_FRONT) {
            p2VariantSlots[P2_FEATURE_CLIP_TRIVIAL].index = P2_CLIP_REJECT_CULL_FRONT;
        } else if (culling == P2_CULLS_BACK) {
            p2VariantSlots[P2_FEATURE_CLIP_TRIVIAL].index = P2_CLIP_REJECT_CULL_BACK;
        } else {
            p2VariantSlots[P2_FEATURE_CLIP_TRIVIAL].index = P2_CLIP_CULL_BOTH;
        }
    } else if (culling == P2_CULLS_FRONT) {
        p2VariantSlots[P2_FEATURE_CLIP_TRIVIAL].index = P2_CLIP_CULL_FRONT;
    } else if (culling == P2_CULLS_BACK) {
        p2VariantSlots[P2_FEATURE_CLIP_TRIVIAL].index = P2_CLIP_CULL_BACK;
    } else {
        p2VariantSlots[P2_FEATURE_CLIP_TRIVIAL].index = P2_CLIP_CULL_BOTH;
    }
}

/* What goes before a full clipper, as P2_CLIP_*. A full clipper reads the colours as floats. They are turned into floats ahead of it
 * unless nobody sees them, or an earlier program has left them as floats (vertexColour). */
static inline int p2FullClipper(int colourUnseen, int vertexColour) {
    return colourUnseen ? P2_CLIP_STANDARD : !vertexColour; /* 1 is P2_CLIP_COLOUR_TO_FLOAT */
}

/* What prepares a primitive for a full clipper. */
static inline int p2ClipSetupProgram(void) {
    return p2ClipSetupPrograms[p2CurrentPrimitive == P2_PRIM_TRIANGLE_FAN];
}

/* How a batch is drawn: P2_KICK_*. */
static inline int p2KickSetting(int colourUnseen, int vertexColour) {
    int setting = p2CurrentPrimitive == P2_PRIM_TRIANGLE_STRIPS; /* P2_KICK_STRIPS */
    setting |= p2StagesTextured(0, 1, 0) ? 0 : P2_KICK_UNTEXTURED;
    setting |= colourUnseen ? P2_KICK_COLOUR_UNSEEN : 0;
    setting |= vertexColour ? P2_KICK_CONVERT : 0;
    return setting;
}

/* Adds the programs of the passes behind the first to function table 0. When the vertices are kept for the next pass, each
 * pass needs one program, the one that makes its texture coordinates, or P2_CONTROL_NOP. When they are not, the finished
 * packet is drawn again for each pass, behind P2_CONTROL_SWITCH_CONTEXT. The game never draws in several passes. */
static inline void p2AppendPassPrograms(int multipass, long long mask, int &count) {
    int stage;

    if (multipass) {
        if (mask & P2_SAVE_FEATURES) {
            p2FunctionTables[count++] = p2ControlPrograms[P2_CONTROL_SWITCH_CONTEXT];
            for (stage = 1; stage <= p2ExtraPassCount; stage++) {
                unsigned int stageFlags = p2ProgramFlags[stage];
                int texgen = (stageFlags >> P2_CAP_TEXGEN) & 1;
                int stageTextured = (stageFlags >> P2_CAP_TEXTURE) & 1;

                if (texgen && stageTextured) {
                    if ((mask & P2_BIT(P2_FEATURE_SAVE_TEXGEN_MODE4)) && p2TexgenMode[stage] == P2_TEXGEN_LINEAR_COMBINED) {
                        p2FunctionTables[count++] = p2TexgenMode4Programs[0];
                    } else {
                        p2FunctionTables[count++] = p2TexgenPrograms[p2TexgenMode[stage]];
                    }
                } else {
                    p2FunctionTables[count++] = p2ControlPrograms[P2_CONTROL_NOP];
                }
            }
        } else {
            if (p2VuProgramSpriteBits & P2_OUTPUT_UNTEXTURED) {
                p2VariantSlots[P2_FEATURE_PASS_OUTPUT].index = P2_PASS_XGKICK_UNTEXTURED;
            }
            for (stage = 2; stage <= p2ExtraPassCount; stage++) {
                p2FunctionTables[count++] = p2ControlPrograms[P2_CONTROL_SWITCH_CONTEXT];
                p2FunctionTables[count++] = p2PassOutputPrograms[p2VariantSlots[P2_FEATURE_PASS_OUTPUT].index];
            }
            /* matching construct: `> 1`, not `>= 2`; the compare then goes through at */
            if (p2ExtraPassCount > 1) {
                p2FunctionTables[count++] = p2ControlPrograms[P2_CONTROL_SWITCH_CONTEXT];
            }
        }
    }
}

/* Chooses the VU1 programs of a draw and lists them in the function tables, which the programs run through:
 *   table 0  one program for each feature in p2VertexArrayMask, in the order of the features, then those of the later passes
 *   table 1  what runs on each clipped primitive: its setup, the end of the stage, then what is left to do with it
 * First every feature's slot gets its programs and the setting the draw's state asks for. Then merged programs replace those
 * of features that have one in common, unless the current program wants them separate. */
void p2BuildFunctionTables(void) {
    long long mask;
    int separatePrograms;
    int multipass;
    int viewportClipping;
    int oldSpriteBits;
    int culling;                        /* 1 front faces, 2 back faces, 3 both */
    int vertexColour;
    int colourUnseen;
    int guardBandClipping;
    int clippedPrograms[3];             /* what runs on the primitives a full clipper leaves: fog, culling, the kick */

    mask = p2VertexArrayMask;
    separatePrograms = (p2ProgramFlags[p2CurrentProgram] >> P2_CAP_SEPARATE_PROGRAMS) & 1;
    int cpuLightLoading = (p2ProgramFlags[p2CurrentProgram] >> P2_CAP_CPU_LIGHT_LOADING) & 1;
    culling = (p2ProgramFlags[p2CurrentProgram] >> P2_CAP_CULL_FRONT) & 3;
    vertexColour = (mask & P2_VERTEX_COLOUR_FEATURES) ||
                   ((mask & P2_BIT(P2_FEATURE_TEXGEN)) && p2TexgenMode[0] == P2_TEXGEN_EYE_MTC);
    colourUnseen = p2StagesUseVertexColour(1);
    unsigned int flags = p2ProgramFlags[p2CurrentProgram];
    int objectSpaceLights = mask & (P2_BIT(P2_FEATURE_INFINITE_LIGHTS) | P2_BIT(P2_FEATURE_LOCAL_OBJECT_LIGHTS));
    int clippedCount = 0;
    int clipSetup = 0;
    int oldLightingBits = p2VuProgramLightingBits;
    oldSpriteBits = p2VuProgramSpriteBits;
    p2VuProgramSpriteBits = 0;
    multipass = (flags >> P2_CAP_MULTIPASS) & 1;
    guardBandClipping = (flags >> P2_CAP_GUARD_BAND_CLIPPING) & 1;
    viewportClipping = (flags >> P2_CAP_VIEWPORT_CLIPPING) & 1;
    int eyeNormals = (mask & P2_EYE_NORMAL_FEATURES) || p2StagesUseTexgenNormals(0);
    p2VuProgramLightingBits = 0;
    if (eyeNormals) {
        p2VuProgramLightingBits |= P2_LIGHTING_NORMAL_MATRIX;
    }
    if (objectSpaceLights && !cpuLightLoading) {
        p2VuProgramLightingBits |= p2LightingProgramBits;
    }
    int kick = p2KickSetting(colourUnseen, vertexColour);
    if (p2ConstantColour != 0) {
        int arrayFormat = (p2ProgramFlags[p2CurrentProgram] >> P2_CAP_ARRAY_FORMAT) & 1;
        if ((p2VertexFormat & P2_FORMAT_COLOURS) && !(p2VertexFormat & P2_FORMAT_RECORDING) && !arrayFormat) {
            p2VertexFormat &= ~P2_FORMAT_COLOURS;
        }
    }
    if (mask & P2_BIT(P2_FEATURE_DECOMPRESSION)) {
        p2SelectProgram(P2_FEATURE_DECOMPRESSION, p2DecompressionPrograms, 0);
    }
    if (mask & P2_BIT(P2_FEATURE_PARTICLES)) {
        bool counted = p2CurrentParticleFormat != 0 && p2CurrentParticleFormat->lifetimeCount > 0;

        p2SelectProgram(P2_FEATURE_PARTICLES, p2ParticlePrograms,
                        ((p2VertexFormat & P2_FORMAT_SPRITE_ROTATIONS) ? 1 : 0) | (counted ? 2 : 0));
    }
    if (mask & P2_BIT(P2_FEATURE_VERTEX_BLEND)) {
        p2SelectProgram(P2_FEATURE_VERTEX_BLEND, p2BlendPrograms,
                        (p2VertexFormat & P2_FORMAT_NORMALS) | (p2BlendWeightCount - 1) << 1);
    }
    if (mask & P2_BIT(P2_FEATURE_SET_COLOUR)) {
        p2SelectProgram(P2_FEATURE_SET_COLOUR, p2SetColourPrograms, 0);
    }
    if (mask & P2_BIT(P2_FEATURE_CONVERT_COLOUR)) {
        p2SelectProgram(P2_FEATURE_CONVERT_COLOUR, p2ConvertColourPrograms, 0);
    }
    p2SelectProgram(P2_FEATURE_MODEL_VIEW, p2ModelViewPrograms, eyeNormals);
    if (mask & P2_BIT(P2_FEATURE_PROJECTION)) {
        p2SelectProgram(P2_FEATURE_PROJECTION, p2ProjectionPrograms,
                        p2VariantSlots[32].index); /* always 0: no feature has slot 32, and there is one program */
    }
    if (mask & P2_BIT(P2_FEATURE_SPRITES)) {
        int arrayFormat = (p2ProgramFlags[p2CurrentProgram] >> P2_CAP_ARRAY_FORMAT) & 1;

        p2SelectProgram(P2_FEATURE_SPRITES, p2SpritePrograms,
                        p2SpriteSizeMode | ((p2VertexFormat & P2_FORMAT_SPRITE_ROTATIONS) ? P2_SPRITE_ROTATION : 0));
        p2SelectProgram(P2_FEATURE_KICK_SPRITES, p2KickSpritePrograms, vertexColour ? 1 : 0);
        if (!(p2VertexFormat & P2_FORMAT_RECORDING) && !arrayFormat && p2SpriteSizeMode < 3) {
            p2VertexFormat &= ~P2_FORMAT_TEXCOORDS;
        }
    }
    if (mask & P2_BIT(P2_FEATURE_TEXGEN_MODE4)) {
        p2SelectProgram(P2_FEATURE_TEXGEN_MODE4, p2TexgenPrograms, 0); /* TEXGEN_LINEAR, which is in both lists */
    }
    if (mask & P2_BIT(P2_FEATURE_TEXGEN)) {
        p2SelectProgram(P2_FEATURE_TEXGEN, p2TexgenPrograms, p2TexgenMode[0]);
    }
    if (mask & P2_BIT(P2_FEATURE_TEXTURE_MATRIX)) {
        p2SelectProgram(P2_FEATURE_TEXTURE_MATRIX, p2TextureMatrixPrograms,
                        (p2ProgramFlags[p2CurrentProgram] >> P2_CAP_PROJECTIVE_TEXTURE) & 1);
    }
    if (mask & P2_BIT(P2_FEATURE_FOG)) {
        p2SelectProgram(P2_FEATURE_FOG, p2FogPrograms, p2FogMode);
        if (!guardBandClipping) {
            clippedPrograms[clippedCount++] = p2ClippedPrograms[P2_CLIPPED_FOG + p2FogMode];
        }
    }
    if (mask & P2_BIT(P2_FEATURE_VU0_PROGRAM)) {
        p2SelectProgram(P2_FEATURE_VU0_PROGRAM, p2Vu0VariantPrograms, p2GetVu0Program());
    }
    if (mask & P2_BIT(P2_FEATURE_PASS_OUTPUT)) {
        int laterEyeNormals = p2StagesUseTexgenNormals(1);

        p2VariantSlots[P2_FEATURE_PASS_OUTPUT].programs = p2PassOutputPrograms;
        if (mask & P2_BIT(P2_FEATURE_SAVE_TEXGEN_MODE4)) {
            p2SelectSaveProgram(P2_FEATURE_SAVE_TEXGEN_MODE4, p2SaveTexgenMode4Programs, colourUnseen, laterEyeNormals);
        } else if (mask & P2_BIT(P2_FEATURE_SAVE_TEXGEN)) {
            p2SelectSaveProgram(P2_FEATURE_SAVE_TEXGEN, p2SaveTexgenPrograms, colourUnseen, laterEyeNormals);
        } else if (mask & P2_BIT(P2_FEATURE_SAVE)) {
            p2SelectSaveProgram(P2_FEATURE_SAVE, p2SavePrograms, colourUnseen, 1);
        } else {
            p2VariantSlots[P2_FEATURE_PASS_OUTPUT].index = P2_PASS_XGKICK;
        }
    }
    /* Clipping: polygons drawn as lines always go through a full clipper. Otherwise it is the full clipper, or with guard
     * band clipping a program that keeps or drops whole primitives. */
    if (p2PolygonMode == P2_POLYGON_LINES &&
        (p2CurrentPrimitive == P2_PRIM_TRIANGLE || p2CurrentPrimitive == P2_PRIM_TRIANGLE_STRIP ||
         p2CurrentPrimitive == P2_PRIM_TRIANGLE_STRIPS || p2CurrentPrimitive == P2_PRIM_TRIANGLE_FAN)) {
        p2SelectProgram(P2_FEATURE_CLIP_PRIMITIVE, p2ClipPrimitivePrograms,
                        p2CurrentPrimitive | P2_CLIP_PRIMITIVE_CULL);
        p2SelectProgram(P2_FEATURE_CLIP_TRIVIAL, p2ClipTrivialPrograms, p2FullClipper(colourUnseen, vertexColour));
        p2SelectProgram(P2_FEATURE_KICK, p2KickPrograms, kick);
        clipSetup = p2ClipSetupProgram();
        clippedPrograms[clippedCount++] = p2ClippedPrograms[P2_CLIPPED_KICK_LINES];
    } else if (culling != 0) {
        p2SelectProgram(P2_FEATURE_CLIP_PRIMITIVE, p2ClipPrimitivePrograms,
                        p2CurrentPrimitive | P2_CLIP_PRIMITIVE_CULL);
        p2VariantSlots[P2_FEATURE_CLIP_TRIVIAL].programs = p2ClipTrivialPrograms;
        p2SelectProgram(P2_FEATURE_KICK, p2KickPrograms, kick);
        if (guardBandClipping) {
            p2SelectGuardBandClipper(viewportClipping, culling);
        } else {
            p2VariantSlots[P2_FEATURE_CLIP_TRIVIAL].index = p2FullClipper(colourUnseen, vertexColour);
            clipSetup = p2ClipSetupProgram();
            clippedPrograms[clippedCount++] = p2ClippedPrograms[P2_CLIPPED_CULL - 1 + culling];
            clippedPrograms[clippedCount++] = p2ClippedPrograms[P2_CLIPPED_KICK];
        }
    } else if (mask & P2_BIT(P2_FEATURE_CLIP_TRIVIAL)) {
        p2SelectProgram(P2_FEATURE_CLIP_PRIMITIVE, p2ClipPrimitivePrograms,
                        (p2VertexFormat & P2_FORMAT_SPRITE_ROTATIONS) ? P2_PRIM_TRIANGLE : p2CurrentPrimitive);
        p2VariantSlots[P2_FEATURE_CLIP_TRIVIAL].programs = p2ClipTrivialPrograms;
        if (guardBandClipping) {
            p2VariantSlots[P2_FEATURE_CLIP_TRIVIAL].index = P2_CLIP_REJECT;
        } else {
            p2VariantSlots[P2_FEATURE_CLIP_TRIVIAL].index = p2FullClipper(colourUnseen, vertexColour);
            clipSetup = p2ClipSetupProgram();
            clippedPrograms[clippedCount++] = p2ClippedPrograms[P2_CLIPPED_KICK];
        }
        p2SelectProgram(P2_FEATURE_KICK, p2KickPrograms, kick);
    } else {
        p2SelectProgram(P2_FEATURE_KICK, p2KickPrograms, kick);
    }
    /* Merged programs, from those of two features on, until a list has none that fits. */
    int i;
    if (!separatePrograms) {
        for (i = 0; i < P2_VARIANT_LIST_COUNT; i++) {
            if (!p2SelectVariantTables(p2VariantLists[i], &mask)) {
                break;
            }
        }
    }
    mask &= ~(P2_BIT(P2_FEATURE_CLIPPED) | P2_BIT(P2_FEATURE_CALC));
    int count = 0;
    for (i = 0; i < 32; i++) {
        if (mask & (1 << i)) {
            p2FunctionTables[count++] = p2VariantSlots[i].programs[p2VariantSlots[i].index];
        }
    }
    p2AppendPassPrograms(multipass, mask, count);
    /* What stands behind a table of more than twelve entries moves with its size, so the lights and the blend matrices are sent
     * again. matching construct: `> 12`, not `>= 13`, as above */
    if ((p2FunctionTableSizes[0] > P2_VU_FUNCTION_TABLE_ENTRIES || count > P2_VU_FUNCTION_TABLE_ENTRIES) && p2FunctionTableSizes[0] != count) {
        p2DirtyFlags |= P2_DIRTY_BLEND_MATRICES | P2_DIRTY_LIGHTS;
    }
    p2FunctionTableSizes[0] = count;
    if (clippedCount != 0) {
        p2FunctionTableSizes[1] = clippedCount + 2;
        p2FunctionTables[count++] = clipSetup;
        p2FunctionTables[count++] = p2ControlPrograms[P2_CONTROL_END_STAGE];
        for (i = 0; i < clippedCount; i++) {
            p2FunctionTables[count++] = clippedPrograms[i];
        }
    } else if (guardBandClipping && (culling != 0 || (mask & P2_BIT(P2_FEATURE_CLIP_TRIVIAL)))) {
        p2FunctionTableSizes[1] = 1;
        p2FunctionTables[count++] = p2ControlPrograms[P2_CONTROL_END_STAGE];
    } else {
        p2FunctionTableSizes[1] = 0;
    }
    p2FunctionTables[count] = p2ControlPrograms[P2_CONTROL_PATH];
    /* What the chosen programs read and write decides the GIF tags and the lighting programs. */
    if (oldSpriteBits != p2VuProgramSpriteBits) {
        p2DirtyFlags |= P2_DIRTY_GIF_TAGS;
    }
    if (oldLightingBits != p2VuProgramLightingBits) {
        p2DirtyFlags |= P2_DIRTY_LIGHTING_FUNCTIONS;
    }
}

p2DmaTag p2PassSetupTag = { 3, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2PassSetupUnpack = { P2_VU_PASSES, 2, P2_VIF_UNPACK_V4 | P2_VIF_UNPACK_MASKED };
p2VifCode p2PassSetupFlushe = { 0, 0, P2_VIF_FLUSHE };
p2VifCode p2PassSetupStmask = { 0, 0, P2_VIF_STMASK };
p2VifCode p2PaletteFlagUnpack = { P2_VU_GIF_TAG, 1, P2_VIF_UNPACK_V4 | P2_VIF_UNPACK_BYTES | P2_VIF_UNPACK_MASKED };

/* Sends the multipass setup when the current program draws in passes: for each pass a vector of
 * the PRIM words of its two GIF tags and the address of its VU program, then the palette flag. */
void p2SendPassSetup(void) {
    int pass;

    if ((p2ProgramFlags[p2CurrentProgram] >> P2_CAP_MULTIPASS) & 1) {
        int mode = p2GetPassTexgenMode();
        p2PacketCursor packet;
        packet.byte = p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
        unsigned __int128 *start = packet.quad;
        p2PassSetupTag.qwc = p2ExtraPassCount + 3;
        *packet.tag = p2PassSetupTag;
        packet.word += 4;
        *packet.code++ = p2PassSetupFlushe;
        *packet.code++ = p2PassSetupStmask;
        *packet.word++ = P2_PASS_MASK;
        p2PassSetupUnpack.num = p2ExtraPassCount + 1;
        *packet.code++ = p2PassSetupUnpack;
        for (pass = 0; pass <= p2ExtraPassCount; pass++) {
            unsigned int tag;
            unsigned int clippedTag;
            p2GetPassPrims(pass, &tag, &clippedTag);
            *packet.word++ = 0;
            *packet.word++ = tag;
            *packet.word++ = clippedTag;
            *packet.word++ = p2GetPassProgramAddress(pass + 1, mode);
        }
        if (p2CurrentPassState.paletted.stages == P2_STAGES_BOTH_PALETTED) {
            *packet.code++ = p2PassSetupStmask;
            *packet.word++ = P2_PALETTE_FLAG_MASK;
            *packet.code++ = p2PaletteFlagUnpack;
            *packet.word++ = P2_PALETTE_FLAG_BOTH;
        } else {
            *packet.code++ = p2PassSetupStmask;
            *packet.word++ = P2_PALETTE_FLAG_MASK;
            *packet.code++ = p2PaletteFlagUnpack;
            *packet.word++ = P2_PALETTE_FLAG_OTHER;
        }
        int quadwords = p2ExtraPassCount + P2_PASS_SETUP_QWC;
        for (int i = 0; i < quadwords; i++) {
            p2SentPassSetup[i] = start[i + 1];
        }
        p2EndVif1Write(packet.word);
    }
}

/* The features of p2VertexArrayMask whose programs need every component of the vertex format. */
#define P2_FULL_FORMAT_FEATURES                                                                \
    (P2_LIGHT_FEATURES | P2_BIT(P2_FEATURE_TEXTURE_MATRIX) | P2_BIT(P2_FEATURE_SPRITES) |        \
     P2_BIT(P2_FEATURE_SCALE_COLOURS) | P2_BIT(P2_FEATURE_CLIP_PRIMITIVE) |                      \
     P2_BIT(P2_FEATURE_CLIP_TRIVIAL) | P2_BIT(P2_FEATURE_FOG) | P2_BIT(P2_FEATURE_KICK_SPRITES))

/* Gives the next array of a batch buffer its place, `batch` vertices at `address`, counted from the buffer's start. */
static inline void p2PlaceArray(short &array, int &address, int batch) {
    array = address - p2VuBuffers.base;
    address += batch;
}

/* Lays the VU1 data memory out for the current program and vertex format:
 *   function table 0 | lighting block | blend matrices | batch buffer | batch buffer
 * A batch buffer has an array for every component of the vertices and behind them the room for the GS packet the programs make
 * of them. Everything ahead of the batch buffers has a fixed size, so what is left decides how many vertices a batch holds. If
 * that is less than sixteen with the blend matrices in place, only their address is cleared. */
void p2LayoutVuBuffers(void) {
    /* matching construct: the order of the declarations gives retail's registers and stack slots; with the values set
     * where they are declared, the first registers saved and cleared differ */
    int vertexBlend;
    int lighting;
    int arrayFormat;
    int address;
    int inputQuadwords;
    int components;

    int addedNormals = 0;
    int secondSpriteArray = 0;
    int sprites = 0;
    int outputQuadwords = P2_VU_OUTPUT_VERTEX;
    unsigned int flags = p2ProgramFlags[p2CurrentProgram];
    vertexBlend = (flags >> P2_CAP_VERTEX_BLEND) & 1;
    lighting = (flags >> P2_CAP_LIGHTING) & 1;
    int clipping = (flags >> P2_CAP_VIEWPORT_CLIPPING) & 1;
    int textured = p2StagesTextured(0, 1, 0);
    int vertexColour = p2StagesUseVertexColour(1);
    flags = p2ProgramFlags[p2CurrentProgram];
    inputQuadwords = 2;
    components = P2_FORMAT_TEXCOORDS;
    int recording = p2VertexFormat & P2_FORMAT_RECORDING;
    int oldBlendMatrices = p2VuBuffers.blendMatrices;
    int oldLighting = p2VuBuffers.lighting;
    arrayFormat = (flags >> P2_CAP_ARRAY_FORMAT) & 1;
    int separatePrograms = (flags >> P2_CAP_SEPARATE_PROGRAMS) & 1;
    int multipass = (flags >> P2_CAP_MULTIPASS) & 1;
    /* The arrays a batch buffer needs, a quadword a vertex in each: positions and texture coordinates, and what the format has. */
    if (p2VertexFormat & P2_FORMAT_NORMALS) {
        components |= P2_FORMAT_NORMALS;
        inputQuadwords += 1;
    }
    if ((vertexColour == 0 && recording == 0) || recording != 0) {
        components |= P2_FORMAT_COLOURS;
        inputQuadwords += 1;
    }
    if (p2VertexFormat & P2_FORMAT_BLEND) {
        components |= P2_FORMAT_BLEND;
        if (p2BlendWeightCount > 1) {
            components |= P2_FORMAT_BLEND_WEIGHTS;
            inputQuadwords += 2;
        } else {
            inputQuadwords += 1;
        }
    }
    if (p2CurrentPrimitive == P2_PRIM_SPRITE) {
        sprites = 1;
        inputQuadwords += 1;
        if (!(p2VertexFormat & P2_FORMAT_SPRITE_ROTATIONS)) {
            outputQuadwords *= 2; /* two corners */
            secondSpriteArray = 1;
            inputQuadwords += 1;
        } else if (p2VertexFormat & P2_FORMAT_TEXCOORDS) {
            secondSpriteArray = 1;
            inputQuadwords += 1;
        }
        if (p2VertexFormat & P2_FORMAT_SPRITE_WORDS) {
            components |= P2_FORMAT_SPRITE_WORDS;
        }
    }
    /* The clipper cuts its polygons in the normals' place, so a batch without one gets it. */
    if ((clipping != 0 || recording != 0) && !(components & (P2_FORMAT_NORMALS | P2_FORMAT_BLEND_WEIGHTS)) &&
        sprites == 0) {
        addedNormals = 1;
        components |= P2_FORMAT_NORMALS;
        inputQuadwords += 1;
    }
    /* A draw whose programs do not read them all goes without the arrays it does not use, and its batches hold more. */
    if (!(p2VertexArrayMask & P2_FULL_FORMAT_FEATURES) && separatePrograms == 0 && recording == 0 && multipass == 0) {
        if (textured != 0 && !(components & P2_FORMAT_COLOURS)) {
            if (p2StagesUseTexgenNormals(0) == 0) {
                components &= ~(P2_FORMAT_NORMALS | P2_FORMAT_COLOURS);
            } else {
                components &= ~P2_FORMAT_COLOURS;
            }
        } else if (textured == 0) {
            if (p2CurrentPrimitive == P2_PRIM_TRIANGLE_STRIP || p2CurrentPrimitive == P2_PRIM_TRIANGLE) {
                components &= ~(P2_FORMAT_NORMALS | P2_FORMAT_TEXCOORDS);
            } else {
                components &= ~P2_FORMAT_NORMALS;
            }
        }
        inputQuadwords = 1;
        if (components & P2_FORMAT_BLEND_WEIGHTS) inputQuadwords += 1;
        if (components & P2_FORMAT_BLEND) inputQuadwords += 1;
        if (components & P2_FORMAT_COLOURS) inputQuadwords += 1;
        if (components & P2_FORMAT_NORMALS) inputQuadwords += 1;
        if (components & P2_FORMAT_TEXCOORDS) inputQuadwords += 1;
    }
    /* The addresses: behind function table 0 the lighting block, then the blend matrices of four quadwords each. */
    address = (p2FunctionTableSizes[0] > P2_VU_FUNCTION_TABLE_ENTRIES ? p2FunctionTableSizes[0]
                                                                      : P2_VU_FUNCTION_TABLE_ENTRIES) +
              P2_VU_FUNCTION_TABLE_0;
    /* a list recorded without clipping leaves room for two more programs */
    if (recording != 0 && clipping == 0 && p2FunctionTableSizes[0] + 2 > P2_VU_FUNCTION_TABLE_ENTRIES) {
        address += 2;
    }
    if ((recording != 0 && addedNormals == 0 && (p2VertexFormat & P2_FORMAT_NORMALS)) ||
        (recording == 0 && (lighting != 0 || arrayFormat != 0))) {
        p2VuBuffers.lighting = address;
        address += p2LightingBlockQuadwords();
        if (p2VuBuffers.lighting != oldLighting) {
            p2DirtyFlags |= P2_DIRTY_LIGHTS;
        }
    } else {
        p2VuBuffers.lighting = -1;
    }
    if ((recording != 0 && (p2VertexFormat & P2_FORMAT_BLEND)) || (recording == 0 && vertexBlend != 0)) {
        p2VuBuffers.blendMatrices = address;
        address += (p2BlendMatrixCount < P2_VU_MIN_BLEND_MATRICES ? P2_VU_MIN_BLEND_MATRICES : p2BlendMatrixCount) * 4;
        if (P2_VU1_QUADWORDS - address < (inputQuadwords + outputQuadwords) * 2 * P2_VU_MIN_BATCH + 2 * P2_VU_BATCH_FIXED) {
            p2VuBuffers.blendMatrices = -1;
            return;
        }
        if (p2VuBuffers.blendMatrices != oldBlendMatrices) {
            p2DirtyFlags |= P2_DIRTY_BLEND_MATRICES;
        }
    } else {
        p2VuBuffers.blendMatrices = -1;
    }
    /* The rest is for two batch buffers of `batch` vertices, one filled while the other is drawn. */
    int batch = P2_VU1_QUADWORDS - address;
    batch -= 2 * P2_VU_BATCH_FIXED;
    batch /= (inputQuadwords + outputQuadwords) * 2;
    p2VuBuffers.base = address;
    address += P2_VU_BATCH_HEADER;
    /* Where the arrays start, from the start of a batch buffer; -1 for one it does not have. */
    p2VuBuffers.positions = address - p2VuBuffers.base;
    address += batch;
    p2VuBuffers.offset = batch * (inputQuadwords + outputQuadwords) + P2_VU_BATCH_FIXED;
    if (components & P2_FORMAT_TEXCOORDS) {
        p2PlaceArray(p2VuBuffers.texCoords, address, batch);
    } else {
        p2VuBuffers.texCoords = -1;
    }
    if (components & P2_FORMAT_COLOURS) {
        p2PlaceArray(p2VuBuffers.colours, address, batch);
    } else {
        p2VuBuffers.colours = -1;
    }
    if (components & P2_FORMAT_NORMALS) {
        p2PlaceArray(p2VuBuffers.normals, address, batch);
    } else {
        p2VuBuffers.normals = -1;
    }
    if (components & P2_FORMAT_BLEND_WEIGHTS) {
        p2PlaceArray(p2VuBuffers.blendWeights, address, batch);
        if (p2VuBuffers.normals == -1) {
            p2VuBuffers.normals = p2VuBuffers.blendWeights;
        }
    } else if (sprites != 0) {
        p2PlaceArray(p2VuBuffers.normals, address, batch);
        if (secondSpriteArray != 0) {
            p2PlaceArray(p2VuBuffers.blendWeights, address, batch);
            p2VuBuffers.blendIndices = -1;
        } else {
            p2VuBuffers.blendWeights = -1;
        }
    } else {
        p2VuBuffers.blendWeights = -1;
    }
    if (components & P2_FORMAT_BLEND) {
        p2PlaceArray(p2VuBuffers.blendIndices, address, batch);
    } else {
        p2VuBuffers.blendIndices = -1;
    }
    p2VuBuffers.output = address + P2_VU_OUTPUT_GAP - p2VuBuffers.base;
    /* The programs work on four vertices at a time and write up to three behind the last; the limit is even. */
    p2VuBuffers.batchVertexLimit = (batch - 3) & 0xFFFFE;
    if (p2CurrentPrimitive == P2_PRIM_SPRITE && (p2VertexFormat & P2_FORMAT_SPRITE_ROTATIONS)) {
        p2VuBuffers.batchVertexLimit /= 6; /* sprites, of two triangles each */
    }
}

p2DmaTag p2VuBufferLayoutTag = { 3, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2VuBufferBytesUnpack = { P2_VU_LAYOUT_ARRAYS | P2_VIF_UNPACK_UNSIGNED, 2, P2_VIF_UNPACK_V4 | P2_VIF_UNPACK_BYTES };
p2VifCode p2VuBufferHalvesUnpack = { P2_VU_LAYOUT_OUTPUT, 1, P2_VIF_UNPACK_V4 | P2_VIF_UNPACK_HALFWORDS };
p2VifCode p2VuBufferLayoutFlush = { 0, 0, P2_VIF_FLUSH };
p2VifCode p2VuBufferBase = { 0, 0, P2_VIF_BASE };
p2VifCode p2VuBufferOffset = { 0, 0, P2_VIF_OFFSET };

/* The packet of p2SendVuBufferLayout. Its three quadwords behind the tag are what the state cache keeps. */
typedef struct p2VuBufferPacket {
    p2VifCode flush;
    p2VifCode bytesUnpack;
    unsigned char positions;
    unsigned char normals;
    unsigned char colours;
    unsigned char texCoords;
    unsigned char blendWeights;
    unsigned char blendIndices;
    unsigned char lighting;
    unsigned char blendMatrices;
} p2VuBufferPacket;

typedef struct p2VuDoubleBufferPacket {
    p2VifCode halvesUnpack;
    short output;
    short firstBuffer;
    short secondBuffer;
    short unused;
    p2VifCode pad[3];
    p2VifCode base;
    p2VifCode offset;
} p2VuDoubleBufferPacket;

/* Tells the VU1 programs where the arrays of a batch are (p2VuBuffers), and the VIF where the two batch buffers are, by
 * its BASE and OFFSET registers. p2VifBase and p2VifOffset keep those two for the state cache. */
void p2SendVuBufferLayout(void) {
    unsigned int *packet = (unsigned int *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    *(p2DmaTag *)packet = p2VuBufferLayoutTag;
    __int128 *data = (__int128 *)(packet + 4);
    p2VuBufferPacket *arrays = (p2VuBufferPacket *)(packet + 4);
    arrays->flush = p2VuBufferLayoutFlush;
    arrays->bytesUnpack = p2VuBufferBytesUnpack;
    arrays->positions = p2VuBuffers.positions;
    arrays->normals = p2VuBuffers.normals;
    arrays->colours = p2VuBuffers.colours;
    arrays->texCoords = p2VuBuffers.texCoords;
    arrays->blendWeights = p2VuBuffers.blendWeights;
    arrays->blendIndices = p2VuBuffers.blendIndices;
    arrays->lighting = p2VuBuffers.lighting;
    arrays->blendMatrices = p2VuBuffers.blendMatrices;
    p2VuDoubleBufferPacket *buffers = (p2VuDoubleBufferPacket *)(packet += 8);
    buffers->halvesUnpack = p2VuBufferHalvesUnpack;
    buffers->output = p2VuBuffers.output;
    buffers->firstBuffer = p2VuBuffers.base;
    buffers->secondBuffer = p2VuBuffers.offset + p2VuBuffers.base;
    buffers->unused = -1;
    p2VuBufferBase.immediate = p2VuBuffers.base;
    p2VifBase = p2VuBuffers.base;
    p2VuBufferOffset.immediate = p2VuBuffers.offset;
    p2VifOffset = p2VuBuffers.offset;
    buffers->pad[0] = p2VuBufferLayoutNop;
    buffers->pad[1] = p2VuBufferLayoutNop;
    buffers->pad[2] = p2VuBufferLayoutNop;
    buffers->base = p2VuBufferBase;
    buffers->offset = p2VuBufferOffset;
    p2SentVuBufferLayout[0] = data[0];
    p2SentVuBufferLayout[1] = data[1];
    p2SentVuBufferLayout[2] = data[2];
    p2EndVif1Write(packet + 8);
}

/* Marks every combination of a feature's settings as one without a program. */
template <int count>
static inline void p2ClearPrograms(int (&programs)[count]) {
    for (int i = 0; i < count; i++) {
        programs[i] = -1;
    }
}

/* Looks up the programs that have only `feature`, by its settings. */
template <int count>
static inline void p2FindPrograms(p2VuFeature feature, int (&programs)[count]) {
    p2FindVuProgramVariants(P2_BIT(feature), programs, count);
}

int p2VariantsFirstSetup = 1;

/* Sorts the programs of the program list by what they do, so that a draw finds them by its features and their settings. */
void p2SetupProgramVariants(void) {
    int program;
    long long excluded;
    p2VariantTable *last;
    p2VariantTable **list;

    /* No feature has a program yet. */
    p2ClearPrograms(p2SetColourPrograms);
    p2ClearPrograms(p2ConvertColourPrograms);
    p2ClearPrograms(p2NormalizePrograms);
    p2ClearPrograms(p2TexgenMode4Programs);
    p2ClearPrograms(p2ModelViewPrograms);
    p2ClearPrograms(p2TexgenPrograms);
    p2ClearPrograms(p2DecompressionPrograms);
    p2ClearPrograms(p2ParticlePrograms);
    p2ClearPrograms(p2BlendPrograms);
    p2ClearPrograms(p2DirectionalLightPrograms);
    p2ClearPrograms(p2InfiniteLightPrograms);
    p2ClearPrograms(p2LocalLightPrograms);
    p2ClearPrograms(p2LocalObjectLightPrograms);
    p2ClearPrograms(p2SpotLightPrograms);
    p2ClearPrograms(p2ProjectionPrograms);
    p2ClearPrograms(p2TextureMatrixPrograms);
    p2ClearPrograms(p2ScaleColourPrograms);
    p2ClearPrograms(p2FogPrograms);
    p2ClearPrograms(p2SpritePrograms);
    p2ClearPrograms(p2ClipPrimitivePrograms);
    p2ClearPrograms(p2ClipTrivialPrograms);
    p2ClearPrograms(p2KickPrograms);
    p2ClearPrograms(p2KickSpritePrograms);
    p2ClearPrograms(p2ClipSetupPrograms);
    p2ClearPrograms(p2ClippedPrograms);
    p2ClearPrograms(p2CalcPrograms);
    p2ClearPrograms(p2ControlPrograms);
    p2ClearPrograms(p2SaveTexgenMode4Programs);
    p2ClearPrograms(p2SaveTexgenPrograms);
    p2ClearPrograms(p2SavePrograms);
    p2ClearPrograms(p2PassOutputPrograms);
    /* Each feature's slot gets its programs and its first setting. */
    p2VariantSlots[P2_FEATURE_INFINITE_LIGHTS].index = 0;
    p2VariantSlots[P2_FEATURE_INFINITE_LIGHTS].programs = p2InfiniteLightPrograms;
    p2VariantSlots[P2_FEATURE_DIRECTIONAL_LIGHTS].programs = p2DirectionalLightPrograms;
    p2VariantSlots[P2_FEATURE_LOCAL_LIGHTS].programs = p2LocalLightPrograms;
    p2VariantSlots[P2_FEATURE_LOCAL_OBJECT_LIGHTS].programs = p2LocalObjectLightPrograms;
    p2VariantSlots[P2_FEATURE_SPOT_LIGHTS].programs = p2SpotLightPrograms;
    p2VariantSlots[P2_FEATURE_DECOMPRESSION].programs = p2DecompressionPrograms;
    p2VariantSlots[P2_FEATURE_PARTICLES].programs = p2ParticlePrograms;
    p2VariantSlots[P2_FEATURE_VERTEX_BLEND].programs = p2BlendPrograms;
    p2VariantSlots[P2_FEATURE_SET_COLOUR].programs = p2SetColourPrograms;
    p2VariantSlots[P2_FEATURE_CONVERT_COLOUR].programs = p2ConvertColourPrograms;
    p2VariantSlots[P2_FEATURE_NORMALIZE_NORMALS].programs = p2NormalizePrograms;
    p2VariantSlots[P2_FEATURE_TEXGEN_MODE4].programs = p2TexgenMode4Programs;
    p2VariantSlots[P2_FEATURE_TEXGEN].programs = p2TexgenPrograms;
    p2VariantSlots[P2_FEATURE_TEXTURE_MATRIX].programs = p2TextureMatrixPrograms;
    p2VariantSlots[P2_FEATURE_SCALE_COLOURS].programs = p2ScaleColourPrograms;
    p2VariantSlots[P2_FEATURE_FOG].programs = p2FogPrograms;
    p2VariantSlots[P2_FEATURE_CLIP_PRIMITIVE].programs = p2ClipPrimitivePrograms;
    p2VariantSlots[P2_FEATURE_CLIP_TRIVIAL].programs = p2ClipTrivialPrograms;
    p2VariantSlots[P2_FEATURE_CLIP_SETUP].programs = p2ClipSetupPrograms;
    p2VariantSlots[P2_FEATURE_CLIPPED].programs = p2ClippedPrograms;
    p2VariantSlots[P2_FEATURE_CONTROL].index = P2_CONTROL_END_STAGE;
    p2VariantSlots[P2_FEATURE_CONTROL].programs = p2ControlPrograms;
    p2VariantSlots[P2_FEATURE_VU0_PROGRAM].programs = p2Vu0VariantPrograms;
    p2VariantSlots[P2_FEATURE_DECOMPRESSION].index = 0;
    p2VariantSlots[P2_FEATURE_PARTICLES].index = 0;
    p2VariantSlots[P2_FEATURE_VERTEX_BLEND].index = 0;
    p2VariantSlots[P2_FEATURE_SET_COLOUR].index = 0;
    p2VariantSlots[P2_FEATURE_CONVERT_COLOUR].index = 0;
    p2VariantSlots[P2_FEATURE_NORMALIZE_NORMALS].index = 0;
    p2VariantSlots[P2_FEATURE_TEXGEN_MODE4].index = 0;
    p2VariantSlots[P2_FEATURE_TEXGEN].index = 0;
    p2VariantSlots[P2_FEATURE_TEXTURE_MATRIX].index = 0;
    p2VariantSlots[P2_FEATURE_SCALE_COLOURS].index = 0;
    p2VariantSlots[P2_FEATURE_FOG].index = 0;
    p2VariantSlots[P2_FEATURE_CLIP_PRIMITIVE].index = 0;
    p2VariantSlots[P2_FEATURE_CLIP_TRIVIAL].index = 0;
    p2VariantSlots[P2_FEATURE_CLIP_SETUP].index = 0;
    p2VariantSlots[P2_FEATURE_CLIPPED].index = 0;
    p2VariantSlots[P2_FEATURE_VU0_PROGRAM].index = 0;
    /* The programs of one feature, from the program list. */
    p2FindPrograms(P2_FEATURE_DECOMPRESSION, p2DecompressionPrograms);
    p2FindPrograms(P2_FEATURE_PARTICLES, p2ParticlePrograms);
    p2FindPrograms(P2_FEATURE_VERTEX_BLEND, p2BlendPrograms);
    p2FindPrograms(P2_FEATURE_SET_COLOUR, p2SetColourPrograms);
    p2FindPrograms(P2_FEATURE_CONVERT_COLOUR, p2ConvertColourPrograms);
    p2FindPrograms(P2_FEATURE_NORMALIZE_NORMALS, p2NormalizePrograms);
    p2FindPrograms(P2_FEATURE_VU0_PROGRAM, p2Vu0VariantPrograms);
    p2FindPrograms(P2_FEATURE_TEXGEN_MODE4, p2TexgenMode4Programs);
    p2FindPrograms(P2_FEATURE_MODEL_VIEW, p2ModelViewPrograms);
    p2FindPrograms(P2_FEATURE_TEXGEN, p2TexgenPrograms);
    p2FindPrograms(P2_FEATURE_VERTEX_BLEND, p2BlendPrograms);
    p2FindPrograms(P2_FEATURE_DIRECTIONAL_LIGHTS, p2DirectionalLightPrograms);
    p2FindPrograms(P2_FEATURE_INFINITE_LIGHTS, p2InfiniteLightPrograms);
    p2FindPrograms(P2_FEATURE_LOCAL_LIGHTS, p2LocalLightPrograms);
    p2FindPrograms(P2_FEATURE_LOCAL_OBJECT_LIGHTS, p2LocalObjectLightPrograms);
    p2FindPrograms(P2_FEATURE_SPOT_LIGHTS, p2SpotLightPrograms);
    p2FindPrograms(P2_FEATURE_PROJECTION, p2ProjectionPrograms);
    p2FindPrograms(P2_FEATURE_TEXTURE_MATRIX, p2TextureMatrixPrograms);
    p2FindPrograms(P2_FEATURE_SCALE_COLOURS, p2ScaleColourPrograms);
    p2FindPrograms(P2_FEATURE_FOG, p2FogPrograms);
    p2FindPrograms(P2_FEATURE_SPRITES, p2SpritePrograms);
    p2FindPrograms(P2_FEATURE_CLIP_PRIMITIVE, p2ClipPrimitivePrograms);
    p2FindPrograms(P2_FEATURE_CLIP_TRIVIAL, p2ClipTrivialPrograms);
    p2FindPrograms(P2_FEATURE_KICK, p2KickPrograms);
    p2FindPrograms(P2_FEATURE_KICK_SPRITES, p2KickSpritePrograms);
    p2FindPrograms(P2_FEATURE_CLIP_SETUP, p2ClipSetupPrograms);
    p2FindPrograms(P2_FEATURE_CLIPPED, p2ClippedPrograms);
    p2FindPrograms(P2_FEATURE_CALC, p2CalcPrograms);
    p2FindPrograms(P2_FEATURE_CONTROL, p2ControlPrograms);
    p2FindPrograms(P2_FEATURE_SAVE_TEXGEN_MODE4, p2SaveTexgenMode4Programs);
    p2FindPrograms(P2_FEATURE_SAVE_TEXGEN, p2SaveTexgenPrograms);
    p2FindPrograms(P2_FEATURE_SAVE, p2SavePrograms);
    p2FindPrograms(P2_FEATURE_PASS_OUTPUT, p2PassOutputPrograms);
    p2GsRegisterProgram = p2ControlPrograms[P2_CONTROL_XGKICK_GS];
    /* Points, lines and sprites have no faces to cull: the same clipper serves. */
    p2ClipPrimitivePrograms[P2_PRIM_POINT | P2_CLIP_PRIMITIVE_CULL] = p2ClipPrimitivePrograms[P2_PRIM_POINT];
    p2ClipPrimitivePrograms[P2_PRIM_LINE | P2_CLIP_PRIMITIVE_CULL] = p2ClipPrimitivePrograms[P2_PRIM_LINE];
    p2ClipPrimitivePrograms[P2_PRIM_LINE_STRIP | P2_CLIP_PRIMITIVE_CULL] = p2ClipPrimitivePrograms[P2_PRIM_LINE_STRIP];
    p2ClipPrimitivePrograms[P2_PRIM_SPRITE | P2_CLIP_PRIMITIVE_CULL] = p2ClipPrimitivePrograms[P2_PRIM_SPRITE];
    /* Only merged programs differ by texture and vertex colour, bits 2 and 3 of a kick's setting. The kicks alone are the same
     * four, by the strips and the conversion, bits 0 and 1. */
    p2KickPrograms[12] = p2KickPrograms[8] = p2KickPrograms[4] = p2KickPrograms[0];
    p2KickPrograms[5] = p2KickPrograms[1];
    p2KickPrograms[6] = p2KickPrograms[2];
    p2KickPrograms[7] = p2KickPrograms[3];
    p2KickPrograms[9] = p2KickPrograms[1];
    p2KickPrograms[13] = p2KickPrograms[1];
    p2KickPrograms[10] = p2KickPrograms[2];
    p2KickPrograms[14] = p2KickPrograms[2];
    p2KickPrograms[11] = p2KickPrograms[3];
    p2KickPrograms[15] = p2KickPrograms[3];
    if (p2VariantsFirstSetup != 0) {
        p2CachedProgramAddresses[0] = p2GetVuProgramAddress(p2ControlPrograms[P2_CONTROL_PATH]);
        p2CachedProgramAddresses[1] = p2GetVuProgramAddress(p2ControlPrograms[P2_CONTROL_PRE_PATH]);
        for (int i = 0; i < P2_VARIANT_LIST_COUNT; i++) {
            p2VariantLists[i] = 0;
        }
        p2VariantsFirstSetup = 0;
    }
    /* The programs of several features, a list for each number of features from two on. Programs with the same features share a
     * table, which has them by their setting, the high half of the flags. */
    program = 0;
    int bitCount = 0;
    do {
        last = 0;
        list = &p2VariantLists[bitCount];
        while ((program = p2FindVuProgramByBitCount(bitCount + 2, program)) != 0) {
            p2VuProgram *entry = &p2VuPrograms[program];
            excluded = p2MaskGaps(entry->key);
            p2VariantTable *table = p2FindVariantTable(*list, entry->key);
            if (table == 0) {
                table = p2CreateVariantTable(program);
                if (table != 0) {
                    table->excluded = excluded;
                    if (last != 0) {
                        last->next = table;
                    }
                    last = table;
                    if (*list == 0) {
                        *list = table;
                    }
                }
            }
            table->programs[(entry->flags & 0xFFFF0000) >> 16] = program;
            program += 1;
        }
        bitCount += 1;
    } while (bitCount < P2_VARIANT_LIST_COUNT);
}

/* Where the VU1 program of a pass starts, 0 when there is no such pass or it only sends the last packet again. The vertices are
 * kept, so a pass goes back only as far as it must: the second to the model-view or the projection program when its texture
 * coordinates are generated, any other to the clipper if there is one, else to the kick. The caller also gives the texgen mode,
 * which the choice ignores. */
int p2GetPassProgramAddress(int pass, int texgenMode) {
    int address = 0;
    if (p2ExtraPassCount < pass) {
        return 0;
    }
    int viewportClipping = (p2ProgramFlags[0] >> P2_CAP_VIEWPORT_CLIPPING) & 1;
    int culling = (p2ProgramFlags[0] >> P2_CAP_CULL_FRONT) & 3;
    if (pass == 1) {
        if (p2VertexArrayMask & P2_BIT(P2_FEATURE_SAVE_TEXGEN_MODE4)) {
            return p2GetVuProgramAddress(p2ModelViewPrograms[p2VariantSlots[P2_FEATURE_MODEL_VIEW].index]);
        }
    }
    if (pass == 1 && (p2VertexArrayMask & P2_BIT(P2_FEATURE_SAVE_TEXGEN))) {
        return p2GetVuProgramAddress(p2ProjectionPrograms[p2VariantSlots[P2_FEATURE_PROJECTION].index]);
    }
    if (viewportClipping != 0 || culling != 0) {
        return p2GetVuProgramAddress(p2ClipPrimitivePrograms[p2VariantSlots[P2_FEATURE_CLIP_PRIMITIVE].index]);
    }
    if (p2VertexArrayMask & P2_SAVE_FEATURES) {
        address = p2GetVuProgramAddress(p2KickPrograms[p2VariantSlots[P2_FEATURE_KICK].index]);
    }
    return address;
}

p2VariantTable *p2FindVariantTable(p2VariantTable *table, long long key) {
    for (; table != 0; table = table->next) {
        if (key == p2VuPrograms[table->program].key) break;
    }
    return table;
}

/* The features missing from `mask` between its lowest and highest. */
int p2MaskGaps(long long mask) {
    int bit;

    long long filled = mask;
    for (unsigned int i = 0; i < 0x20U; i++) {
        int low = 1 << i;
        if (mask & low) {
            break;
        }
        filled |= low;
    }
    int j = 0x1F;
    while (1) {
        bit = 1 << j;
        if (mask & bit) {
            break;
        }
        filled |= bit;
        j--;
    }
    return ~filled;
}

/* Makes the empty table for the merged programs that have the features of `program`: a place for each combination of the
 * features' settings. `shift` is how many bits the settings ahead of the highest feature's take in the index.
 * A bug of the original: a square root does not count bits. For the program list it always gives 1, which is right behind the
 * model-view feature with its two settings. DECOMPRESSION_INFINITE_4 has nothing ahead and would need 0: from setting 6 of the
 * infinite lights on, p2SelectVariantTables reads behind the table. The game never gets there: only an igVertexArray2 has
 * compressed vertices, and no file has one and nothing makes one; and those settings need vertex colours that replace a colour
 * of the material, which setMaterialColorMode is never asked for. */
p2VariantTable *p2CreateVariantTable(int program) {
    p2VariantTable *table;
    int counts[32];

    int dimensions = 0;
    long long mask = p2VuPrograms[program].key;
    if (mask & P2_BIT(P2_FEATURE_DECOMPRESSION)) counts[dimensions++] = P2_COUNT(p2DecompressionPrograms);
    if (mask & P2_BIT(P2_FEATURE_PARTICLES)) counts[dimensions++] = P2_COUNT(p2ParticlePrograms);
    if (mask & P2_BIT(P2_FEATURE_VERTEX_BLEND)) counts[dimensions++] = P2_COUNT(p2BlendPrograms);
    if (mask & P2_BIT(P2_FEATURE_SET_COLOUR)) counts[dimensions++] = P2_COUNT(p2SetColourPrograms);
    if (mask & P2_BIT(P2_FEATURE_NORMALIZE_NORMALS)) counts[dimensions++] = P2_COUNT(p2NormalizePrograms);
    if (mask & P2_BIT(P2_FEATURE_VU0_PROGRAM)) counts[dimensions++] = P2_COUNT(p2Vu0VariantPrograms);
    if (mask & P2_BIT(P2_FEATURE_INFINITE_LIGHTS)) counts[dimensions++] = P2_COUNT(p2InfiniteLightPrograms);
    if (mask & P2_BIT(P2_FEATURE_TEXGEN_MODE4)) counts[dimensions++] = P2_COUNT(p2TexgenMode4Programs);
    if (mask & P2_BIT(P2_FEATURE_MODEL_VIEW)) counts[dimensions++] = P2_COUNT(p2ModelViewPrograms);
    if (mask & P2_BIT(P2_FEATURE_TEXGEN)) counts[dimensions++] = P2_COUNT(p2TexgenPrograms);
    if (mask & P2_BIT(P2_FEATURE_DIRECTIONAL_LIGHTS)) counts[dimensions++] = P2_COUNT(p2DirectionalLightPrograms);
    if (mask & P2_BIT(P2_FEATURE_LOCAL_OBJECT_LIGHTS)) counts[dimensions++] = P2_COUNT(p2LocalObjectLightPrograms);
    if (mask & P2_BIT(P2_FEATURE_LOCAL_LIGHTS)) counts[dimensions++] = P2_COUNT(p2LocalLightPrograms);
    if (mask & P2_BIT(P2_FEATURE_SPOT_LIGHTS)) counts[dimensions++] = P2_COUNT(p2SpotLightPrograms);
    if (mask & P2_BIT(P2_FEATURE_PROJECTION)) counts[dimensions++] = P2_COUNT(p2ProjectionPrograms);
    if (mask & P2_BIT(P2_FEATURE_TEXTURE_MATRIX)) counts[dimensions++] = P2_COUNT(p2TextureMatrixPrograms);
    if (mask & P2_BIT(P2_FEATURE_SCALE_COLOURS)) counts[dimensions++] = P2_COUNT(p2ScaleColourPrograms);
    if (mask & P2_BIT(P2_FEATURE_FOG)) counts[dimensions++] = P2_COUNT(p2FogPrograms);
    if (mask & P2_BIT(P2_FEATURE_SPRITES)) counts[dimensions++] = P2_COUNT(p2SpritePrograms);
    if (mask & P2_BIT(P2_FEATURE_CLIP_TRIVIAL)) counts[dimensions++] = P2_COUNT(p2ClipTrivialPrograms);
    if (mask & P2_BIT(P2_FEATURE_KICK)) counts[dimensions++] = P2_COUNT(p2KickPrograms);
    if (mask & P2_BIT(P2_FEATURE_KICK_SPRITES)) counts[dimensions++] = P2_COUNT(p2KickSpritePrograms);
    if (mask & P2_BIT(P2_FEATURE_CLIP_SETUP)) counts[dimensions++] = P2_COUNT(p2ClipSetupPrograms);
    if (mask & P2_BIT(P2_FEATURE_CLIPPED)) counts[dimensions++] = P2_COUNT(p2ClippedPrograms);
    if (mask & P2_BIT(P2_FEATURE_CALC)) counts[dimensions++] = P2_COUNT(p2CalcPrograms);
    if (mask & P2_BIT(P2_FEATURE_CONTROL)) counts[dimensions++] = P2_COUNT(p2ControlPrograms);
    if (mask & P2_BIT(P2_FEATURE_SAVE_TEXGEN_MODE4)) counts[dimensions++] = P2_COUNT(p2SaveTexgenMode4Programs);
    if (mask & P2_BIT(P2_FEATURE_SAVE_TEXGEN)) counts[dimensions++] = P2_COUNT(p2SaveTexgenPrograms);
    if (mask & P2_BIT(P2_FEATURE_SAVE)) counts[dimensions++] = P2_COUNT(p2SavePrograms);
    if (mask & P2_BIT(P2_FEATURE_PASS_OUTPUT)) counts[dimensions++] = P2_COUNT(p2PassOutputPrograms);
    int total = 1;
    int withoutLast = 0;
    int i;
    for (i = 0; i < dimensions; i++) {
        withoutLast = total;
        total *= counts[i];
    }
    table = (p2VariantTable *)Memory_AllocateAligned16(total * sizeof(int) + sizeof(p2VariantTable), kIGMemoryPoolHandleDriverDataID);
    if (table != 0) {
        table->next = 0;
        table->key = p2VuPrograms[program].key;
        table->excluded = 0;
        table->program = program;
        table->shift = sqrt(withoutLast);
        table->count = total;
        for (i = 0; i < total; i++) {
            table->programs[i] = -1;
        }
    }
    return table;
}

void p2FreeVariantTables(void) {
    int i = 0;
    do {
        p2VariantTable *table = p2VariantLists[i];
        while (table != 0) {
            p2VariantTable *next = table->next;
            Memory_FreeToSelector(table, kIGMemoryPoolHandleDriverDataID);
            table = next;
        }
        p2VariantLists[i] = 0;
        i += 1;
    } while (i < P2_VARIANT_LIST_COUNT);
}
