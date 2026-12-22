/* Multipass texturing. With the multipass capability on, each texture stage beyond the first is
 * drawn as a pass of its own in GS context 2, so the GS register sets of the stages and the stage
 * capabilities are read per pass. p2SetPassCount sets how many passes there are. */
#include "dw4/p2/p2dma.h"
#include "dw4/p2/p2core.h"
#include "dw4/p2/dmaChannel.h"
#include "dw4/p2/p2draw.h"
#include "dw4/p2/p2multipass.h"
#include "dw4/p2/p2packet.h"
#include "dw4/p2/psx2ParticleFormat.h"
#include "dw4/p2/renderState.h"

/* GS TEX0.TFX, p2TextureFunction */
enum {
    P2_TFX_MODULATE,
    P2_TFX_DECAL,
    P2_TFX_HIGHLIGHT,
    P2_TFX_HIGHLIGHT2
};

#define P2_PASS_COUNT_UNSET 0x1234

#define P2_STAGE_FLAG(stage, cap) ((p2ProgramFlags[stage] >> (cap)) & 1)

/* The packets and VIF codes the file writes, from templates that keep their constant words. */
p2DmaTag p2PassDmaTag = { 5, 0, 0, P2_DMA_TAG_CNT };
unsigned int p2PassGifTag[4] = { 0x00008001, 0x40000000, 0xEEEEEEEE, 0xEEEEEEEE };
p2VifCode p2PassUnpack = { 2 | P2_VIF_UNPACK_RELATIVE, 6, P2_VIF_UNPACK_V3 };
p2VifCode p2PassMscnt = { 0, 0, P2_VIF_MSCNT };
p2DmaTag p2Tex0UploadTag = { 2, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2Tex0UploadFlushe = { 0, 0, P2_VIF_FLUSHE };
p2VifCode p2Tex0UploadStmask = { 0, 0, P2_VIF_STMASK };
p2VifCode p2Tex0UploadUnpack = { 0x49, 1, P2_VIF_UNPACK_V4 | P2_VIF_UNPACK_MASKED };
p2VifCode p2ParticleUnpackV4 = { 0, 0, P2_VIF_UNPACK_V4 };
p2VifCode p2ParticleUnpackV3 = { 0, 0, P2_VIF_UNPACK_V3 };
p2VifCode p2ParticleUnpackV2 = { 0, 0, P2_VIF_UNPACK_V2 };
p2VifCode p2ParticleUnpackS = { 0, 0, P2_VIF_UNPACK_S };
p2VifCode p2ParticleBlockHeader[3] = { { 0x1B, 0, P2_VIF_MARK }, { 0, 0, P2_VIF_STMASK } };
/* The row's two unpacks and the MSCAL behind them; the rest of the array is unused. */
p2VifCode p2ParticleRowCodes[5] = {
    { P2_VIF_UNPACK_RELATIVE | P2_VIF_UNPACK_UNSIGNED, 1, P2_VIF_UNPACK_V4 | P2_VIF_UNPACK_BYTES | P2_VIF_UNPACK_MASKED },
    { 2 | P2_VIF_UNPACK_RELATIVE, 1, P2_VIF_UNPACK_V4 | P2_VIF_UNPACK_BYTES },
    { 0, 0, P2_VIF_MSCAL }
};

p2PassState p2CurrentPassState;
int p2ExtraPassCount;
Psx2ParticleFormat *p2CurrentParticleFormat;
p2VifCode p2ParticleBlockNop;

/* The low (0) or high (1) word of a 64-bit GS register image. */
#define P2_GS_WORD(reg, half) (((unsigned int *)&(reg))[half])

/* The number of passes beyond the first, which the stages 1.. draw. */
void p2SetPassCount(int passes) {
    int extra = passes - 1;
    extra = extra > 0 ? extra : 0;
    p2ExtraPassCount = extra;
    p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT | P2_DIRTY_VU_BUFFERS | P2_DIRTY_PASSES;
}

/* Context 2 takes over the context 1 drawing area, frame, depth and test registers. */
void p2CopyContext1ToContext2(void) {
    p2GsRegisterSet *registers;

    P2_COPY_TO_CONTEXT_2(frame);
    P2_COPY_TO_CONTEXT_2(zbuf);
    P2_COPY_TO_CONTEXT_2(test);
    registers = p2CurrentGsRegisters;
    registers->xyoffset[1].field.ofx = registers->xyoffset[0].field.ofx;
    registers->xyoffset[1].field.unused0 = registers->xyoffset[0].field.unused0;
    registers->xyoffset[1].field.ofy = registers->xyoffset[0].field.ofy;
    registers->xyoffset[1].field.unused1 = registers->xyoffset[0].field.unused1;
    P2_COPY_TO_CONTEXT_2(scissor);
    P2_COPY_TO_CONTEXT_2(fba);
    p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
    p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_XYOFFSET_2) | ((long long)0xA902 << 32);
}


/* Whether the drawn stages are textured as asked, `textured` with the combiner off when
 * `uncombined`: with `all` set, whether every stage is, else whether any stage is. */
int p2StagesTextured(int all, unsigned int textured, int uncombined) {
    int stage;
    int last;
    unsigned int flags;

    last = 0;
    if (P2_STAGE_FLAG(p2CurrentProgram, P2_CAP_MULTIPASS)) {
        last = p2ExtraPassCount;
    }
    for (stage = 0; stage <= last; stage++) {
        flags = p2ProgramFlags[stage];
        unsigned int texture = (flags >> P2_CAP_TEXTURE) & 1;
        if ((textured != texture || (uncombined ? ((flags >> P2_CAP_TEXTURE_COMBINE) & 1) : 0)) && all) {
            all = 0;
            break;
        } else if (textured == texture && (uncombined ? !((flags >> P2_CAP_TEXTURE_COMBINE) & 1) : 1) && !all) {
            all = 1;
            break;
        }
    }
    return all;
}

/* Whether every drawn stage (`all`) or any of them textures with the vertex colour taking part, that
 * is with a texture function other than decal. */
int p2StagesUseVertexColour(int all) {
    int stage;

    int last = 0;
    if (P2_STAGE_FLAG(p2CurrentProgram, P2_CAP_MULTIPASS)) {
        last = p2ExtraPassCount;
    }
    for (stage = 0; stage <= last; stage++) {

        if ((!P2_STAGE_FLAG(stage, P2_CAP_TEXTURE) || p2TextureFunction[stage] != P2_TFX_DECAL) && all) {
            all = 0;
            break;
        } else if (P2_STAGE_FLAG(stage, P2_CAP_TEXTURE) && p2TextureFunction[stage] != P2_TFX_DECAL && !all) {
            all = 1;
            break;
        }
    }
    return all;
}

/* Whether a drawn stage from `first` on textures with the combiner on in combine mode 1 or 3. */
int p2StagesUseOddCombineMode(int first) {
    int last;

    int found = 0;
    if (P2_STAGE_FLAG(p2CurrentProgram, P2_CAP_MULTIPASS)) {
        last = p2ExtraPassCount;
    } else {
        last = 0;
    }
    for (int stage = first; last >= stage; stage++) {
        unsigned int flags = p2ProgramFlags[stage];
        unsigned int textured = (flags >> P2_CAP_TEXTURE) & 1;
        unsigned int combined = (flags >> P2_CAP_TEXTURE_COMBINE) & 1;

        if (textured && combined) {
            if (p2TextureCombineMode[stage] == 1 || p2TextureCombineMode[stage] == 3) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* The highest combine mode among the drawn stages that texture with the combiner on, or -1. */
int p2GetPassCombineMode(void) {
    int stage;
    int last;

    int mode = -1;
    if (P2_STAGE_FLAG(p2CurrentProgram, P2_CAP_MULTIPASS)) {
        last = p2ExtraPassCount;
    } else {
        last = 0;
    }
    for (stage = 0; last >= stage; stage++) {
        unsigned int flags = p2ProgramFlags[stage];
        unsigned int textured = (flags >> P2_CAP_TEXTURE) & 1;
        unsigned int combined = (flags >> P2_CAP_TEXTURE_COMBINE) & 1;

        if (textured && combined) {
            const int &value = p2TextureCombineMode[stage];

            switch (value) {
            case 0:
            case 1:
            case 2:
            case 3:
                if (mode != 4) {
                    mode = p2TextureCombineMode[stage];
                }
                break;
            case 4:
                mode = 4;
                break;
            }
        }
    }
    return mode;
}

/* Appends the GS setup of `pass` to the packet at the cursor: its pass number for the VU1 program, then
 * an A+D GIF tag loading the pass's ALPHA, TEX0 and TEX1 (context 2 for passes beyond the first,
 * from the register set of stage pass-1) and flushing the texture cache, then MSCNT. With `tagged`
 * set, the DMA tag that heads the packet comes first. */
void p2WritePassPacket(p2PacketCursor *p, int pass, int tagged) {
    int stage;

    if (tagged != 0) {
        *p->tag++ = p2PassDmaTag;
    }
    *p->code++ = p2PassUnpack;
    *p->word++ = pass;
    if (pass > 0) {
        *p->word++ = pass;
    } else {
        *p->word++ = P2_PASS_COUNT_UNSET;
    }
    *p->word++ = pass;
    if (pass > 1) {
        stage = pass - 1;
    } else {
        stage = 0;
    }
    p2GsRegisterSet *registers = &p2GsRegisterSets[stage];
    *p->word++ = p2PassGifTag[0];
    *p->word++ = p2PassGifTag[1];
    *p->word++ = p2PassGifTag[2];
    if (pass > 0) {
        *p->word++ = P2_GS_WORD(registers->alpha[1], 0);
        *p->word++ = P2_GS_WORD(registers->alpha[1], 1);
        *p->word++ = P2_GS_REG_ALPHA_2;
        *p->word++ = registers->tex0[1].half[0];
        *p->word++ = registers->tex0[1].half[1];
        *p->word++ = P2_GS_REG_TEX0_2;
        *p->word++ = P2_GS_WORD(registers->tex1[1], 0);
        *p->word++ = P2_GS_WORD(registers->tex1[1], 1);
        *p->word++ = P2_GS_REG_TEX1_2;
    } else {
        *p->word++ = P2_GS_WORD(registers->alpha[0], 0);
        *p->word++ = P2_GS_WORD(registers->alpha[0], 1);
        *p->word++ = P2_GS_REG_ALPHA_1;
        *p->word++ = registers->tex0[0].half[0];
        *p->word++ = registers->tex0[0].half[1];
        *p->word++ = P2_GS_REG_TEX0_1;
        *p->word++ = P2_GS_WORD(registers->tex1[0], 0);
        *p->word++ = P2_GS_WORD(registers->tex1[0], 1);
        *p->word++ = P2_GS_REG_TEX1_1;
    }
    *p->word++ = 0;
    *p->word++ = 0;
    *p->word++ = P2_GS_REG_TEXFLUSH;
    *p->code++ = p2PassMscnt;
}

/* PRIM bits in word 2 of p2SentGifTags: texture mapping, and drawing in GS context 2. */
#define P2_GIF_PRIM_TME (0x10 << 15)
#define P2_GIF_PRIM_CTXT (0x200 << 15)

/* The PRIM words of the two GIF tags `pass` draws with: a pass beyond the first draws in context 2, textured when its
 * stage is. */
void p2GetPassPrims(int pass, unsigned int *tag, unsigned int *clippedTag) {
    if (pass > 0) {
        if (P2_STAGE_FLAG(pass, P2_CAP_TEXTURE)) {
            *tag = p2SentGifTags[0].word[2] | (P2_GIF_PRIM_CTXT | P2_GIF_PRIM_TME);
            *clippedTag = p2SentGifTags[1].word[2] | (P2_GIF_PRIM_CTXT | P2_GIF_PRIM_TME);
        } else {
            *tag = (p2SentGifTags[0].word[2] | P2_GIF_PRIM_CTXT) & ~P2_GIF_PRIM_TME;
            *clippedTag = (p2SentGifTags[1].word[2] | P2_GIF_PRIM_CTXT) & ~P2_GIF_PRIM_TME;
        }
    } else {
        *tag = p2SentGifTags[0].word[2];
        *clippedTag = p2SentGifTags[1].word[2];
    }
}

/* Sends the TEX0 register of context 2 to VU1: the two halves of the register set's image go to
 * the last two words of one vector, the mask leaving the other two as they are. */
void p2UploadTex0Context2(void) {
    p2PacketCursor packet;

    packet.byte = p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    *packet.tag++ = p2Tex0UploadTag;
    *packet.code++ = p2Tex0UploadFlushe;
    *packet.code++ = p2Tex0UploadStmask;
    *packet.word++ = 0x0F0F0F0F;
    *packet.code++ = p2Tex0UploadUnpack;
    *packet.word++ = 0;
    *packet.word++ = 0;
    *packet.word++ = p2GsRegisterSets[0].tex0[1].half[0];
    *packet.word++ = p2GsRegisterSets[0].tex0[1].half[1];
    p2EndVif1Write(packet.word);
}

/* Lays out a particle block for `format`: the vertex format and attribute kind its components
 * need, how many particles a row holds (what one VU batch takes, whole primitives), where each
 * component's array sits in a row, and the block's size, which it returns. */
int p2LayoutParticleFormat(Psx2ParticleFormat *format) {
    enum p2Primitive primitive;

    primitive = p2CurrentPrimitive;
    int vertexFormat = p2VertexFormat;
    p2VertexFormat = P2_FORMAT_RECORDING;
    p2VertexFormat |= format->colourCount ? P2_FORMAT_COLOURS : 0;
    p2VertexFormat |= format->texCoordCount ? P2_FORMAT_TEXCOORDS : 0;
    p2CurrentPrimitive = format->primitive;
    format->sizeWords = 0;
    if (format->heightCount || format->widthCount) {
        if (format->heightCount) {
            p2VertexFormat |= P2_FORMAT_SPRITE_SIZE_MODE1;
            format->sizeWords = 2;
        } else {
            p2VertexFormat |= P2_FORMAT_SPRITE_SIZE_MODE0;
            format->sizeWords = 1;
        }
    }
    if (format->rotationCount) {
        p2VertexFormat |= P2_FORMAT_SPRITE_BYTES;
        format->sizeWords = 3;
    }
    if (format->lifetimeCount) {
        p2VertexFormat |= P2_FORMAT_SPRITE_WORDS;
        format->sizeWords = 4;
    }
    p2DisplayListMode = 1;
    p2LayoutVuBuffers();
    p2DisplayListMode = 0;
    format->verticesPerPrimitive = 2;
    if (format->positionCount == 3 || format->colourCount == 3 || format->rotationCount == 3 ||
        format->widthCount == 3 || format->heightCount == 3) {
        format->verticesPerPrimitive = 3;
    }
    format->vertexFormat = P2_FORMAT_RECORDING;
    format->keysPerRow = p2VuBuffers.batchVertexLimit / format->verticesPerPrimitive;
    if (format->rotationCount) {
        format->keysPerRow = p2VuBuffers.batchVertexLimit;
    }
    switch (format->primitive) {
    case P2_PRIM_LINE:
        if (format->keysPerRow % 2) {
            format->keysPerRow -= (short)(format->keysPerRow % 2);
        }
        break;
    case P2_PRIM_TRIANGLE:
        if (format->keysPerRow % 3) {
            format->keysPerRow -= (short)(format->keysPerRow % 3);
        }
        break;
    case P2_PRIM_POINT:
    case P2_PRIM_LINE_STRIP:
    case P2_PRIM_TRIANGLE_STRIP:
    case P2_PRIM_TRIANGLE_FAN:
    case P2_PRIM_SPRITE:
        break;
    }
    format->headerBytes = 12;
    format->tagBytes = 4;
    format->trailerBytes = 20;
    format->rowStride = 0;
    if (format->positionCount) {
        format->rowStride += format->tagBytes;
        format->positionOffset = format->rowStride;
        format->rowStride += (short)(format->keysPerRow * (format->positionCount * 12));
    }
    if (format->colourCount) {
        format->rowStride += format->tagBytes;
        format->colourOffset = format->rowStride;
        format->rowStride += (short)(format->keysPerRow * (format->colourCount * 16));
        format->vertexFormat |= P2_FORMAT_COLOURS;
    }
    if (format->sizeWords) {
        int width = format->widthCount > format->heightCount ? format->widthCount : format->heightCount;
        width = width > format->rotationCount ? width : format->rotationCount;
        width = width > format->lifetimeCount ? width : format->lifetimeCount;
        format->rowStride += format->tagBytes;
        format->sizeOffset = format->rowStride;
        if (p2VertexFormat & P2_FORMAT_SPRITE_SIZE_MODE0) {
            format->vertexFormat |= P2_FORMAT_SPRITE_SIZE_MODE0;
        } else if (p2VertexFormat & P2_FORMAT_SPRITE_SIZE_MODE1) {
            format->vertexFormat |= P2_FORMAT_SPRITE_SIZE_MODE1;
        }
        if (format->rotationCount) {
            format->vertexFormat |= P2_FORMAT_SPRITE_BYTES;
        }
        if (format->lifetimeCount) {
            format->vertexFormat |= P2_FORMAT_SPRITE_WORDS;
        }
        format->rowStride += (short)(format->keysPerRow * (format->sizeWords * (width * 4)));
    }
    if (format->texCoordCount) {
        format->rowStride += format->tagBytes;
        format->texCoordOffset = format->rowStride;
        format->rowStride += (short)(format->keysPerRow * 8);
        format->vertexFormat |= P2_FORMAT_TEXCOORDS;
    }
    format->endOffset = format->rowStride;
    format->rowStride += format->trailerBytes;
    format->rowCount = (format->count + (format->keysPerRow - 1)) / format->keysPerRow;
    format->positionAddress = p2VuBuffers.positions;
    format->colourAddress = p2VuBuffers.colours;
    format->sizeAddress = p2VuBuffers.normals;
    format->texCoordAddress = p2VuBuffers.texCoords;
    format->size = format->headerBytes + format->rowCount * format->rowStride;
    format->size = (format->size + 15) & ~15;
    p2VertexFormat = vertexFormat;
    p2CurrentPrimitive = primitive;
    p2DirtyFlags |= P2_DIRTY_VU_BUFFERS;
    return format->size;
}

void p2WriteParticleBlockCodes(Psx2ParticleFormat *format) {
    unsigned char *rows;
    int remaining;
    int width;
    p2VifCode *slot;

    width = format->widthCount > format->heightCount ? format->widthCount : format->heightCount;
    width = width > format->rotationCount ? width : format->rotationCount;
    width = width > format->lifetimeCount ? width : format->lifetimeCount;
    unsigned int *word = (unsigned int *)format->data;
    *(p2VifCode *)word++ = p2ParticleBlockHeader[0];
    *(p2VifCode *)word++ = p2ParticleBlockHeader[1];
    *word++ = 0x0C0C0C0C;
    remaining = format->count;
    rows = (unsigned char *)word;
    p2ParticleRowCodes[2].immediate = p2GetVuProgramAddress(p2VariantsBit30[6]);
    int widthField = (unsigned char)(width - 2) << 16;
    for (int row = 0; row < format->rowCount; ) {
        if (format->positionCount) {
            slot = (p2VifCode *)(rows + format->rowStride * row + format->positionOffset);
            p2ParticleUnpackV3.num = format->keysPerRow * format->positionCount;
            p2ParticleUnpackV3.immediate = format->positionAddress | P2_VIF_UNPACK_RELATIVE;
            slot[-1] = p2ParticleUnpackV3;
        }
        if (format->colourCount) {
            slot = (p2VifCode *)(rows + format->rowStride * row + format->colourOffset);
            p2ParticleUnpackV4.num = format->keysPerRow * format->colourCount;
            p2ParticleUnpackV4.immediate = format->colourAddress | P2_VIF_UNPACK_RELATIVE;
            slot[-1] = p2ParticleUnpackV4;
        }
        if (format->sizeWords) {
            slot = (p2VifCode *)(rows + format->rowStride * row + format->sizeOffset);
            if (format->sizeWords == 1) {
                p2ParticleUnpackS.num = format->keysPerRow * width;
                p2ParticleUnpackS.immediate = format->sizeAddress | P2_VIF_UNPACK_RELATIVE;
                slot[-1] = p2ParticleUnpackS;
            } else if (format->sizeWords == 2) {
                p2ParticleUnpackV2.num = format->keysPerRow * width;
                p2ParticleUnpackV2.immediate = format->sizeAddress | P2_VIF_UNPACK_RELATIVE;
                slot[-1] = p2ParticleUnpackV2;
            } else if (format->sizeWords == 3) {
                p2ParticleUnpackV3.num = format->keysPerRow * width;
                p2ParticleUnpackV3.immediate = format->sizeAddress | P2_VIF_UNPACK_RELATIVE;
                slot[-1] = p2ParticleUnpackV3;
            } else if (format->sizeWords == 4) {
                p2ParticleUnpackV4.num = format->keysPerRow * width;
                p2ParticleUnpackV4.immediate = format->sizeAddress | P2_VIF_UNPACK_RELATIVE;
                slot[-1] = p2ParticleUnpackV4;
            }
        }
        if (format->texCoordCount) {
            slot = (p2VifCode *)(rows + format->rowStride * row + format->texCoordOffset);
            p2ParticleUnpackV2.num = format->keysPerRow;
            p2ParticleUnpackV2.immediate = format->texCoordAddress | P2_VIF_UNPACK_RELATIVE;
            slot[-1] = p2ParticleUnpackV2;
        }
        remaining -= format->keysPerRow;
        word = (unsigned int *)(rows + format->rowStride * row + format->endOffset);
        *(p2VifCode *)word = p2ParticleRowCodes[0];
        if (remaining < 0) {
            int count = format->keysPerRow + remaining;
            switch (format->primitive) {
            case P2_PRIM_LINE:
                if (count % 2) {
                    count -= count % 2;
                }
                break;
            case P2_PRIM_TRIANGLE:
                if (count % 3) {
                    count -= count % 3;
                }
                break;
            case P2_PRIM_POINT:
            case P2_PRIM_LINE_STRIP:
            case P2_PRIM_TRIANGLE_STRIP:
            case P2_PRIM_TRIANGLE_FAN:
            case P2_PRIM_SPRITE:
                break;
            }
            word[1] = count | (row == 0) << 16;
            word += 2;
        } else {
            word[1] = format->keysPerRow | (row == 0) << 16;
            word += 2;
        }
        row++;
        *(p2VifCode *)word++ = p2ParticleRowCodes[1];
        *word = (unsigned char)(format->positionCount - 2);
        *word |= (unsigned char)(format->colourCount - 2) << 8;
        *word |= widthField;
        word++;
        *(p2VifCode *)word++ = p2ParticleRowCodes[2];
    }
    for (; (int)word < (int)format->data + format->size; word++) {
        *(p2VifCode *)word = p2ParticleBlockNop;
    }
}
