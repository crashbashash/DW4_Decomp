#ifndef DW4_RENDERSTATE_H
#define DW4_RENDERSTATE_H

#include "dw4/p2/p2dma.h"

/* One slot per bit of a VU program's feature mask. p2VariantsBitN lists the programs that have bit N, one
 * entry per combination of that feature's settings (-1: none); the slot's programs points at it and
 * index is the combination the current state selects. */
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
/* The programs with feature bit 30: [0] runs the GS register uploads, [6] draws particles. */
extern int p2VariantsBit30[8];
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
