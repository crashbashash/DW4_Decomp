#ifndef DW4_P2_P2MULTIPASS_H
#define DW4_P2_P2MULTIPASS_H

#include "dw4/p2/p2core.h"
#include "dw4/p2/p2dma.h"

#ifdef __cplusplus
extern "C" {
#endif

/* How a program with P2_CAP_TEXGEN on generates its texture coordinates; the VU1 programs are named after it. */
enum {
    P2_TEXGEN_LINEAR,                   /* from the position */
    P2_TEXGEN_SPHERICAL,                /* a sphere map, from the normal */
    P2_TEXGEN_EYE_MTC,                  /* from the position, which gives the colour too */
    P2_TEXGEN_EYE_NORMAL,               /* from the normal */
    P2_TEXGEN_LINEAR_COMBINED           /* the linear program as part of merged ones; nothing in the game asks for it */
};
extern int p2TexgenMode[P2_PROGRAM_COUNT];
extern int p2TextureFunction[P2_PROGRAM_COUNT];
void p2CopyContext1ToContext2(void);
int p2GetPassTexgenMode(void);
void p2GetPassPrims(int pass, unsigned int *tag, unsigned int *clippedTag);
void p2SetPassCount(int passes);
void p2UploadTex0Context2(void);
/* Appends what switches the VU1 program to `pass` at *packet and steps it, with `tagged` in a DMA tag of its own. */
void p2WritePassPacket(p2PacketCursor *packet, int pass, int tagged);
int p2StagesTextured(int all, unsigned int textured, int ungenerated);
int p2StagesUseVertexColour(int all);
int p2StagesUseTexgenNormals(int first);

#ifdef __cplusplus
}
#endif

#endif
