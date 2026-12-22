#ifndef DW4_P2MULTIPASS_H
#define DW4_P2MULTIPASS_H

#include "dw4/p2/p2core.h"

/* A bit for each stage; `word` is the whole datum, which p2OpenDisplay clears. */
typedef union p2StageMask {
    long long word;
    int stages;
} p2StageMask;

#ifdef __cplusplus
extern "C" {
#endif

extern int p2TextureCombineMode[P2_PROGRAM_COUNT];
extern int p2TextureFunction[P2_PROGRAM_COUNT];
void p2CopyContext1ToContext2(void);
int p2GetPassCombineMode(void);
void p2GetPassMasks(int pass, unsigned int *frameMask, unsigned int *zbufMask);
void p2SetPassCount(int passes);
void p2UploadTex0Context2(void);
int p2StagesTextured(int all, unsigned int textured, int uncombined);
int p2StagesUseVertexColour(int all);
int p2StagesUseOddCombineMode(int first);
/* Bit n: the texture bound to stage n has a palette. */
extern p2StageMask p2PalettedStages;

#ifdef __cplusplus
}
#endif

#endif
