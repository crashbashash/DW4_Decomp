#include <stdio.h>
#include "dw4/sony/libkernl.h"
#include "dw4/p2/p2core.h"
#include "dw4/p2/p2pool.h"
#include "dw4/p2/p2texture.h"
#include "dw4/p2/p2multipass.h"
#include "dw4/p2/dmaChannel.h"
#include "dw4/p2/p2gs.h"
#include "dw4/p2/p2packet.h"
#include "dw4/p2/p2swap.h"
#include "dw4/p2/renderState.h"
#include "dw4/p2/p2textureCalls.h"
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

extern "C" {
P2Texture *p2AllocTextureRecord(void);
static void p2FreeTextureRecord(P2Texture *texture);
void p2TextureUploadDone(void *arg);
void p2TextureLoadDone(void *arg);
void p2SetProgramTextureFunction(int function);
void p2SetTextureAlpha(char alpha0, unsigned char alpha1, int expandAlpha);
/* Selects the mipmap levels (the textures after the first of a binding) for the draws. */
void p2SetTextureMipmapLevels(P2Texture **levels, int palettedStages);
void p2UploadTextures(P2Texture **list, int count);
void p2PlaceTextureBlock(P2Texture *texture, P2Texture *block, int address);
P2Texture *p2FindTextureSpace(P2Texture *texture, int *address, int fenced, long long *drawSequence);
int p2AllocTextureMemory(P2Texture *texture);
void p2FenceTexture(P2Texture *texture);
}

/* Nibbles per pixel of each texture format: in the transfer and VRAM, and in the image, whose 24-bit pixels are packed. */
unsigned int p2TextureFormatNibbles[] = { 8, 8, 4, 4, 2, 1, 2, 1, 1, 8, 8, 4, 4, 8, 8 };
unsigned int p2TextureFormatImageNibbles[] = { 8, 6, 4, 4, 2, 1, 2, 1, 1, 8, 6, 4, 4, 8, 8 };

/* The GS pixel storage mode of each texture format. */
int p2TextureFormatPsm[13] = {
    P2_PSM_CT32, P2_PSM_CT24, P2_PSM_CT16, P2_PSM_CT16S, P2_PSM_T8, P2_PSM_T4, P2_PSM_T8H,
    P2_PSM_T4HL, P2_PSM_T4HH, P2_PSM_Z32, P2_PSM_Z24, P2_PSM_Z16, P2_PSM_Z16S
};

p2DmaTag p2UploadDmaTag = { 1, 0, 0, P2_DMA_TAG_CNT };
p2DmaTag p2UploadImageRef = { 0, 0, 0, P2_DMA_TAG_REF };
p2GifTag p2UploadGifTag = { 0, 1, 0, 0, 0, 0, 2 };
int p2UploadRegisters[] = { P2_GS_BITBLTBUF, P2_GS_TRXPOS, P2_GS_TRXREG, P2_GS_TRXDIR };

/* The register lists p2UploadGsRegisters sends to set up a copy by sprites, and to draw one sprite corner. */
int p2CopySetupRegisters[9] = {
    P2_GS_PRIM, P2_GS_PRMODE, P2_GS_XYOFFSET_1, P2_GS_TEX0_1, P2_GS_TEST_1, P2_GS_ZBUF_1,
    P2_GS_FRAME_1, P2_GS_SCISSOR_1, P2_GS_TEXFLUSH
};
int p2CopySpriteRegisters[2] = { P2_GS_UV, P2_GS_XYZ2 };

/* The register lists p2UploadGsRegisters sends for a screen copy, a texture copy, a render target
 * (context 1 then context 2) and its restore. */
int p2ScreenCopyRegisters[4] = { P2_GS_BITBLTBUF, P2_GS_TRXPOS, P2_GS_TRXREG, P2_GS_TRXDIR };

int p2TextureCopyRegisters[4] = { P2_GS_BITBLTBUF, P2_GS_TRXPOS, P2_GS_TRXREG, P2_GS_TRXDIR };

int p2RenderTargetRegisterList[4] = { P2_GS_FRAME_1, P2_GS_XYOFFSET_1, P2_GS_SCANMSK, P2_GS_ZBUF_1 };
int p2RenderTargetContext2RegisterList[3] = { P2_GS_FRAME_2, P2_GS_XYOFFSET_2, P2_GS_ZBUF_2 };

int p2RestoreTargetRegisters[4] = { P2_GS_FRAME_1, P2_GS_XYOFFSET_1, P2_GS_SCANMSK, P2_GS_ZBUF_1 };
int p2RestoreTargetContext2Registers[3] = { P2_GS_FRAME_2, P2_GS_XYOFFSET_2, P2_GS_ZBUF_2 };

int p2TextureCombineMode[P2_PROGRAM_COUNT];

/* The VRAM block range textures are placed in. */
int p2TextureMemoryEnd;
long long p2StatTextureBinds;
long long p2StatTextureMemoryUsed;
int p2TextureMemoryBase;
int p2TextureFunction[P2_PROGRAM_COUNT];
int p2TextureLoadFailures;
P2Texture *p2FreeTextures;

/* The VRAM block list, in address order, and where the next search for space starts. */
P2Texture *p2TextureBlocks;
P2Texture *p2TextureSearchStart;
P2Texture *p2TextureStages[17];

/* The stages p2MarkTextureStage has marked this frame. */
unsigned int p2TextureStageMask;

/* 1: a texture that has to wait for VRAM waits for the GS to finish drawing, else for the DMA. */
int p2TextureWaitMode;

/* FRAME, ZBUF and SCANMSK of the display, saved by the first p2SetRenderTarget. */
int p2SavedFrame;
int p2SavedZbuf;
long long p2SavedScanmsk;

void p2SetTextureCombineMode(int mode) {
    int idx = p2CurrentProgram * 4;
    *(int *)((char *)p2TextureCombineMode + idx) = mode;
    long long bitsCleared = p2CurrentPassState.combineBits & ~((long long)0xF << idx);
    p2CurrentPassState.combineBits = bitsCleared;
    int bits = ((mode * 2) | ((*(unsigned int *)((char *)p2ProgramFlags + idx) >> 0xA) & 1)) & 0xF;
    p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT | P2_DIRTY_PASSES;
    long long bitsWide = bits;
    p2CurrentPassState.combineBits = bitsCleared | (bitsWide << idx);
}

int p2GetTextureHeight(P2Texture *texture)
{
    return texture->height;
}

P2Texture *p2AllocTextureRecord(void) {
    if (p2FreeTextures == 0) {
        p2GrowPool(0xA, &p2FreeTextures);
    }
    P2Texture *texture = p2FreeTextures;
    p2FreeTextures = texture->next;
    texture->state = P2_TEXTURE_FREE;
    texture->drawSequence = 0;
    texture->uploadSequence = 0;
    texture->detached = 0;
    texture->palette = 0;
    texture->chain = 0;
    texture->clut = 0;
    texture->used = 0;
    texture->chainCount = 0;
    return texture;
}

static void p2FreeTextureRecord(P2Texture *texture) {
    texture->state = P2_TEXTURE_FREE;
    texture->drawSequence = 0;
    texture->uploadSequence = 0;
    texture->next = p2FreeTextures;
    texture->prev = 0;
    p2FreeTextures = texture;
}

void p2InitTextures(void) {
    unsigned int i = 0;
    p2FreeTextures = 0;
    p2TextureMemoryEnd = 0x4000;
    do {
        p2TextureStages[i] = 0;
        i += 1;
    } while (i < 0x11U);
    p2TextureStageMask = 0;
    p2GrowPool(0xA, &p2FreeTextures);
    P2Texture *head = p2AllocTextureRecord();
    p2TextureBlocks = head;
    head->next = 0;
    p2TextureBlocks->prev = 0;
    p2GetTextureBase(&head->address);
    head->blocks = p2TextureMemoryEnd - head->address;
    p2TextureSearchStart = p2TextureBlocks;
    p2TextureMemoryBase = head->address;
    if (p2FirstOpen != 0) {
        p2RegisterPredicateName(textureLoadedPredicate, "textureLoadedPredicate");
        p2RegisterPredicateName(textureDeferredPredicate, "textureDeferredPredicate");
    }
    unsigned int j = 0;
    do {
        p2TextureFunction[j] = 0;
        j += 1;
    } while (j < 0x10U);
    p2SetTextureAlpha(0, 0x80, 0);
}

void p2TextureUploadDone(void *arg) {
    P2Texture *texture = (P2Texture *)arg;
    if (texture->state == P2_TEXTURE_FENCED && p2DmaSequenceLastCompleted(1, texture->drawSequence) != 0) {
        texture->state = P2_TEXTURE_DRAWN;
    }
}

void p2TextureLoadDone(void *arg)
{
    P2Texture *texture = (P2Texture *)arg;
    const P2Texture *view = texture;

    if (view->state == P2_TEXTURE_LOADING)
        texture->state = P2_TEXTURE_RESIDENT;
}

void p2SetTexture(P2Texture *texture) {
    if (texture == 0) return;
    if (texture->clut != 0) {
        p2SetClut(texture->clut);
        return;
    }
    p2StatTextureBinds++;
    p2CurrentGsRegisters->texa.field.ta0 = texture->texAlpha;
    if (texture->source != P2_TEXTURE_SOURCE_IMAGE) {
        if (texture->source == P2_TEXTURE_SOURCE_FRONT) {
            texture->address = p2Display.drawBuffer ? 0 : p2Display.secondBufferPage;
        }
        if (texture->source == P2_TEXTURE_SOURCE_BACK) {
            texture->address = p2Display.drawBuffer ? p2Display.secondBufferPage : 0;
        }
        if (texture->source == P2_TEXTURE_SOURCE_DEPTH) {
            texture->address = p2Display.secondBufferPage * 2;
        }
        texture->address = texture->address << 5;
    }
    if (p2CurrentProgram == 0) {
        p2CurrentGsRegisters->tex0[0].field.tbp0 = texture->address;
        p2CurrentGsRegisters->tex0[0].field.tbw = texture->tex0.field.tbw;
        p2CurrentGsRegisters->tex0[0].field.psm = texture->tex0.field.psm;
        p2CurrentGsRegisters->tex0[0].field.tw = texture->tex0.field.tw;
        p2CurrentGsRegisters->tex0[0].field.th = texture->tex0.field.th;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEX0_1) | P2_GS_BIT(P2_GS_TEXA) | P2_GS_BIT(P2_GS_TEXFLUSH);
    } else {
        p2CurrentGsRegisters->tex0[1].field.tbp0 = texture->address;
        p2CurrentGsRegisters->tex0[1].field.tbw = texture->tex0.field.tbw;
        p2CurrentGsRegisters->tex0[1].field.psm = texture->tex0.field.psm;
        p2CurrentGsRegisters->tex0[1].field.tw = texture->tex0.field.tw;
        p2CurrentGsRegisters->tex0[1].field.th = texture->tex0.field.th;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEX0_2) | P2_GS_BIT(P2_GS_TEXA) | P2_GS_BIT(P2_GS_TEXFLUSH);
        if (p2CurrentProgram == 1 && texture->source == P2_TEXTURE_SOURCE_IMAGE) p2UploadTex0Context2();
    }
}

/* Writes the mipmap levels of the current texture into the MIPTBP registers of the current
 * program's context, up to the first level smaller than 8 texels when the filter samples mipmaps. */
void p2SetTextureMipmapLevels(P2Texture **levels, int palettedStages) {
    int last;
    int limit;
    int base;
    int i;

    last = 0;
    limit = 6;
    if (p2CurrentGsRegisters->tex1[0].field.mmin == 4 || p2CurrentGsRegisters->tex1[0].field.mmin == 5) {
        for (i = 0; i < 6; i++) {
            /* matching construct: the level pointer is tested as a signed value (blez); `!= 0` gives beqz */
            if ((int)levels[i] > 0 && (levels[i]->width < 8 || levels[i]->height < 8)) {
                limit = i;
                break;
            }
        }
    }
    for (i = 0; i < limit; i++) {
        P2Texture *level = levels[i];
        if (level == 0 || level->state == P2_TEXTURE_UNPLACED) {
            break;
        }
        last = i;
        base = level->address;
        int width = level->width;
        switch (i) {
        case 0:
            if (p2CurrentProgram == 0) {
                p2CurrentGsRegisters->miptbp1[0].field.tbp1 = base;
                p2CurrentGsRegisters->miptbp1[0].field.tbw1 = (width + 63) / 64;
            } else {
                p2CurrentGsRegisters->miptbp1[1].field.tbp1 = base;
                p2CurrentGsRegisters->miptbp1[1].field.tbw1 = (width + 63) / 64;
            }
            break;
        case 1:
            if (p2CurrentProgram == 0) {
                p2CurrentGsRegisters->miptbp1[0].field.tbp2 = base;
                p2CurrentGsRegisters->miptbp1[0].field.tbw2 = (width + 63) / 64;
            } else {
                p2CurrentGsRegisters->miptbp1[1].field.tbp2 = base;
                p2CurrentGsRegisters->miptbp1[1].field.tbw2 = (width + 63) / 64;
            }
            break;
        case 2:
            if (p2CurrentProgram == 0) {
                p2CurrentGsRegisters->miptbp1[0].field.tbp3 = base;
                p2CurrentGsRegisters->miptbp1[0].field.tbw3 = (width + 63) / 64;
            } else {
                p2CurrentGsRegisters->miptbp1[1].field.tbp3 = base;
                p2CurrentGsRegisters->miptbp1[1].field.tbw3 = (width + 63) / 64;
            }
            break;
        case 3:
            if (p2CurrentProgram == 0) {
                p2CurrentGsRegisters->miptbp2[0].field.tbp1 = base;
                p2CurrentGsRegisters->miptbp2[0].field.tbw1 = (width + 63) / 64;
            } else {
                p2CurrentGsRegisters->miptbp2[1].field.tbp1 = base;
                p2CurrentGsRegisters->miptbp2[1].field.tbw1 = (width + 63) / 64;
            }
            break;
        case 4:
            if (p2CurrentProgram == 0) {
                p2CurrentGsRegisters->miptbp2[0].field.tbp2 = base;
                p2CurrentGsRegisters->miptbp2[0].field.tbw2 = (width + 63) / 64;
            } else {
                p2CurrentGsRegisters->miptbp2[1].field.tbp2 = base;
                p2CurrentGsRegisters->miptbp2[1].field.tbw2 = (width + 63) / 64;
            }
            break;
        case 5:
            if (p2CurrentProgram == 0) {
                p2CurrentGsRegisters->miptbp2[0].field.tbp3 = base;
                p2CurrentGsRegisters->miptbp2[0].field.tbw3 = (width + 63) / 64;
            } else {
                p2CurrentGsRegisters->miptbp2[1].field.tbp3 = base;
                p2CurrentGsRegisters->miptbp2[1].field.tbw3 = (width + 63) / 64;
            }
            break;
        }
    }
    if (p2CurrentProgram == 0) {
        p2CurrentGsRegisters->tex1[0].field.mxl = last + 1;
        p2CurrentGsRegisters->tex1[0].field.mtba = 0;
    } else {
        p2CurrentGsRegisters->tex1[1].field.mxl = last + 1;
        p2CurrentGsRegisters->tex1[1].field.mtba = 0;
    }
    p2CurrentGsRegisters->texflush = 0;
    if (p2CurrentProgram == 0) {
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEX1_1) | P2_GS_BIT(P2_GS_MIPTBP1_1) | P2_GS_BIT(P2_GS_MIPTBP2_1) | P2_GS_BIT(P2_GS_TEXFLUSH);
    } else {
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEX1_2) | P2_GS_BIT(P2_GS_MIPTBP1_2) | P2_GS_BIT(P2_GS_MIPTBP2_2) | P2_GS_BIT(P2_GS_TEXFLUSH);
    }
}

void p2SetProgramTextureFunction(int function) {
    int shift = p2CurrentProgram * 2;
    p2CurrentPassState.texture.functions &= ~(3 << shift);
    p2CurrentPassState.texture.functions |= (function & 3) << shift;
}

void p2SetTextureFunction(int function) {
    p2SetProgramTextureFunction(function);
    if (p2CurrentProgram == 0) {
        p2TextureFunction[p2CurrentProgram] = function;
        p2CurrentGsRegisters->tex0[0].field.tfx = function;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEX0_1);
    } else {
        p2TextureFunction[p2CurrentProgram] = function;
        p2CurrentGsRegisters->tex0[1].field.tfx = function;
        int dirty = p2DirtyFlags | P2_DIRTY_GS_REGISTERS;
        long long dirtyRegisters = p2GsDirtyRegisters | P2_GS_BIT(P2_GS_TEX0_2);
        p2DirtyFlags = dirty;
        p2GsDirtyRegisters = dirtyRegisters;
        if (p2CurrentProgram == 1) {
            p2UploadTex0Context2();
        }
    }
    p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT;
}

void p2SetTextureFunctionAndAlpha(int function, int alpha) {
    p2SetProgramTextureFunction(function);
    if (p2CurrentProgram == 0) {
        p2TextureFunction[p2CurrentProgram] = function;
        p2CurrentGsRegisters->tex0[0].field.tfx = function;
        p2CurrentGsRegisters->tex0[0].field.tcc = alpha;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEX0_1);
    } else {
        p2TextureFunction[p2CurrentProgram] = function;
        p2CurrentGsRegisters->tex0[1].field.tfx = function;
        p2CurrentGsRegisters->tex0[1].field.tcc = alpha;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEX0_2);
        if (p2CurrentProgram == 1) {
            p2UploadTex0Context2();
        }
    }
    p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT;
}

void p2SetTextureClamp(int wms, int wmt, int minu, int maxu, int minv, int maxv, int alpha) {
    p2GsClamp *clamp;
    if (p2CurrentProgram == 0) {
        p2CurrentGsRegisters->tex0[0].field.tcc = alpha;
        p2CurrentGsRegisters->clamp[0].field.wms = wms;
        p2CurrentGsRegisters->clamp[0].field.wmt = wmt;
        p2CurrentGsRegisters->clamp[0].field.minu = minu;
        clamp = &p2CurrentGsRegisters->clamp[0];
        clamp->field.maxu = maxu;
        clamp->field.minv = minv;
        clamp->field.maxv = maxv;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEX0_1) | P2_GS_BIT(P2_GS_CLAMP_1);
    } else {
        p2CurrentGsRegisters->tex0[1].field.tcc = alpha;
        p2CurrentGsRegisters->clamp[1].field.wms = wms;
        p2CurrentGsRegisters->clamp[1].field.wmt = wmt;
        p2CurrentGsRegisters->clamp[1].field.minu = minu;
        clamp = &p2CurrentGsRegisters->clamp[1];
        clamp->field.maxu = maxu;
        clamp->field.minv = minv;
        clamp->field.maxv = maxv;
        int dirty = p2DirtyFlags | P2_DIRTY_GS_REGISTERS;
        long long dirtyRegisters = p2GsDirtyRegisters | P2_GS_BIT(P2_GS_TEX0_2) | P2_GS_BIT(P2_GS_CLAMP_2);
        p2DirtyFlags = dirty;
        p2GsDirtyRegisters = dirtyRegisters;
        if (p2CurrentProgram == 1) {
            p2UploadTex0Context2();
        }
    }
}

void p2SetTextureFilter(int magnify, int minify) {
    if (p2CurrentProgram == 0) {
        p2CurrentGsRegisters->tex1[0].field.mmag = magnify;
        p2CurrentGsRegisters->tex1[0].field.mmin = minify;
        if (p2CurrentGsRegisters->tex1[0].field.mmin == 1 || p2CurrentGsRegisters->tex1[0].field.mmin == 0) {
            p2CurrentGsRegisters->tex1[0].field.mxl = 0;
        }
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEX1_1);
    } else {
        p2CurrentGsRegisters->tex1[1].field.mmag = magnify;
        p2CurrentGsRegisters->tex1[1].field.mmin = minify;
        if (p2CurrentGsRegisters->tex1[1].field.mmin == 1 || p2CurrentGsRegisters->tex1[1].field.mmin == 0) {
            p2CurrentGsRegisters->tex1[1].field.mxl = 0;
        }
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEX1_2);
    }
}

void p2SetTextureLod(int lcm, int l, int k) {
    if (p2CurrentProgram == 0) {
        p2CurrentGsRegisters->tex1[0].field.lcm = lcm;
        p2CurrentGsRegisters->tex1[0].field.l = l;
        p2CurrentGsRegisters->tex1[0].field.k = k;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEX1_1);
    } else {
        p2CurrentGsRegisters->tex1[1].field.lcm = lcm;
        p2CurrentGsRegisters->tex1[1].field.l = l;
        p2CurrentGsRegisters->tex1[1].field.k = k;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEX1_2);
    }
}

void p2SetTextureAlpha(char alpha0, unsigned char alpha1, int expandAlpha) {
    p2CurrentGsRegisters->texa.field.ta0 = alpha0;
    p2CurrentGsRegisters->texa.field.ta1 = alpha1;
    p2CurrentGsRegisters->texa.field.aem = expandAlpha;
    p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
    p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEXA);
}

void p2UploadTextures(P2Texture **list, int count) {
    int rowsLeft;
    int y;
    int maxBandHeight;

    DIntr();
    if (p2DmaPacketQueued(2, p2DmaLastPacket[P2_DMA_GIF]) != 0) {
        long long waitSequence = p2DmaCurrentPacket[P2_DMA_GIF]->waitSequence;
        if (waitSequence >= 0 && p2DmaLastPacket[P2_DMA_GIF]->waitSequence >= waitSequence && p2DmaLastPacket[P2_DMA_GIF]->cursor < p2DmaLastPacket[P2_DMA_GIF]->limit) {
            p2DmaPredicate *predicates = p2DmaCurrentPacket[P2_DMA_GIF]->predicates;
            p2DmaLastPacket[P2_DMA_GIF]->ready = 0;
            p2DmaCurrentPacket[P2_DMA_GIF]->waitSequence = -1;
            if (predicates != 0) {
                p2DmaCurrentPacket[P2_DMA_GIF]->predicates = 0;
                p2DmaCurrentPacket[P2_DMA_GIF]->lastPredicate = 0;
                predicates->next = p2DmaLastPacket[P2_DMA_GIF]->predicates;
                if (p2DmaLastPacket[P2_DMA_GIF]->predicates == 0) {
                    p2DmaLastPacket[P2_DMA_GIF]->lastPredicate = predicates;
                }
                p2DmaLastPacket[P2_DMA_GIF]->predicates = predicates;
            }
            p2DmaFreePackets[P2_DMA_GIF]++;
            p2DmaCurrentPacket[P2_DMA_GIF] = p2DmaLastPacket[P2_DMA_GIF];
            p2StatGifDmaCount--;
        }
    }
    EIntr();
    do {
        p2CurrentGsRegisters->bitbltbuf.field.dpsm = p2TextureFormatPsm[(*list)->format];
        p2CurrentGsRegisters->bitbltbuf.field.dbw = ((*list)->width + 63) / 64;
        p2CurrentGsRegisters->trxreg.field.rrw = (*list)->width;
        p2CurrentGsRegisters->trxdir.field.xdir = 0;
        P2Texture *texture = *list;
        int format = texture->format;
        int width = texture->width;
        int address = (int)texture->image;
        rowsLeft = texture->height;
        maxBandHeight = 0xfffe0 / (width * p2TextureFormatNibbles[format]);
        y = 0;
        while (rowsLeft > 0) {
            int bandHeight = rowsLeft < maxBandHeight ? rowsLeft : maxBandHeight;
            unsigned int qwc = (p2TextureFormatNibbles[format] * (width * bandHeight) + 31) >> 5;
            p2CurrentGsRegisters->bitbltbuf.field.dbp = texture->address;
            p2CurrentGsRegisters->trxpos.field.dsax = 0;
            p2CurrentGsRegisters->trxpos.field.dsay = y;
            p2CurrentGsRegisters->trxreg.field.rrh = bandHeight;
            p2UploadGsRegistersGif(4, p2UploadRegisters, 0);
            y += bandHeight;
            rowsLeft -= bandHeight;
            p2UploadGifTag.nloop = qwc;
            p2UploadImageRef.qwc = p2UploadGifTag.nloop;
            p2PacketQuad *packet = (p2PacketQuad *)p2DmaCurrentPacket[P2_DMA_GIF]->cursor;
            p2UploadImageRef.addr = address;
            packet->tag = p2UploadDmaTag;
            packet++;
            packet->gif = p2UploadGifTag;
            packet++;
            packet->tag = p2UploadImageRef;
            packet++;
            p2DmaCurrentPacket[P2_DMA_GIF]->cursor = (char *)packet;
            texture = *list;
            format = texture->format;
            width = texture->width;
            address += (p2TextureFormatImageNibbles[format] * (width * bandHeight)) >> 1;
        }
        texture->uploadSequence = p2DmaCurrentPacket[P2_DMA_GIF]->sequence;
        p2AddDmaCompletion(2, p2TextureLoadDone, *list);
        count--;
        list++;
        if (count != 0 && p2DmaCurrentPacket[P2_DMA_GIF]->cursor > p2DmaCurrentPacket[P2_DMA_GIF]->limit) {
            p2SubmitDmaPacket(2);
        }
    } while (count != 0);
    p2SubmitDmaPacket(2);
}

int p2Log2(int value) {
    int exponent;
    for (exponent = 0; (value >>= 1) != 0; exponent++) {}
    return exponent;
}

/* Copies part of the frame buffer (or, with depth set, the depth buffer) into a texture: the buffer
 * is bound as texture 1 and two sprites draw it into the texture's VRAM, flipped vertically. */
void p2DrawFramebufferToTexture(P2Texture *source, P2Texture *target, int x, int y, int width, int height, int depth) {
    int sourceWidth;
    int sourceHeight;
    int tw;
    int th;

    int antialias = (p2GetDisplayFlags() & P2_DISPLAY_ANTIALIAS) != 0;
    if (source != 0) {
        source->used = 1;
        switch (source->state) {
        case P2_TEXTURE_UNPLACED:
            if (p2AllocTextureMemory(source) == 0) return;
            source->state = P2_TEXTURE_RESIDENT;
            break;
        case P2_TEXTURE_FENCED:
        case P2_TEXTURE_RESIDENT:
        case P2_TEXTURE_DRAWN:
            source->state = P2_TEXTURE_RESIDENT;
            break;
        }
        sourceWidth = source->width;
        sourceHeight = source->height;
    } else {
        sourceWidth = antialias ? p2Display.antialiasWidth : p2Display.width;
        sourceHeight = antialias ? p2Display.antialiasHeight : p2Display.height;
    }
    target->used = 1;
    switch (target->state) {
    case P2_TEXTURE_UNPLACED:
        if (p2AllocTextureMemory(target) == 0) return;
        target->state = P2_TEXTURE_RESIDENT;
        break;
    case P2_TEXTURE_FENCED:
    case P2_TEXTURE_RESIDENT:
    case P2_TEXTURE_DRAWN:
        target->state = P2_TEXTURE_RESIDENT;
        break;
    }
    if (p2DirtyFlags & P2_DIRTY_GS_REGISTERS) {
        p2PrepareRenderState(P2_DIRTY_VU_BUFFERS | P2_DIRTY_GS_REGISTERS | P2_DIRTY_VERTEX_FORMAT);
        p2SendRenderState(P2_DIRTY_VU_BUFFERS | P2_DIRTY_GS_REGISTERS);
    }
    unsigned long long tex0 = p2CurrentGsRegisters->tex0[0].word;
    unsigned int testLow = p2CurrentGsRegisters->test[0].half[0];
    unsigned int testHigh = p2CurrentGsRegisters->test[0].half[1];
    unsigned int zbufLow = p2CurrentGsRegisters->zbuf[0].half[0];
    unsigned int zbufHigh = p2CurrentGsRegisters->zbuf[0].half[1];
    unsigned int frameLow = p2CurrentGsRegisters->frame[0].half[0];
    unsigned int frameHigh = p2CurrentGsRegisters->frame[0].half[1];
    unsigned int scissorLow = p2CurrentGsRegisters->scissor[0].half[0];
    unsigned int scissorHigh = p2CurrentGsRegisters->scissor[0].half[1];
    unsigned int prmodeLow = p2CurrentGsRegisters->prmode.half[0];
    unsigned int prmodeHigh = p2CurrentGsRegisters->prmode.half[1];
    short ofx = p2CurrentGsRegisters->xyoffset[0].field.ofx;
    short offsetUnused0 = p2CurrentGsRegisters->xyoffset[0].field.unused0;
    short ofy = p2CurrentGsRegisters->xyoffset[0].field.ofy;
    short offsetUnused1 = p2CurrentGsRegisters->xyoffset[0].field.unused1;
    for (tw = 1; tw < sourceWidth; tw <<= 1) {
    }
    for (th = 1; th < sourceHeight; th <<= 1) {
    }
    if (depth) {
        p2CurrentGsRegisters->tex0[0].field.tbp0 = p2CurrentGsRegisters->zbuf[0].field.zbp << 5;
        p2CurrentGsRegisters->tex0[0].field.psm = p2CurrentGsRegisters->zbuf[0].field.psm | 0x30;
    } else {
        p2CurrentGsRegisters->tex0[0].field.tbp0 = p2CurrentGsRegisters->frame[0].field.fbp << 5;
        p2CurrentGsRegisters->tex0[0].field.psm = p2CurrentGsRegisters->frame[0].field.psm;
    }
    p2CurrentGsRegisters->tex0[0].field.tbw = p2CurrentGsRegisters->frame[0].field.fbw;
    p2CurrentGsRegisters->tex0[0].field.tw = p2Log2(tw);
    p2CurrentGsRegisters->tex0[0].field.th = p2Log2(th);
    p2CurrentGsRegisters->tex0[0].field.tfx = 1;
    p2CurrentGsRegisters->test[0].field.ztst = 1;
    p2CurrentGsRegisters->zbuf[0].field.zmsk = 1;
    p2CurrentGsRegisters->prim.field.type = 6;
    p2CurrentGsRegisters->prmode.field.iip = 1;
    p2CurrentGsRegisters->prmode.field.tme = 1;
    p2CurrentGsRegisters->prmode.field.fge = 0;
    p2CurrentGsRegisters->prmode.field.fst = 1;
    p2CurrentGsRegisters->frame[0].field.fbp = ((target->address << 9) / 8) / 2048;
    p2CurrentGsRegisters->frame[0].field.fbw = target->width / 64;
    p2CurrentGsRegisters->frame[0].field.psm = p2TextureFormatPsm[target->format];
    p2CurrentGsRegisters->scissor[0].field.scax0 = 0;
    p2CurrentGsRegisters->scissor[0].field.scay0 = 0;
    p2CurrentGsRegisters->scissor[0].field.scax1 = target->width - 1;
    p2CurrentGsRegisters->scissor[0].field.scay1 = target->height - 1;
    p2CurrentGsRegisters->xyoffset[0].field.ofx = (2048 - (target->width >> 1)) * 16;
    p2CurrentGsRegisters->xyoffset[0].field.ofy = (2048 - (target->height >> 1)) * 16;
    p2UploadGsRegisters(9, p2CopySetupRegisters);
    p2CurrentGsRegisters->uv.field.u = x * 16;
    p2CurrentGsRegisters->uv.field.v = (sourceHeight - y) * 16;
    p2CurrentGsRegisters->xyz2.field.x = p2CurrentGsRegisters->xyoffset[0].field.ofx;
    /* matching construct: the sprite extents are held in locals; written in the sums, the two loads swap registers */
    int spriteY = target->height * 16;
    p2CurrentGsRegisters->xyz2.field.y = spriteY + p2CurrentGsRegisters->xyoffset[0].field.ofy;
    p2CurrentGsRegisters->xyz2.field.z = 0;
    p2UploadGsRegisters(2, p2CopySpriteRegisters);
    p2CurrentGsRegisters->uv.field.u = (x + width) * 16;
    p2CurrentGsRegisters->uv.field.v = (sourceHeight - (y + height)) * 16;
    int spriteX = target->width * 16;
    p2CurrentGsRegisters->xyz2.field.x = spriteX + p2CurrentGsRegisters->xyoffset[0].field.ofx;
    p2CurrentGsRegisters->xyz2.field.y = p2CurrentGsRegisters->xyoffset[0].field.ofy;
    p2CurrentGsRegisters->xyz2.field.z = 0;
    p2UploadGsRegisters(2, p2CopySpriteRegisters);
    /* matching construct: the register set is fetched again for each register restored; without the local the restore is
     * 64 bytes longer, and with the registers saved as whole structures the function is 116 bytes shorter */
    p2GsRegisterSet *registers = p2CurrentGsRegisters;
    registers->xyoffset[0].field.ofx = ofx;
    registers->xyoffset[0].field.unused0 = offsetUnused0;
    registers->xyoffset[0].field.ofy = ofy;
    registers->xyoffset[0].field.unused1 = offsetUnused1;
    registers = p2CurrentGsRegisters;
    registers->tex0[0].word = tex0;
    registers->test[0].half[0] = testLow;
    registers->test[0].half[1] = testHigh;
    registers = p2CurrentGsRegisters;
    registers->zbuf[0].half[0] = zbufLow;
    registers->zbuf[0].half[1] = zbufHigh;
    registers = p2CurrentGsRegisters;
    registers->frame[0].half[0] = frameLow;
    registers->frame[0].half[1] = frameHigh;
    registers = p2CurrentGsRegisters;
    registers->scissor[0].half[0] = scissorLow;
    registers->scissor[0].half[1] = scissorHigh;
    registers = p2CurrentGsRegisters;
    registers->prmode.half[0] = prmodeLow;
    registers->prmode.half[1] = prmodeHigh;
    p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
    p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEX0_1) | P2_GS_BIT(P2_GS_XYOFFSET_1) | P2_GS_BIT(P2_GS_PRMODE) | P2_GS_BIT(P2_GS_TEXFLUSH) | P2_GS_BIT(P2_GS_SCISSOR_1) | P2_GS_BIT(P2_GS_TEST_1) | P2_GS_BIT(P2_GS_FRAME_1) | P2_GS_BIT(P2_GS_ZBUF_1);
}

void p2CopyFramebufferToTexture(P2Texture *texture, int sourceX, int sourceY, int destinationX, int destinationY,
                                int width, int height, int fromDepth) {
    short bufferWidth;
    short bufferHeight;
    int framePsm = p2CurrentGsRegisters->frame[0].field.psm;
    int antialiased = (p2GetDisplayFlags() & 2) != 0;
    texture->used = 1;
    switch (texture->state) {
    case P2_TEXTURE_UNPLACED:
        if (p2AllocTextureMemory(texture) == 0) return;
        texture->state = P2_TEXTURE_RESIDENT;
        break;
    case P2_TEXTURE_FENCED:
    case P2_TEXTURE_RESIDENT:
    case P2_TEXTURE_DRAWN:
        texture->state = P2_TEXTURE_RESIDENT;
        break;
    }
    p2CurrentGsRegisters->bitbltbuf.field.dpsm = p2TextureFormatPsm[texture->format];
    p2CurrentGsRegisters->bitbltbuf.field.dbp = texture->address;
    p2CurrentGsRegisters->bitbltbuf.field.dbw = (texture->width + 63) / 64;
    p2CurrentGsRegisters->bitbltbuf.field.spsm = framePsm;
    if (fromDepth != 0) {
        p2CurrentGsRegisters->bitbltbuf.field.sbp = p2CurrentGsRegisters->zbuf[0].field.zbp << 5;
    } else {
        p2CurrentGsRegisters->bitbltbuf.field.sbp = (p2Display.drawBuffer != 0 && !antialiased) ? (p2Display.width * p2Display.height) / 64 : 0;
    }
    if (antialiased != 0) bufferWidth = p2Display.antialiasWidth; else bufferWidth = p2Display.width;
    p2CurrentGsRegisters->bitbltbuf.field.sbw = bufferWidth / 64;
    p2CurrentGsRegisters->trxpos.field.dsax = destinationX;
    p2CurrentGsRegisters->trxpos.field.dsay = destinationY;
    p2CurrentGsRegisters->trxpos.field.ssax = sourceX;
    if (antialiased != 0) bufferHeight = p2Display.antialiasHeight; else bufferHeight = p2Display.height;
    p2CurrentGsRegisters->trxpos.field.ssay = bufferHeight - (height + sourceY);
    p2CurrentGsRegisters->trxpos.field.dir = 0;
    p2CurrentGsRegisters->trxreg.field.rrw = width;
    p2CurrentGsRegisters->trxreg.field.rrh = height;
    p2CurrentGsRegisters->trxdir.field.xdir = 2;
    p2UploadGsRegisters(4, p2ScreenCopyRegisters);
}

/* matching construct: the records arrive as void * and are copied to typed locals, which keeps retail's registers */
void p2CopyTexture(void *source, int sourceX, int sourceY, void *destination, int destinationX,
                   int destinationY, int width, int height) {
    int xdir = sourceX < destinationX;
    int ydir = sourceY < destinationY;
    P2Texture *dst = (P2Texture *)destination;
    P2Texture *src = (P2Texture *)source;
    dst->used = 1;
    switch (dst->state) {
    case P2_TEXTURE_UNPLACED:
        if (p2AllocTextureMemory(dst) == 0) return;
        dst->state = P2_TEXTURE_RESIDENT;
        break;
    case P2_TEXTURE_FENCED:
    case P2_TEXTURE_RESIDENT:
    case P2_TEXTURE_DRAWN:
        dst->state = P2_TEXTURE_RESIDENT;
        break;
    }
    src->used = 1;
    switch (src->state) {
    case P2_TEXTURE_UNPLACED:
        if (p2AllocTextureMemory(src) == 0) return;
        src->state = P2_TEXTURE_RESIDENT;
        break;
    case P2_TEXTURE_FENCED:
    case P2_TEXTURE_RESIDENT:
    case P2_TEXTURE_DRAWN:
        src->state = P2_TEXTURE_RESIDENT;
        break;
    }
    p2CurrentGsRegisters->bitbltbuf.field.spsm = p2TextureFormatPsm[src->format];
    p2CurrentGsRegisters->bitbltbuf.field.sbp = src->address;
    p2CurrentGsRegisters->bitbltbuf.field.sbw = (src->width + 63) / 64;
    p2CurrentGsRegisters->bitbltbuf.field.dpsm = p2TextureFormatPsm[dst->format];
    p2CurrentGsRegisters->bitbltbuf.field.dbp = dst->address;
    p2CurrentGsRegisters->bitbltbuf.field.dbw = (dst->width + 63) / 64;
    p2CurrentGsRegisters->trxpos.field.dsax = destinationX;
    p2CurrentGsRegisters->trxpos.field.dsay = destinationY;
    p2CurrentGsRegisters->trxpos.field.ssax = sourceX;
    p2CurrentGsRegisters->trxpos.field.ssay = sourceY;
    p2CurrentGsRegisters->trxpos.field.dir = (xdir << 1) + ydir;
    p2CurrentGsRegisters->trxreg.field.rrw = width;
    p2CurrentGsRegisters->trxreg.field.rrh = height;
    p2CurrentGsRegisters->trxdir.field.xdir = 2;
    p2UploadGsRegisters(4, p2TextureCopyRegisters);
}

int p2SetRenderTarget(P2Texture *colour, P2Texture *depth) {
    int multipass = (p2ProgramFlags[p2CurrentProgram] >> 0x17) & 1;
    colour->used = 1;
    switch (colour->state) {
    case P2_TEXTURE_UNPLACED:
        if (p2AllocTextureMemory(colour) == 0) return 0;
        colour->state = P2_TEXTURE_RESIDENT;
        if (depth != 0) {
            depth->used = 1;
            if (p2AllocTextureMemory(depth) == 0) return 0;
            depth->state = P2_TEXTURE_RESIDENT;
        }
        break;
    case P2_TEXTURE_FENCED:
    case P2_TEXTURE_RESIDENT:
    case P2_TEXTURE_DRAWN:
        colour->state = P2_TEXTURE_RESIDENT;
        break;
    default:
        return 0;
    }
    p2CurrentGsRegisters->xyoffset[0].field.ofx = (0x800 - (colour->width >> 1)) * 0x10;
    p2CurrentGsRegisters->xyoffset[0].field.ofy = (0x800 - (colour->height >> 1)) * 0x10;
    if (p2Display.renderTarget == -1) {
        p2Display.renderTarget = (int)colour;
        p2SavedFrame = p2CurrentGsRegisters->frame[0].half[0];
        p2SavedZbuf = p2CurrentGsRegisters->zbuf[0].half[0];
        p2SavedScanmsk = p2CurrentGsRegisters->scanmsk.word;
    }
    if (depth != 0) {
        p2DepthTarget = (int)depth;
        p2CurrentGsRegisters->zbuf[0].field.zbp = ((depth->address << 9) / 8) / 2048;
        if (depth->format == 12 && colour->format == 3) {
            depth->format = 11;
            colour->format = 2;
            colour->tex0.field.psm = p2TextureFormatPsm[2];
        }
        p2CurrentGsRegisters->zbuf[0].field.psm = p2TextureFormatPsm[depth->format] & 0xF;
    } else {
        p2DepthTarget = -1;
    }
    p2CurrentGsRegisters->frame[0].field.fbp = ((colour->address << 9) / 8) / 2048;
    p2CurrentGsRegisters->frame[0].field.fbw = (unsigned int)colour->width >> 6;
    p2CurrentGsRegisters->frame[0].field.psm = p2TextureFormatPsm[colour->format];
    p2CurrentGsRegisters->scanmsk.field.msk = 0;
    if (multipass != 0) {
        p2GsRegisterSet *registers = p2CurrentGsRegisters;
        registers->frame[1].word = registers->frame[0].word;
        registers->xyoffset[1].word = registers->xyoffset[0].word;
        registers->zbuf[1].word = registers->zbuf[0].word;
        p2UploadGsRegisters(3, p2RenderTargetContext2RegisterList);
    }
    p2UploadGsRegisters(4, p2RenderTargetRegisterList);
    return 1;
}

void p2RestoreRenderTarget(void) {
    int multipass = (p2ProgramFlags[p2CurrentProgram] >> 0x17) & 1;
    int antialiased = (p2GetDisplayFlags() & 2) != 0;
    if (p2Display.renderTarget != -1) {
        short size;
        p2CurrentGsRegisters->frame[0].half[0] = p2SavedFrame;
        p2CurrentGsRegisters->zbuf[0].half[0] = p2SavedZbuf;
        p2GsRegisterSet *registers = p2CurrentGsRegisters;
        registers->scanmsk.word = p2SavedScanmsk;
        if (antialiased != 0) size = p2Display.antialiasWidth; else size = p2Display.width;
        registers->xyoffset[0].field.ofx = (0x800 - (size >> 1)) * 0x10;
        if (antialiased != 0) size = p2Display.antialiasHeight; else size = p2Display.height;
        p2CurrentGsRegisters->xyoffset[0].field.ofy = (0x800 - (size >> 1)) * 0x10;
        if (multipass != 0) {
            registers = p2CurrentGsRegisters;
            registers->frame[1].word = registers->frame[0].word;
            registers->xyoffset[1].word = registers->xyoffset[0].word;
            registers->zbuf[1].word = registers->zbuf[0].word;
            p2UploadGsRegisters(3, p2RestoreTargetContext2Registers);
        }
        p2UploadGsRegisters(4, p2RestoreTargetRegisters);
        p2Display.renderTarget = -1;
        p2DepthTarget = -1;
    }
}

long long p2GetTextureUploadSequence(P2Texture *texture) {
    return texture->uploadSequence;
}

void p2PlaceTextureBlock(P2Texture *texture, P2Texture *block, int address) {
    long long blockState;
    int end;
    P2Texture *below;
    P2Texture *split;
    int span;
    P2Texture *above;
    long long state;
    blockState = block->state;
    while (address != block->address) {
        unsigned short blocks = block->blocks;
        below = block->prev;
        int covered = address >= block->address + blocks;
        if (below != 0 && below->state == P2_TEXTURE_FREE) {
            if (covered != 0) {
                below->blocks += blocks;
            } else {
                below->blocks += ((address - block->address) & 0xFFFF);
            }
        } else {
            split = p2AllocTextureRecord();
            split->address = block->address;
            split->next = block;
            split->prev = block->prev;
            block->prev = split;
            if (below != 0) {
                below->next = split;
            } else {
                p2TextureBlocks = split;
            }
            if (covered != 0) {
                split->blocks = block->blocks;
            } else {
                { int length = address - block->address; split->blocks = length; }
            }
        }
        if (covered != 0) {
            P2Texture *prev = block->prev;
            P2Texture *next = block->next;
            if (prev != 0) {
                prev->next = next;
            }
            if (next != 0) {
                next->prev = block->prev;
            }
            block->next = 0;
            block->prev = 0;
            state = block->state;
            block->state = P2_TEXTURE_UNPLACED;
            block->address = -1;
            if (blockState == 0) {
                p2FreeTextureRecord(block);
            } else {
                block->detached = 1;
            }
            block = next;
            blockState = next->state;
        } else {
            block->blocks -= ((address - block->address) & 0xFFFF);
            block->address = address;
        }
    }
    span = block->blocks;
    goto reload;
    while (!!above && (address + texture->blocks) > (block->address + span)) {
        unsigned short aboveBlocks;
        state = above->state;
        aboveBlocks = above->blocks;
        block->next = above->next;
        span += aboveBlocks;
        if (above->next != 0) {
            above->next->prev = block;
        }
        above->next = 0;
        above->prev = 0;
        above->state = P2_TEXTURE_UNPLACED;
        above->address = -1;
        if (state == 0) {
            p2FreeTextureRecord(above);
        } else {
            above->detached = 1;
        }
    reload:
        above = block->next;
    }
    int blockEnd = block->address + span;
    end = address + texture->blocks;
    if (end < blockEnd) {
        if (above != 0 && above->state == P2_TEXTURE_FREE) {
            above->blocks += ((blockEnd - end) & 0xFFFF);
            above->address = address + texture->blocks;
        } else {
            split = p2AllocTextureRecord();
            split->address = address + texture->blocks;
            { int length = span - texture->blocks; split->blocks = length; }
            split->next = above;
            split->prev = block;
            block->next = split;
            if (above != 0) {
                above->prev = split;
            }
        }
    }
    texture->address = address;
    texture->next = block->next;
    texture->prev = block->prev;
    if (block->prev != 0) {
        block->prev->next = texture;
    }
    if (block->next != 0) {
        block->next->prev = texture;
    }
    if (p2TextureBlocks == block) {
        p2TextureBlocks = texture;
    }
    state = block->state;
    block->next = 0;
    block->prev = 0;
    block->state = P2_TEXTURE_UNPLACED;
    block->address = -1;
    if (state == 0) {
        p2FreeTextureRecord(block);
        return;
    }
    block->detached = 1;
}

/* A record's state, read again each time: the DMA completion handlers change it. */
static inline int p2ReadTextureState(P2Texture *texture) {
    return ((volatile P2TextureFlags *)&texture->flags)->state;
}

P2Texture *p2FindTextureSpace(P2Texture *texture, int *address, int fenced, long long *drawSequence) {
    P2Texture *stop;
    int pass;
    long long latest;
    P2Texture *next;
    int end;

    stop = 0;
    P2Texture *block = p2TextureSearchStart;
    latest = 0;
    pass = 0;
    while (pass < 2) {
        while (block != stop) {
            if (block->used == 0 && (p2ReadTextureState(block) == P2_TEXTURE_DRAWN || p2ReadTextureState(block) == P2_TEXTURE_FREE || (fenced == 0 && p2ReadTextureState(block) == P2_TEXTURE_FENCED))) {
                int start = block->address;
                int spanEnd = start + block->blocks;
                int alignMask = texture->alignMask;
                end = (start + alignMask) & ~alignMask;
                next = block->next;
                latest = block->drawSequence;
                while (!!next && next->used == 0 && (p2ReadTextureState(next) == P2_TEXTURE_DRAWN || p2ReadTextureState(next) == P2_TEXTURE_FREE || (fenced == 0 && p2ReadTextureState(next) == P2_TEXTURE_FENCED)) && spanEnd < end + texture->blocks) {
                    if (latest < next->drawSequence) {
                        latest = next->drawSequence;
                    }
                    spanEnd += next->blocks;
                    next = next->next;
                }
                if (spanEnd >= end + texture->blocks) {
                    *address = end;
                    break;
                }
            }
            block = block->next;
        }
        if (*address != -1) {
            break;
        }
        pass++;
        block = p2TextureBlocks;
        stop = p2TextureSearchStart;
    }
    if (drawSequence != 0) {
        *drawSequence = latest;
    }
    return block;
}

int p2AllocTextureMemory(P2Texture *texture) {
    int address = -1;
    P2Texture *block = p2FindTextureSpace(texture, &address, 1, 0);
    if (address >= 0) {
        p2PlaceTextureBlock(texture, block, address);
    } else {
        long long drawn;
        block = p2FindTextureSpace(texture, &address, 0, &drawn);
        if (address >= 0) {
            if (p2TextureWaitMode == 1) {
                p2AddFinishFunc(p2RecordFinishedSequence, 0);
                drawn = p2DmaCurrentPacket[P2_DMA_VIF1]->sequence;
                p2SubmitDmaPacket(1);
                p2PlaceTextureBlock(texture, block, address);
                p2AddDmaPredicate(2, p2SequenceFinishedPredicate, drawn);
            } else {
                p2DmaPacket *packet = p2DmaCurrentPacket[P2_DMA_VIF1];
                if (packet->sequence == drawn || packet->chain == packet->cursor) {
                    packet->restartProgram = 1;
                }
                p2SubmitDmaPacket(1);
                p2PlaceTextureBlock(texture, block, address);
                p2AddDmaPredicate(2, textureDeferredPredicate, drawn);
            }
            long long *wait = &p2DmaCurrentPacket[P2_DMA_GIF]->waitSequence;
            if (*wait < drawn) {
                *wait = drawn;
            }
        }
    }
    if (address >= 0) {
        texture->state = P2_TEXTURE_LOADING;
        texture->uploadSequence = 0;
        texture->drawSequence = 0;
        p2TextureSearchStart = texture->next;
        if (p2TextureSearchStart == 0) {
            p2TextureSearchStart = p2TextureBlocks;
        }
    }
    return !(address == -1);
}

static inline int p2TextureState(const P2Texture *texture) {
    return texture->state;
}

/* The state of a texture that may be absent: an absent one counts as free. */
static inline int p2TextureStateOrFree(const P2Texture *texture) {
    return texture != 0 ? texture->state : P2_TEXTURE_FREE;
}

static inline void p2FenceTextureRecord(P2Texture *texture) {
    texture->state = P2_TEXTURE_FENCED;
    texture->drawSequence = p2DmaCurrentPacket[P2_DMA_VIF1]->sequence;
    p2AddDmaCompletion(1, &p2TextureUploadDone, texture);
}

void p2FenceTexture(P2Texture *texture) {
    int records = (texture->palette != 0) + 1;
    P2Texture *level = texture->chain;
    int completions = texture->chainCount + records;
    if (texture->used == 0) {
        p2ReserveDmaCompletions(completions);
        DIntr();
        p2FenceTextureRecord(texture);
        P2Texture *palette = texture->palette;
        if (palette != 0) {
            palette->state = P2_TEXTURE_FENCED;
            texture->palette->drawSequence = p2DmaCurrentPacket[P2_DMA_VIF1]->sequence;
            p2AddDmaCompletion(1, &p2TextureUploadDone, texture->palette);
        }
        while (level != 0) {
            if (p2TextureState(level) != P2_TEXTURE_UNPLACED) {
                p2FenceTextureRecord(level);
            }
            level = level->chain;
        }
        EIntr();
    }
}

/* Reads a stage mask through a pointer that cannot change it. */
static inline int p2ReadStages(const int *stages) {
    return *stages;
}

/* A program without a palette clears its bit of p2CurrentPassState.paletted.stages. */
static inline void p2ClearPalettedStage(int program) {
    if (program == 0) {
        p2CurrentPassState.paletted.stages &= ~1;
    } else if (program == 1) {
        p2CurrentPassState.paletted.stages &= ~2;
    }
}

/* Binds the texture of every level in `list` (pointers to the texture, then its palette, then the
 * rest of its chain) to program `program`: fences what the program had bound, uploads the levels
 * that are not in VRAM, selects the texture and makes the draws wait for the uploads. Returns 0
 * when a level found no VRAM. */
int p2BindTexture(void *list, int program, int deferred) {
    P2Texture **textures = (P2Texture **)list;
    int uploadCount;
    int count;
    int sequence;
    int i;
    P2Texture *palette;
    int j;
    P2Texture *uploads[8];

    int result = 1;
    P2Texture **slot = &p2TextureStages[program];
    P2Texture *bound = *slot;
    uploadCount = 0;
    int state = p2TextureStateOrFree(bound);
    count = textures[0]->chainCount + ((textures[0]->palette != 0) + 1);
    if (bound != 0 && bound != textures[0] &&
        (state == P2_TEXTURE_STALE || state == P2_TEXTURE_RESIDENT || state == P2_TEXTURE_LOADING)) {
        {
            if (count == 1 && textures[0]->clut != 0) {
                palette = bound->palette;
                state = p2TextureStateOrFree(palette);
                if (palette != 0 && palette != textures[0] &&
                    (state == P2_TEXTURE_RESIDENT || state == P2_TEXTURE_LOADING)) {
                    p2FenceTexture(palette);
                }
            } else {
                p2FenceTexture(bound);
                p2TextureStageMask &= ~(1 << program);
                unsigned int stages = p2TextureStageMask;
                int stage = 0;
                while (stages != 0) {
                    stages >>= 1;
                    stage++;
                    if (stages & 1) {
                        P2Texture *texture = p2TextureStages[stage];
                        if (texture != 0) {
                            state = p2TextureStateOrFree(texture);
                            if (state == P2_TEXTURE_RESIDENT || state == P2_TEXTURE_LOADING) {
                                p2FenceTexture(texture);
                            }
                        }
                    }
                }
            }
        }
    }
    if (count > 1 || deferred != 0) {
        for (i = 0; i < count; i++) {
            if (textures[i] != 0) {
                textures[i]->used = 1;
            } else {
                count = i;
                if (i == 1) {
                    textures[0]->used = 0;
                }
            }
        }
    }
    for (i = 0; i < count; i++) {
        P2TextureFlags *flags = &textures[i]->flags;

        switch (p2TextureState(textures[i])) {
        case P2_TEXTURE_STALE:
            uploads[uploadCount++] = textures[i];
            if (textures[i]->image != 0) {
                textures[i]->state = P2_TEXTURE_LOADING;
                if (bound == textures[i]) {
                    textures[i]->drawSequence = p2DmaCurrentPacket[P2_DMA_VIF1]->sequence;
                    p2AddDmaCompletion(1, &p2TextureUploadDone, textures[i]);
                    p2SubmitDmaPacket(P2_DMA_VIF1);
                    p2AddDmaPredicate(2, &textureDeferredPredicate, textures[i]->drawSequence);
                }
            }
            break;
        case P2_TEXTURE_UNPLACED:
            if (p2AllocTextureMemory(textures[i]) == 0) {
                if (uploadCount != 0) {
                    result = 0;
                    break;
                }
                if (count > 1) {
                    for (j = 0; j < count; j++) {
                        textures[j]->used = 0;
                    }
                }
                return 0;
            }
            if (textures[i]->image != 0) {
                uploads[uploadCount++] = textures[i];
            } else {
                textures[i]->used = 1;
            }
            break;
        case P2_TEXTURE_FENCED:
        case P2_TEXTURE_DRAWN:
        case P2_TEXTURE_RESIDENT:
            flags->state = P2_TEXTURE_RESIDENT;
            break;
        case P2_TEXTURE_FREE:
        case P2_TEXTURE_LOADING:
            break;
        }
    }
    if (textures[0]->clut != 0) {
        if (*slot != 0) {
            (*slot)->palette = textures[0];
        }
    } else {
        *slot = textures[0];
    }
    if (uploadCount != 0) {
        p2UploadTextures(uploads, uploadCount);
    }
    if (count > 1 && deferred == 0) {
        for (j = 0; j < count; j++) {
            textures[j]->used = 0;
        }
    }
    p2TextureStageMask &= ~(1 << program);
    int set = program > 1 ? program - 1 : 0;
    p2CurrentProgram = program;
    p2CurrentGsRegisters = &p2GsRegisterSets[set];
    p2SetTexture(textures[0]);
    if (count > 1) {
        palette = textures[0]->palette;
        int previous = p2ReadStages(&p2CurrentPassState.paletted.stages);
        if (palette != 0) {
            p2SetClut(palette->clut);
            if (program == 0) {
                p2CurrentPassState.paletted.stages |= 1;
            } else if (program == 1 && p2TextureStages[0]->palette != p2TextureStages[1]->palette) {
                p2CurrentPassState.paletted.stages |= 2;
            }
        } else {
            p2ClearPalettedStage(program);
        }
        if ((previous & 2) != (p2CurrentPassState.paletted.stages & 2) ||
            ((previous & 1) != (p2CurrentPassState.paletted.stages & 1) && (p2CurrentPassState.paletted.stages & 2))) {
            p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT;
        }
        if (textures[0]->chainCount != 0) {
            p2SetTextureMipmapLevels(textures + 1, p2CurrentPassState.paletted.stages);
        }
    } else if (textures[0]->clut == 0) {
        p2ClearPalettedStage(program);
    }
    p2ReserveDmaPredicates(count);
    DIntr();
    sequence = -1;
    if (textureLoadedPredicate(textures[0]->uploadSequence) == 0) {
        p2AddDmaPredicate(1, &textureLoadedPredicate, textures[0]->uploadSequence);
        sequence = textures[0]->uploadSequence;
    }
    if (count > 1) {
        palette = textures[0]->palette;
        P2Texture *level = textures[0]->chain;
        if (palette != 0 && sequence < palette->uploadSequence && textureLoadedPredicate(palette->uploadSequence) == 0) {
            p2AddDmaPredicate(1, &textureLoadedPredicate, palette->uploadSequence);
            sequence = textures[0]->uploadSequence;
        }
        while (level != 0) {
            if (sequence < level->uploadSequence && textureLoadedPredicate(level->uploadSequence) == 0) {
                p2AddDmaPredicate(1, &textureLoadedPredicate, level->uploadSequence);
                sequence = textures[0]->uploadSequence;
            }
            level = level->chain;
            if (level != 0 && level->state == P2_TEXTURE_UNPLACED) {
                level = 0;
            }
        }
    }
    EIntr();
    p2CurrentProgram = 0;
    p2CurrentGsRegisters = &p2GsRegisterSets[0];
    return result;
}

P2Texture *p2LoadTexture(void *image, int width, int height, int format, int deferred) {
    P2Texture *texture;
    int paddedWidth;
    int paddedHeight;

    texture = p2AllocTextureRecord();
    if (texture == 0) {
        p2TextureLoadFailures++;
        return 0;
    }
    texture->source = deferred;
    texture->detached = 0;
    texture->address = -1;
    texture->image = image;
    texture->width = width;
    texture->height = height;
    texture->format = format;
    texture->next = 0;
    texture->texAlpha = (format == 1) ? 0x80 : 0;
    texture->tex0.field.tbw = (texture->width + 63) / 64;
    texture->tex0.field.psm = p2TextureFormatPsm[texture->format];
    if (deferred == 0) {
        texture->tex0.field.tw = p2Log2(texture->width);
        texture->tex0.field.th = p2Log2(texture->height);
        texture->state = P2_TEXTURE_UNPLACED;
    } else {
        paddedHeight = paddedWidth = 1;
        while (paddedWidth < width) paddedWidth <<= 1;
        while (paddedHeight < height) paddedHeight <<= 1;
        texture->tex0.field.tw = p2Log2(paddedWidth);
        texture->tex0.field.th = p2Log2(paddedHeight);
        texture->state = P2_TEXTURE_RESIDENT;
        texture->uploadSequence = 0;
    }
    if (deferred == 0) {
        switch (format) {
        case 0: case 1: case 9: case 10: case 13: case 14:
            width = MAX(width, 8);
            height = MAX(height, 8);
            paddedWidth = MIN(height, 64);
            paddedWidth = MAX(width, paddedWidth);
            width = MIN(width, 64);
            paddedHeight = width / 2;
            paddedHeight = MAX(height, paddedHeight);
            break;
        case 2: case 3: case 11: case 12:
            width = MAX(width, 16);
            height = MAX(height, 8);
            paddedHeight = width / 2;
            paddedHeight = MIN(paddedHeight, 64);
            paddedHeight = MAX(height, paddedHeight);
            height = MIN(height, 64);
            paddedWidth = MAX(width, height);
            break;
        case 4:
            width = MAX(width, 16);
            height = MAX(height, 16);
            paddedWidth = MIN(height, 128);
            paddedWidth = MAX(width, paddedWidth);
            width = MIN(width, 128);
            paddedHeight = width / 2;
            paddedHeight = MAX(height, paddedHeight);
            break;
        case 5:
            width = MAX(width, 32);
            height = MAX(height, 16);
            paddedHeight = MIN(width, 128);
            paddedHeight = MAX(height, paddedHeight);
            height = MIN(height, 128);
            paddedWidth = height / 2;
            paddedWidth = MAX(width, paddedWidth);
            break;
        default:
            printf("Unsupported texture format in p2LoadTexture: %d\n", format);
            return (P2Texture *)-1;
        }
        texture->blocks = (p2TextureFormatNibbles[format] * (paddedWidth * paddedHeight)) >> 9;
        texture->blocks = (texture->blocks == 0) ? 1 : texture->blocks;
        texture->alignMask = texture->blocks - 1;
        if (texture->alignMask >= 32 || image == 0) texture->alignMask = 31;
    }
    return texture;
}

void p2ChainTexture(P2Texture *texture, P2Texture *level) {
    P2Texture *last = texture;
    while (last->chain != 0) last = last->chain;
    last->chain = level;
    level->chain = 0;
    texture->chainCount = texture->chainCount + 1;
}

void p2SetTexturePalette(P2Texture *texture, P2Texture *palette)
{
    texture->palette = palette;
}

void p2InvalidateTexture(P2Texture *texture) {
    if (p2TextureState(texture) != P2_TEXTURE_UNPLACED) {
        texture->state = P2_TEXTURE_STALE;
    }
}

void p2SetTextureImage(P2Texture *texture, void *image) {
    if (p2TextureState(texture) != P2_TEXTURE_UNPLACED) {
        texture->state = P2_TEXTURE_STALE;
    }
    texture->image = image;
}

void p2MarkTextureStage(int stage) {
    if (stage > 0) {
        p2TextureStageMask |= 1 << stage;
    }
}

/* The state byte of a staged record, read the same way: retail addresses it apart from the record for the second read. */
typedef struct P2TextureStageState { char recordBelow[70]; volatile signed char state : 7; unsigned char detached : 1; } P2TextureStageState;
void p2FenceUsedTexture(P2Texture *texture) {
    int stage;

    if (p2ReadTextureState(texture) == P2_TEXTURE_FENCED || p2ReadTextureState(texture) == P2_TEXTURE_DRAWN || p2ReadTextureState(texture) == P2_TEXTURE_UNPLACED) return;
    if (texture->used != 0) {
        texture->used = 0;
        p2FenceTexture(texture);
        p2TextureStageMask &= ~1;
        unsigned int stages = p2TextureStageMask;
        stage = 0;
        while (stages != 0) {
            stages = stages >> 1;
            stage += 1;
            if (stages & 1) {
                P2Texture *staged = p2TextureStages[stage];
                if (staged != 0 && (((P2TextureStageState *)staged)->state == P2_TEXTURE_RESIDENT || ((P2TextureStageState *)staged)->state == P2_TEXTURE_LOADING)) {
                    p2FenceTexture(staged);
                }
            }
        }
        p2TextureStageMask = 0;
    }
}

void p2SetTextureWaitMode(int mode) {
    p2TextureWaitMode = mode;
}

void p2FreeTexture(P2Texture *texture) {
    texture->used = 0;
    texture->palette = 0;
    texture->chain = 0;
    P2Texture *stage = p2TextureStages[0];
    P2Texture *merged = texture;
    if (stage == texture) {
        while (stage != 0) stage = 0;
        p2TextureStages[0] = stage;
    }
    if (texture->image == 0 && texture->source == P2_TEXTURE_SOURCE_IMAGE) {
        p2WaitDmaSequence(1, texture->drawSequence);
    }
    DIntr();
    texture->state = P2_TEXTURE_FREE;
    EIntr();
    P2Texture *neighbour = texture->prev;
    if (neighbour != 0 && neighbour->state == P2_TEXTURE_FREE) {
        neighbour->blocks += texture->blocks;
        merged = texture->prev;
        merged->next = texture->next;
        if (texture->next != 0) {
            texture->next->prev = merged;
        }
        if (p2TextureSearchStart != 0 && p2TextureSearchStart == texture) {
            p2TextureSearchStart = p2TextureSearchStart->next;
        }
        p2FreeTextureRecord(texture);
    }
    neighbour = merged->next;
    if (neighbour != 0 && neighbour->state == P2_TEXTURE_FREE) {
        neighbour->blocks += merged->blocks;
        merged->next->address = merged->address;
        merged->next->prev = merged->prev;
        if (merged->prev != 0) {
            merged->prev->next = merged->next;
        }
        if (merged == p2TextureBlocks) {
            p2TextureBlocks = merged->next;
        }
        if (p2TextureSearchStart != 0 && p2TextureSearchStart == merged) {
            p2TextureSearchStart = p2TextureSearchStart->next;
        }
        p2FreeTextureRecord(merged);
        merged = 0;
    }
    if (merged == texture) {
        if (texture->address > -1) {
            texture->state = P2_TEXTURE_FREE;
            return;
        }
        p2FreeTextureRecord(texture);
    }
}
