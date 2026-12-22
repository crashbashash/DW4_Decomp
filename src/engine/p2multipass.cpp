/* Multipass texturing. With the multipass capability on, each texture stage beyond the first is
 * drawn as a pass of its own in GS context 2, so the GS register sets of the stages and the stage
 * capabilities are read per pass. p2SetPassCount sets how many passes there are. */
#include "dw4/p2/p2dma.h"
#include "dw4/p2/p2core.h"
#include "dw4/p2/dmaChannel.h"
#include "dw4/p2/p2draw.h"
#include "dw4/p2/p2multipass.h"
#include "dw4/p2/p2packet.h"
#include "dw4/p2/p2vif.h"
#include "dw4/p2/psx2ParticleFormat.h"
#include "dw4/p2/renderState.h"

#define P2_PASS_COUNT_UNSET 0x1234

/* The words behind a row's arrays: an UNPACK and the particle count, an UNPACK and the vectors of each array, the MSCAL. */
#define P2_PARTICLE_TRAILER_BYTES (5 * sizeof(unsigned int))

#define P2_STAGE_FLAG(stage, cap) ((p2ProgramFlags[stage] >> (cap)) & 1)

/* The packets and VIF codes the file writes, from templates that keep their constant words. */
p2DmaTag p2PassDmaTag = { 5, 0, 0, P2_DMA_TAG_CNT };
/* the tag as words: one loop, four registers, each with its address (A+D) */
unsigned int p2PassGifTag[4] = { 0x00008001, 0x40000000, 0xEEEEEEEE, 0xEEEEEEEE };
p2VifCode p2PassUnpack = { 2 | P2_VIF_UNPACK_RELATIVE, 6, P2_VIF_UNPACK_V3 };
p2VifCode p2PassMscnt = { 0, 0, P2_VIF_MSCNT };
p2DmaTag p2Tex0UploadTag = { 2, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2Tex0UploadFlushe = { 0, 0, P2_VIF_FLUSHE };
p2VifCode p2Tex0UploadStmask = { 0, 0, P2_VIF_STMASK };
p2VifCode p2Tex0UploadUnpack = { P2_VU_GIF_TAG, 1, P2_VIF_UNPACK_V4 | P2_VIF_UNPACK_MASKED };
p2VifCode p2ParticleUnpackV4 = { 0, 0, P2_VIF_UNPACK_V4 };
p2VifCode p2ParticleUnpackV3 = { 0, 0, P2_VIF_UNPACK_V3 };
p2VifCode p2ParticleUnpackV2 = { 0, 0, P2_VIF_UNPACK_V2 };
p2VifCode p2ParticleUnpackS = { 0, 0, P2_VIF_UNPACK_S };
p2VifCode p2ParticleBlockHeader[3] = { { P2_MARK_PARTICLES, 0, P2_VIF_MARK }, { 0, 0, P2_VIF_STMASK } };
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
    p2MarkGsRegisters(P2_GS_BIT(P2_GS_XYOFFSET_2) | P2_GS_BIT(P2_GS_SCISSOR_2) | P2_GS_BIT(P2_GS_TEST_2) |
                      P2_GS_BIT(P2_GS_FBA_2) | P2_GS_BIT(P2_GS_FRAME_2) | P2_GS_BIT(P2_GS_ZBUF_2));
}

/* Whether the drawn stages are textured as asked, `textured` with coordinates of their own when
 * `ungenerated`: with `all` set, whether every stage is, else whether any stage is. */
int p2StagesTextured(int all, unsigned int textured, int ungenerated) {
    int stage;

    int last = 0;
    if (P2_STAGE_FLAG(p2CurrentProgram, P2_CAP_MULTIPASS)) {
        last = p2ExtraPassCount;
    }
    for (stage = 0; stage <= last; stage++) {
        unsigned int flags = p2ProgramFlags[stage];
        unsigned int texture = (flags >> P2_CAP_TEXTURE) & 1;
        if ((textured != texture || (ungenerated ? (flags >> P2_CAP_TEXGEN) & 1 : 0)) && all) {
            all = 0;
            break;
        } else if (textured == texture && (ungenerated ? !((flags >> P2_CAP_TEXGEN) & 1) : 1) && !all) {
            all = 1;
            break;
        }
    }
    return all;
}

/* Without `all`: whether any drawn stage textures with the vertex colour taking part, that is with a texture function other than
 * decal. With `all`, against what the name says: whether every stage is a decal, so that the vertex colour is not seen at all. */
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

/* Whether a drawn stage from `first` on makes its texture coordinates from the normals. */
int p2StagesUseTexgenNormals(int first) {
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
        unsigned int generated = (flags >> P2_CAP_TEXGEN) & 1;

        if (textured && generated) {
            if (p2TexgenMode[stage] == P2_TEXGEN_SPHERICAL || p2TexgenMode[stage] == P2_TEXGEN_EYE_NORMAL) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* The mode the drawn stages generate texture coordinates in, or -1: P2_TEXGEN_LINEAR_COMBINED when any stage uses it, else the
 * last such stage's. */
int p2GetPassTexgenMode(void) {
    int stage;

    int mode = -1;
    int last;
    if (P2_STAGE_FLAG(p2CurrentProgram, P2_CAP_MULTIPASS)) {
        last = p2ExtraPassCount;
    } else {
        last = 0;
    }
    for (stage = 0; last >= stage; stage++) {
        unsigned int flags = p2ProgramFlags[stage];
        unsigned int textured = (flags >> P2_CAP_TEXTURE) & 1;
        unsigned int generated = (flags >> P2_CAP_TEXGEN) & 1;

        if (textured && generated) {
            const int &value = p2TexgenMode[stage];

            switch (value) {
            case P2_TEXGEN_LINEAR:
            case P2_TEXGEN_SPHERICAL:
            case P2_TEXGEN_EYE_MTC:
            case P2_TEXGEN_EYE_NORMAL:
                if (mode != P2_TEXGEN_LINEAR_COMBINED) {
                    mode = p2TexgenMode[stage];
                }
                break;
            case P2_TEXGEN_LINEAR_COMBINED:
                mode = P2_TEXGEN_LINEAR_COMBINED;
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
    /* a vector with the pass number; of pass 0 the second word is marked as unset */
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
    /* a GIF tag, and the registers as vectors of three words: the two of the value, and the address */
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
    *packet.word++ = P2_VIF_MASK_KEEP_XY;
    *packet.code++ = p2Tex0UploadUnpack;
    *packet.word++ = 0;
    *packet.word++ = 0;
    *packet.word++ = p2GsRegisterSets[0].tex0[1].half[0];
    *packet.word++ = p2GsRegisterSets[0].tex0[1].half[1];
    p2EndVif1Write(packet.word);
}

/* Lays out a particle block for `format`: a header, then rows that each hold what one VU1 batch takes. A row has an
 * array for each attribute, with the UNPACK that sends it ahead of it, and ends with the codes that start the program.
 * This works out how many particles a row holds, where its arrays start and where they go in VU1 memory, and returns
 * the block's size. */
int p2LayoutParticleFormat(Psx2ParticleFormat *format) {
    enum p2Primitive primitive;

    primitive = p2CurrentPrimitive;
    int vertexFormat = p2VertexFormat;
    p2VertexFormat = P2_FORMAT_RECORDING;
    p2VertexFormat |= format->colourCount ? P2_FORMAT_COLOURS : 0;
    p2VertexFormat |= format->texCoordCount ? P2_FORMAT_TEXCOORDS : 0;
    p2CurrentPrimitive = format->primitive;
    /* Width, height, rotation and lifetime share an array: how many words a particle has there. */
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
        p2VertexFormat |= P2_FORMAT_SPRITE_ROTATIONS;
        format->sizeWords = 3;
    }
    if (format->lifetimeCount) {
        p2VertexFormat |= P2_FORMAT_SPRITE_WORDS;
        format->sizeWords = 4;
    }
    /* The VU buffers as for a recorded list with these arrays tell how many vectors a batch holds. */
    p2DisplayListMode = P2_DISPLAY_LIST_COPIES;
    p2LayoutVuBuffers();
    p2DisplayListMode = 0;
    /* A particle has two vectors in an array, a value and its velocity, or three with an acceleration. */
    format->vectorsPerParticle = 2;
    if (format->positionCount == 3 || format->colourCount == 3 || format->rotationCount == 3 ||
        format->widthCount == 3 || format->heightCount == 3) {
        format->vectorsPerParticle = 3;
    }
    format->vertexFormat = P2_FORMAT_RECORDING;
    /* A row holds the particles of one batch, and it ends with a whole line or triangle. */
    format->keysPerRow = p2VuBuffers.batchVertexLimit / format->vectorsPerParticle;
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
    /* Where each array of a row starts, behind the VIF code that unpacks it: positions of 3 floats, colours of 4, `sizeWords`
     * words, texture coordinates of 2 floats; then the codes that start the program. */
    format->headerBytes = P2_PARTICLE_HEADER_BYTES;
    format->tagBytes = sizeof(p2VifCode);
    format->trailerBytes = P2_PARTICLE_TRAILER_BYTES;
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
        int width = p2ParticleSizeTerms(format);
        format->rowStride += format->tagBytes;
        format->sizeOffset = format->rowStride;
        if (p2VertexFormat & P2_FORMAT_SPRITE_SIZE_MODE0) {
            format->vertexFormat |= P2_FORMAT_SPRITE_SIZE_MODE0;
        } else if (p2VertexFormat & P2_FORMAT_SPRITE_SIZE_MODE1) {
            format->vertexFormat |= P2_FORMAT_SPRITE_SIZE_MODE1;
        }
        if (format->rotationCount) {
            format->vertexFormat |= P2_FORMAT_SPRITE_ROTATIONS;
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
    /* the row's end, the number of rows, and where the vertex format keeps each array in a batch buffer */
    format->endOffset = format->rowStride;
    format->rowStride += format->trailerBytes;
    /* The rows, and where their arrays go in VU1 memory. */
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

/* Writes the VIF codes of a particle block around the arrays of its rows, which the setters of p2SetParticlePosition and so on
 * fill. The VIF unpacks a row into a batch buffer and starts the program that draws it; so the block is a packet that can be
 * sent again and again. */
void p2WriteParticleBlockCodes(Psx2ParticleFormat *format) {
    unsigned char *rows;
    int remaining;

    int width = format->widthCount > format->heightCount ? format->widthCount : format->heightCount;
    width = width > format->rotationCount ? width : format->rotationCount;
    width = width > format->lifetimeCount ? width : format->lifetimeCount;
    unsigned int *word = (unsigned int *)format->data;
    *(p2VifCode *)word++ = p2ParticleBlockHeader[0];
    *(p2VifCode *)word++ = p2ParticleBlockHeader[1];
    *word++ = P2_VIF_MASK_KEEP_Y;
    remaining = format->count; /* particles, of this row and those behind it */
    rows = (unsigned char *)word;
    p2ParticleRowCodes[2].immediate = p2GetVuProgramAddress(p2ControlPrograms[P2_CONTROL_RENDER_LIST]);
    int sizeMotion = (unsigned char)(width - 2) << 16;
    p2VifCode *slot;
    for (int row = 0; row < format->rowCount; ) {
        /* The codes that unpack the row's arrays, each right ahead of its data. */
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
        /* The row's first unpack: how many particles it has, only whole primitives in the last row. 1 in z for the first row
         * says that its batch brings the time, in y; the others read it at P2_VU_PARTICLE_TIME. */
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
        /* The second: how the positions, colours and sizes move, a byte each: -1 not at all, 0 steadily, 1 accelerated. The
         * MSCAL starts the program. */
        *(p2VifCode *)word++ = p2ParticleRowCodes[1];
        *word = (unsigned char)(format->positionCount - 2);
        *word |= (unsigned char)(format->colourCount - 2) << 8;
        *word |= sizeMotion;
        word++;
        *(p2VifCode *)word++ = p2ParticleRowCodes[2];
    }
    /* NOPs up to the end of the last quadword. */
    for (; (int)word < (int)format->data + format->size; word++) {
        *(p2VifCode *)word = p2ParticleBlockNop;
    }
}
