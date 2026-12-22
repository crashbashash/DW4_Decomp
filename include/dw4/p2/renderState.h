#ifndef DW4_P2_RENDERSTATE_H
#define DW4_P2_RENDERSTATE_H

#include "dw4/p2/p2dma.h"

/* The features of a VU program, a bit each in its key; p2VertexArrayMask has the ones the draw needs. The names in the
 * comments are the program list's (p2core.cpp). */
enum p2VuFeature {
    P2_FEATURE_DECOMPRESSION = 0,       /* vertices are compressed (DECOMPRESSION, COMPRESS_*) */
    P2_FEATURE_PARTICLES = 1,           /* moves particles (PARTICLE_UPDATE*) */
    P2_FEATURE_VERTEX_BLEND = 2,        /* BLEND_W1 to BLEND_W4 */
    P2_FEATURE_SET_COLOUR = 3,          /* one colour for all vertices (*SET_COLOR, *SETCOLOR) */
    P2_FEATURE_CONVERT_COLOUR = 4,      /* colours become floats (*CONVERT*) */
    P2_FEATURE_VU0_PROGRAM = 5,         /* the setting is the VU0 program; no program has it */
    P2_FEATURE_NORMALIZE_NORMALS = 6,
    P2_FEATURE_INFINITE_LIGHTS = 7,     /* at most four directional lights (INFINITE_4) */
    P2_FEATURE_LOCAL_OBJECT_LIGHTS = 8, /* local lights lit in object space (LOCAL_OBJ) */
    P2_FEATURE_TEXGEN_MODE4 = 9,        /* texture coordinates generated in mode 4 (TEXGEN_LINEAR) */
    P2_FEATURE_SAVE_TEXGEN_MODE4 = 10,  /* MULTIPASS_SAVE*, for the next pass: with mode 4, */
    P2_FEATURE_MODEL_VIEW = 11,         /* to eye space (*MV*) */
    P2_FEATURE_TEXGEN = 12,             /* texture coordinates generated in modes 0 to 3 (TEXGEN_*) */
    P2_FEATURE_DIRECTIONAL_LIGHTS = 13, /* more directional lights (LIGHT_N_..._DIRECTIONAL) */
    P2_FEATURE_LOCAL_LIGHTS = 14,       /* local lights lit in eye space (POSITIONAL, LOCAL) */
    P2_FEATURE_SPOT_LIGHTS = 15,        /* spot lights (SPOT) */
    P2_FEATURE_SAVE_TEXGEN = 16,        /* with modes 0 to 3, */
    P2_FEATURE_TEXTURE_MATRIX = 17,     /* TRANS_MT_* */
    P2_FEATURE_PROJECTION = 18,         /* to clip space (TRANS_MP, *MVP*) */
    P2_FEATURE_SPRITES = 19,            /* TRANS_*SPRITE* */
    P2_FEATURE_SCALE_COLOURS = 20,      /* *SCALE* */
    P2_FEATURE_SAVE = 21,               /* without generated coordinates */
    P2_FEATURE_CLIP_PRIMITIVE = 22,     /* a clipper for each primitive (CLIP_TRIANGLE ...) */
    P2_FEATURE_CLIP_TRIVIAL = 23,       /* which primitives need it (p2ClipTrivialSetting) */
    P2_FEATURE_FOG = 24,                /* FOG_* */
    P2_FEATURE_KICK = 25,               /* the viewport transform and the draw (VIEWPORT_KICK_END*) */
    P2_FEATURE_KICK_SPRITES = 26,       /* VIEWPORT_KICK_END_SPRITE* */
    P2_FEATURE_CLIPPED = 27,            /* what runs on a clipped primitive (p2ClippedSetting) */
    P2_FEATURE_CLIP_SETUP = 28,         /* CLIP_VERTEX_SETUP, and _FAN */
    P2_FEATURE_CALC = 29,               /* matrices and lights before the batches (p2CalcSetting) */
    P2_FEATURE_CONTROL = 30,            /* p2ControlSetting */
    P2_FEATURE_PASS_OUTPUT = 31         /* MULTIPASS_GOTO, MULTIPASS_OUTPUT_XGKICK* */
};

#define P2_BIT(feature) (1LL << (feature))

#define P2_LIGHT_FEATURES                                                            \
    (P2_BIT(P2_FEATURE_INFINITE_LIGHTS) | P2_BIT(P2_FEATURE_LOCAL_OBJECT_LIGHTS) |   \
     P2_BIT(P2_FEATURE_DIRECTIONAL_LIGHTS) | P2_BIT(P2_FEATURE_LOCAL_LIGHTS) | P2_BIT(P2_FEATURE_SPOT_LIGHTS))

/* Function table 0's room in VU1 memory. A longer table pushes the lighting block and the blend matrices behind it. */
#define P2_VU_FUNCTION_TABLE_ENTRIES 12

/* The settings of P2_FEATURE_CONTROL: the programs around the vertex programs. */
enum p2ControlSetting {
    P2_CONTROL_XGKICK_GS,               /* sends a packet of GS registers */
    P2_CONTROL_END,
    P2_CONTROL_PATH,                    /* ends a function table */
    P2_CONTROL_PRE_PATH,
    P2_CONTROL_END_STAGE,
    P2_CONTROL_SWITCH_CONTEXT,
    P2_CONTROL_RENDER_LIST,             /* a recorded list's batches, and particles */
    P2_CONTROL_NOP
};

/* One slot per feature: programs lists the programs that have it, one entry per combination of the feature's
 * settings (-1: none), and index is the combination the current state selects. */
typedef struct p2VariantSlot { int index; int *programs; } p2VariantSlot;

#ifdef __cplusplus
extern "C" {
#endif

extern int p2FunctionTableSizes[3];
extern int p2FunctionTables[72];
extern int p2LightingFunctions[6];
extern int p2CachedProgramAddresses[2];
extern int p2LightCalcPending;
extern int p2LightingProgramBits;
extern int p2VuProgramLightingBits;
extern int p2VuProgramSpriteBits;
extern long long p2VertexArrayMask;
extern p2VariantSlot p2VariantSlots[33];
extern int p2ControlPrograms[8];        /* by p2ControlSetting */
/* The packet data the last render state send wrote. */
extern __int128 p2SentVuBufferLayout[3];
extern __int128 p2SentLightingFunctionsCode;
extern __int128 p2SentLightingFunctions;
/* Its GIF tags, each behind the UNPACK that loads it: word 2 holds the tag's PRIM. */
extern p2PacketQuad p2SentGifTags[2];
extern __int128 p2SentFunctionTables[19];
extern int p2SentFunctionTablesQwc;
extern __int128 p2SentPassSetup[18];
/* Statistics: render state sends, and what each send uploaded. */
extern long long p2StatPassSetupsSent;
extern long long p2StatVuBufferLayoutsSent;
extern long long p2StatGsRegistersSent;
extern long long p2StatBlendMatricesSent;
extern long long p2StatVertexFormatsSent;
extern long long p2StatGifTagsSent;
extern long long p2StatLightsSent;
extern long long p2StatLightingFunctionsSent;
extern long long p2StatFunctionTablesSent;
extern long long p2StatStateSends;
int p2SendRenderState(int mask);
void p2PrepareRenderState(int mask);
/* Sets the vertex format bits and the program capability mask from the current program, the bound
 * arrays and the primitive. */
void p2BuildVertexFormat(void);
void p2BuildFunctionTables(void);
void p2SetupProgramVariants(void);
void p2FreeVariantTables(void);

#ifdef __cplusplus
}
#endif

#endif
