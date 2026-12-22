#ifndef DW4_P2MULTIPASS_H
#define DW4_P2MULTIPASS_H

#include "dw4/p2/p2core.h"
#include "dw4/p2/p2dma.h"
#include "dw4/p2/psx2ParticleFormat.h"

#ifdef __cplusplus
extern "C" {
#endif

extern int p2TextureCombineMode[P2_PROGRAM_COUNT];
extern int p2TextureFunction[P2_PROGRAM_COUNT];
void p2CopyContext1ToContext2(void);
int p2GetPassCombineMode(void);
void p2GetPassPrims(int pass, unsigned int *tag, unsigned int *clippedTag);
void p2SetPassCount(int passes);
void p2UploadTex0Context2(void);
/* Appends what switches the VU1 program to `pass` at *packet and steps it, with `tagged` in a DMA tag of its own. */
void p2WritePassPacket(p2PacketCursor *packet, int pass, int tagged);
int p2StagesTextured(int all, unsigned int textured, int uncombined);
int p2StagesUseVertexColour(int all);
int p2StagesUseOddCombineMode(int first);

#ifdef __cplusplus
}
#endif

#endif
