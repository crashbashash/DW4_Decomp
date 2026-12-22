/* p2core.cpp - the p2 renderer's state, VU program table, display and display lists.
 *
 * The renderer keeps one image of the GS drawing registers per render program and marks each
 * register it changes in p2GsDirtyRegisters; the next draw sends the marked ones. Program 0 draws
 * in GS context 1, every other program in context 2, and with multipass rendering context 2
 * follows what program 0 sets. A program's capability bits in p2ProgramFlags switch its features
 * (fog, lighting, vertex blending, fixed-point vertex data) on and off.
 *
 * The VU1 microcode is a table of named programs, loaded into VU memory on demand. Opening the
 * display sets up the GS, the VU program table and the pools; closing it takes them down again.
 * A display list records the VIF1 data of a run of draws into chained heap blocks, which a later
 * frame calls with a DMA call tag instead of building the data again. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dw4/support/eekernel.h"
#include "dw4/sony/libkernl.h"
#include "dw4/p2/p2dma.h"
#include "dw4/p2/p2core.h"
#include "dw4/p2/dmaChannel.h"
#include "dw4/p2/p2draw.h"
#include "dw4/p2/p2gs.h"
#include "dw4/p2/p2lighting.h"
#include "dw4/p2/p2pool.h"
#include "dw4/p2/p2stateCache.h"
#include "dw4/p2/p2swap.h"
#include "dw4/p2/p2timer.h"
#include "dw4/p2/p2vif.h"
#include "dw4/p2/p2vu0.h"
#include "dw4/p2/p2vu1Symbols.h"
#include "dw4/p2/p2multipass.h"
#include "dw4/p2/p2packet.h"
#include "dw4/p2/p2watchdog.h"
#include "dw4/p2/p2viewport.h"
#include "dw4/core/igMemory.h"
#include "dw4/p2/p2texture.h"
#include "dw4/sony/libgraph.h"

#define P2_COMPONENT_COUNT 5
#define P2_DISPLAY_LIST_BLOCK_SIZE 0x8000
#define P2_DISPLAY_LIST_RESERVE 0x1400

/* p2VuProgram.flags */
enum {
    P2_VU_PROGRAM_VU1 = 0x1,
    P2_VU_PROGRAM_ALIAS = 0x2,
    P2_VU_PROGRAM_RESIDENT = 0x4
};
#define P2_VU_PROGRAM_SLOT_MASK 0xFFFF0000
#define P2_VU_PROGRAM_SLOT_SHIFT 16

/* p2VuProgram.state */
enum {
    P2_VU_PROGRAM_LOADED = 0x1
};

enum {
    P2_DISPLAY_LIST_PATCH_KEY = 0x1234
};

/* Where the picture starts on the screen, as DISPLAY counts it, and how many clocks a line of the screen takes. */
#define P2_SCREEN_X 636
#define P2_SCREEN_Y 50
#define P2_SCREEN_X_PAL_512 656
#define P2_SCREEN_Y_PAL_512 72
#define P2_SCREEN_LINE_CLOCKS 2560

/* The bias of the mipmap level: -5, with 4 fraction bits, in 12 bits. */
#define P2_MIPMAP_BIAS 0xFB0

/* SCANMSK: the lines that are not drawn. */
#define P2_SCANMSK_EVEN 2
#define P2_SCANMSK_ODD 3

/* The mark p2OpenDisplay writes to the GS's LABEL register. */
#define P2_DISPLAY_LABEL 0xBABE

/* A page of the GS's memory holds 64 x 32 pixels of 24 or 32 bits or 64 x 64 of 16 bits; texture addresses count 64
 * words. */
#define P2_GS_PAGE_LINES 32
#define P2_GS_PAGE_LINES_16 64
#define P2_GS_PAGE_WORDS_LOG2 11
#define P2_GS_ADDRESS_WORDS 64

/* How one vertex component is stored: fixed point with this many integer and fraction bits,
 * or float when both are zero. */
typedef struct p2ComponentLayout {
    unsigned short isSigned : 1;
    unsigned short fractionBits : 15;
    unsigned short integerBits : 15;
    unsigned short : 1;
} p2ComponentLayout;

#include "dw4/p2/renderState.h"
#include "dw4/core/igMemoryPoolHandles.h"

extern "C" {
static void p2UpdateDepthTest(void);
void p2InitCapabilities(void);
void p2SetCapability(int capability, int on);
void p2UploadFog(void);
void p2SoftwareBlendOneWeight(int count, float *out);
void p2SoftwareBlendTwoWeights(int count, float *out);
void p2SoftwareBlendThreeWeights(int count, float *out);
void p2SoftwareBlendFourWeights(int count, float *out);
void p2SoftwareBlendWeights(int count, int weights, float *out);
void p2DrawClearSprites(int width, int height, unsigned int depth);
void p2UnloadVuPrograms(int vu);
int p2LoadVuProgram(int program);
void p2AliasVuProgram(int program, int target);
int p2AddVuProgram(unsigned int flags, unsigned int start, unsigned int end);
void p2ParseVuProgramList(const char *list);
void p2FreeVuProgramNames(void);
void p2GetComponentOffset(int component, int *scale);
void p2ArmBreakpoint(void);
p2DisplayList *p2AllocDisplayList(void);
void p2FreeDisplayListBlock(p2DisplayList *list);
int p2PatchDisplayListTextures(p2DisplayList *list);
void p2FreeDisplayList(p2DisplayList *list);
}

/* The fog constants in VU1 memory: a vertex's fog is its depth times the scale plus the offset. */
typedef struct p2FogConstants {
    float scale;
    float offset;
    float enable;
} p2FogConstants;

/* What DISPLAY1 and DISPLAY2 were given; nothing reads it back. */
typedef struct p2ReadCircuitRect {
    int dx;
    int dy;
    int dw;
    int dh;
    int magh;
    int magv;
} p2ReadCircuitRect;

p2FogConstants p2Fog = { -1.0f, 0.0f, 0.0f };

p2DmaTag p2FogUploadTag = { 2, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2FogUploadUnpack = { P2_VU_FOG, 1, P2_VIF_UNPACK_V3 };
p2VifCode p2FogUploadFlushe = { 0, 0, P2_VIF_FLUSHE };

p2DmaTag p2ColorScalerUploadTag = { 2, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2ColorScalerUploadFlushe = { 0, 0, P2_VIF_FLUSHE };
p2VifCode p2ColorScalerUploadUnpack = { P2_VU_COLOUR_SCALE, 1, P2_VIF_UNPACK_V4 };

int p2BlendWeightCount = -1;

int p2BlendWeightLimit = -1;

/* The blend matrices' packet: a DMA tag over every batch, then per batch of up to 64 matrices
 * a FLUSHE, two NOPs and an UNPACK V4-32 of the batch into VU1 data memory. */
p2DmaTag p2BlendMatrixUploadTag = { 1, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2BlendMatrixUploadUnpack = { 0, 0, P2_VIF_UNPACK_V4 };
p2VifCode p2BlendMatrixUploadFlushe = { 0, 0, P2_VIF_FLUSHE };

#define P2_COUNT_OF(array) (sizeof(array) / sizeof((array)[0]))

int p2ClearRegisters[8] = {
    P2_GS_SCISSOR_1, P2_GS_PRIM, P2_GS_PRMODE, P2_GS_TEST_1, P2_GS_FRAME_1, P2_GS_ZBUF_1,
    P2_GS_RGBAQ, P2_GS_XYOFFSET_1
};

int p2ClearDrawBufferRegisters[10] = {
    P2_GS_SCISSOR_1, P2_GS_PRIM, P2_GS_PRMODE, P2_GS_XYOFFSET_1, P2_GS_TEST_1, P2_GS_FRAME_1,
    P2_GS_ZBUF_1, P2_GS_RGBAQ, P2_GS_XYZ3, P2_GS_XYZ2
};

int p2ClearSpriteRegisters[2] = { P2_GS_XYZ3, P2_GS_XYZ2 };

/* The built-in program list: a line for each program of the VU1 microcode, `name;key;list value;flags;;;;shared`
 * with '.' for the newline. `key` is the program's feature mask and the high half of `flags` its slot among the
 * programs of that mask (renderState.cpp's variant tables); the low half are p2VuProgram's flags. A line that
 * names a shared program is another name for that program's code. p2InitVuPrograms splits the list where it stands. */
#define P2_VU_PROGRAM_LINE(name, key, flags) #name ";" #key ";;" #flags ";;;;."
#define P2_VU_SHARED_PROGRAM_LINE(name, key, flags, shared) #name ";" #key ";;" #flags ";;;;" #shared "."

char p2VuProgramList[] =
    P2_VU_PROGRAM_LINE(EXECUTE_PATH, 1073741824, 131077)
    P2_VU_PROGRAM_LINE(EXECUTE_RENDERLIST, 1073741824, 393221)
    P2_VU_PROGRAM_LINE(EXECUTE_ENDSTAGE, 1073741824, 262149)
    P2_VU_PROGRAM_LINE(EXECUTE_PRE_PATH, 1073741824, 196613)
    P2_VU_PROGRAM_LINE(EXECUTE_END, 1073741824, 65541)
    P2_VU_PROGRAM_LINE(XGKICK_GS, 1073741824, 5)
    P2_VU_PROGRAM_LINE(EXECUTE_SWITCHCONTEXT, 1073741824, 327681)
    P2_VU_PROGRAM_LINE(EXECUTE_NOP, 1073741824, 458753)
    P2_VU_PROGRAM_LINE(TRANS_MVPN, 264192, 65617)
    P2_VU_PROGRAM_LINE(TRANS_MVP, 264192, 17)
    P2_VU_PROGRAM_LINE(TRANS_MVP_SCALE, 1312768, 17)
    P2_VU_PROGRAM_LINE(TRANS_SETCONVERT_MVP_SCALE, 1312792, 17)
    P2_VU_PROGRAM_LINE(TRANS_CONVERT_MVP_SCALE, 1312784, 17)
    P2_VU_PROGRAM_LINE(TRANS_MVN, 2048, 65601)
    P2_VU_PROGRAM_LINE(TRANS_MV, 2048, 1)
    P2_VU_PROGRAM_LINE(TRANS_MP, 262144, 1)
    P2_VU_PROGRAM_LINE(NORMALIZE_NORMALS, 64, 1)
    P2_VU_PROGRAM_LINE(TRANS_MT_PROJECTIVE, 131072, 65537)
    P2_VU_PROGRAM_LINE(TRANS_MT_NONPROJECTIVE, 131072, 1)
    P2_VU_PROGRAM_LINE(TRANS_MVPS, 33818624, 524593)
    P2_VU_PROGRAM_LINE(TRANS_MVPS_CONVERT, 33818624, 786737)
    P2_VU_PROGRAM_LINE(TRANS_SETCOLOR_MVPS, 33818632, 524337)
    P2_VU_SHARED_PROGRAM_LINE(TRANS_MVPS_TEXTURE, 33818624, 262193, TRANS_MVPS_TEXTURE_SHARED)
    P2_VU_SHARED_PROGRAM_LINE(TRANS_MVPS_TEXTURE, 33818624, 49, TRANS_MVPS_TEXTURE_SHARED)
    P2_VU_PROGRAM_LINE(TRANS_MVPS_TEXTURE_NC, 33818624, 1048625)
    P2_VU_PROGRAM_LINE(TRANS_CONVERT_MVPS_SCALE_TEXTURE, 34867216, 262193)
    P2_VU_PROGRAM_LINE(TRANS_MVPS_SCALE_TEXTURE, 34867200, 262193)
    P2_VU_SHARED_PROGRAM_LINE(TRANS_SETCOLOR_MVPS_TEXTURE, 33818632, 49, TRANS_SETCOLOR_MVPS_TEXTURE_SHARED)
    P2_VU_SHARED_PROGRAM_LINE(TRANS_SETCOLOR_MVPS_TEXTURE, 33818632, 262193, TRANS_SETCOLOR_MVPS_TEXTURE_SHARED)
    P2_VU_PROGRAM_LINE(TRANS_SETCONVERT_MVPS_SCALE_TEXTURE, 34867224, 262193)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_N_DIFFUSE_AMBIENT_DIRECTIONAL, 8192, 1, LIGHT_SHARED)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_N_SPECULAR_DIRECTIONAL, 8192, 65537, LIGHT_SHARED)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_N_POSITIONAL, 16384, 1, LIGHT_SHARED)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_N_SPOTLIGHT, 32768, 1, LIGHT_SHARED)
    P2_VU_PROGRAM_LINE(LIGHT_N_SPOTLIGHT_MC_A, 32768, 131073)
    P2_VU_PROGRAM_LINE(LIGHT_N_SPOTLIGHT_MC_E, 32768, 65537)
    P2_VU_PROGRAM_LINE(LIGHT_N_SPOTLIGHT_MC_D, 32768, 196609)
    P2_VU_PROGRAM_LINE(LIGHT_N_SPOTLIGHT_MC_AD, 32768, 262145)
    P2_VU_PROGRAM_LINE(LIGHT_N_SPOTLIGHT_MC_S, 32768, 327681)
    P2_VU_PROGRAM_LINE(LIGHT_INFINITE_4, 128, 1)
    P2_VU_PROGRAM_LINE(DECOMPRESSION_INFINITE_4, 129, 1)
    P2_VU_PROGRAM_LINE(LIGHT_INFINITE_4_MC_AD, 128, 262145)
    P2_VU_PROGRAM_LINE(LIGHT_INFINITE_4_MC_E, 128, 65537)
    P2_VU_PROGRAM_LINE(LIGHT_INFINITE_4_MC_A, 128, 131073)
    P2_VU_PROGRAM_LINE(LIGHT_INFINITE_4_MC_D, 128, 196609)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_1_NOSPEC, 16384, 65537, LIGHT_SHARED_LOCAL_1_NOSPEC)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_OBJ_1_NOSPEC, 256, 1, LIGHT_SHARED_LOCAL_1_NOSPEC)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_1_NOSPEC_MC_E, 16384, 131073, LIGHT_SHARED_LOCAL_1_NOSPEC_MC_E)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_OBJ_1_NOSPEC_MC_E, 256, 65537, LIGHT_SHARED_LOCAL_1_NOSPEC_MC_E)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_1_NOSPEC_MC_A, 16384, 196609, LIGHT_SHARED_LOCAL_1_NOSPEC_MC_A)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_OBJ_1_NOSPEC_MC_A, 256, 131073, LIGHT_SHARED_LOCAL_1_NOSPEC_MC_A)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_1_NOSPEC_MC_D, 16384, 262145, LIGHT_SHARED_LOCAL_1_NOSPEC_MC_D)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_OBJ_1_NOSPEC_MC_D, 256, 196609, LIGHT_SHARED_LOCAL_1_NOSPEC_MC_D)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_1_NOSPEC_MC_AD, 16384, 327681, LIGHT_SHARED_LOCAL_1_NOSPEC_MC_AD)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_OBJ_1_NOSPEC_MC_AD, 256, 262145, LIGHT_SHARED_LOCAL_1_NOSPEC_MC_AD)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_1_LINEAR_ATT_NOSPEC, 16384, 786433, LIGHT_SHARED_LOCAL_1_LINEAR_ATT_NOSPEC)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_OBJ_1_LINEAR_ATT_NOSPEC, 256, 655361, LIGHT_SHARED_LOCAL_1_LINEAR_ATT_NOSPEC)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_1_LINEAR_ATT_NOSPEC_MC_E, 16384, 851969, LIGHT_SHARED_LOCAL_1_LINEAR_ATT_NOSPEC_MC_E)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_OBJ_1_LINEAR_ATT_NOSPEC_MC_E, 256, 720897, LIGHT_SHARED_LOCAL_1_LINEAR_ATT_NOSPEC_MC_E)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_1_LINEAR_ATT_NOSPEC_MC_A, 16384, 917505, LIGHT_SHARED_LOCAL_1_LINEAR_ATT_NOSPEC_MC_A)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_OBJ_1_LINEAR_ATT_NOSPEC_MC_A, 256, 786433, LIGHT_SHARED_LOCAL_1_LINEAR_ATT_NOSPEC_MC_A)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_1_LINEAR_ATT_NOSPEC_MC_D, 16384, 983041, LIGHT_SHARED_LOCAL_1_LINEAR_ATT_NOSPEC_MC_D)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_OBJ_1_LINEAR_ATT_NOSPEC_MC_D, 256, 851969, LIGHT_SHARED_LOCAL_1_LINEAR_ATT_NOSPEC_MC_D)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_1_LINEAR_ATT_NOSPEC_MC_AD, 16384, 1048577, LIGHT_SHARED_LOCAL_1_LINEAR_ATT_NOSPEC_MC_AD)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_OBJ_1_LINEAR_ATT_NOSPEC_MC_AD, 256, 917505, LIGHT_SHARED_LOCAL_1_LINEAR_ATT_NOSPEC_MC_AD)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_N_INFINITE_4_LINEAR_ATT_NOSPEC, 16384, 1114113, LIGHT_SHARED_LOCAL_N_INFINITE_4_LINEAR_ATT_NOSPEC)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_OBJ_N_INFINITE_4_LINEAR_ATT_NOSPEC, 256, 983041, LIGHT_SHARED_LOCAL_N_INFINITE_4_LINEAR_ATT_NOSPEC)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_N_INFINITE_4_LINEAR_ATT_NOSPEC_MC_E, 16384, 1179649, LIGHT_SHARED_LOCAL_N_INFINITE_4_LINEAR_ATT_NOSPEC_MC_E)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_OBJ_N_INFINITE_4_LINEAR_ATT_NOSPEC_MC_E, 256, 1048577, LIGHT_SHARED_LOCAL_N_INFINITE_4_LINEAR_ATT_NOSPEC_MC_E)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_N_INFINITE_4_LINEAR_ATT_NOSPEC_MC_A, 16384, 1245185, LIGHT_SHARED_LOCAL_N_INFINITE_4_LINEAR_ATT_NOSPEC_MC_A)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_OBJ_N_INFINITE_4_LINEAR_ATT_NOSPEC_MC_A, 256, 1114113, LIGHT_SHARED_LOCAL_N_INFINITE_4_LINEAR_ATT_NOSPEC_MC_A)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_N_INFINITE_4_LINEAR_ATT_NOSPEC_MC_D, 16384, 1310721, LIGHT_SHARED_LOCAL_N_INFINITE_4_LINEAR_ATT_NOSPEC_MC_D)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_OBJ_N_INFINITE_4_LINEAR_ATT_NOSPEC_MC_D, 256, 1179649, LIGHT_SHARED_LOCAL_N_INFINITE_4_LINEAR_ATT_NOSPEC_MC_D)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_N_INFINITE_4_LINEAR_ATT_NOSPEC_MC_AD, 16384, 1376257, LIGHT_SHARED_LOCAL_N_INFINITE_4_LINEAR_ATT_NOSPEC_MC_AD)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_OBJ_N_INFINITE_4_LINEAR_ATT_NOSPEC_MC_AD, 256, 1245185, LIGHT_SHARED_LOCAL_N_INFINITE_4_LINEAR_ATT_NOSPEC_MC_AD)
    P2_VU_PROGRAM_LINE(LIGHT_INFINITE_4_SPEC, 128, 327681)
    P2_VU_PROGRAM_LINE(LIGHT_INFINITE_4_SPEC_MC_E, 128, 393217)
    P2_VU_PROGRAM_LINE(LIGHT_INFINITE_4_SPEC_MC_A, 128, 458753)
    P2_VU_PROGRAM_LINE(LIGHT_INFINITE_4_SPEC_MC_D, 128, 524289)
    P2_VU_PROGRAM_LINE(LIGHT_INFINITE_4_SPEC_MC_AD, 128, 589825)
    P2_VU_PROGRAM_LINE(LIGHT_INFINITE_4_SPEC_MC_S, 128, 655361)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_N_INFINITE_4_NOSPEC, 16384, 458753, LIGHT_LOCAL_N_INFINITE_4_NOSPEC_SHARED)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_OBJ_N_INFINITE_4_NOSPEC, 256, 327681, LIGHT_LOCAL_N_INFINITE_4_NOSPEC_SHARED)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_N_INFINITE_4_NOSPEC_MC_E, 16384, 524289, LIGHT_LOCAL_N_INFINITE_4_NOSPEC_SHARED_MC_E)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_OBJ_N_INFINITE_4_NOSPEC_MC_E, 256, 393217, LIGHT_LOCAL_N_INFINITE_4_NOSPEC_SHARED_MC_E)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_N_INFINITE_4_NOSPEC_MC_A, 16384, 589825, LIGHT_LOCAL_N_INFINITE_4_NOSPEC_SHARED_MC_A)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_OBJ_N_INFINITE_4_NOSPEC_MC_A, 256, 458753, LIGHT_LOCAL_N_INFINITE_4_NOSPEC_SHARED_MC_A)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_N_INFINITE_4_NOSPEC_MC_D, 16384, 655361, LIGHT_LOCAL_N_INFINITE_4_NOSPEC_SHARED_MC_D)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_OBJ_N_INFINITE_4_NOSPEC_MC_D, 256, 524289, LIGHT_LOCAL_N_INFINITE_4_NOSPEC_SHARED_MC_D)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_N_INFINITE_4_NOSPEC_MC_AD, 16384, 720897, LIGHT_LOCAL_N_INFINITE_4_NOSPEC_SHARED_MC_AD)
    P2_VU_SHARED_PROGRAM_LINE(LIGHT_LOCAL_OBJ_N_INFINITE_4_NOSPEC_MC_AD, 256, 589825, LIGHT_LOCAL_N_INFINITE_4_NOSPEC_SHARED_MC_AD)
    P2_VU_PROGRAM_LINE(LIGHT_SPOT_1_NOSPEC, 32768, 393217)
    P2_VU_PROGRAM_LINE(LIGHT_SPOT_1_NOSPEC_MC_E, 32768, 458753)
    P2_VU_PROGRAM_LINE(LIGHT_SPOT_1_NOSPEC_MC_A, 32768, 524289)
    P2_VU_PROGRAM_LINE(LIGHT_SPOT_1_NOSPEC_MC_D, 32768, 589825)
    P2_VU_PROGRAM_LINE(LIGHT_SPOT_1_NOSPEC_MC_AD, 32768, 655361)
    P2_VU_PROGRAM_LINE(LIGHT_SPOT_N_INFINITE_4_NOSPEC, 32768, 720897)
    P2_VU_PROGRAM_LINE(LIGHT_SPOT_N_INFINITE_4_NOSPEC_MC_E, 32768, 786433)
    P2_VU_PROGRAM_LINE(LIGHT_SPOT_N_INFINITE_4_NOSPEC_MC_A, 32768, 851969)
    P2_VU_PROGRAM_LINE(LIGHT_SPOT_N_INFINITE_4_NOSPEC_MC_D, 32768, 917505)
    P2_VU_PROGRAM_LINE(LIGHT_SPOT_N_INFINITE_4_NOSPEC_MC_AD, 32768, 983041)
    P2_VU_PROGRAM_LINE(VIEWPORT_KICK_END_ARRAY, 33554432, 196609)
    P2_VU_PROGRAM_LINE(VIEWPORT_KICK_END, 33554432, 131073)
    P2_VU_PROGRAM_LINE(VIEWPORT_KICK_END_ARRAY_NOCONVERT, 33554432, 65537)
    P2_VU_PROGRAM_LINE(VIEWPORT_KICK_END_NOCONVERT, 33554432, 1)
    P2_VU_PROGRAM_LINE(CALC_MVP, 536870912, 1)
    P2_VU_PROGRAM_LINE(CALC_PS, 536870912, 65537)
    P2_VU_PROGRAM_LINE(CALC_MVPS, 536870912, 131073)
    P2_VU_PROGRAM_LINE(CALC_NORMAL_MATRIX, 536870912, 262145)
    P2_VU_PROGRAM_LINE(CALC_INFINITE_4, 536870912, 327681)
    P2_VU_PROGRAM_LINE(CALC_INFINITE_4_SPEC, 536870912, 393217)
    P2_VU_PROGRAM_LINE(CALC_POINT_N, 536870912, 458753)
    P2_VU_PROGRAM_LINE(CALC_POINT_N_LINEAR, 536870912, 524289)
    P2_VU_PROGRAM_LINE(CALC_POINT_N_INFINITE_4, 536870912, 589825)
    P2_VU_PROGRAM_LINE(CALC_POINT_N_LINEAR_INFINITE_4, 536870912, 655361)
    P2_VU_PROGRAM_LINE(TEXGEN_LINEAR, 512, 1)
    P2_VU_PROGRAM_LINE(TEXGEN_LINEAR, 4096, 1)
    P2_VU_PROGRAM_LINE(TEXGEN_SPHERICAL, 4096, 65537)
    P2_VU_PROGRAM_LINE(TEXGEN_EYE_MTC, 4096, 131073)
    P2_VU_PROGRAM_LINE(TEXGEN_EYE_NORMAL, 4096, 196609)
    P2_VU_PROGRAM_LINE(EXECUTE_SET_COLOR, 8, 1)
    P2_VU_PROGRAM_LINE(EXECUTE_CONVERT_COLOR, 16, 1)
    P2_VU_PROGRAM_LINE(EXECUTE_SET_CONVERT_COLOR, 24, 1)
    P2_VU_PROGRAM_LINE(SCALE_COLORS, 1048576, 1)
    P2_VU_PROGRAM_LINE(CLIP_SPRITE, 4194304, 393217)
    P2_VU_PROGRAM_LINE(CLIP_TRIANGLESTRIP_ARRAY, 4194304, 458753)
    P2_VU_PROGRAM_LINE(CLIP_TRIANGLEFAN, 4194304, 327681)
    P2_VU_PROGRAM_LINE(CLIP_TRIANGLESTRIP, 4194304, 262145)
    P2_VU_PROGRAM_LINE(CLIP_TRIANGLE, 4194304, 196609)
    P2_VU_PROGRAM_LINE(CLIP_POINT, 4194304, 1)
    P2_VU_PROGRAM_LINE(CLIP_LINE, 4194304, 65537)
    P2_VU_PROGRAM_LINE(CLIP_LINESTRIP, 4194304, 131073)
    P2_VU_PROGRAM_LINE(CLIP_TRIANGLE_CULLFACE, 4194304, 720897)
    P2_VU_PROGRAM_LINE(CLIP_TRIANGLESTRIP_CULLFACE, 4194304, 786433)
    P2_VU_PROGRAM_LINE(CLIP_TRIANGLEFAN_CULLFACE, 4194304, 851969)
    P2_VU_PROGRAM_LINE(CLIP_TRIANGLESTRIP_ARRAY_CULLFACE, 4194304, 983041)
    P2_VU_SHARED_PROGRAM_LINE(CLIP_VERTEX_SETUP, 268435456, 1, CLIP_SHARED)
    P2_VU_SHARED_PROGRAM_LINE(CLIP_VERTEX_SETUP_FAN, 268435456, 65537, CLIP_SHARED)
    P2_VU_SHARED_PROGRAM_LINE(CLIP_COLOR_CONVERT_TO_FLOAT, 8388608, 65537, CLIP_SHARED)
    P2_VU_SHARED_PROGRAM_LINE(CLIP_STANDARD, 8388608, 1, CLIP_SHARED)
    P2_VU_PROGRAM_LINE(VIEWPORT_KICK_END_CLIP, 134217728, 1)
    P2_VU_PROGRAM_LINE(VIEWPORT_KICK_END_CLIP_LINES, 134217728, 262145)
    P2_VU_PROGRAM_LINE(CLIP_TRIVIAL_REJECT, 8388608, 131073)
    P2_VU_PROGRAM_LINE(CLIP_TRIVIAL_REJECT_CULLBACK, 8388608, 327681)
    P2_VU_PROGRAM_LINE(CLIP_TRIVIAL_REJECT_CULLFRONT, 8388608, 262145)
    P2_VU_PROGRAM_LINE(CLIP_TRIVIAL_CULLBACK, 8388608, 458753)
    P2_VU_PROGRAM_LINE(CLIP_TRIVIAL_CULLFRONT, 8388608, 393217)
    P2_VU_PROGRAM_LINE(FOG_LINEAR, 16777216, 1)
    P2_VU_PROGRAM_LINE(FOG_EXP, 16777216, 65537)
    P2_VU_PROGRAM_LINE(FOG_EXP2, 16777216, 131073)
    P2_VU_PROGRAM_LINE(CLIP_FOG_LINEAR, 134217728, 327681)
    P2_VU_PROGRAM_LINE(CLIP_FOG_EXP, 134217728, 393217)
    P2_VU_PROGRAM_LINE(CLIP_FOG_EXP2, 134217728, 458753)
    P2_VU_PROGRAM_LINE(CULL_FRONTFACE, 134217728, 65537)
    P2_VU_PROGRAM_LINE(CULL_BACKFACE, 134217728, 131073)
    P2_VU_PROGRAM_LINE(CULL_FRONTBACKFACE, 134217728, 196609)
    P2_VU_PROGRAM_LINE(TRANS_SPRITE_GLOBAL, 524288, 131073)
    P2_VU_PROGRAM_LINE(TRANS_SPRITE_GLOBAL_ROTATION, 524288, 655361)
    P2_VU_PROGRAM_LINE(TRANS_SPRITE, 524288, 1)
    P2_VU_PROGRAM_LINE(TRANS_SPRITE_ROTATION, 524288, 524289)
    P2_VU_PROGRAM_LINE(TRANS_SPRITE_XY, 524288, 65537)
    P2_VU_PROGRAM_LINE(TRANS_SPRITE_XY_ROTATION, 524288, 589825)
    P2_VU_PROGRAM_LINE(TRANS_SPRITE_GLOBAL_TEX, 524288, 327681)
    P2_VU_PROGRAM_LINE(TRANS_SPRITE_GLOBAL_TEX_ROTATION, 524288, 851969)
    P2_VU_PROGRAM_LINE(TRANS_SPRITE_TEX, 524288, 196609)
    P2_VU_PROGRAM_LINE(TRANS_SPRITE_TEX_ROTATION, 524288, 720897)
    P2_VU_PROGRAM_LINE(TRANS_SPRITE_XY_TEX, 524288, 262145)
    P2_VU_PROGRAM_LINE(TRANS_SPRITE_XY_TEX_ROTATION, 524288, 786433)
    P2_VU_PROGRAM_LINE(VIEWPORT_KICK_END_SPRITE_NOCONVERT, 67108864, 1)
    P2_VU_PROGRAM_LINE(VIEWPORT_KICK_END_SPRITE, 67108864, 65537)
    P2_VU_PROGRAM_LINE(TRANS_MVSPRITE_GLOBAL, 526336, 262145)
    P2_VU_PROGRAM_LINE(PARTICLE_UPDATE, 2, 1)
    P2_VU_PROGRAM_LINE(PARTICLE_UPDATE_LIFETIME, 2, 131073)
    P2_VU_PROGRAM_LINE(PARTICLE_UPDATE_ROTATION, 2, 65537)
    P2_VU_PROGRAM_LINE(PARTICLE_UPDATE_ROTATION_LIFETIME, 2, 196609)
    P2_VU_SHARED_PROGRAM_LINE(MULTIPASS_SAVE, 1024, 262145, MULTIPASS_SHARED)
    P2_VU_SHARED_PROGRAM_LINE(MULTIPASS_SAVE, 65536, 262145, MULTIPASS_SHARED)
    P2_VU_SHARED_PROGRAM_LINE(MULTIPASS_SAVE, 2097152, 1, MULTIPASS_SHARED)
    P2_VU_SHARED_PROGRAM_LINE(MULTIPASS_SAVE_DRAWMULTIPLE, 1024, 327681, MULTIPASS_SHARED2)
    P2_VU_SHARED_PROGRAM_LINE(MULTIPASS_SAVE_DRAWMULTIPLE, 65536, 327681, MULTIPASS_SHARED2)
    P2_VU_SHARED_PROGRAM_LINE(MULTIPASS_SAVE_DRAWMULTIPLE, 2097152, 65537, MULTIPASS_SHARED2)
    P2_VU_SHARED_PROGRAM_LINE(MULTIPASS_SAVE_NOCOLOR, 1024, 393217, MULTIPASS_SHARED3)
    P2_VU_SHARED_PROGRAM_LINE(MULTIPASS_SAVE_NOCOLOR, 65536, 393217, MULTIPASS_SHARED3)
    P2_VU_SHARED_PROGRAM_LINE(MULTIPASS_SAVE_NOCOLOR, 2097152, 131073, MULTIPASS_SHARED3)
    P2_VU_SHARED_PROGRAM_LINE(MULTIPASS_SAVE_DRAWMULTIPLE_NOCOLOR, 1024, 458753, MULTIPASS_SHARED4)
    P2_VU_SHARED_PROGRAM_LINE(MULTIPASS_SAVE_DRAWMULTIPLE_NOCOLOR, 65536, 458753, MULTIPASS_SHARED4)
    P2_VU_SHARED_PROGRAM_LINE(MULTIPASS_SAVE_DRAWMULTIPLE_NOCOLOR, 2097152, 196609, MULTIPASS_SHARED4)
    P2_VU_SHARED_PROGRAM_LINE(MULTIPASS_SAVE_NORMAL, 1024, 1, MULTIPASS_SHARED5)
    P2_VU_SHARED_PROGRAM_LINE(MULTIPASS_SAVE_NORMAL, 65536, 1, MULTIPASS_SHARED5)
    P2_VU_SHARED_PROGRAM_LINE(MULTIPASS_SAVE_DRAWMULTIPLE_NORMAL, 1024, 65537, MULTIPASS_SHARED2)
    P2_VU_SHARED_PROGRAM_LINE(MULTIPASS_SAVE_DRAWMULTIPLE_NORMAL, 65536, 65537, MULTIPASS_SHARED2)
    P2_VU_SHARED_PROGRAM_LINE(MULTIPASS_SAVE_NOCOLOR_NORMAL, 1024, 131073, MULTIPASS_SHARED7)
    P2_VU_SHARED_PROGRAM_LINE(MULTIPASS_SAVE_NOCOLOR_NORMAL, 65536, 131073, MULTIPASS_SHARED7)
    P2_VU_SHARED_PROGRAM_LINE(MULTIPASS_SAVE_DRAWMULTIPLE_NOCOLOR_NORMAL, 1024, 196609, MULTIPASS_SHARED8)
    P2_VU_SHARED_PROGRAM_LINE(MULTIPASS_SAVE_DRAWMULTIPLE_NOCOLOR_NORMAL, 65536, 196609, MULTIPASS_SHARED8)
    P2_VU_PROGRAM_LINE(MULTIPASS_GOTO, 2147483648, 65537)
    P2_VU_PROGRAM_LINE(MULTIPASS_OUTPUT_XGKICK, 2147483648, 1)
    P2_VU_PROGRAM_LINE(MULTIPASS_OUTPUT_XGKICK_NOTEXTURE, 2147483648, 131073)
    P2_VU_PROGRAM_LINE(DECOMPRESSION, 1, 1)
    P2_VU_PROGRAM_LINE(COMPRESS_MVPS, 33818625, 524593)
    P2_VU_PROGRAM_LINE(COMPRESS_MVPS_CONVERT, 33818625, 786737)
    P2_VU_PROGRAM_LINE(COMPRESS_SETCOLOR_MVPS, 33818633, 524337)
    P2_VU_SHARED_PROGRAM_LINE(COMPRESS_MVPS_TEXTURE, 33818625, 262193, COMPRESS_MVPS_TEXTURE_SHARED)
    P2_VU_SHARED_PROGRAM_LINE(COMPRESS_MVPS_TEXTURE, 33818625, 49, COMPRESS_MVPS_TEXTURE_SHARED)
    P2_VU_PROGRAM_LINE(COMPRESS_MVPS_TEXTURE_NC, 33818625, 1048625)
    P2_VU_PROGRAM_LINE(COMPRESS_CONVERT_MVPS_SCALE_TEXTURE, 34867217, 262193)
    P2_VU_PROGRAM_LINE(COMPRESS_MVPS_SCALE_TEXTURE, 34867201, 262193)
    P2_VU_SHARED_PROGRAM_LINE(COMPRESS_SETCOLOR_MVPS_TEXTURE, 33818633, 49, COMPRESS_SETCOLOR_MVPS_TEXTURE_SHARED)
    P2_VU_SHARED_PROGRAM_LINE(COMPRESS_SETCOLOR_MVPS_TEXTURE, 33818633, 262193, COMPRESS_SETCOLOR_MVPS_TEXTURE_SHARED)
    P2_VU_PROGRAM_LINE(COMPRESS_SETCONVERT_MVPS_SCALE_TEXTURE, 34867225, 262193)
    P2_VU_PROGRAM_LINE(BLEND_W4, 4, 393217)
    P2_VU_PROGRAM_LINE(BLEND_W4_NORMAL, 4, 458753)
    P2_VU_PROGRAM_LINE(BLEND_W3, 4, 262145)
    P2_VU_PROGRAM_LINE(BLEND_W3_NORMAL, 4, 327681)
    P2_VU_PROGRAM_LINE(BLEND_W2, 4, 131073)
    P2_VU_PROGRAM_LINE(BLEND_W2_NORMAL, 4, 196609)
    P2_VU_PROGRAM_LINE(BLEND_W1, 4, 1)
    P2_VU_PROGRAM_LINE(BLEND_W1_NORMAL, 4, 65537);

/* The packet that sends a program's microcode: a DMA cnt tag over the VIF codes, then per
 * 256-instruction piece an MPG and a DMA ref tag to the microcode in the symbol image. */
p2DmaTag p2VuProgramUploadTag = { 1, 0, 0, P2_DMA_TAG_CNT };
p2DmaTag p2VuProgramUploadRefTag = { 0, 0, 0, P2_DMA_TAG_REF };
p2VifCode p2VuProgramUploadMark = { P2_MARK_VU_PROGRAM, 0, P2_VIF_MARK };
p2VifCode p2VuProgramUploadMpg = { 0, 0, P2_VIF_MPG };
p2VifCode p2VuProgramUploadFlushe = { 0, 0, P2_VIF_FLUSHE };

p2DmaTag p2ComponentScaleUploadTag = { 2, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2ComponentScaleUploadFlushe = { 0, 0, P2_VIF_FLUSHE };
p2VifCode p2ComponentScaleUploadUnpack = { P2_VU_FIXED_POINT_OFFSETS, 1, P2_VIF_UNPACK_V4 };

int p2FirstOpen = 1;
int p2WatchdogEnabled = 1;
int p2DisplayFrameCount = 2;
int p2IntcHandlerIds[P2_INTC_CAUSES] = { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };

p2DmaTag p2DisplayListReturnTag = { 0, 0, 0, P2_DMA_TAG_RET };

p2DmaTag p2DisplayListNextTag = { 0, 0, 0, P2_DMA_TAG_NEXT };

p2DmaTag p2DisplayListCallTag = { 0, 0, 0, P2_DMA_TAG_CALL };

/* The packet that puts the light program's address in VU1 memory ahead of a list. */
p2DmaTag p2DisplayListLightTag = { 1, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2DisplayListFlushe = { 0, 0, P2_VIF_FLUSHE };
p2VifCode p2DisplayListLightProgramUnpack = { P2_VU_PARTICLE_TIME, 1, P2_VIF_UNPACK_S };

/* The word a multipass texture upload starts with in a recorded list (p2PassUnpack's code). */
unsigned int p2TexturePatchMarker = 0x68068002;

unsigned int p2ProgramFlags[P2_PROGRAM_COUNT];
int p2ColorScalerState;
int p2FogMode;
long long p2StatCapabilityChanges;
char p2DepthTestEnabled[P2_PROGRAM_COUNT];
char p2DepthFunction[P2_PROGRAM_COUNT];
char p2DepthWriteDisabled[P2_PROGRAM_COUNT];
p2VifCode p2FogUploadNop;
p2VifCode p2ColorScalerUploadNop;
const float *p2BlendPositions;
const float *p2BlendMatrices;
const float *p2BlendWeights;
const unsigned char *p2BlendIndices;
int p2BlendIndexStride;
long long p2StatFourWeightBlendVertices;
const void *p2BlendMatrixBase;
int p2BlendMatrixCount;
const void *p2BlendIndexArray;
const void *p2BlendWeightArray;
p2VifCode p2BlendMatrixUploadNop;
int p2ClearWidth;
int p2ClearPasses;
int p2ClearPass;
int p2ImagePoolSize;
p2Image *p2ImagePool;
int p2VuMemoryUsed[2];
int p2VuMemorySize[2];
p2VuProgram p2VuPrograms[P2_VU_PROGRAM_COUNT];
int p2VuProgramLast;
p2VifCode p2VuProgramUploadNop;
p2ComponentLayout p2ComponentLayouts[P2_COMPONENT_COUNT];
p2VifCode p2ComponentScaleUploadNop;
p2ReadCircuitRect p2ReadCircuitRects[2];
p2DisplayState p2Display;
int p2DepthTarget;
int p2DisplayClosing;
int p2RequestedFrameMode;
int p2DisplayFlags;
int p2DisplayListMode;
p2DisplayList *p2DisplayListPool;
p2DmaPacket *p2SavedVif1Packet;
p2DmaPacket p2DisplayListPacket;
p2DisplayList *p2RecordingBlock;
p2DisplayList *p2RecordingList;
p2VifCode p2DisplayListNop;

extern int p2VuMicrocode;

/* Set, lists are called without bringing the renderer state up to date; nothing sets it. */
char p2DisplayListKeepsState;

/* Switches a capability of the current program on; the switch runs only on a change. */
void p2EnableCapability(int capability) {
    int bit = 1 << capability;
    unsigned int *flags = &p2ProgramFlags[p2CurrentProgram];
    if (!(bit & *flags)) {
        *flags |= bit;
        p2SetCapability(capability, 1);
    }
}

void p2DisableCapability(int capability) {
    int bit = 1 << capability;
    unsigned int *flags = &p2ProgramFlags[p2CurrentProgram];
    if (bit & *flags) {
        *flags &= ~bit;
        p2SetCapability(capability, 0);
    }
}

int p2IsCapabilityEnabled(int capability) {
    int program = p2CurrentProgram;
    int bit = 1 << capability;
    return (bit & p2ProgramFlags[program]) != 0;
}

/* Sends the depth test and depth write of the current program's context; with the test off the
 * GS still needs ZTE set, so it passes every pixel and writes nothing. */
static void p2UpdateDepthTest(void) {
    if (p2CurrentProgram == 0) {
        if (p2DepthTestEnabled[0] != 0) {
            p2CurrentGsRegisters->test[0].field.zte = 1;
            p2CurrentGsRegisters->test[0].field.ztst = p2DepthFunction[0];
            p2CurrentGsRegisters->zbuf[0].field.zmsk = p2DepthWriteDisabled[0];
        } else {
            p2CurrentGsRegisters->test[0].field.zte = 1;
            p2CurrentGsRegisters->test[0].field.ztst = P2_ZTST_ALWAYS;
            p2CurrentGsRegisters->zbuf[0].field.zmsk = 1;
        }
        p2MarkGsRegisters(P2_GS_BIT(P2_GS_TEST_1) | P2_GS_BIT(P2_GS_ZBUF_1));
        if (p2ExtraPassCount != 0) {
            p2CurrentGsRegisters->test[1].field.zte = p2CurrentGsRegisters->test[0].field.zte;
            p2CurrentGsRegisters->test[1].field.ztst = p2CurrentGsRegisters->test[0].field.ztst;
            p2CurrentGsRegisters->zbuf[1].field.zmsk = p2CurrentGsRegisters->zbuf[0].field.zmsk;
            p2MarkGsRegisters(P2_GS_BIT(P2_GS_TEST_2) | P2_GS_BIT(P2_GS_ZBUF_2));
        }
    } else {
        if (p2DepthTestEnabled[1] != 0) {
            p2CurrentGsRegisters->test[1].field.zte = 1;
            p2CurrentGsRegisters->test[1].field.ztst = p2DepthFunction[1];
            p2CurrentGsRegisters->zbuf[1].field.zmsk = p2DepthWriteDisabled[1];
        } else {
            p2CurrentGsRegisters->test[1].field.zte = 1;
            p2CurrentGsRegisters->test[1].field.ztst = P2_ZTST_ALWAYS;
            p2CurrentGsRegisters->zbuf[1].field.zmsk = 1;
        }
        p2MarkGsRegisters(P2_GS_BIT(P2_GS_TEST_2) | P2_GS_BIT(P2_GS_ZBUF_2));
    }
}

/* Switches every capability of every program off. Program 0 and program 1 share register set
 * 0; program n above 1 uses set n - 1. */
void p2InitCapabilities(void) {
    for (int program = 0; program < P2_PROGRAM_COUNT; program++) {
        p2SelectProgram(program);
        for (int capability = 0; capability < P2_CAPABILITY_COUNT; capability++) {
            p2SetCapability(capability, 0);
        }
        p2ProgramFlags[program] = 0;
    }
    p2SelectProgram(0);
}

/* Switches a capability of the current program; the next draw sends what the switch marks. */
void p2SetCapability(int capability, int on) {

    p2StatCapabilityChanges++;
    switch (capability) {
    case P2_CAP_DEPTH_TEST:
        p2DepthTestEnabled[p2CurrentProgram] = on;
        p2UpdateDepthTest();
        break;
    case P2_CAP_TEXTURE: {
        if (p2CurrentProgram == 0) {
            p2CurrentGsRegisters->prmode.field.tme = on;
            p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT | P2_DIRTY_GS_REGISTERS;
            p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_PRMODE);
        }
        int bit = 1 << p2CurrentProgram;
        if (on) {
            p2CurrentPassState.texture.enabled |= bit;
        } else {
            p2CurrentPassState.texture.enabled &= ~bit;
        }
        break;
    }
    case P2_CAP_ALPHA_BLEND:
        p2CurrentGsRegisters->prmode.field.abe = on;
        p2MarkGsRegisters(P2_GS_BIT(P2_GS_PRMODE));
        if (p2CurrentProgram != 0) {
            p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT | P2_DIRTY_PASSES;
        }
        break;
    case P2_CAP_ALPHA_TEST:
        if (p2CurrentProgram == 0) {
            p2CurrentGsRegisters->test[0].field.ate = on;
            p2MarkGsRegisters(P2_GS_BIT(P2_GS_TEST_1));
            if (p2ExtraPassCount != 0) {
                p2CurrentGsRegisters->test[1].field.ate = on;
                p2MarkGsRegisters(P2_GS_BIT(P2_GS_TEST_2));
            }
        } else {
            p2CurrentGsRegisters->test[1].field.ate = on;
            p2MarkGsRegisters(P2_GS_BIT(P2_GS_TEST_2));
        }
        break;
    case P2_CAP_DESTINATION_ALPHA_TEST:
        if (p2CurrentProgram == 0) {
            p2CurrentGsRegisters->test[0].field.date = on;
            p2MarkGsRegisters(P2_GS_BIT(P2_GS_TEST_1));
            if (p2ExtraPassCount != 0) {
                p2CurrentGsRegisters->test[1].field.date = on;
                p2MarkGsRegisters(P2_GS_BIT(P2_GS_TEST_2));
            }
        } else {
            p2CurrentGsRegisters->test[1].field.date = on;
            p2MarkGsRegisters(P2_GS_BIT(P2_GS_TEST_2));
        }
        break;
    case P2_CAP_ANTIALIAS:
        p2CurrentGsRegisters->prmode.field.aa1 = on;
        p2MarkGsRegisters(P2_GS_BIT(P2_GS_PRMODE));
        break;
    case P2_CAP_FOG:
        p2CurrentGsRegisters->prmode.field.fge = on;
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT | P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_PRMODE);
        if (on) {
            p2Fog.enable = 1.0f;
        } else {
            p2Fog.enable = 0.0f;
        }
        p2UploadFog();
        break;
    case P2_CAP_DITHER:
        p2CurrentGsRegisters->dthe.field.on = on;
        p2MarkGsRegisters(P2_GS_BIT(P2_GS_DTHE));
        break;
    case P2_CAP_TEXTURE_MATRIX:
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT;
        break;
    case P2_CAP_UNUSED:
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT;
        break;
    case P2_CAP_COLOUR_MATERIAL:
        p2DirtyFlags |= P2_DIRTY_LIGHTS;
        break;
    case P2_CAP_CULL_BACK:
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT;
        break;
    case P2_CAP_CULL_FRONT:
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT;
        break;
    case P2_CAP_SMOOTH_SHADING:
        p2CurrentGsRegisters->prmode.field.iip = on;
        p2MarkGsRegisters(P2_GS_BIT(P2_GS_PRMODE));
        break;
    case P2_CAP_LIGHTING:
        if (on) {
            p2EnableLighting();
        } else {
            p2DisableLighting();
        }
        if (p2ProgramHas(p2CurrentProgram, P2_CAP_VERTEX_BLEND)) {
            p2DirtyFlags |= P2_DIRTY_BLEND_MATRICES;
        }
        break;
    case P2_CAP_TEXGEN:
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT;
        if (p2CurrentProgram != 0) {
            p2DirtyFlags |= P2_DIRTY_PASSES;
        }
        break;
    case P2_CAP_VIEWPORT_CLIPPING:
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT;
        break;
    case P2_CAP_NORMALIZE_NORMALS:
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT;
        break;
    case P2_CAP_SEPARATE_PROGRAMS:
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT;
        break;
    case P2_CAP_EYE_LOCAL_LIGHTS:
        p2DirtyFlags |= P2_DIRTY_LIGHTS;
        break;
    case P2_CAP_VERTEX_BLEND:
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT | P2_DIRTY_BLEND_MATRICES;
        if (p2ProgramHas(p2CurrentProgram, P2_CAP_LIGHTING) && !on) {
            p2DirtyFlags |= P2_DIRTY_LIGHTS;
        }
        break;
    case P2_CAP_GUARD_BAND_CLIPPING:
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT;
        break;
    case P2_CAP_ARRAY_FORMAT:
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT | P2_DIRTY_VU_BUFFERS;
        if (!on) {
            unsigned int flags = p2ProgramFlags[p2CurrentProgram];
            if ((flags >> P2_CAP_LIGHTING) & 1) {
                p2DirtyFlags |= P2_DIRTY_LIGHTS;
            }
            if ((flags >> P2_CAP_VERTEX_BLEND) & 1) {
                p2DirtyFlags |= P2_DIRTY_BLEND_MATRICES;
            }
        }
        break;
    case P2_CAP_MULTIPASS:
        if (on) {
            p2CopyContext1ToContext2();
            p2DirtyFlags |= P2_DIRTY_PASSES;
            p2CurrentGsRegisters->prmodecont.field.on = 1;
            p2MarkGsRegisters(P2_GS_BIT(P2_GS_PRMODECONT));
        } else {
            p2CurrentGsRegisters->prmodecont.field.on = 0;
            p2SendGsRegister(P2_GS_PRMODECONT);
            p2MarkGsRegisters(P2_GS_BIT(P2_GS_PRMODE));
        }
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT | P2_DIRTY_VU_BUFFERS;
        break;
    case P2_CAP_PROJECTIVE_TEXTURE:
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES;
        break;
    case P2_CAP_FIXED_POINT:
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT;
        break;
    }
}

void p2SetDepthFunction(int function, int writeDisabled) {
    int program = p2CurrentProgram;
    p2DepthFunction[program] = function;
    p2DepthWriteDisabled[program] = writeDisabled;
    p2UpdateDepthTest();
}

/* Writes the blend equation to ALPHA of one drawing context. */
static inline void p2SetAlphaRegister(int context, int a, int b, int c, int d, int fix) {
    p2CurrentGsRegisters->alpha[context].field.a = a;
    p2CurrentGsRegisters->alpha[context].field.b = b;
    p2CurrentGsRegisters->alpha[context].field.c = c;
    p2CurrentGsRegisters->alpha[context].field.d = d;
    p2CurrentGsRegisters->alpha[context].field.fix = fix;
}

/* Sets how the current program's pixels are mixed with the frame: (A - B) * C / 128 + D. a, b and d choose the source's
 * colour, the frame's or 0, c the source's alpha, the frame's or `fix`. The pass state keeps the five in 16 bits. */
void p2SetBlendEquation(int a, int b, int c, int d, int fix) {
    ((unsigned short *)p2CurrentPassState.blendEquations)[p2CurrentProgram] = a | (b << 2) | (c << 4) | (d << 6) | (fix << 8);
    if (p2CurrentProgram == 0) {
        p2SetAlphaRegister(0, a, b, c, d, fix);
        p2MarkGsRegisters(P2_GS_BIT(P2_GS_ALPHA_1));
    } else {
        p2SetAlphaRegister(1, a, b, c, d, fix);
        p2MarkGsRegisters(P2_GS_BIT(P2_GS_ALPHA_2));
    }
}

/* Sets whether the GS sets the highest bit of every alpha it writes into the frame (its FBA register). With more passes
 * than one the first program's setting counts for the second context too, in which they are drawn. */
void p2SetFrameBufferAlpha(int on) {
    if (p2CurrentProgram == 0) {
        int allPasses = on;
        p2CurrentGsRegisters->fba[0].field.on = allPasses;
        p2MarkGsRegisters(P2_GS_BIT(P2_GS_FBA_1));
        if (p2ExtraPassCount != 0) {
            p2CurrentGsRegisters->fba[1].field.on = allPasses;
            p2MarkGsRegisters(P2_GS_BIT(P2_GS_FBA_2));
        }
    } else {
        p2CurrentGsRegisters->fba[1].field.on = on;
        p2MarkGsRegisters(P2_GS_BIT(P2_GS_FBA_2));
    }
}

void p2SetPixelAlphaBlend(int on) {
    p2CurrentGsRegisters->pabe.field.on = on;
    p2MarkGsRegisters(P2_GS_BIT(P2_GS_PABE));
}

void p2SetAlphaTest(int method, int reference, int fail) {
    if (p2CurrentProgram == 0) {
        p2CurrentGsRegisters->test[0].field.atst = method;
        p2CurrentGsRegisters->test[0].field.aref = reference;
        p2CurrentGsRegisters->test[0].field.afail = fail;
        p2MarkGsRegisters(P2_GS_BIT(P2_GS_TEST_1));
        if (p2ExtraPassCount != 0) {
            p2CurrentGsRegisters->test[1].field.atst = method;
            p2CurrentGsRegisters->test[1].field.aref = reference;
            p2CurrentGsRegisters->test[1].field.afail = fail;
            p2MarkGsRegisters(P2_GS_BIT(P2_GS_TEST_2));
        }
    } else {
        p2CurrentGsRegisters->test[1].field.atst = method;
        p2CurrentGsRegisters->test[1].field.aref = reference;
        p2CurrentGsRegisters->test[1].field.afail = fail;
        p2MarkGsRegisters(P2_GS_BIT(P2_GS_TEST_2));
    }
}

void p2SetDestinationAlphaMode(int mode) {
    if (p2CurrentProgram == 0) {
        p2CurrentGsRegisters->test[0].field.datm = mode;
        p2MarkGsRegisters(P2_GS_BIT(P2_GS_TEST_1));
        if (p2ExtraPassCount != 0) {
            p2CurrentGsRegisters->test[1].field.datm = mode;
            p2MarkGsRegisters(P2_GS_BIT(P2_GS_TEST_2));
        }
    } else {
        p2CurrentGsRegisters->test[1].field.datm = mode;
        p2MarkGsRegisters(P2_GS_BIT(P2_GS_TEST_2));
    }
}

void p2SetFogColour(float r, float g, float b) {
    p2CurrentGsRegisters->fogcol.field.fcr = (unsigned int)(255.0f * r);
    p2CurrentGsRegisters->fogcol.field.fcg = (unsigned int)(255.0f * g);
    p2CurrentGsRegisters->fogcol.field.fcb = (unsigned int)(255.0f * b);
    p2MarkGsRegisters(P2_GS_BIT(P2_GS_FOGCOL));
}

/* Sends the fog scale, offset and enable to the VU1 constants the fog programs read. */
void p2UploadFog(void) {
    p2PacketQuad *packet = (p2PacketQuad *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;

    packet->tag = p2FogUploadTag;
    packet[1].code[0] = p2FogUploadFlushe;
    packet[1].code[1] = p2FogUploadNop;
    packet[1].code[2] = p2FogUploadNop;
    packet[1].code[3] = p2FogUploadNop;
    packet[2].code[0] = p2FogUploadUnpack;
    packet[2].real[1] = p2Fog.scale;
    packet[2].real[2] = p2Fog.offset;
    packet[2].real[3] = p2Fog.enable;
    p2EndVif1Write(packet[3].word);
}

/* Linear fog runs from 255 at start to 0 at end; the exponential modes take the density. */
void p2SetFog(int mode, int unused, float start, float end, float density, float unused0, float unused1,
              float unused2) {

    if (p2FogMode != mode) {
        p2FogMode = mode;
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES;
    }
    switch (mode) {
    case P2_FOG_LINEAR: {
        float scale = -255.0f / (end - start);
        p2Fog.scale = scale;
        p2Fog.offset = 255.0f - scale * start;
        break;
    }
    case P2_FOG_EXP:
    case P2_FOG_EXP2:
        p2Fog.scale = density;
        p2Fog.offset = density;
        break;
    case P2_FOG_NONE:
        break;
    }
    p2UploadFog();
}

void p2SetDitherMatrix(long long matrix) {
    p2CurrentGsRegisters->dimx = matrix;
    p2MarkGsRegisters(P2_GS_BIT(P2_GS_DIMX));
}

void p2SetColourClamp(int on) {
    p2CurrentGsRegisters->colclamp.field.on = on;
    p2MarkGsRegisters(P2_GS_BIT(P2_GS_COLCLAMP));
}

/* Sends the colour scaler's four factors to VU1 when it is on, and records its state. */
int p2SetColorScaler(int state, const float *value) {
    if (state != 0) {
        p2PacketQuad *packet = (p2PacketQuad *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
        packet->tag = p2ColorScalerUploadTag;
        packet[1].code[0] = p2ColorScalerUploadFlushe;
        packet[1].code[1] = p2ColorScalerUploadNop;
        packet[1].code[2] = p2ColorScalerUploadNop;
        packet[1].code[3] = p2ColorScalerUploadUnpack;
        packet[2].real[0] = value[0];
        packet[2].real[1] = value[1];
        packet[2].real[2] = value[2];
        packet[2].real[3] = value[3];
        p2EndVif1Write(packet[3].word);
    }
    p2ColorScalerState = state;
    p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT;
    return 1;
}

static inline void p2SetScissorRegister(int context, int left, int top, int right, int bottom) {
    p2CurrentGsRegisters->scissor[context].field.scay1 = bottom;
    p2CurrentGsRegisters->scissor[context].field.scay0 = top;
    p2CurrentGsRegisters->scissor[context].field.scax1 = right;
    p2CurrentGsRegisters->scissor[context].field.scax0 = left;
}

/* Sets the scissor rectangle for the current program's context, with y counted from the bottom of the buffer drawn into, as
 * in GL. Edges below 0 are cut to 0 and the right edge to the display's width, also when a texture is drawn into; the
 * bottom edge is not cut. In field rendering the buffer is half height. */
void p2SetScissor(int x, int y, int width, int height) {
    int top;
    int right;

    int antialias = (p2GetDisplayFlags() & P2_DISPLAY_ANTIALIAS) != 0;
    if (p2Display.frameMode == 0 && p2Display.interlaced > 0 && p2Display.renderTarget == -1) {
        y = y / 2;
        height = height / 2;
    }
    int bufferHeight;
    if (p2Display.renderTarget < 0) {
        bufferHeight = antialias != 0 ? p2Display.antialiasHeight : p2Display.height;
    } else {
        bufferHeight = p2GetTextureHeight((P2Texture *)p2Display.renderTarget);
    }
    int bottom = bufferHeight - y - 1;
    right = x + width - 1;
    top = bottom - height + 1;
    if (top < 0) top = 0;
    if (bottom < 0) bottom = 0;
    if (x < 0) x = 0;
    if (right < 0) right = 0;
    int limit = antialias != 0 ? p2Display.antialiasWidth : p2Display.width;
    if (right >= limit) {
        limit = antialias != 0 ? p2Display.antialiasWidth : p2Display.width;
        right = limit - 1;
    }
    if (p2CurrentProgram == 0) {
        p2SetScissorRegister(0, x, top, right, bottom);
        p2MarkGsRegisters(P2_GS_BIT(P2_GS_SCISSOR_1));
        if (p2ExtraPassCount != 0) {
            p2SetScissorRegister(1, x, top, right, bottom);
            p2MarkGsRegisters(P2_GS_BIT(P2_GS_SCISSOR_2));
        }
    } else {
        p2SetScissorRegister(1, x, top, right, bottom);
        p2MarkGsRegisters(P2_GS_BIT(P2_GS_SCISSOR_2));
    }
}

/* The inputs of the CPU vertex blend, used when the VU1 cannot blend the array itself. */
void p2SetSoftwareBlendSource(const float *positions, const float *matrices, const void *weights,
                              const unsigned char *indices, int indexStride) {
    p2BlendPositions = positions;
    p2BlendMatrices = matrices;
    p2BlendWeights = (const float *)weights;
    p2BlendIndices = indices;
    p2BlendIndexStride = indexStride;
}

/* The software blend's five forms. Each moves count packed three-float positions:
 *     out = the sum over the weights of weight * (position * matrix)
 *     position * matrix = x * row0 + y * row1 + z * row2 + row3
 * but the form for one weight leaves the weight out. vf17 is the position, vf20 the weights, vf30 the result. The matrices are on 16 bytes; positions and weights are read
 * from any address (mtsab, two lq, qfsrv), and out is written a word at a time (prot3w brings the next one down). */

/* Any number of weights per vertex, one indexed matrix per weight: vf1 to vf4 the matrix, vf8.x its weight, vf9 the
 * sum. */
void p2SoftwareBlendWeights(int count, int weightCount, float *out) {
    int i;
    int j;
    const float *position = p2BlendPositions;
    const float *weights = p2BlendWeights;
    const unsigned char *indices = p2BlendIndices;
    const float *matrices = p2BlendMatrices;
    int stride = p2BlendIndexStride;

    for (i = 0; i < count; i++) {
        asm volatile {
            vmulx.xyzw vf9, vf0, vf0x
            mtsab position, 0
            lq a2, 0(position)
            lq a3, 16(position)
            qfsrv a2, a3, a2
            qmtc2 a2, vf17
        }
        for (j = 0; j < weightCount; j++) {
            int index = indices[j];
            float weight = weights[j];
            const float *matrix = matrices + (index << 4);
            int weightBits;
            asm volatile {
                mfc1 weightBits, weight
                lqc2 vf1, 0(matrix)
                lqc2 vf2, 16(matrix)
                lqc2 vf3, 32(matrix)
                lqc2 vf4, 48(matrix)
                qmtc2 weightBits, vf8
                vmulax.xyzw ACC, vf1, vf17x
                vmadday.xyzw ACC, vf2, vf17y
                vmaddaz.xyzw ACC, vf3, vf17z
                vmaddw.xyzw vf25, vf4, vf0w
                vmulx.xyzw vf25, vf25, vf8x
                vadd.xyzw vf9, vf9, vf25
            }
        }
        asm volatile {
            qmfc2 a2, vf9
            sw a2, 0(out)
            prot3w a2, a2
            sw a2, 4(out)
            prot3w a2, a2
            sw a2, 8(out)
        }
        position += 3;
        out += 3;
        weights += stride;
        indices += stride;
    }
}

void p2SoftwareBlendFourWeights(int count, float *out) {
    int i;
    const float *position = p2BlendPositions;
    const unsigned char *indices = p2BlendIndices;
    const float *weights = p2BlendWeights;
    const float *matrices = p2BlendMatrices;
    int stride = p2BlendIndexStride;

    for (i = 0; i < count; i++) {
        const float *matrix0 = matrices + indices[0] * 16;
        const float *matrix1 = matrices + indices[1] * 16;
        const float *matrix2 = matrices + indices[2] * 16;
        const float *matrix3 = matrices + indices[3] * 16;
        /* the rows of matrix0 to matrix3 in vf1 to vf16, the position moved by each in vf25 to vf28 */
        asm {
            lqc2 vf1, 0(matrix0)
            lqc2 vf2, 16(matrix0)
            lqc2 vf3, 32(matrix0)
            lqc2 vf4, 48(matrix0)
            lqc2 vf5, 0(matrix1)
            lqc2 vf6, 16(matrix1)
            lqc2 vf7, 32(matrix1)
            lqc2 vf8, 48(matrix1)
            lqc2 vf9, 0(matrix2)
            lqc2 vf10, 16(matrix2)
            lqc2 vf11, 32(matrix2)
            lqc2 vf12, 48(matrix2)
            lqc2 vf13, 0(matrix3)
            lqc2 vf14, 16(matrix3)
            lqc2 vf15, 32(matrix3)
            lqc2 vf16, 48(matrix3)
            mtsab position, 0
            lq a2, 0(position)
            lq a3, 16(position)
            qfsrv a2, a3, a2
            qmtc2 a2, vf17
            mtsab weights, 0
            lq a2, 0(weights)
            lq a3, 16(weights)
            qfsrv a2, a3, a2
            qmtc2 a2, vf20
            /* position * matrix0 */
            vmulaw.xyzw ACC, vf4, vf0w
            vmaddax.xyzw ACC, vf1, vf17x
            vmadday.xyzw ACC, vf2, vf17y
            vmaddz.xyzw vf25, vf3, vf17z
            /* position * matrix1 */
            vmulaw.xyzw ACC, vf8, vf0w
            vmaddax.xyzw ACC, vf5, vf17x
            vmadday.xyzw ACC, vf6, vf17y
            vmaddz.xyzw vf26, vf7, vf17z
            /* position * matrix2 */
            vmulaw.xyzw ACC, vf12, vf0w
            vmaddax.xyzw ACC, vf9, vf17x
            vmadday.xyzw ACC, vf10, vf17y
            vmaddz.xyzw vf27, vf11, vf17z
            /* position * matrix3 */
            vmulaw.xyzw ACC, vf16, vf0w
            vmaddax.xyzw ACC, vf13, vf17x
            vmadday.xyzw ACC, vf14, vf17y
            vmaddz.xyzw vf28, vf15, vf17z
            /* each times its weight */
            vmulax.xyzw ACC, vf25, vf20x
            vmadday.xyzw ACC, vf26, vf20y
            vmaddaz.xyzw ACC, vf27, vf20z
            vmaddw.xyzw vf30, vf28, vf20w
            qmfc2 a2, vf30
            sw a2, 0(out)
            prot3w a2, a2
            sw a2, 4(out)
            prot3w a2, a2
            sw a2, 8(out)
        }
        position += 3;
        out += 3;
        weights += stride;
        indices += stride;
    }
}

void p2SoftwareBlendThreeWeights(int count, float *out) {
    int i;
    const float *position = p2BlendPositions;
    const unsigned char *indices = p2BlendIndices;
    const float *weights = p2BlendWeights;
    const float *matrices = p2BlendMatrices;
    int stride = p2BlendIndexStride;

    for (i = 0; i < count; i++) {
        const float *matrix0 = matrices + indices[0] * 16;
        const float *matrix1 = matrices + indices[1] * 16;
        const float *matrix2 = matrices + indices[2] * 16;
        /* the rows of matrix0 to matrix2 in vf1 to vf12, the position moved by each in vf25 to vf27 */
        asm {
            lqc2 vf1, 0(matrix0)
            lqc2 vf2, 16(matrix0)
            lqc2 vf3, 32(matrix0)
            lqc2 vf4, 48(matrix0)
            lqc2 vf5, 0(matrix1)
            lqc2 vf6, 16(matrix1)
            lqc2 vf7, 32(matrix1)
            lqc2 vf8, 48(matrix1)
            lqc2 vf9, 0(matrix2)
            lqc2 vf10, 16(matrix2)
            lqc2 vf11, 32(matrix2)
            lqc2 vf12, 48(matrix2)
            mtsab position, 0
            lq a2, 0(position)
            lq a3, 16(position)
            qfsrv a2, a3, a2
            qmtc2 a2, vf17
            mtsab weights, 0
            lq a2, 0(weights)
            lq a3, 16(weights)
            qfsrv a2, a3, a2
            qmtc2 a2, vf20
            /* position * matrix0 */
            vmulaw.xyzw ACC, vf4, vf0w
            vmaddax.xyzw ACC, vf1, vf17x
            vmadday.xyzw ACC, vf2, vf17y
            vmaddz.xyzw vf25, vf3, vf17z
            /* position * matrix1 */
            vmulaw.xyzw ACC, vf8, vf0w
            vmaddax.xyzw ACC, vf5, vf17x
            vmadday.xyzw ACC, vf6, vf17y
            vmaddz.xyzw vf26, vf7, vf17z
            /* position * matrix2 */
            vmulaw.xyzw ACC, vf12, vf0w
            vmaddax.xyzw ACC, vf9, vf17x
            vmadday.xyzw ACC, vf10, vf17y
            vmaddz.xyzw vf27, vf11, vf17z
            /* each times its weight */
            vmulax.xyzw ACC, vf25, vf20x
            vmadday.xyzw ACC, vf26, vf20y
            vmaddz.xyzw vf30, vf27, vf20z
            qmfc2 a2, vf30
            sw a2, 0(out)
            prot3w a2, a2
            sw a2, 4(out)
            prot3w a2, a2
            sw a2, 8(out)
        }
        position += 3;
        out += 3;
        weights += stride;
        indices += stride;
    }
}

void p2SoftwareBlendTwoWeights(int count, float *out) {
    int i;
    const float *position = p2BlendPositions;
    const unsigned char *indices = p2BlendIndices;
    const float *weights = p2BlendWeights;
    const float *matrices = p2BlendMatrices;
    int stride = p2BlendIndexStride;

    for (i = 0; i < count; i++) {
        const float *matrix0 = matrices + indices[0] * 16;
        const float *matrix1 = matrices + indices[1] * 16;
        /* the rows of matrix0 to matrix1 in vf1 to vf8, the position moved by each in vf25 to vf26 */
        asm {
            lqc2 vf1, 0(matrix0)
            lqc2 vf2, 16(matrix0)
            lqc2 vf3, 32(matrix0)
            lqc2 vf4, 48(matrix0)
            lqc2 vf5, 0(matrix1)
            lqc2 vf6, 16(matrix1)
            lqc2 vf7, 32(matrix1)
            lqc2 vf8, 48(matrix1)
            mtsab position, 0
            lq a2, 0(position)
            lq a3, 16(position)
            qfsrv a2, a3, a2
            qmtc2 a2, vf17
            mtsab weights, 0
            lq a2, 0(weights)
            lq a3, 16(weights)
            qfsrv a2, a3, a2
            qmtc2 a2, vf20
            /* position * matrix0 */
            vmulaw.xyzw ACC, vf4, vf0w
            vmaddax.xyzw ACC, vf1, vf17x
            vmadday.xyzw ACC, vf2, vf17y
            vmaddz.xyzw vf25, vf3, vf17z
            /* position * matrix1 */
            vmulaw.xyzw ACC, vf8, vf0w
            vmaddax.xyzw ACC, vf5, vf17x
            vmadday.xyzw ACC, vf6, vf17y
            vmaddz.xyzw vf26, vf7, vf17z
            /* each times its weight */
            vmulax.xyzw ACC, vf25, vf20x
            vmaddy.xyzw vf30, vf26, vf20y
            qmfc2 a2, vf30
            sw a2, 0(out)
            prot3w a2, a2
            sw a2, 4(out)
            prot3w a2, a2
            sw a2, 8(out)
        }
        position += 3;
        out += 3;
        weights += stride;
        indices += stride;
    }
}

void p2SoftwareBlendOneWeight(int count, float *out) {
    int i;
    const float *position = p2BlendPositions;
    const unsigned char *indices = p2BlendIndices;
    const float *matrices = p2BlendMatrices;
    int stride = p2BlendIndexStride;

    for (i = 0; i < count; i++) {
        const float *matrix0 = matrices + indices[0] * 16;
        asm {
            lqc2 vf1, 0(matrix0)
            lqc2 vf2, 16(matrix0)
            lqc2 vf3, 32(matrix0)
            lqc2 vf4, 48(matrix0)
            mtsab position, 0
            lq a2, 0(position)
            lq a3, 16(position)
            qfsrv a2, a3, a2
            qmtc2 a2, vf17
            vmulaw.xyzw ACC, vf4, vf0w
            vmaddax.xyzw ACC, vf1, vf17x
            vmadday.xyzw ACC, vf2, vf17y
            vmaddz.xyzw vf30, vf3, vf17z
            qmfc2 a2, vf30
            sw a2, 0(out)
            prot3w a2, a2
            sw a2, 4(out)
            prot3w a2, a2
            sw a2, 8(out)
        }
        position += 3;
        out += 3;
        indices += stride;
    }
}

int p2SoftwareBlend(int count, int weights, float *out, int matrixCount) {
    if (weights == 4) {
        p2StatFourWeightBlendVertices += count;
    }
    switch (weights) {
    case 1:
        p2SoftwareBlendOneWeight(count, out);
        break;
    case 2:
        p2SoftwareBlendTwoWeights(count, out);
        break;
    case 3:
        p2SoftwareBlendThreeWeights(count, out);
        break;
    case 4:
        p2SoftwareBlendFourWeights(count, out);
        break;
    default:
        p2SoftwareBlendWeights(count, weights, out);
        break;
    }
    return count;
}

void p2SetBlendWeightCount(int count, int limit) {
    if (p2BlendWeightCount != count || p2BlendWeightLimit != limit) {
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VU_BUFFERS;
    }
    p2BlendWeightCount = count;
    p2BlendWeightLimit = limit;
}

void p2SetBlendWeightArray(const void *weights) {
    p2BlendWeightArray = weights;
}

void p2SetBlendIndexArray(const void *indices) {
    p2BlendIndexArray = indices;
}

void p2SetBlendMatrices(const void *matrices, int count) {
    p2BlendMatrixBase = matrices;
    p2BlendMatrixCount = count;
    p2DirtyFlags |= P2_DIRTY_BLEND_MATRICES | P2_DIRTY_VU_BUFFERS;
}

/* One UNPACK writes at most 256 quadwords. */
#define P2_BLEND_MATRICES_PER_UNPACK 64

typedef struct p2BlendMatrix {
    unsigned __int128 row[4];
} p2BlendMatrix;

/* Sends the current blend matrices to VU1 when the program blends vertices and they changed: one packet, with a quadword of
 * VIF codes in front of every 64 matrices, as one UNPACK takes no more. The packet needs room for the DMA tag and the
 * codes of two such parts beside the matrices. */
void p2UploadBlendMatrices(void) {
    unsigned int flags = p2ProgramFlags[p2CurrentProgram];
    p2BlendMatrix *dest;
    unsigned int count;
    unsigned int batches;
    p2BlendMatrix *src;
    unsigned int i;
    int address;

    if (!((flags >> P2_CAP_VERTEX_BLEND) & 1) || !(p2DirtyFlags & P2_DIRTY_BLEND_MATRICES) || ((flags >> P2_CAP_ARRAY_FORMAT) & 1) ||
        p2BlendMatrixBase == 0) {
        return;
    }
    p2PacketQuad *packet = (p2PacketQuad *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    if ((char *)packet + p2BlendMatrixCount * sizeof(p2BlendMatrix) + 3 * sizeof(p2PacketQuad) > p2DmaCurrentPacket[P2_DMA_VIF1]->end) {
        p2FlushVif1Packet();
        packet = (p2PacketQuad *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    }
    count = p2BlendMatrixCount;
    batches = (count - 1) / P2_BLEND_MATRICES_PER_UNPACK + 1;
    p2BlendMatrixUploadTag.qwc = batches + count * 4;
    (packet++)->tag = p2BlendMatrixUploadTag;
    address = p2VuBuffers.blendMatrices;
    unsigned __int128 *matrices = (unsigned __int128 *)p2BlendMatrixBase;
    while (batches != 0) {
        unsigned int batchSize = count < P2_BLEND_MATRICES_PER_UNPACK ? count : P2_BLEND_MATRICES_PER_UNPACK;
        unsigned int quadwords = batchSize * 4;
        p2BlendMatrixUploadUnpack.immediate = address;
        p2BlendMatrixUploadUnpack.num = quadwords;
        packet->code[0] = p2BlendMatrixUploadFlushe;
        packet->code[1] = p2BlendMatrixUploadNop;
        packet->code[2] = p2BlendMatrixUploadNop;
        packet->code[3] = p2BlendMatrixUploadUnpack;
        packet++;
        src = (p2BlendMatrix *)matrices;
        dest = (p2BlendMatrix *)packet;
        for (i = 0; i < batchSize; i++) {
            unsigned __int128 row0 = src->row[0];
            unsigned __int128 row1 = src->row[1];
            unsigned __int128 row2 = src->row[2];
            unsigned __int128 row3 = src->row[3];
            dest->row[0] = row0;
            dest->row[1] = row1;
            dest->row[2] = row2;
            dest->row[3] = row3;
            src++;
            dest++;
        }
        packet = (p2PacketQuad *)dest;
        count -= batchSize;
        batches--;
        address += quadwords;
        matrices += quadwords;
    }
    p2EndVif1Write(packet->word);
}

void p2SetClearWidth(int width) {
    p2ClearWidth = width;
    p2BuildDisplayPacket();
}

/* The registry's showGuardBand: p2Clear then draws two rectangles more, one for the guard band and one for the picture in it. */
void p2SetClearPasses(int on) {
    p2ClearPasses = on ? 2 : 0;
}

/* How much redder each rectangle of showGuardBand is than the one around it. */
#define P2_CLEAR_PASS_RED 32

/* Clears the colour (P2_CLEAR_COLOUR) and depth (P2_CLEAR_DEPTH) of the buffer drawn into by drawing
 * sprites over it in context 1, then restores the registers it borrowed. */
void p2Clear(int mask, unsigned int colour, int depth) {
    long long prmode;
    long long zbuf;
    int antialias;

    antialias = (p2GetDisplayFlags() & P2_DISPLAY_ANTIALIAS) != 0;
    int height;
    long long test;
    if (mask != 0) {
        if (p2Display.renderTarget < 0) {
            height = antialias != 0 ? p2Display.antialiasHeight : p2Display.height;
        } else {
            height = p2GetTextureHeight((P2Texture *)p2Display.renderTarget);
        }
        prmode = p2CurrentGsRegisters->prmode.word;
        test = p2CurrentGsRegisters->test[0].word;
        zbuf = p2CurrentGsRegisters->zbuf[0].word;
        long long frame = p2CurrentGsRegisters->frame[0].word;
        long long scissor = p2CurrentGsRegisters->scissor[0].word;
        if (!(mask & P2_CLEAR_COLOUR)) p2CurrentGsRegisters->frame[0].field.fbmsk = -1;
        p2CurrentGsRegisters->scissor[0].field.scax0 = 0;
        p2CurrentGsRegisters->scissor[0].field.scay0 = 0;
        p2CurrentGsRegisters->scissor[0].field.scax1 = (antialias != 0 ? p2Display.antialiasWidth : p2Display.width) - 1;
        p2CurrentGsRegisters->scissor[0].field.scay1 = (antialias != 0 ? p2Display.antialiasHeight : p2Display.height) - 1;
        p2CurrentGsRegisters->prmode.word = 0;
        p2CurrentGsRegisters->prim.field.type = P2_PRIM_SPRITE;
        p2CurrentGsRegisters->test[0].word = 0;
        p2CurrentGsRegisters->test[0].field.zte = 1;
        p2CurrentGsRegisters->test[0].field.ztst = P2_ZTST_ALWAYS;
        p2CurrentGsRegisters->zbuf[0].field.zmsk = ((mask & P2_CLEAR_DEPTH) != 0) ^ 1;
        for (p2ClearPass = 0; p2ClearPass < p2ClearPasses + 1; p2ClearPass++) {
            if (p2ClearPasses != 0) {
                p2CurrentGsRegisters->rgbaq.field.r = p2ClearPass * P2_CLEAR_PASS_RED;
            } else {
                p2CurrentGsRegisters->rgbaq.field.r = colour & 0xff;
            }
            p2CurrentGsRegisters->rgbaq.field.g = (colour >> 8) & 0xff;
            p2CurrentGsRegisters->rgbaq.field.b = (colour >> 16) & 0xff;
            p2CurrentGsRegisters->rgbaq.field.a = (colour >> 24) & 0xff;
            p2UploadGsRegisters(P2_COUNT_OF(p2ClearRegisters), p2ClearRegisters);
            if (p2ClearWidth != 0) {
                p2DrawClearSprites(p2ClearWidth, height, depth);
            } else {
                p2DrawClearSprites(antialias != 0 ? p2Display.antialiasWidth : p2Display.width, height, depth);
            }
        }
        p2CurrentGsRegisters->prmode.word = prmode;
        p2CurrentGsRegisters->test[0].word = test;
        p2CurrentGsRegisters->zbuf[0].word = zbuf;
        p2CurrentGsRegisters->frame[0].word = frame;
        p2CurrentGsRegisters->scissor[0].word = scissor;
        p2MarkGsRegisters(P2_GS_BIT(P2_GS_PRMODE) | P2_GS_BIT(P2_GS_SCISSOR_1) | P2_GS_BIT(P2_GS_TEST_1)
            | P2_GS_BIT(P2_GS_FRAME_1) | P2_GS_BIT(P2_GS_ZBUF_1));
    }
}

/* Whether drawing goes to the antialiasing buffer: the display has one and the frame is at
 * its base page. */
static inline bool p2DrawingToAntialiasBuffer(void) {
    return (p2GetDisplayFlags() & P2_DISPLAY_ANTIALIAS) && p2CurrentGsRegisters->frame[0].field.fbp == 0;
}

/* An interlaced video mode of `lines` lines. In frame mode the buffer holds both fields of the picture, otherwise one. */
static inline void p2OpenInterlaced(int standard, int pixels, int lines, int &width, int &height, int &interlaced) {
    sceGsResetGraph(0, SCE_GS_INTERLACE, standard, !p2RequestedFrameMode ? SCE_GS_FRAME : SCE_GS_FIELD);
    width = pixels;
    interlaced = 1;
    height = p2RequestedFrameMode ? lines : lines / 2;
}

/* A mode that shows whole pictures, as monitors do. */
static inline void p2OpenProgressive(int standard, int pixels, int lines, int &width, int &height, int &interlaced) {
    sceGsResetGraph(0, SCE_GS_NOINTERLACE, standard, SCE_GS_FRAME);
    width = pixels;
    height = lines;
    interlaced = 0;
}

/* Opens the display in a video mode (P2_VIDEO_*) and gets the whole renderer ready to draw. colourBits and depthBits are 16,
 * 24 or 32. With an antialias size the picture is drawn in that size and made smaller when it is shown. programList and
 * symbolTable were the files that describe the VU1 programs; here both are built in, and the names are not read. */
void p2OpenDisplay(int mode, int colourBits, int depthBits, const char *programList,
                   const char *symbolTable, int antialiasWidth, int antialiasHeight) {
    int width;
    int height;
    int interlaced;
    int offsetX = P2_SCREEN_X;
    int offsetY = P2_SCREEN_Y;
    int antialias = 0;
    int framePsm;
    char name[16];
    p2GsRegisterSet *registers;

    p2Display.renderTarget = -1;
    p2DepthTarget = -1;
    if (p2FirstOpen == 0 && p2DisplayClosing == 0) {
        printf("XXX\n");
        printf("FATAL : error trying to reopen the VC. display was not closed\n");
        exit(-1);
    }
    EnableCache(3);
    sceGsSyncV(0);
    switch (mode) {
    case P2_VIDEO_NTSC_256:
        p2OpenInterlaced(SCE_GS_NTSC, 256, 448, width, height, interlaced);
        strcpy(name, "NTSC");
        break;
    case P2_VIDEO_NTSC_320:
        p2OpenInterlaced(SCE_GS_NTSC, 320, 448, width, height, interlaced);
        strcpy(name, "NTSC");
        break;
    case P2_VIDEO_NTSC_384:
        p2OpenInterlaced(SCE_GS_NTSC, 384, 448, width, height, interlaced);
        strcpy(name, "NTSC");
        break;
    case P2_VIDEO_NTSC_512:
        p2OpenInterlaced(SCE_GS_NTSC, 512, 448, width, height, interlaced);
        strcpy(name, "NTSC");
        break;
    case P2_VIDEO_NTSC_640:
        p2OpenInterlaced(SCE_GS_NTSC, 640, 448, width, height, interlaced);
        strcpy(name, "NTSC");
        break;
    case P2_VIDEO_VESA_640_60HZ:
        p2OpenProgressive(SCE_GS_VESA1A, 640, 480, width, height, interlaced);
        strcpy(name, "VESA");
        break;
    case P2_VIDEO_VESA_640_72HZ:
        p2OpenProgressive(SCE_GS_VESA1B, 640, 480, width, height, interlaced);
        strcpy(name, "VESA");
        break;
    case P2_VIDEO_VESA_640_75HZ:
        p2OpenProgressive(SCE_GS_VESA1C, 640, 480, width, height, interlaced);
        strcpy(name, "VESA");
        break;
    case P2_VIDEO_VESA_800_56HZ:
        p2OpenProgressive(SCE_GS_VESA2A, 800, 600, width, height, interlaced);
        strcpy(name, "VESA");
        break;
    case P2_VIDEO_VESA_1024_75HZ:
        p2OpenProgressive(SCE_GS_VESA3C, 1024, 768, width, height, interlaced);
        strcpy(name, "VESA");
        break;
    case P2_VIDEO_HD_1920:
        /* A bug of the original: the size is that of 1080i, whose number is 0x51 */
        p2OpenProgressive(SCE_GS_DTV_576P, 1920, 1080, width, height, interlaced);
        strcpy(name, "HD");
        break;
    case P2_VIDEO_PAL_256:
        p2OpenInterlaced(SCE_GS_PAL, 256, 576, width, height, interlaced);
        strcpy(name, "PAL");
        break;
    case P2_VIDEO_PAL_320:
        p2OpenInterlaced(SCE_GS_PAL, 320, 576, width, height, interlaced);
        strcpy(name, "PAL");
        break;
    case P2_VIDEO_PAL_384:
        p2OpenInterlaced(SCE_GS_PAL, 384, 576, width, height, interlaced);
        strcpy(name, "PAL");
        break;
    case P2_VIDEO_PAL_512:
        p2OpenInterlaced(SCE_GS_PAL, 512, 576, width, height, interlaced);
        strcpy(name, "PAL");
        break;
    case P2_VIDEO_PAL_640:
        p2OpenInterlaced(SCE_GS_PAL, 640, 576, width, height, interlaced);
        strcpy(name, "PAL");
        break;
    case P2_VIDEO_PAL_256_LINES_512:
        p2OpenInterlaced(SCE_GS_PAL, 256, 512, width, height, interlaced);
        offsetX = P2_SCREEN_X_PAL_512;
        offsetY = P2_SCREEN_Y_PAL_512;
        strcpy(name, "PAL");
        break;
    case P2_VIDEO_PAL_320_LINES_512:
        p2OpenInterlaced(SCE_GS_PAL, 320, 512, width, height, interlaced);
        offsetX = P2_SCREEN_X_PAL_512;
        offsetY = P2_SCREEN_Y_PAL_512;
        strcpy(name, "PAL");
        break;
    case P2_VIDEO_PAL_384_LINES_512:
        p2OpenInterlaced(SCE_GS_PAL, 384, 512, width, height, interlaced);
        offsetX = P2_SCREEN_X_PAL_512;
        offsetY = P2_SCREEN_Y_PAL_512;
        strcpy(name, "PAL");
        break;
    case P2_VIDEO_PAL_512_LINES_512:
        p2OpenInterlaced(SCE_GS_PAL, 512, 512, width, height, interlaced);
        offsetX = P2_SCREEN_X_PAL_512;
        offsetY = P2_SCREEN_Y_PAL_512;
        strcpy(name, "PAL");
        break;
    case P2_VIDEO_PAL_640_LINES_512:
        p2OpenInterlaced(SCE_GS_PAL, 640, 512, width, height, interlaced);
        offsetX = P2_SCREEN_X_PAL_512;
        offsetY = P2_SCREEN_Y_PAL_512;
        strcpy(name, "PAL");
        break;
    default:
        interlaced = 0;
        height = 0;
        width = 0;
        strcpy(name, "INVALID");
        break;
    }
    if (interlaced == 0) {
        p2RequestedFrameMode = 0;
    }

    /* what the display was opened with */
    p2SetDisplayFlag(P2_DISPLAY_ANTIALIAS, 0);
    if (antialiasWidth != -1 && antialiasHeight != -1 && (width != antialiasWidth || height != antialiasHeight)) {
        p2SetDisplayFlag(P2_DISPLAY_ANTIALIAS, 1);
        antialias = 1;
    }
    if (p2GetDisplayFlags() == P2_DISPLAY_32_BACK_16_FRONT) {
        printf("Alchemy display %dx%d %s (color 32 back / 16 front, depth %d)\n", width, height, name, depthBits);
    } else if (p2GetDisplayFlags() == P2_DISPLAY_ANTIALIAS) {
        printf("Alchemy display %dx%d %s (fullscreen AA (%d,%d), depth %d)\n", width, height, name,
               antialiasWidth, antialiasHeight, depthBits);
    } else if (p2GetDisplayFlags() == (P2_DISPLAY_32_BACK_16_FRONT | P2_DISPLAY_ANTIALIAS)) {
        printf("Alchemy display %dx%d %s (fullscreen AA (%d,%d) color 32 back / 16 front, depth %d)\n", width,
               height, name, antialiasWidth, antialiasHeight, depthBits);
    } else {
        printf("Alchemy display %dx%d %s (color %d, depth %d)\n", width, height, name, colourBits, depthBits);
    }
    p2Display.mode = mode;
    p2Display.interlaced = interlaced;
    p2Display.offsetX = offsetX;
    p2Display.offsetY = offsetY;
    p2CurrentGsRegisters = &p2GsRegisterSets[0];
    p2Display.width = width;
    p2Display.height = height;
    p2Display.antialiasWidth = antialiasWidth;
    p2Display.antialiasHeight = antialiasHeight;
    p2Display.depthBits = depthBits;
    p2Display.colourBits = colourBits;
    p2CurrentProgram = 0;
    p2Display.frameMode = p2RequestedFrameMode;
    p2Display.frameCount = p2DisplayFrameCount;

    /* The frame and the depth buffer. From here on `antialias ? antialiasWidth : width` is the size that is drawn in. */
    p2CurrentGsRegisters->frame[0].field.fbw = (antialias ? antialiasWidth : width) / P2_GS_PAGE_PIXELS;
    int pageHeight = 0;
    int depthPageWidth = 0;
    int depthPageHeight = 0;
    p2CurrentGsRegisters->frame[0].field.fbmsk = 0;
    int pageWidth = 0;
    switch (colourBits) {
    case 16:
        framePsm = depthBits == 16 ? P2_PSM_CT16 : P2_PSM_CT16S;
        pageHeight = P2_GS_PAGE_LINES_16;
        pageWidth = P2_GS_PAGE_PIXELS;
        break;
    case 24:
        pageHeight = P2_GS_PAGE_LINES;
        framePsm = P2_PSM_CT24;
        pageWidth = P2_GS_PAGE_PIXELS;
        break;
    case 32:
        pageHeight = P2_GS_PAGE_LINES;
        framePsm = P2_PSM_CT32;
        pageWidth = P2_GS_PAGE_PIXELS;
        break;
    default:
        printf("Error: Invalid Bit size to screen...\n");
        framePsm = P2_PSM_CT32;
        break;
    }
    p2CurrentGsRegisters->frame[0].field.psm = framePsm;
    p2CurrentGsRegisters->xyoffset[0].field.ofx = p2CentredOffset(antialias ? antialiasWidth : width);
    p2CurrentGsRegisters->xyoffset[0].field.ofy = p2CentredOffset(antialias ? antialiasHeight : height);
    /* ZBUF takes the low four bits of the PSMZ format, which equal the PSMCT one's */
    switch (depthBits) {
    case 32:
        p2CurrentGsRegisters->zbuf[0].field.psm = P2_PSM_CT32;
        depthPageHeight = P2_GS_PAGE_LINES;
        depthPageWidth = P2_GS_PAGE_PIXELS;
        break;
    case 24:
        p2CurrentGsRegisters->zbuf[0].field.psm = P2_PSM_CT24;
        depthPageWidth = P2_GS_PAGE_PIXELS;
        depthPageHeight = P2_GS_PAGE_LINES;
        break;
    case 16:
        if (colourBits == 16) {
            p2CurrentGsRegisters->zbuf[0].field.psm = P2_PSM_CT16;
        } else {
            p2CurrentGsRegisters->zbuf[0].field.psm = P2_PSM_CT16S;
        }
        depthPageWidth = P2_GS_PAGE_PIXELS;
        depthPageHeight = P2_GS_PAGE_LINES_16;
        break;
    }
    /* The GS's memory from its start: the buffer drawn into, the one shown, the depth buffer, and the textures behind
     * them. Each begins on a new page. */
    p2Display.secondBufferPage = ((pageWidth - 1 + (antialias ? antialiasWidth : width)) / pageWidth)
        * ((pageHeight - 1 + (antialias ? antialiasHeight : height)) / pageHeight);
    if (p2GetDisplayFlags() & P2_DISPLAY_32_BACK_16_FRONT) {
        p2CurrentGsRegisters->zbuf[0].field.zbp = p2Display.secondBufferPage +
            ((width + P2_GS_PAGE_PIXELS - 1) / P2_GS_PAGE_PIXELS) * ((height + P2_GS_PAGE_LINES_16 - 1) / P2_GS_PAGE_LINES_16);
    } else {
        p2CurrentGsRegisters->zbuf[0].field.zbp = p2Display.secondBufferPage
            + ((width + (pageWidth - 1)) / pageWidth) * ((height + (pageHeight - 1)) / pageHeight);
    }
    p2Display.textureBase = (p2CurrentGsRegisters->zbuf[0].field.zbp << P2_GS_PAGE_WORDS_LOG2) / P2_GS_ADDRESS_WORDS
        + (((depthPageWidth + (antialias ? antialiasWidth : width) - 1) / depthPageWidth)
           * ((depthPageHeight + (antialias ? antialiasHeight : height) - 1) / depthPageHeight)
           << P2_GS_PAGE_WORDS_LOG2) / P2_GS_ADDRESS_WORDS;
    if (p2FirstOpen != 0) {
        printf("Base texture address = 0x%x\n", p2Display.textureBase);
    }
    if (p2Display.frameMode != 0 || p2Display.singleBuffered != 0) {
        p2CurrentGsRegisters->frame[0].field.fbp = 0;
    } else {
        p2CurrentGsRegisters->frame[0].field.fbp = p2Display.drawBuffer ? p2Display.secondBufferPage : 0;
    }
    p2CurrentGsRegisters->zbuf[0].field.zmsk = 0;
    if (p2FirstOpen != 0) {
        p2InitGsRegisterAddresses();
    }
    p2InitDmaChannels();

    /* Both buffers are cleared, over the GIF, as nothing else is set up yet. */
    {
        int registerList[8] = {
            P2_GS_FRAME_1, P2_GS_FRAME_2, P2_GS_XYOFFSET_1, P2_GS_ZBUF_1, P2_GS_ZBUF_2,
            P2_GS_PRMODECONT, P2_GS_PRMODE, P2_GS_SCANMSK
        };
        p2CurrentGsRegisters->prmodecont.field.on = 0;
        p2CurrentGsRegisters->prmode.field.ctxt = 0;
        p2CurrentGsRegisters->scanmsk.field.msk = 0;
        p2UploadGsRegistersGif(8, registerList, 0);
    }
    p2CurrentGsRegisters->frame[0].field.fbp = p2Display.secondBufferPage;
    if (p2GetDisplayFlags() & P2_DISPLAY_32_BACK_16_FRONT) {
        p2CurrentGsRegisters->frame[0].field.psm = P2_PSM_CT16S;
    }
    p2ClearDrawBuffer(0, 0);
    p2CurrentGsRegisters->frame[0].field.fbp = 0;
    p2CurrentGsRegisters->frame[0].field.psm = framePsm;
    p2ClearDrawBuffer(0, 0);

    /* the second drawing context is the same as the first */
    P2_COPY_TO_CONTEXT_2(frame);
    registers = p2CurrentGsRegisters;
    registers->xyoffset[1].field.ofx = registers->xyoffset[0].field.ofx;
    registers->xyoffset[1].field.unused0 = registers->xyoffset[0].field.unused0;
    registers->xyoffset[1].field.ofy = registers->xyoffset[0].field.ofy;
    registers->xyoffset[1].field.unused1 = registers->xyoffset[0].field.unused1;
    P2_COPY_TO_CONTEXT_2(zbuf);

    /* the parts of the renderer */
    sceGsResetPath();
    p2InitTimer();
    p2InitVu0();
    p2InitVifRegisters();
    p2InitGs();
    if (programList == 0 || symbolTable == 0) {
        p2InitVuPrograms("host:vu1.ini", "host:sym.ini");
    } else if (*programList == 0 || *symbolTable == 0) {
        p2InitVuPrograms("host:vu1.ini", "host:sym.ini");
    } else {
        p2InitVuPrograms(programList, symbolTable);
    }
    p2InitGsInterrupt();
    p2InitTextures();
    p2InitImagePool();
    p2InitLighting();
    p2InitSwap();
    {
        int registerList[5] = { P2_GS_FRAME_1, P2_GS_FRAME_2, P2_GS_XYOFFSET_1, P2_GS_ZBUF_1, P2_GS_ZBUF_2 };
        p2UploadGsRegisters(5, registerList);
    }
    p2GsBusdir = 0;
    p2writeGSPrivRegister(GSPRIV_BUSDIR);

    /* the state every draw starts from */
    p2InitStateCache();
    p2InitCapabilities();
    p2SetDepthFunction(P2_ZTST_GREATER, 1);
    p2SetBlendEquation(0, 0, 0, 0, 0);
    p2SetDitherMatrix(0);
    p2SetFrameBufferAlpha(0);
    p2SetFogColour(255.0f, 255.0f, 255.0f);
    p2DisableCapability(P2_CAP_PROJECTIVE_TEXTURE);
    p2SetPixelAlphaBlend(0);
    p2SetColourClamp(1);
    {
        /* 128 / 255: the GS multiplies a texture by 1 where the colour is 128 */
        float scale[4] = { P2_NEUTRAL_COLOUR_SCALE, P2_NEUTRAL_COLOUR_SCALE, P2_NEUTRAL_COLOUR_SCALE, 1.0f };
        p2SetColorScaler(1, scale);
    }
    /* One buffer that holds both fields: each picture draws the lines of one field and leaves the other's. */
    p2CurrentGsRegisters->scanmsk.field.msk = 0;
    if (p2Display.singleBuffered == 0 && p2Display.interlaced != 0 && p2Display.frameMode != 0
        && p2Display.frameCount == 1) {
        if (p2Display.drawBuffer == 0) {
            p2CurrentGsRegisters->scanmsk.field.msk = P2_SCANMSK_ODD;
        } else {
            p2CurrentGsRegisters->scanmsk.field.msk = P2_SCANMSK_EVEN;
        }
    }
    p2CurrentGsRegisters->label.field.id = P2_DISPLAY_LABEL;
    p2CurrentGsRegisters->label.field.mask = 0xFFFF;
    p2SendGsRegister(P2_GS_LABEL);
    p2CurrentPassState.paletted.word = 0;
    p2FlushVif1Packet();
    p2InitGsSiglblid();
    p2CurrentGsRegisters->prmodecont.field.on = 0;
    p2CurrentGsRegisters->prmode.field.ctxt = 0;
    p2CurrentPrimitive = P2_PRIM_POINT;
    p2CurrentGsRegisters->prim.field.type = 0;
    {
        int registerList[4] = { P2_GS_PRMODECONT, P2_GS_PRMODE, P2_GS_PRIM, P2_GS_SCANMSK };
        p2UploadGsRegisters(4, registerList);
    }
    p2SetScissor(0, 0, antialias ? antialiasWidth : width, antialias ? antialiasHeight : height);
    /* how many whole screens fit into the GS's drawing space, which clipping uses up */
    p2SetViewportScale((float)(P2_GS_CENTRE * 2 /
                               (antialias ? (antialiasHeight < antialiasWidth ? antialiasWidth : antialiasHeight)
                                          : (height < width ? width : height))));
    p2SetViewport(0, 0, antialias ? antialiasWidth : width, antialias ? antialiasHeight : height,
                  1.0f, 0.0f);
    p2SetTextureLod(0, 0, P2_MIPMAP_BIAS);
    if (p2WatchdogEnabled != 0) {
        p2StartWatchdog();
    }
    if (p2GetDisplayFlags() & P2_DISPLAY_32_BACK_16_FRONT) {
        p2InitReadCircuits(width, height, P2_PSM_CT16S);
    } else {
        p2InitReadCircuits(width, height, framePsm);
    }
    p2InitDisplayListPool();
    p2FirstOpen = 0;
    p2DisplayClosing = 0;
}

static inline void p2KeepReadCircuit(p2ReadCircuitRect &rect, const p2GsDisplayImage &display) {
    rect.dx = display.field.dx;
    rect.dy = display.field.dy;
    rect.dw = display.field.dw;
    rect.dh = display.field.dh;
    rect.magh = display.field.magh;
    rect.magv = display.field.magv;
}

/* Sets what the GS sends to the screen: a width x height picture in the pixel format psm. The GS has two read circuits,
 * each with a buffer (DISPFB) and a place on the screen (DISPLAY), and PMODE says which are on and how they are mixed. In
 * frame mode with two buffers both show the picture, the second from one line further down, half and half, against the
 * flicker of interlaced lines. Otherwise only the second is on. The last lines set what may interrupt: the vertical
 * blank, the end of drawing and the SIGNAL register. */
void p2InitReadCircuits(int width, int height, int psm) {
    p2GsBgcolor.field.r = 0;
    p2GsBgcolor.field.g = 0;
    p2GsBgcolor.field.b = 0;
    p2GsPmode.field.en2 = 1;
    p2GsPmode.field.crtmd = 1;
    p2GsPmode.field.mmod = 1;
    p2GsPmode.field.amod = 1;
    p2GsPmode.field.slbg = 0;
    if (p2Display.frameMode == 1 && p2Display.frameCount == 2) {
        printf("Two read circuit enabled\n");
        p2GsPmode.field.en1 = 1;
        p2GsPmode.field.alp = 0x80;     /* half of each */
    } else {
        p2GsPmode.field.alp = 0;
        p2GsPmode.field.en1 = 0;
    }
    p2GsSmode2.field.interlaced = p2Display.interlaced;
    p2GsSmode2.field.ffmd = !p2Display.frameMode;
    p2GsSmode2.field.dpms = 0;
    if (p2Display.singleBuffered || (p2Display.frameMode && p2Display.frameCount == 1)) {
        p2GsDispfb1.field.fbp = 0;
    } else {
        p2GsDispfb1.field.fbp = p2Display.displayBuffer ? p2Display.secondBufferPage : 0;
    }
    p2GsDispfb1.field.fbw = width / P2_GS_PAGE_PIXELS;
    p2GsDispfb1.field.psm = psm;
    p2GsDispfb1.field.dbx = 0;
    p2GsDispfb1.field.dby = 0;
    if (p2Display.singleBuffered || (p2Display.frameMode && p2Display.frameCount == 1)) {
        p2GsDispfb2.field.fbp = 0;
    } else {
        p2GsDispfb2.field.fbp = p2Display.displayBuffer ? p2Display.secondBufferPage : 0;
    }
    p2GsDispfb2.field.fbw = width / P2_GS_PAGE_PIXELS;
    p2GsDispfb2.field.psm = psm;
    p2GsDispfb2.field.dbx = 0;
    if (p2Display.frameMode == 1 && p2Display.frameCount == 2) {
        p2GsDispfb2.field.dby = 1;
    } else {
        p2GsDispfb2.field.dby = 0;
    }
    if (p2Display.frameMode == 1 && p2Display.frameCount == 2) {
        p2GsDisplay1.field.dh = height - 1;
        p2GsDisplay1.field.dw = P2_SCREEN_LINE_CLOCKS - 1;
        p2GsDisplay1.field.magh = (width + P2_SCREEN_LINE_CLOCKS - 1) / width - 1;
        p2GsDisplay1.field.magv = 0;
        p2GsDisplay1.field.dx = p2Display.offsetX;
        p2GsDisplay1.field.dy = p2Display.offsetY;
        p2GsDisplay2.field.dh = height - 2;
        p2GsDisplay2.field.dw = P2_SCREEN_LINE_CLOCKS - 1;
        p2GsDisplay2.field.magh = (width + P2_SCREEN_LINE_CLOCKS - 1) / width - 1;
        p2GsDisplay2.field.magv = 0;
        p2GsDisplay2.field.dx = p2Display.offsetX;
        p2GsDisplay2.field.dy = p2Display.offsetY;
    } else {
        /* The first circuit is off. The second leaves out where the picture starts in the video mode: 624 and 43 are
         * fixed numbers here. */
        p2GsDisplay1.field.dh = height * 2;
        p2GsDisplay1.field.dw = width;
        p2GsDisplay1.field.magh = (width + P2_SCREEN_LINE_CLOCKS - 1) / width - 1;
        p2GsDisplay1.field.magv = 0;
        p2GsDisplay1.field.dy = 0;
        p2GsDisplay1.field.dx = 0;
        p2GsDisplay2.field.dh = height * 2 - 1;
        p2GsDisplay2.field.dw = P2_SCREEN_LINE_CLOCKS;
        p2GsDisplay2.field.magh = (width + P2_SCREEN_LINE_CLOCKS - 1) / width - 1;
        p2GsDisplay2.field.magv = 0;
        p2GsDisplay2.field.dy = 43;
        p2GsDisplay2.field.dx = 624;
    }
    p2GsCsr.word = 0;
    p2KeepReadCircuit(p2ReadCircuitRects[0], p2GsDisplay1);
    p2KeepReadCircuit(p2ReadCircuitRects[1], p2GsDisplay2);
    p2GsCsr.field.vsint = 1;
    p2GsCsr.field.hsint = 0;
    p2GsCsr.field.finish = 1;
    p2GsCsr.field.signal = 1;
    p2GsImr.word = -1;
    p2GsImr.field.sigmsk = 0;
    p2GsImr.field.finishmsk = 0;
    p2GsImr.field.vsmsk = 0;
    sceGsSyncV(0);
    p2writeGSPrivRegister(GSPRIV_BGCOLOR);
    p2writeGSPrivRegister(GSPRIV_PMODE);
    p2writeGSPrivRegister(GSPRIV_SMODE2);
    p2writeGSPrivRegister(GSPRIV_DISPFB1);
    p2writeGSPrivRegister(GSPRIV_DISPFB2);
    p2writeGSPrivRegister(GSPRIV_DISPLAY2);
    p2writeGSPrivRegister(GSPRIV_DISPLAY1);
    p2writeGSPrivRegister(GSPRIV_CSR);
    p2writeGSPrivRegister(GSPRIV_IMR);
}

/* The size of the buffer drawn into. */
static inline short p2DrawWidth(bool antialias) {
    return antialias ? p2Display.antialiasWidth : p2Display.width;
}

static inline short p2DrawHeight(bool antialias) {
    return antialias ? p2Display.antialiasHeight : p2Display.height;
}

/* Clears the buffer drawn into with one sprite sent straight through the GIF, centred in the GS
 * drawing space, then restores the registers it borrowed. */
void p2ClearDrawBuffer(int colour, int depth) {
    bool antialias = p2DrawingToAntialiasBuffer();
    int offset[2] = {
        p2CentredOffset(p2DrawWidth(antialias)),
        p2CentredOffset(p2DrawHeight(antialias))
    };
    long long prmode;
    long long zbuf;

    prmode = p2CurrentGsRegisters->prmode.word;
    long long test = p2CurrentGsRegisters->test[0].word;
    zbuf = p2CurrentGsRegisters->zbuf[0].word;
    p2CurrentGsRegisters->scissor[0].field.scax0 = 0;
    p2CurrentGsRegisters->scissor[0].field.scay0 = 0;
    p2CurrentGsRegisters->scissor[0].field.scax1 = p2DrawWidth(antialias) - 1;
    p2CurrentGsRegisters->scissor[0].field.scay1 = p2DrawHeight(antialias) - 1;
    p2CurrentGsRegisters->xyoffset[0].field.ofx = offset[0];
    p2CurrentGsRegisters->xyoffset[0].field.ofy = offset[1];
    p2CurrentGsRegisters->frame[0].field.fbmsk = 0;
    p2CurrentGsRegisters->frame[0].field.fbw = p2DrawWidth(antialias) / P2_GS_PAGE_PIXELS;
    p2CurrentGsRegisters->zbuf[0].field.zmsk = 0;
    p2CurrentGsRegisters->prmode.word = 0;
    p2CurrentGsRegisters->prim.field.type = P2_PRIM_SPRITE;
    p2CurrentGsRegisters->test[0].word = 0;
    p2CurrentGsRegisters->test[0].field.zte = 1;
    p2CurrentGsRegisters->test[0].field.ztst = P2_ZTST_ALWAYS;
    p2CurrentGsRegisters->rgbaq.field.r = colour;
    p2CurrentGsRegisters->rgbaq.field.g = colour >> 8;
    p2CurrentGsRegisters->rgbaq.field.b = colour >> 16;
    p2CurrentGsRegisters->rgbaq.field.a = colour >> 24;
    p2CurrentGsRegisters->xyz3.field.x = offset[0];
    p2CurrentGsRegisters->xyz3.field.y = offset[1] + (p2DrawHeight(antialias) << P2_GS_SUBPIXEL_BITS);
    p2CurrentGsRegisters->xyz3.field.z = depth;
    p2CurrentGsRegisters->xyz2.field.x = offset[0] + (p2DrawWidth(antialias) << P2_GS_SUBPIXEL_BITS);
    p2CurrentGsRegisters->xyz2.field.y = offset[1];
    p2CurrentGsRegisters->xyz2.field.z = depth;
    p2UploadGsRegistersGif(P2_COUNT_OF(p2ClearDrawBufferRegisters), p2ClearDrawBufferRegisters, 0);
    p2SubmitDmaPacket(P2_DMA_GIF);
    p2CurrentGsRegisters->prmode.word = prmode;
    p2CurrentGsRegisters->test[0].word = test;
    p2CurrentGsRegisters->zbuf[0].word = zbuf;
}

/* Draws the sprite that clears the viewport, `height` being the buffer's. Where the viewport is a multiple of `width`
 * wide it is drawn in strips of that width. */
void p2DrawClearSprites(int width, int height, unsigned int depth) {
    int i;
    int x = p2Viewport.x;
    int y = p2Viewport.y;
    int areaHeight = p2Viewport.height;
    int areaWidth = p2Viewport.width;

    /* The registry's showGuardBand: three rectangles, each a little redder, for the whole screen, the guard band and the
     * picture itself. */
    if (p2ClearPasses != 0) {
        if (p2ClearPass == 0) {
            x = 0;
            y = 0;
            areaWidth = 640;
            areaHeight = 448;
        } else if (p2ClearPass == 1) {
            x = 160;
            y = 112;
            areaWidth = 320;
            areaHeight = 224;
        } else {
            x = P2_GUARD_BAND_VIEW_X;
            y = P2_GUARD_BAND_VIEW_Y;
            areaWidth = P2_GUARD_BAND_VIEW_WIDTH;
            areaHeight = P2_GUARD_BAND_VIEW_HEIGHT;
        }
    }
    if (width < areaWidth && x == 0 && y == 0 && areaWidth % width == 0) {
        int count = areaWidth / width;
        for (i = 0; i < count; i++) {
            p2CurrentGsRegisters->xyz3.field.x = p2CurrentGsRegisters->xyoffset[0].field.ofx + ((width * i) << P2_GS_SUBPIXEL_BITS);
            p2CurrentGsRegisters->xyz3.field.y = p2CurrentGsRegisters->xyoffset[0].field.ofy + ((height - y) << P2_GS_SUBPIXEL_BITS);
            p2CurrentGsRegisters->xyz3.field.z = depth;
            p2CurrentGsRegisters->xyz2.field.x = p2CurrentGsRegisters->xyoffset[0].field.ofx + ((width + width * i) << P2_GS_SUBPIXEL_BITS);
            p2CurrentGsRegisters->xyz2.field.y = p2CurrentGsRegisters->xyoffset[0].field.ofy + ((height - y - areaHeight) << P2_GS_SUBPIXEL_BITS);
            p2CurrentGsRegisters->xyz2.field.z = depth;
            p2UploadGsRegisters(2, p2ClearSpriteRegisters);
        }
    } else {
        p2CurrentGsRegisters->xyz3.field.x = (x << P2_GS_SUBPIXEL_BITS) + p2CurrentGsRegisters->xyoffset[0].field.ofx;
        p2CurrentGsRegisters->xyz3.field.y = p2CurrentGsRegisters->xyoffset[0].field.ofy + ((height - y) << P2_GS_SUBPIXEL_BITS);
        p2CurrentGsRegisters->xyz3.field.z = depth;
        p2CurrentGsRegisters->xyz2.field.x = p2CurrentGsRegisters->xyoffset[0].field.ofx + ((x + areaWidth) << P2_GS_SUBPIXEL_BITS);
        p2CurrentGsRegisters->xyz2.field.y = p2CurrentGsRegisters->xyoffset[0].field.ofy + ((height - y - areaHeight) << P2_GS_SUBPIXEL_BITS);
        p2CurrentGsRegisters->xyz2.field.z = depth;
        p2UploadGsRegisters(2, p2ClearSpriteRegisters);
    }
}

/* Begins the pool of image records. The size, 4 MB, is the GS's whole memory; nothing reads it. */
void p2InitImagePool(void) {
    p2ImagePool = 0;
    p2ImagePoolSize = 4 * 1024 * 1024;
    p2GrowPool(P2_POOL_IMAGE, &p2ImagePool);
}

P2Texture *p2GetImageTexture(p2Image *image) {
    return image->texture;
}

/* Takes a record from the pool. */
static inline p2Image *p2AllocImage(void) {
    if (p2ImagePool == 0) p2GrowPool(P2_POOL_IMAGE, &p2ImagePool);
    p2Image *image = p2ImagePool;
    p2ImagePool = image->next;
    image->pixels = 0;
    return image;
}

/* Creates a palette over caller memory, which is uploaded as a texture of 32-bit colours: 16 as 8 x 2 pixels, 256 as 16 x 16.
 * `layout` is the pixel storage mode the GS reads it by. */
p2Image *p2CreateImage(int format, int order, int layout, void *pixels) {
    int textureFormat;
    int width;

    switch (layout) {
    case P2_PSM_CT32:
    case P2_PSM_CT16:
    case P2_PSM_CT16S:
        break;
    default:
        return 0;
    }
    int height;
    switch (format) {
    case P2_PALETTE_16:
        width = 8;
        height = 2;
        textureFormat = P2_TEXTURE_FORMAT_PALETTE16;
        break;
    case P2_PALETTE_256:
        width = 16;
        height = 16;
        textureFormat = P2_TEXTURE_FORMAT_PALETTE256;
        break;
    default:
        return 0;
    }
    p2Image *image = p2AllocImage();
    image->pixels = pixels;
    image->format = format;
    image->order = order;
    image->layout = layout;
    image->texture = p2LoadTexture(image->pixels, width, height, textureFormat, P2_TEXTURE_SOURCE_IMAGE);
    if (image->texture != 0) image->texture->clut = image;
    return image;
}

/* Binds a palette for the current program's texture context. */
void p2SetClut(p2Image *clut) {
    if (clut->texture == 0) return;
    if (p2CurrentProgram == 0) {
        p2CurrentGsRegisters->tex0[0].field.cbp = clut->texture->address;
        p2CurrentGsRegisters->tex0[0].field.cpsm = clut->layout;
        p2CurrentGsRegisters->tex0[0].field.csm = clut->order;
        p2CurrentGsRegisters->tex0[0].field.csa = 0;
        p2CurrentGsRegisters->tex0[0].field.cld = 2;
        p2MarkGsRegisters(P2_GS_BIT(P2_GS_TEXFLUSH) | P2_GS_BIT(P2_GS_TEXCLUT) | P2_GS_BIT(P2_GS_TEX0_1));
    } else {
        p2CurrentGsRegisters->tex0[1].field.cbp = clut->texture->address;
        p2CurrentGsRegisters->tex0[1].field.cpsm = clut->layout;
        p2CurrentGsRegisters->tex0[1].field.csm = clut->order;
        p2CurrentGsRegisters->tex0[1].field.csa = 0;
        p2CurrentGsRegisters->tex0[1].field.cld = 2;
        p2MarkGsRegisters(P2_GS_BIT(P2_GS_TEXFLUSH) | P2_GS_BIT(P2_GS_TEXCLUT) | P2_GS_BIT(P2_GS_TEX0_2));
        if (p2CurrentProgram == 1) p2UploadTex0Context2();
    }
    p2CurrentGsRegisters->texclut.field.cbw = 1;
    p2CurrentGsRegisters->texclut.field.cou = 0;
    p2CurrentGsRegisters->texclut.field.cov = 0;
}

void p2FreeImage(p2Image *image) {
    image->next = p2ImagePool;
    image->texture = 0;
    p2ImagePool = image;
    image->pixels = 0;
}

/* Empties the VU program table and, given a program list, reads it and the symbol table. The
 * built-in list separates its lines with '.', which become newlines first. */
void p2InitVuPrograms(const char *programList, const char *symbolTable) {
    int i;

    p2VuMemoryUsed[0] = 0;
    p2VuMemoryUsed[1] = 0;
    /* in instructions of 8 bytes */
    p2VuMemorySize[0] = 0x200;
    p2VuMemorySize[1] = 0x800;
    for (i = 0; i < P2_VU_PROGRAM_COUNT; i++) {
        p2VuPrograms[i].size = -1;
    }
    p2VuProgramLast = -1;
    int length = strlen(p2VuProgramList);
    for (i = 0; i < length; i++) {
        if (p2VuProgramList[i] == '.') {
            p2VuProgramList[i] = '\n';
        }
    }
    if (programList != 0 && p2OpenVu1Symbols(symbolTable, (int)&p2VuMicrocode) != 0) {
        p2ParseVuProgramList(programList);
        p2CloseVu1Symbols();
        p2SetupProgramVariants();
    }
}

/* Unloads every program of one VU that is not resident, recounting the memory resident ones
 * keep. */
void p2UnloadVuPrograms(int vu) {
    int i;
    int last;

    int *used = &p2VuMemoryUsed[vu];
    *used = 0;
    last = p2VuProgramLast;
    for (i = 0; i <= last; i++) {
        p2VuProgram *program = &p2VuPrograms[i];
        if (vu == (program->flags & P2_VU_PROGRAM_VU1)) {
            if (!(program->flags & P2_VU_PROGRAM_RESIDENT)) {
                program->state = program->state & ~P2_VU_PROGRAM_LOADED;
            } else {
                *used += program->size;
            }
        }
    }
}

/* Loads the programs a draw needs. When one does not fit, VU1 is emptied once and every
 * program is loaded again; 0 then tells the caller its earlier uploads are gone, -1 that they
 * still do not fit. */
int p2LoadVuPrograms(int *programs, int *extraPrograms, int count, int extraCount) {
    int i;

    int result = 1;
    for (i = 0; i < count; i++) {
        if (p2LoadVuProgram(programs[i]) == 0) {
            break;
        }
    }
    if (i != count) {
        p2UnloadVuPrograms(1);
        p2InvalidateStateCache();
        result = 0;
        for (i = 0; i < count; i++) {
            if (p2LoadVuProgram(programs[i]) == 0) {
                return -1;
            }
        }
        for (i = 0; i < extraCount; i++) {
            if (p2LoadVuProgram(extraPrograms[i]) == 0) {
                return -1;
            }
        }
    }
    return result;
}

/* A VU instruction has 8 bytes. An MPG loads at most 256, from a DMA tag that counts two to the quadword. */
#define P2_VU_INSTRUCTION_SHIFT 3
#define P2_MPG_INSTRUCTIONS 256

/* Puts a program into VU memory unless it is there: an alias takes its address from the
 * program it shares microcode with, loading that one when it is not loaded. Returns 0 when
 * the program does not fit. */
int p2LoadVuProgram(int index) {
    p2VuProgram *program = &p2VuPrograms[index];
    p2PacketQuad *packet;

    if (program->state & P2_VU_PROGRAM_LOADED) {
        return 1;
    }
    int unit = (program->flags & P2_VU_PROGRAM_VU1) != 0;
    int address = p2VuMemoryUsed[unit];
    if (program->flags & P2_VU_PROGRAM_ALIAS) {
        program->state |= P2_VU_PROGRAM_LOADED;
        p2VuProgram *alias = program->alias;
        if (!(alias->state & P2_VU_PROGRAM_LOADED)) {
            program->address = address + ((int)(program->code - alias->code) >> P2_VU_INSTRUCTION_SHIFT);
            program = program->alias;
        } else {
            program->address = alias->address + ((int)(program->code - alias->code) >> P2_VU_INSTRUCTION_SHIFT);
        }
    }
    if (!(program->state & P2_VU_PROGRAM_LOADED)) {
        int remaining = program->size;
        p2VuMemoryUsed[unit] += remaining;
        if (p2VuMemoryUsed[unit] > p2VuMemorySize[unit]) {
            return 0;
        }
        int channel = unit != 0;
        unsigned int code = program->code;
        program->address = address;
        packet = (p2PacketQuad *)p2DmaCurrentPacket[channel]->cursor;
        while (remaining > 0) {
            int chunk = remaining < P2_MPG_INSTRUCTIONS ? remaining : P2_MPG_INSTRUCTIONS;
            p2VuProgramUploadMpg.num = chunk;
            p2VuProgramUploadRefTag.qwc = chunk >> 1;
            p2VuProgramUploadMpg.immediate = address;
            p2VuProgramUploadRefTag.addr = code;
            remaining -= chunk;
            address += chunk;
            packet->tag = p2VuProgramUploadTag;
            packet[1].code[0] = p2VuProgramUploadFlushe;
            packet[1].code[1] = p2VuProgramUploadMark;
            packet[1].code[2] = p2VuProgramUploadNop;
            packet[1].code[3] = p2VuProgramUploadMpg;
            p2PacketQuad *refTag = packet += 2;
            packet++;
            refTag->tag = p2VuProgramUploadRefTag;
            code += chunk << P2_VU_INSTRUCTION_SHIFT;
        }
        p2DmaCurrentPacket[channel]->cursor = (char *)packet;
        if (p2DmaCurrentPacket[channel]->cursor >= p2DmaCurrentPacket[channel]->limit) {
            if (p2DisplayListMode != 0) {
                p2GrowDisplayList();
            } else {
                p2SubmitDmaPacket(channel);
            }
        }
        program->state |= P2_VU_PROGRAM_LOADED;
    }
    return 1;
}

int p2GetVuProgramAddress(int program) {
    return p2VuPrograms[program].address;
}

void p2AliasVuProgram(int program, int target) {
    p2VuPrograms[program].alias = &p2VuPrograms[target];
    p2VuPrograms[program].reserved = 0;
    p2VuPrograms[program].flags = p2VuPrograms[program].flags | P2_VU_PROGRAM_ALIAS;
}

/* Adds a program whose microcode runs from start to end, as the next entry of the table. */
int p2AddVuProgram(unsigned int flags, unsigned int start, unsigned int end) {
    int result = -1;
    if (p2VuProgramLast + 1 < P2_VU_PROGRAM_COUNT) {
        result = ++p2VuProgramLast;
        p2VuPrograms[p2VuProgramLast].code = start;
        p2VuPrograms[p2VuProgramLast].size = (end - start) >> P2_VU_INSTRUCTION_SHIFT;
        p2VuPrograms[p2VuProgramLast].state = 0;
        p2VuPrograms[p2VuProgramLast].index = p2VuProgramLast;
        p2VuPrograms[p2VuProgramLast].address = 0;
        p2VuPrograms[p2VuProgramLast].alias = 0;
        p2VuPrograms[p2VuProgramLast].reserved = 0;
        p2VuPrograms[p2VuProgramLast].key = 0;
        p2VuPrograms[p2VuProgramLast].listValue = 0;
        p2VuPrograms[p2VuProgramLast].flags = flags;
        p2VuPrograms[p2VuProgramLast].reservedWords[0] = 0;
        p2VuPrograms[p2VuProgramLast].reservedWords[2] = 0;
        p2VuPrograms[p2VuProgramLast].reservedWords[1] = 0;
        p2VuPrograms[p2VuProgramLast].name = 0;
    }
    return result;
}

/* The names of the symbols between which a program's microcode stands, up to the program's own. */
static inline void p2StartSymbolNames(unsigned int flags, char *entryName, char *endName) {
    if (flags & P2_VU_PROGRAM_VU1) {
        strcpy(entryName, "vu1_entry_");
        strcpy(endName, "vu1_end_");
    } else {
        strcpy(entryName, "vu0_entry_");
        strcpy(endName, "vu0_end_");
    }
}

/* Reads the program list: one line a program, eight fields separated by ';' (name, key, list
 * value, flags, three unused, and the program whose microcode it shares). A program's microcode
 * runs from the symbol vu1_entry_<name> to vu1_end_<name> (vu0_ for VU0 programs). The list read is
 * the one built in, whatever file `list` names. */
void p2ParseVuProgramList(const char *list) {
    int offset;
    int length;
    int shared;
    char text[256];
    char *fields[8];
    char entryName[256];
    char endName[256];
    char *sharedName;
    unsigned int entry;

    for (offset = 0; offset < (int)sizeof(p2VuProgramList); offset += length + 1) {
        int listValue;
        long long key;
        unsigned int flags;
        if (sscanf(p2VuProgramList + offset, "%s", text) == 0) {
            break;
        }
        length = strlen(text);
        fields[0] = text;
        int count = 1;
        for (int i = 0; i <= length; i++) {
            if (text[i] == ';') {
                text[i] = 0;
                fields[count++] = &text[i + 1];
            }
        }
        if (count != 8) {
            break;
        }
        sscanf(fields[1], "%ld", &key);
        sscanf(fields[2], "%d", &listValue);
        sscanf(fields[3], "%d", &flags);
        shared = -1;
        char **sharedField = &fields[7];
        if (strlen(*sharedField) != 0) {
            sharedName = *sharedField;
            if ((shared = p2FindVuProgram(sharedName)) == -1) {
                /* the first program that shares it: the code gets an entry under its own name */
                p2StartSymbolNames(flags, entryName, endName);
                char *baseName = *sharedField;
                strcat(entryName, baseName);
                strcat(endName, baseName);
                entry = p2FindVu1Symbol(entryName);
                shared = p2AddVuProgram(flags & P2_VU_PROGRAM_VU1, entry, p2FindVu1Symbol(endName));
                p2SetVuProgramName(shared, sharedName);
            }
        }
        p2StartSymbolNames(flags, entryName, endName);
        strcat(entryName, fields[0]);
        strcat(endName, fields[0]);
        entry = p2FindVu1Symbol(entryName);
        int program = p2AddVuProgram(flags & P2_VU_PROGRAM_VU1, entry, p2FindVu1Symbol(endName));
        p2SetVuProgramName(program, fields[0]);
        p2SetVuProgram(program, key, listValue, flags);
        if (shared >= 0) {
            p2AliasVuProgram(program, shared);
        }
        if (flags & P2_VU_PROGRAM_RESIDENT) {
            p2LoadVuProgram(program);
            strcmp(fields[0], "EXECUTE_PATH");      /* the result is not used */
        }
    }
}

void p2SetVuProgramName(int program, const char *name) {
    p2VuPrograms[program].name = (char *)Memory_AllocateAligned16(strlen(name) + 1, kIGMemoryPoolHandleStringID);
    char *copy = p2VuPrograms[program].name;
    if (copy != 0) {
        strcpy(copy, name);
    }
}

char *p2GetVuProgramName(int program) {
    if (program != -1) return p2VuPrograms[program].name;
    return 0;
}

void p2SetVuProgram(int program, long long key, int listValue, unsigned int flags) {
    p2VuPrograms[program].key = key;
    p2VuPrograms[program].listValue = listValue;
    p2VuPrograms[program].flags = flags;
}

int p2IsVuProgramLoaded(int program) {
    return p2VuPrograms[program].state & P2_VU_PROGRAM_LOADED;
}

int p2FindVuProgram(const char *name) {
    int i;

    int found = -1;
    for (i = 0; p2VuProgramLast >= i; i++) {
        if (strcmp(p2VuPrograms[i].name, name) == 0) {
            found = i;
            break;
        }
    }
    return found;
}

/* Collects the programs with the features `key`: each goes to the place of its slot, which numbers the variants of a
 * feature. Returns how many there are. The size of `variants` is not looked at. */
int p2FindVuProgramVariants(long long key, int *variants, int size) {
    int count = 0;

    for (int i = 0; p2VuProgramLast >= i; i++) {
        p2VuProgram *program = &p2VuPrograms[i];
        if (key == program->key) {
            variants[(program->flags & P2_VU_PROGRAM_SLOT_MASK) >> P2_VU_PROGRAM_SLOT_SHIFT] = i;
            count++;
        }
    }
    return count;
}

/* The first program from first on whose key has bitCount bits set in its low word. */
int p2FindVuProgramByBitCount(int bitCount, int first) {
    int bits;

    int found = 0;
    long long key;
    for (; first <= p2VuProgramLast; first++) {
        bits = 0;
        unsigned int bit = 0;
        key = p2VuPrograms[first].key;
        do {
            if (key & 1) {
                bits += 1;
            }
            bit += 1;
            key = key >> 1;
        } while (bit < 32U);
        if (bits == bitCount) {
            found = first; break;
        }
    }
    return found;
}

void p2FreeVuProgramNames(void) {
    for (int i = 0; i <= p2VuProgramLast; i++) {
        char **name = &p2VuPrograms[i].name;
        if (*name != 0) {
            Memory_FreeToSelector(*name, kIGMemoryPoolHandleStringID);
            *name = 0;
        }
    }
}

void p2SetComponentLayout(int component, int isSigned, int integerBits, int fractionBits) {
    p2ComponentLayouts[component].isSigned = isSigned;
    p2ComponentLayouts[component].fractionBits = fractionBits;
    p2ComponentLayouts[component].integerBits = integerBits;
}

/* A float with this exponent has its integer in the mantissa's bits. */
#define P2_FLOAT_MANTISSA_BITS 23
#define P2_FLOAT_INTEGER_EXPONENT (127 + P2_FLOAT_MANTISSA_BITS)

/* Whether a component is fixed point, and the float bits of 2^(23 - fractionBits). */
int p2GetComponentFixedScale(int component, int *scale) {
    p2ComponentLayout *layout = &p2ComponentLayouts[component];
    int fixed = layout->isSigned + layout->integerBits;
    *scale = (P2_FLOAT_INTEGER_EXPONENT - layout->fractionBits) << P2_FLOAT_MANTISSA_BITS;
    return fixed != 0;
}

/* What VU1 takes off a fixed-point component. The VIF makes a float of the number by adding the bits of
 * 2^(23 - fractionBits) to it, which leaves exactly that power of two too much. A signed number is stored with
 * 2^integerBits added, so that it is never negative, and that comes off as well. 0 for a component of less than a
 * byte, which is not fixed point. */
void p2GetComponentOffset(int component, int *offset) {
    int isSigned;
    p2ComponentLayout *layout = &p2ComponentLayouts[component];
    int integerBits = layout->integerBits;
    isSigned = layout->isSigned;
    int fractionBits = layout->fractionBits;
    int bytes = (fractionBits + (isSigned + integerBits)) / 8;
    int bias;
    if (bytes != 0) {
        if (isSigned != 0) {
            bias = 1 << integerBits;
        } else {
            bias = 0;
        }
        *offset = (1 << (P2_FLOAT_MANTISSA_BITS - fractionBits)) + bias;
        return;
    }
    *offset = 0;
}

/* The bytes one vertex's component takes in the vertex data. */
int p2GetComponentSize(int component) {
    p2ComponentLayout *layout = &p2ComponentLayouts[component];
    int bits = layout->fractionBits + (layout->isSigned + layout->integerBits);
    int bytes = bits / 8;
    switch (component) {
    case P2_COMPONENT_POSITION: case P2_COMPONENT_NORMAL:
        if (bytes == 0) return 12;
        return bytes * 3;
    case P2_COMPONENT_TEXCOORD:
        if (bytes == 0) return 8;
        return bytes * 2;
    case P2_COMPONENT_BLEND_WEIGHT:
        if (bytes == 0) return p2BlendWeightCount * 4;
        bytes = bytes * p2BlendWeightCount;
    case P2_COMPONENT_SPRITE_SIZE:
        break;
    }
    return bytes;
}

/* Sends VU1 the offsets of the fixed-point components the current format uses. */
void p2UploadComponentOffsets(void) {
    int offsets[P2_COMPONENT_COUNT];
    p2PacketQuad *packet = (p2PacketQuad *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    p2GetComponentOffset(P2_COMPONENT_POSITION, &offsets[0]);
    p2GetComponentOffset(P2_COMPONENT_NORMAL, &offsets[1]);
    p2GetComponentOffset(P2_COMPONENT_TEXCOORD, &offsets[2]);
    p2GetComponentOffset(P2_COMPONENT_BLEND_WEIGHT, &offsets[3]);
    p2GetComponentOffset(P2_COMPONENT_SPRITE_SIZE, &offsets[4]);
    if (!(p2VertexFormat & (P2_FORMAT_RECORDING | P2_FORMAT_NORMALS))) offsets[1] = 0;
    if (!(p2VertexFormat & (P2_FORMAT_RECORDING | P2_FORMAT_TEXCOORDS))) offsets[2] = 0;
    if (!(p2VertexFormat & (P2_FORMAT_RECORDING | P2_FORMAT_BLEND_WEIGHTS))) offsets[3] = 0;
    if (!(p2VertexFormat & (P2_FORMAT_RECORDING | P2_FORMAT_SPRITE_SIZE))) offsets[4] = 0;
    packet->tag = p2ComponentScaleUploadTag;
    p2ComponentScaleUploadUnpack.immediate = P2_VU_FIXED_POINT_OFFSETS;
    p2ComponentScaleUploadUnpack.num = 1;
    p2ComponentScaleUploadUnpack.command = P2_VIF_UNPACK_V4;
    packet[1].code[0] = p2ComponentScaleUploadFlushe;
    packet[1].code[1] = p2ComponentScaleUploadNop;
    packet[1].code[2] = p2ComponentScaleUploadNop;
    packet[1].code[3] = p2ComponentScaleUploadUnpack;
    packet[2].real[0] = (float)offsets[0];
    if (p2ComponentLayouts[P2_COMPONENT_NORMAL].integerBits + p2ComponentLayouts[P2_COMPONENT_NORMAL].fractionBits != 0)
        packet[2].real[1] = (float)offsets[1];
    else
        packet[2].real[1] = (float)offsets[4];
    packet[2].real[2] = (float)offsets[2];
    packet[2].real[3] = (float)offsets[3];
    p2EndVif1Write(packet[3].word);
}

void p2ArmBreakpoint(void);

/* Stops in the debugger: it sets the processor's own instruction breakpoint on code it is about to run. BPC, the
 * breakpoint control register, has the breakpoint's switch in bit 31; one that is still on is switched off first. The
 * call goes to the function right behind this one, which gives this one's frame back and returns to its caller. */
asm void p2DebugBreak(void) {
    .set noreorder
    addiu   sp, sp, -16
    sd      ra, 0(sp)
    sync.p
    mfbpc   a0                      /* BPC; its sign bit is the switch */
    bgez    a0, set_breakpoint
    nop
    nop
    ori     a1, zero, 0             /* the switch is on: a1 = 0x80000000 takes it off */
    dsll    a1, a1, 16
    dsll    a1, a1, 16
    ori     a1, a1, 0x8000
    dsll    a1, a1, 16
    xor     a0, a1, a0
    mtbpc   a0
    sync.p
set_breakpoint:
    jal     p2ArmBreakpoint
    nop
}

/* The second half of p2DebugBreak: sets the breakpoint on the four nops at its own end and runs into them.
 * ra is this function's own start here, so ra + 92 is the first of the four nops: the breakpoint's address. The mask
 * leaves the last four bits out, which covers all four. */
asm void p2ArmBreakpoint(void) {
    .set noreorder
    addiu   a0, ra, 92              /* the first of the four nops: the 24th instruction of this function */
    mtiab   a0                      /* the breakpoint's address */
    ori     a1, zero, 0             /* a1 = 0xfffffff0 */
    dsll    a1, a1, 16
    dsll    a1, a1, 16
    ori     a1, a1, 0xffff
    dsll    a1, a1, 16
    ori     a1, a1, 0xfff0
    mtiabm  a1                      /* the bits of it that count */
    nop
    mfbpc   a0
    /* BPC = (BPC & 0xf87dfffe) | 0x84128000. The bits taken out are those of the instruction breakpoint: in which modes of
     * the processor it counts (26 to 23), its trigger signal (17), and whether it has occurred (0). The bits put in are
     * its switch (31), user mode (26), the trigger signal (17), bit 15 for the exception, and bit 20, which is one of
     * the data breakpoint's and has no effect, as that is not switched on here. */
    lui     at, 0xf87d
    ori     a1, at, 0xfffe
    and     a0, a0, a1
    ori     a2, zero, 0
    dsll    a2, a2, 16
    dsll    a2, a2, 16
    ori     a2, a2, 0x8412
    dsll    a2, a2, 16
    ori     a2, a2, 0x8000
    or      a1, a0, a2
    mtbpc   a1
    sync.p
    nop
    nop
    nop
    nop
    ld      ra, 0(sp)
    jr      ra
    addiu   sp, sp, 16
}

/* For an interlaced picture: whether each frame drawn has all its lines (frame mode) or only those of one field. It counts at once,
 * and p2RequestedFrameMode keeps it for when the display is opened. */
void p2SetFrameMode(int on) {
    int value = on != 0;
    p2RequestedFrameMode = value;
    p2Display.frameMode = value;
}

void p2SetDisplayFrameCount(int count) {
    switch (count) {
    case 1:
    case 2:
        p2DisplayFrameCount = count;
        break;
    default:
        printf("p2SetDisplayFrameCount: invalid frame count, %d\n", count);
        break;
    }
    int frames = p2DisplayFrameCount;
    p2Display.frameCount = frames;
}

void p2SetDisplayFlag(int flag, int on) {
    if (flag == P2_DISPLAY_32_BACK_16_FRONT) {
        if (on != 0) {
            p2DisplayFlags |= P2_DISPLAY_32_BACK_16_FRONT;
        } else {
            p2DisplayFlags &= ~P2_DISPLAY_32_BACK_16_FRONT;
        }
    } else if (flag == P2_DISPLAY_ANTIALIAS) {
        if (on != 0) {
            p2DisplayFlags |= P2_DISPLAY_ANTIALIAS;
        } else {
            p2DisplayFlags &= ~P2_DISPLAY_ANTIALIAS;
        }
    }
}

int p2GetDisplayFlags(void) {
    return p2DisplayFlags;
}

/* The size of the buffer drawn into, and the pixel formats of the frame and depth buffers. */
void p2GetDisplaySize(int *width, int *height, int *framePsm, int *depthPsm) {

    int antialias = (p2GetDisplayFlags() & P2_DISPLAY_ANTIALIAS) != 0;
    short displayWidth;
    if (antialias != 0) {
        displayWidth = p2Display.antialiasWidth;
    } else {
        displayWidth = p2Display.width;
    }
    *width = displayWidth;
    short displayHeight;
    if (antialias != 0) {
        displayHeight = p2Display.antialiasHeight;
    } else {
        displayHeight = p2Display.height;
    }
    *height = displayHeight;
    if (p2Display.frameMode == 0 && p2Display.interlaced > 0) {
        *height *= 2;
    }
    if (framePsm != 0) {
        *framePsm = p2CurrentGsRegisters->frame[0].field.psm;
    }
    if (depthPsm != 0) {
        *depthPsm = p2CurrentGsRegisters->zbuf[0].field.psm;
    }
}

void p2GetTextureBase(int *base) {
    *base = p2Display.textureBase;
}

/* Turns colour channels' writes off (a channel argument of 0 masks it) for the current
 * program's frame buffer. */
void p2SetColourMask(int r, int g, int b, int a) {
    int psm;
    int mask;

    if (p2CurrentProgram == 0) {
        psm = p2CurrentGsRegisters->frame[0].field.psm;
        switch (psm) {
        case P2_PSM_CT32:
        case P2_PSM_CT24:
            mask = (!a ? 0xFF000000 : 0) | ((!b ? 0xFF0000 : 0) | ((!r ? 0xFF : 0) | (!g ? 0xFF00 : 0)));
            p2CurrentGsRegisters->frame[0].field.fbmsk = mask;
            break;
        case P2_PSM_CT16S:
        case P2_PSM_CT16:
            mask = (!a ? 0x80000000 : 0) | ((!b ? 0xF80000 : 0) | ((!r ? 0xF8 : 0) | (!g ? 0xF800 : 0)));
            p2CurrentGsRegisters->frame[0].field.fbmsk = mask;
            break;
        }
        p2MarkGsRegisters(P2_GS_BIT(P2_GS_FRAME_1));
        if (p2ExtraPassCount != 0) {
            p2CurrentGsRegisters->frame[1].field.fbmsk = p2CurrentGsRegisters->frame[0].field.fbmsk;
            p2MarkGsRegisters(P2_GS_BIT(P2_GS_FRAME_2));
        }
    } else {
        p2GsRegisterSet *registers = p2CurrentGsRegisters;
        psm = registers->frame[1].field.psm;
        switch (psm) {
        case P2_PSM_CT32:
        case P2_PSM_CT24:
            mask = (!a ? 0xFF000000 : 0) | ((!b ? 0xFF0000 : 0) | ((!r ? 0xFF : 0) | (!g ? 0xFF00 : 0)));
            registers->frame[1].field.fbmsk = mask;
            break;
        case P2_PSM_CT16:
        case P2_PSM_CT16S:
            /* A bug of the original: red is masked by the wrong bits, 0x1F for context 1's 0xF8 */
            mask = (!a ? 0x80000000 : 0) | ((!b ? 0xF80000 : 0) | ((!r ? 0x1F : 0) | (!g ? 0xF800 : 0)));
            registers->frame[1].field.fbmsk = mask;
            break;
        }
        p2MarkGsRegisters(P2_GS_BIT(P2_GS_FRAME_2));
    }
}

void p2EnableWatchdog(int on) {
    p2WatchdogEnabled = on;
}

/* Takes down what opening the display set up: the handlers, the watchdog thread, the VU
 * program names, the DMA channels and the pools. */
void p2CloseDisplay(void) {
    p2WaitFinishSequence(p2NewFinishSequence(1));
    p2DirtyFlags = P2_DIRTY_ALL;
    p2UnloadVuPrograms(1);
    p2InvalidateStateCache();
    if (p2FirstOpen == 0) {
        printf("Alchemy display closed\n");
        p2DisplayClosing = 1;
        if (DisableDmac(P2_DMA_VIF1) == 0) {
            printf(" VIF1 already disabled\n");
        }
        if (DisableDmac(P2_DMA_VIF0) == 0) {
            printf(" VIF0 already disabled\n");
        }
        if (DisableDmac(P2_DMA_GIF) == 0) {
            printf(" GIF already disabled\n");
        }
        if (RemoveDmacHandler(P2_DMA_VIF1, p2DmaHandlerIds[P2_DMA_VIF1]) == -1) {
            printf("Error removing VIF1 dmac handler\n");
        }
        if (p2DmaHandlerIds[P2_DMA_VIF0] != -1 && RemoveDmacHandler(P2_DMA_VIF0, p2DmaHandlerIds[P2_DMA_VIF0]) == -1) {
            printf("Error removing VIF0 dmac handler\n");
        }
        if (RemoveDmacHandler(P2_DMA_GIF, p2DmaHandlerIds[P2_DMA_GIF]) == -1) {
            printf("Error removing GIF dmac handler\n");
        }
        p2ShutdownTimer();
        DisableIntc(P2_INTC_GS);
        RemoveIntcHandler(P2_INTC_GS, p2IntcHandlerIds[P2_INTC_GS]);
        if (p2IntcHandlerIds[P2_INTC_VBLANK_START] != -1) {
            DisableIntc(P2_INTC_VBLANK_START);
            RemoveIntcHandler(P2_INTC_VBLANK_START, p2IntcHandlerIds[P2_INTC_VBLANK_START]);
        }
        if (p2IntcHandlerIds[P2_INTC_VIF1] != -1) {
            DisableIntc(P2_INTC_VIF1);
            RemoveIntcHandler(P2_INTC_VIF1, p2IntcHandlerIds[P2_INTC_VIF1]);
        }
        TerminateThread(p2WatchdogThread);
        DeleteThread(p2WatchdogThread);
        p2FreeVuProgramNames();
        p2FreeVariantTables();
        p2ShutdownDmaChannels();
        p2FreePool(P2_POOL_IMAGE, 0);
        p2FreePool(P2_POOL_FINISH, 0);
        p2FreePool(P2_POOL_TEXTURE, 0);
        p2FreePool(P2_POOL_DMA_PREDICATE, 0);
        p2FreePool(P2_POOL_DMA_COMPLETION, 0);
        p2FreePool(P2_POOL_STATE_CACHE, 0);
        p2FreePool(P2_POOL_DISPLAY_LIST, 0);
        p2FreePool(P2_POOL_DMA_BUFFER_VIF0, 0);
        p2FreePool(P2_POOL_DMA_BUFFER_VIF1, 0);
        p2FreePool(P2_POOL_DMA_BUFFER_GIF, 0);
        p2FreePool(P2_POOL_DMA_BUFFER_VIF0_SIZE, 0);
        p2FreePool(P2_POOL_DMA_BUFFER_VIF1_SIZE, 0);
        p2FreePool(P2_POOL_DMA_BUFFER_GIF_SIZE, 0);
    }
}

void p2FreeDisplayListBlock(p2DisplayList *list) {
    list->next = p2DisplayListPool;
    list->previous = 0;
    p2DisplayListPool = list;
}

p2DisplayList *p2AllocDisplayList(void) {
    if (p2DisplayListPool == 0) {
        p2GrowPool(P2_POOL_DISPLAY_LIST, &p2DisplayListPool);
    }
    p2DisplayList *list = p2DisplayListPool;
    p2DisplayListPool = list->next;
    list->sequence = 0;
    list->previous = 0;
    list->ownsData = 1;
    list->fixedPoint = 0;
    return list;
}

void p2InitDisplayListPool(void) {
    p2DisplayListPool = 0;
    p2GrowPool(P2_POOL_DISPLAY_LIST, &p2DisplayListPool);
}

/* Starts recording: the VIF1 data of the draws that follow goes into the list's blocks instead
 * of the current VIF1 packet. Returns -1 while a list is already being recorded. */
p2DisplayList *p2BeginDisplayList(int mode) {
    if (p2DisplayListMode != 0) {
        return (p2DisplayList *)-1;
    }
    if (p2ProgramHas(p2CurrentProgram, P2_CAP_VERTEX_BLEND)) {
        p2VertexFormat = P2_FORMAT_RECORDING | P2_FORMAT_BLEND;
        if (1 < p2BlendWeightCount) {
            p2VertexFormat = p2VertexFormat | P2_FORMAT_BLEND_WEIGHTS;
        }
    } else {
        p2VertexFormat = P2_FORMAT_RECORDING;
    }
    p2DisplayListMode = mode;
    p2DrawPipeline = P2_PIPELINE_RECORDING;
    p2DisplayList *list = p2AllocDisplayList();
    p2RecordingBlock = list;
    p2RecordingList = list;
    list->next = 0;
    list->vertexCount = p2VertexCount;
    list->primitiveCount = p2PrimitiveCount;
    memset(&p2DisplayListPacket, 0, sizeof(p2DmaPacket));
    p2DisplayListPacket.chain = (char *)Memory_AllocateAligned16(P2_DISPLAY_LIST_BLOCK_SIZE, kIGMemoryPoolHandleRenderListID);
    p2DisplayListPacket.cursor = p2DisplayListPacket.chain;
    p2DisplayListPacket.end = p2DisplayListPacket.chain + P2_DISPLAY_LIST_BLOCK_SIZE - 16;
    p2SavedVif1Packet = p2DmaCurrentPacket[P2_DMA_VIF1];
    p2DmaCurrentPacket[P2_DMA_VIF1] = &p2DisplayListPacket;
    p2DisplayListPacket.limit = p2DisplayListPacket.end - P2_DISPLAY_LIST_RESERVE;
    p2DisplayListPacket.softLimit = p2DisplayListPacket.limit;
    list->data = p2DisplayListPacket.chain;
    return list;
}

/* Ends recording: closes the list with a DMA return tag, notes what it draws, and shrinks the
 * last block to its contents. */
void p2EndDisplayList(void) {
    int fixedPoint = p2ProgramFlags[p2CurrentProgram] >> P2_CAP_FIXED_POINT & 1;
    if (p2DisplayListMode != 0) {
        p2DisplayList *list = p2RecordingList;
        list->primitive = p2CurrentPrimitive;
        list->constantColour = p2ConstantColour;
        list->vertexCount = p2VertexCount - list->vertexCount;
        list->primitiveCount = p2PrimitiveCount - list->primitiveCount;
        if (p2VertexFormat & P2_FORMAT_BLEND) {
            list->blendWeightCount = p2BlendWeightCount;
            list->blendMatrixCount = p2BlendMatrixCount;
        } else {
            list->blendWeightCount = 0;
            list->blendMatrixCount = 0;
        }
        list->fixedPoint = fixedPoint;
        list->format = p2VertexFormat;
        p2DrawPipeline = P2_PIPELINE_VERTEX_ARRAYS;
        p2VertexFormat &= ~P2_FORMAT_RECORDING;
        p2DirtyFlags |= P2_DIRTY_VERTEX_FORMAT | P2_DIRTY_VU_BUFFERS;
        p2DmaTag *tag = (p2DmaTag *)p2DisplayListPacket.cursor;
        *tag++ = p2DisplayListReturnTag;
        p2DisplayList *block = p2RecordingBlock;
        block->end = (char *)tag;
        p2DisplayListMode = 0;
        p2DmaCurrentPacket[P2_DMA_VIF1] = p2SavedVif1Packet;
        int size = block->end - block->data;
        char *data = (char *)Memory_ReallocateAligned16(block->data, size, kIGMemoryPoolHandleRenderListID);
        if (data != block->data && block->previous) {
            ((p2DmaTag *)(block->previous->end - 16))->addr = (unsigned int)data;
        }
        block->data = data;
        block->end = data + size;
    }
}

/* Chains a fresh block to the list being recorded once the current one is full: the old block
 * ends with a DMA next tag that points at the new one. */
void p2GrowDisplayList(void) {
    p2DisplayList *previous = p2RecordingBlock;
    p2RecordingBlock = p2AllocDisplayList();
    p2DisplayList *block = p2RecordingBlock;
    block->next = 0;
    block->previous = previous;
    block->sequence = 0;
    previous->next = block;
    p2DmaTag *tag = (p2DmaTag *)p2DisplayListPacket.cursor;
    memset(&p2DisplayListPacket, 0, sizeof(p2DmaPacket));
    p2DisplayListPacket.chain = (char *)Memory_AllocateAligned16(P2_DISPLAY_LIST_BLOCK_SIZE, kIGMemoryPoolHandleRenderListID);
    p2DisplayListPacket.cursor = p2DisplayListPacket.chain;
    p2DisplayListPacket.end = p2DisplayListPacket.chain + P2_DISPLAY_LIST_BLOCK_SIZE - 16;
    p2DisplayListPacket.limit = p2DisplayListPacket.end - P2_DISPLAY_LIST_RESERVE;
    p2DisplayListPacket.softLimit = p2DisplayListPacket.limit;
    block->data = p2DisplayListPacket.chain;
    p2DisplayListNextTag.addr = (unsigned int)p2DisplayListPacket.chain;
    *tag++ = p2DisplayListNextTag;
    previous->end = (char *)tag;
}

int p2GetDisplayListBlendWeightCount(p2DisplayList *list) {
    return list->blendWeightCount;
}

int p2GetDisplayListBlendMatrixCount(p2DisplayList *list) {
    return list->blendMatrixCount;
}

/* Sends a recorded display list with a DMA call tag, after bringing the renderer state the
 * list was recorded with up to date. */
int p2CallDisplayList(p2DisplayList *list) {
    int patched = 0;

    p2VertexCount += list->vertexCount;
    p2PrimitiveCount += list->primitiveCount;
    p2StatDisplayListVertices += list->vertexCount;
    p2StatDisplayListPrimitives += list->primitiveCount;
    if (p2DisplayListKeepsState == 0) {
        unsigned char fixedPoint = list->fixedPoint;
        if (fixedPoint ^ p2ProgramHas(p2CurrentProgram, P2_CAP_FIXED_POINT)) {
            if (fixedPoint) {
                p2EnableCapability(P2_CAP_FIXED_POINT);
            } else {
                p2DisableCapability(P2_CAP_FIXED_POINT);
            }
        }
        if (p2CurrentPrimitive != list->primitive) {
            p2CurrentPrimitive = list->primitive;
            p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_GIF_TAGS;
            p2PrimitiveChanges++;
        }
        if (p2ConstantColour ^ list->constantColour) {
            p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT;
            p2ConstantColour = list->constantColour;
            p2ColourModeChanges++;
        }
        if (((p2VertexFormat ^ list->format) & P2_FORMAT_LAYOUT) || p2DrawPipeline != P2_PIPELINE_DISPLAY_LIST) {
            p2DirtyFlags |= P2_DIRTY_VU_BUFFERS;
        }
        p2DrawPipeline = P2_PIPELINE_DISPLAY_LIST;
        if (p2DirtyFlags != 0) {
            p2VertexFormat = list->format;
            p2PrepareRenderState(P2_DIRTY_ALL);
            p2SendRenderState(P2_DIRTY_ALL);
            p2VertexFormat &= ~P2_FORMAT_RECORDING;
        }
    }
    if (p2StatMask & P2_STAT_FAST_PATH) p2StatFastPathVertices += list->vertexCount;
    if (p2StatMask & P2_STAT_LIT_PATH) p2StatLitPathVertices += list->vertexCount;
    if (p2StatMask & P2_STAT_FAST_LIT_PATH) p2StatFastLitPathVertices += list->vertexCount;
    if (p2StatMask & P2_STAT_VU1_BLEND) p2StatVu1BlendVertices += list->vertexCount;
    if (p2StatMask & P2_STAT_VU1_MULTIPASS) p2StatVu1MultiPassVertices += list->vertexCount;
    if (p2ExtraPassCount != 0 && p2ProgramHas(p2CurrentProgram, P2_CAP_MULTIPASS)) {
        char wait = 0;
        for (int i = 0; i <= p2ExtraPassCount; i++) {
            P2Texture *texture = p2TextureStages[i];
            P2TextureFlags *flags = &texture->flags;

            if (texture != 0 && texture->detached) {
                flags->detached = 0;
                if (p2CurrentPassState.paletted.stages == P2_STAGES_BOTH_PALETTED) {
                    wait = 1;
                }
            }
        }
        if (wait) {
            p2WaitFinishSequence(p2NewFinishSequence(1));
            patched = p2PatchDisplayListTextures(list);
        }
    }
    p2PacketQuad *packet = (p2PacketQuad *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    if (p2LightCalcPending == 1) {
        packet->tag = p2DisplayListLightTag;
        packet[1].code[0] = p2DisplayListNop;
        packet[1].code[1] = p2DisplayListFlushe;
        packet[1].code[2] = p2DisplayListLightProgramUnpack;
        packet[1].word[3] = p2TakeLightProgramAddress();
        packet += 2;
    }
    p2DisplayListCallTag.addr = (unsigned int)list->data;
    packet->tag = p2DisplayListCallTag;
    packet++;
    p2DmaCurrentPacket[P2_DMA_VIF1]->cursor = (char *)packet;
    list->sequence = p2DmaCurrentPacket[P2_DMA_VIF1]->sequence;
    p2ReserveVif1(0);
    return patched;
}

/* What p2WritePassPacket records in front of a pass's vertices, as far as p2PatchDisplayListTextures needs it. */
typedef struct p2PassPacket {
    unsigned int unpackCode;            /* p2PassUnpack */
    int pass;
    unsigned int mark;                  /* P2_DISPLAY_LIST_PATCH_KEY in the first pass; the others have their number here */
    int passAgain;
    unsigned int gifTag[3];
    unsigned int alpha[2];
    unsigned int alphaRegister;
    unsigned int tex0[2];
    unsigned int tex0Register;
} p2PassPacket;

/* Puts the texture that is bound now into a display list, as it may have moved in the GS's memory since the list was
 * recorded. The list keeps no note of where its TEX0 values are, so every word is looked at as the start of a pass's
 * packet. Returns whether there was one. */
int p2PatchDisplayListTextures(p2DisplayList *list) {
    int patched = 0;
    int set;
    do {
        for (unsigned int *word = (unsigned int *)list->data; word < (unsigned int *)list->end; word++) {
            p2PassPacket *packet = (p2PassPacket *)word;
            if (packet->unpackCode == p2TexturePatchMarker && packet->mark == P2_DISPLAY_LIST_PATCH_KEY) {
                int pass = packet->pass;
                if (pass == packet->passAgain && pass < P2_PROGRAM_COUNT) {
                    if (pass > 1) {
                        set = pass - 1;
                    } else {
                        set = 0;
                    }
                    p2GsRegisterSet *registers = &p2GsRegisterSets[set];
                    if (packet->tex0Register == P2_GS_REG_TEX0_2) {
                        packet->tex0[0] = registers->tex0[1].half[0];
                        packet->tex0[1] = registers->tex0[1].half[1];
                    } else {
                        packet->tex0[0] = registers->tex0[0].half[0];
                        packet->tex0[1] = registers->tex0[0].half[1];
                    }
                    patched = 1;
                }
            }
        }
        list = list->next;
    } while (list != 0);
    return patched;
}

void p2FreeDisplayList(p2DisplayList *list) {
    p2DisplayList *next = list->next;
    if (next != 0) {
        p2FreeDisplayList(next);
    }
    Memory_FreeToSelector(list->data, kIGMemoryPoolHandleRenderListID);
    p2FreeDisplayListBlock(list);
}

/* Waits until the last packet that called the list has been sent, then frees it if it owns its
 * blocks. */
void p2ReleaseDisplayList(p2DisplayList *list) {
    p2WaitDmaSequence(P2_DMA_VIF1, list->sequence);
    if (list->ownsData) {
        p2FreeDisplayList(list);
    }
}

/* The bytes the list's data takes once its blocks are joined (without the chaining tags). */
int p2GetDisplayListSize(p2DisplayList *list) {
    int size = list->end - list->data;
    while ((list = list->next) != 0) {
        size -= sizeof(p2DmaTag);
        size += list->end - list->data;
    }
    return size;
}

char *p2GetDisplayListData(p2DisplayList *list) {
    return list->data;
}

/* Joins the list's blocks into dest, writing each block over the chaining tag of the one
 * before; returns the bytes written. */
int p2CopyDisplayListData(p2DisplayList *list, char *dest) {
    char *data;
    p2DisplayList *block = list;
    int size = block->end - (data = block->data);
    memcpy(dest, data, size);
    dest += size;
    while ((block = block->next) != 0) {
        dest -= 0x10;
        size -= 0x10;
        int blockSize = block->end - (data = block->data);
        memcpy(dest, data, blockSize);
        dest += blockSize;
        size += blockSize;
    }
    return size;
}

p2DisplayList *p2CopyDisplayList(p2DisplayList *list) {
    p2DisplayList *copy = (p2DisplayList *)Memory_AllocateAligned16(sizeof(p2DisplayList), kIGMemoryPoolHandleRenderListID);
    memcpy(copy, list, sizeof(p2DisplayList));
    return copy;
}

/* Points a copied list at data joined elsewhere: one block, called afresh, not owning it. */
p2DisplayList *p2RebaseDisplayList(char *data, p2DisplayList *list) {
    int size = list->end - list->data;
    list->sequence = 0;
    list->memory = 0;
    list->data = data;
    list->end = data + size;
    list->next = 0;
    list->previous = 0;
    list->ownsData = 0;
    return list;
}
