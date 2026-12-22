/* Reads and writes the attributes of the particles in an igPsx2ParticleArray's block, and draws the particles.
 * The block holds the attributes as the VU1 program takes them: colours in GS units, half sizes, rotations in
 * turns. Each function takes one attribute's terms: its value, its velocity and its acceleration. */
#include "dw4/p2/p2core.h"
#include "dw4/p2/p2dma.h"
#include "dw4/p2/dmaChannel.h"
#include "dw4/p2/p2draw.h"
#include "dw4/p2/p2lighting.h"
#include "dw4/p2/p2packet.h"
#include "dw4/p2/psx2ParticleFormat.h"
#include "dw4/p2/renderState.h"

/* The STMASK pattern that leaves the second word of a vector written and the other three unchanged. */
#define P2_PARTICLE_TIME_MASK 0xF3F3F3F3

#define P2_TURNS_PER_RADIAN (0.5 / 3.14159265358979323846)
#define P2_RADIANS_PER_TURN (2.0 * 3.14159265358979323846)

/* The packets p2DrawParticles writes, from templates that keep their constant words. */
p2DmaTag p2ParticleDrawBlockTag = { 0, 0, 0, P2_DMA_TAG_REF };
p2DmaTag p2ParticleDrawHeaderTag = { 2, 0, 0, P2_DMA_TAG_CNT };
p2DmaTag p2ParticleDrawBatchTag = { 0, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2ParticleDrawFlushe = { 0, 0, P2_VIF_FLUSHE };
p2VifCode p2ParticleDrawLightProgramUnpack = { 0x2B, 1, P2_VIF_UNPACK_S };
p2VifCode p2ParticleDrawStmask = { 0, 0, P2_VIF_STMASK };
p2VifCode p2ParticleDrawTimeUnpack = { P2_VIF_UNPACK_RELATIVE, 1, P2_VIF_UNPACK_V2 | P2_VIF_UNPACK_MASKED };
p2VifCode p2ParticleDrawLifeUnpack = { 3 | P2_VIF_UNPACK_RELATIVE, 1, P2_VIF_UNPACK_V2 };
p2VifCode p2ParticleDrawUnpackV4 = { 0, 0, P2_VIF_UNPACK_V4 };
p2VifCode p2ParticleDrawUnpackV3 = { 0, 0, P2_VIF_UNPACK_V3 };
p2VifCode p2ParticleDrawUnpackV2 = { 0, 0, P2_VIF_UNPACK_V2 };
p2VifCode p2ParticleDrawUnpackS = { 0, 0, P2_VIF_UNPACK_S };
p2VifCode p2ParticleDrawBatchCodes[2] = {
    { P2_VIF_UNPACK_RELATIVE | P2_VIF_UNPACK_UNSIGNED, 1, P2_VIF_UNPACK_V4 | P2_VIF_UNPACK_BYTES | P2_VIF_UNPACK_MASKED },
    { 2 | P2_VIF_UNPACK_RELATIVE, 1, P2_VIF_UNPACK_V4 | P2_VIF_UNPACK_BYTES }
};
p2VifCode p2ParticleDrawMscal = { 0, 0, P2_VIF_MSCAL };
p2VifCode p2ParticleDrawNop;

/* How many terms the size array has of each particle: the most any attribute in it has. */
static inline int p2ParticleSizeTerms(const Psx2ParticleFormat *format) {
    int count = format->widthCount > format->heightCount ? format->widthCount : format->heightCount;

    count = count > format->rotationCount ? count : format->rotationCount;
    return count > format->lifetimeCount ? count : format->lifetimeCount;
}

/* Term n of a size array entry at p, whose terms are `words` floats each. */
static inline float *p2SizeTerm(char *p, int words, int n) {
    return (float *)(p + words * n * 4);
}

void p2SetParticlePosition(Psx2ParticleFormat *format, int index, const float *position, const float *velocity, const float *acceleration) {
    char *p;
    int row;
    int column;
    float *terms;

    p = format->data + 12;
    row = index / format->keysPerRow;
    p += row * format->rowStride;
    p += format->positionOffset;
    column = index % format->keysPerRow;
    p += column * format->positionCount * 12;
    terms = (float *)p;
    switch (format->positionCount) {
    case 3:
        terms[6] = acceleration[0];
        terms[7] = acceleration[1];
        terms[8] = acceleration[2];
    case 2:
        terms[3] = velocity[0];
        terms[4] = velocity[1];
        terms[5] = velocity[2];
    case 1:
        terms[0] = position[0];
        terms[1] = position[1];
        terms[2] = position[2];
    }
}

void p2SetParticleColour(Psx2ParticleFormat *format, int index, const float *colour, const float *velocity, const float *acceleration) {
    char *p;
    int row;
    int column;
    float *terms;

    p = format->data + 12;
    row = index / format->keysPerRow;
    p += row * format->rowStride;
    p += format->colourOffset;
    column = index % format->keysPerRow;
    p += column * format->colourCount * 16;
    terms = (float *)p;
    switch (format->colourCount) {
    case 3:
        terms[8] = 255.0f * acceleration[0];
        terms[9] = 255.0f * acceleration[1];
        terms[10] = 255.0f * acceleration[2];
        terms[11] = 128.0f * acceleration[3];
    case 2:
        terms[4] = 255.0f * velocity[0];
        terms[5] = 255.0f * velocity[1];
        terms[6] = 255.0f * velocity[2];
        terms[7] = 128.0f * velocity[3];
    case 1:
        terms[0] = 255.0f * colour[0];
        terms[1] = 255.0f * colour[1];
        terms[2] = 255.0f * colour[2];
        terms[3] = 128.0f * colour[3];
    }
}

void p2SetParticleSize(Psx2ParticleFormat *format, int index, const float *size, const float *velocity, const float *acceleration) {
    char *p;
    int row;
    int column;
    int words;
    int count;
    float *terms;

    p = format->data + 12;
    words = format->sizeWords;
    row = index / format->keysPerRow;
    column = index % format->keysPerRow;
    count = p2ParticleSizeTerms(format);
    p += row * format->rowStride;
    p += format->sizeOffset;
    p += words * (column * count) * 4;
    terms = (float *)p;
    if (words == 1) {
        switch (count) {
        case 3:
            terms[2] = 0.5f * acceleration[0];
        case 2:
            terms[1] = 0.5f * velocity[0];
        case 1:
            terms[0] = 0.5f * size[0];
        }
    } else if (words == 2) {
        switch (count) {
        case 3:
            terms[4] = 0.5f * acceleration[0];
            terms[5] = 0.5f * acceleration[1];
        case 2:
            terms[2] = 0.5f * velocity[0];
            terms[3] = 0.5f * velocity[1];
        case 1:
            terms[0] = 0.5f * size[0];
            terms[1] = 0.5f * size[1];
        }
    } else if (words >= 3) {
        switch (count) {
        case 3:
            p2SizeTerm(p, words, 2)[0] = 0.5f * acceleration[0];
            p2SizeTerm(p, words, 2)[1] = 0.5f * acceleration[1];
        case 2:
            p2SizeTerm(p, words, 1)[0] = 0.5f * velocity[0];
            p2SizeTerm(p, words, 1)[1] = 0.5f * velocity[1];
        case 1:
            terms[0] = 0.5f * size[0];
            terms[1] = 0.5f * size[1];
        }
    }
}

void p2SetParticleRotation(Psx2ParticleFormat *format, int index, const float *angle, const float *velocity, const float *acceleration) {
    char *p;
    int row;
    int column;
    int words;
    int count;
    float *terms;

    p = format->data + 12;
    words = format->sizeWords;
    row = index / format->keysPerRow;
    column = index % format->keysPerRow;
    count = p2ParticleSizeTerms(format);
    p += row * format->rowStride;
    p += format->sizeOffset;
    p += format->sizeWords * (column * count) * 4;
    terms = (float *)p;
    switch (count) {
    case 3:
        p2SizeTerm(p, words, 2)[2] = *acceleration * P2_TURNS_PER_RADIAN;
    case 2:
        p2SizeTerm(p, words, 1)[2] = *velocity * P2_TURNS_PER_RADIAN;
    case 1:
        terms[2] = *angle * P2_TURNS_PER_RADIAN;
    }
}

void p2SetParticleLifetime(Psx2ParticleFormat *format, int index, const float *offset, const float *scale) {
    char *p;
    int row;
    int column;
    int words;
    int count;
    float *terms;

    p = format->data + 12;
    words = format->sizeWords;
    row = index / format->keysPerRow;
    column = index % format->keysPerRow;
    count = p2ParticleSizeTerms(format);
    p += row * format->rowStride;
    p += format->sizeOffset;
    p += words * (column * count) * 4;
    terms = (float *)p;
    switch (count) {
    case 3:
        p2SizeTerm(p, words, 2)[3] = 0.0f;
    case 2:
        p2SizeTerm(p, words, 1)[3] = *scale;
    case 1:
        terms[3] = *offset;
    }
}

void p2SetParticleTexCoord(Psx2ParticleFormat *format, int index, const float *texCoord) {
    char *p;
    int row;
    int column;
    float *terms;

    p = format->data + 12;
    row = index / format->keysPerRow;
    p += row * format->rowStride;
    p += format->texCoordOffset;
    column = index % format->keysPerRow;
    p += column * format->texCoordCount * 8;
    terms = (float *)p;
    switch (format->texCoordCount) {
    case 1:
        terms[0] = texCoord[0];
        terms[1] = texCoord[1];
    }
}

void p2GetParticlePosition(Psx2ParticleFormat *format, int index, float *position, float *velocity, float *acceleration) {
    char *p;
    int row;
    int column;
    float *terms;

    p = format->data + 12;
    row = index / format->keysPerRow;
    p += row * format->rowStride;
    p += format->positionOffset;
    column = index % format->keysPerRow;
    p += column * format->positionCount * 12;
    terms = (float *)p;
    switch (format->positionCount) {
    case 3:
        acceleration[0] = terms[6];
        acceleration[1] = terms[7];
        acceleration[2] = terms[8];
    case 2:
        velocity[0] = terms[3];
        velocity[1] = terms[4];
        velocity[2] = terms[5];
    case 1:
        position[0] = terms[0];
        position[1] = terms[1];
        position[2] = terms[2];
    }
}

void p2GetParticleColour(Psx2ParticleFormat *format, int index, float *colour, float *velocity, float *acceleration) {
    char *p;
    int row;
    int column;
    float *terms;

    p = format->data + 12;
    row = index / format->keysPerRow;
    p += row * format->rowStride;
    p += format->colourOffset;
    column = index % format->keysPerRow;
    p += column * format->colourCount * 16;
    terms = (float *)p;
    switch (format->colourCount) {
    case 3:
        acceleration[0] = 0.00392156886f * terms[8];
        acceleration[1] = 0.00392156886f * terms[9];
        acceleration[2] = 0.00392156886f * terms[10];
        acceleration[3] = 0.0078125f * terms[11];
    case 2:
        velocity[0] = 0.00392156886f * terms[4];
        velocity[1] = 0.00392156886f * terms[5];
        velocity[2] = 0.00392156886f * terms[6];
        velocity[3] = 0.0078125f * terms[7];
    case 1:
        colour[0] = 0.00392156886f * terms[0];
        colour[1] = 0.00392156886f * terms[1];
        colour[2] = 0.00392156886f * terms[2];
        colour[3] = 0.0078125f * terms[3];
    }
}

void p2GetParticleSize(Psx2ParticleFormat *format, int index, float *size, float *velocity, float *acceleration) {
    char *p;
    int row;
    int column;
    int words;
    int count;
    float *terms;

    p = format->data + 12;
    words = format->sizeWords;
    row = index / format->keysPerRow;
    column = index % format->keysPerRow;
    count = p2ParticleSizeTerms(format);
    p += row * format->rowStride;
    p += format->sizeOffset;
    p += words * (column * count) * 4;
    terms = (float *)p;
    if (words == 1) {
        switch (count) {
        case 3:
            acceleration[0] = 2.0f * terms[2];
        case 2:
            velocity[0] = 2.0f * terms[1];
        case 1:
            size[0] = 2.0f * terms[0];
        }
    } else if (words == 2) {
        switch (count) {
        case 3:
            acceleration[0] = 2.0f * terms[4];
            acceleration[1] = 2.0f * terms[5];
        case 2:
            velocity[0] = 2.0f * terms[2];
            velocity[1] = 2.0f * terms[3];
        case 1:
            size[0] = 2.0f * terms[0];
            size[1] = 2.0f * terms[1];
        }
    } else if (words >= 3) {
        switch (count) {
        case 3:
            acceleration[0] = 2.0f * p2SizeTerm(p, words, 2)[0];
            acceleration[1] = 2.0f * p2SizeTerm(p, words, 2)[1];
        case 2:
            velocity[0] = 2.0f * p2SizeTerm(p, words, 1)[0];
            velocity[1] = 2.0f * p2SizeTerm(p, words, 1)[1];
        case 1:
            size[0] = 2.0f * terms[0];
            size[1] = 2.0f * terms[1];
        }
    }
}

void p2GetParticleRotation(Psx2ParticleFormat *format, int index, float *angle, float *velocity, float *acceleration) {
    char *p;
    int row;
    int column;
    int words;
    int count;
    float *terms;

    p = format->data + 12;
    words = format->sizeWords;
    row = index / format->keysPerRow;
    column = index % format->keysPerRow;
    count = p2ParticleSizeTerms(format);
    p += row * format->rowStride;
    p += format->sizeOffset;
    p += words * (column * count) * 4;
    terms = (float *)p;
    switch (count) {
    case 3:
        *acceleration = p2SizeTerm(p, words, 2)[2] * P2_RADIANS_PER_TURN;
    case 2:
        *velocity = p2SizeTerm(p, words, 1)[2] * P2_RADIANS_PER_TURN;
    case 1:
        *angle = terms[2] * P2_RADIANS_PER_TURN;
    }
}

void p2GetParticleLifetime(Psx2ParticleFormat *format, int index, float *offset, float *scale) {
    char *p;
    int row;
    int column;
    int words;
    int count;
    float *terms;

    p = format->data + 12;
    words = format->sizeWords;
    row = index / format->keysPerRow;
    column = index % format->keysPerRow;
    count = p2ParticleSizeTerms(format);
    p += row * format->rowStride;
    p += format->sizeOffset;
    p += words * (column * count) * 4;
    terms = (float *)p;
    switch (count) {
    case 3:
    case 2:
        *scale = p2SizeTerm(p, words, 1)[3];
    case 1:
        *offset = terms[3];
    }
}

void p2GetParticleTexCoord(Psx2ParticleFormat *format, int index, float *texCoord) {
    char *p;
    int row;
    int column;
    float *terms;

    p = format->data + 12;
    row = index / format->keysPerRow;
    p += row * format->rowStride;
    p += format->texCoordOffset;
    column = index % format->keysPerRow;
    p += column * format->texCoordCount * 8;
    terms = (float *)p;
    switch (format->texCoordCount) {
    case 1:
        texCoord[0] = terms[0];
        texCoord[1] = terms[1];
    }
}

/* n without the particles that would start a primitive the batch cannot finish. */
static inline unsigned int p2WholePrimitives(const Psx2ParticleFormat *format, unsigned int n) {
    switch (format->primitive) {
    case P2_PRIM_LINE:
        if (n % 2) {
            n -= n % 2;
        }
        break;
    case P2_PRIM_TRIANGLE:
        if (n % 3) {
            n -= n % 3;
        }
        break;
    case P2_PRIM_POINT:
    case P2_PRIM_LINE_STRIP:
    case P2_PRIM_TRIANGLE_STRIP:
    case P2_PRIM_TRIANGLE_FAN:
    case P2_PRIM_SPRITE:
        break;
    }
    return n;
}

/* Draws `count` particles from particle `first` on, at `time`. All of them come from the format's own packet
 * by reference; a part of them is decoded and packed into batches of one buffer each. The packets start with the
 * life span and the time the VU1 program moves the particles by. */
void p2DrawParticles(Psx2ParticleFormat *format, unsigned int count, unsigned int first, float time) {
    /* matching construct: the order of the declarations; declared at first use, spriteBytes takes another stack slot or n
     * another register */
    const unsigned char *spriteBytes;
    p2DmaTag *batch;
    unsigned int i;
    unsigned int *p;
    int index;
    unsigned int n;
    int sizeTerms;
    int sizeWords;
    float lifetime[2];
    float texCoord[2];
    float positions[3][3];
    float colours[3][4];
    float sizes[3][2];

    spriteBytes = p2SpriteBytes;
    p2CurrentParticleFormat = format;
    if (p2CurrentPrimitive != format->primitive) {
        p2CurrentPrimitive = format->primitive;
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_GIF_TAGS;
    }
    if (p2ConstantColour ^ (format->colourCount == 0)) {
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT;
        p2ConstantColour = format->colourCount == 0;
    }
    if ((p2VertexFormat ^ format->vertexFormat) & 0x3CF) {
        p2DirtyFlags |= P2_DIRTY_VU_BUFFERS;
        if ((p2VertexFormat & P2_FORMAT_SPRITE_BYTES) != (format->vertexFormat & P2_FORMAT_SPRITE_BYTES)) {
            p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_GIF_TAGS;
        }
    }
    if (p2DrawPipeline != P2_PIPELINE_PARTICLES) {
        p2DrawPipeline = P2_PIPELINE_PARTICLES;
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT | P2_DIRTY_VU_BUFFERS;
    }
    if (p2DirtyFlags != 0) {
        int vertexBlend = (p2ProgramFlags[p2CurrentProgram] >> P2_CAP_VERTEX_BLEND) & 1;

        p2ProgramFlags[p2CurrentProgram] &= ~(1 << P2_CAP_VERTEX_BLEND);
        p2VertexFormat = format->vertexFormat;
        if (format->primitive == P2_PRIM_SPRITE) {
            if (p2VertexFormat & P2_FORMAT_SPRITE_SIZE_MODE0) {
                p2SpriteSizeMode = 0;
            } else if (p2VertexFormat & P2_FORMAT_SPRITE_SIZE_MODE1) {
                p2SpriteSizeMode = 1;
            } else {
                p2SpriteSizeMode = 2;
            }
            /* only whether there are any is looked at */
            if (p2VertexFormat & P2_FORMAT_SPRITE_BYTES) {
                p2SpriteBytes = (const unsigned char *)1;
            } else {
                p2SpriteBytes = 0;
            }
        }
        p2PrepareRenderState(P2_DIRTY_ALL);
        p2SendRenderState(P2_DIRTY_ALL);
        p2VertexFormat &= ~P2_FORMAT_RECORDING;
        if (vertexBlend) {
            p2ProgramFlags[p2CurrentProgram] |= 1 << P2_CAP_VERTEX_BLEND;
        }
    }
    p = (unsigned int *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    if (p2LightCalcPending == 1) {
        p2ParticleDrawHeaderTag.qwc = 1;
        *(p2DmaTag *)p = p2ParticleDrawHeaderTag;
        p2ParticleDrawHeaderTag.qwc = 2;
        *(p2VifCode *)&p[4] = p2ParticleDrawNop;
        *(p2VifCode *)&p[5] = p2ParticleDrawFlushe;
        *(p2VifCode *)&p[6] = p2ParticleDrawLightProgramUnpack;
        p[7] = p2TakeLightProgramAddress();
        p += 8;
    }
    *(p2DmaTag *)p = p2ParticleDrawHeaderTag;
    *(p2VifCode *)&p[4] = p2ParticleDrawLifeUnpack;
    ((float *)p)[5] = format->lifeStart;
    ((float *)p)[6] = format->lifeEnd;
    *(p2VifCode *)&p[7] = p2ParticleDrawStmask;
    p[8] = P2_PARTICLE_TIME_MASK;
    *(p2VifCode *)&p[9] = p2ParticleDrawTimeUnpack;
    ((float *)p)[10] = time;
    ((float *)p)[11] = time;
    p += 12;
    if (count == format->count) {
        p2ParticleDrawBlockTag.addr = (unsigned int)format->data;
        p2ParticleDrawBlockTag.qwc = format->size >> 4;
        /* matching construct: an lvalue cast, which only MWCC takes: the stores go through the pointer before the step.
         * p2NextTag, or the step as a statement of its own, gives 4 bytes less */
        *((p2DmaTag *)p)++ = p2ParticleDrawBlockTag;
        p2EndVif1Write(p);
    } else {
        index = first;
        sizeTerms = p2ParticleSizeTerms(format);
        n = format->keysPerRow + 1 < count ? format->keysPerRow : (int)count;
        n = p2WholePrimitives(format, n);
        batch = (p2DmaTag *)p;
        *p2NextTag(p) = p2ParticleDrawBatchTag;
        for (i = 0; i < 3; i++) {
            p[i] = ((unsigned int *)format->data)[i];
        }
        p += i;
        while (index - first < count) {
            if (format->positionCount) {
                for (i = 0; i < n; i++) {
                    if (i == 0) {
                        p2ParticleDrawUnpackV3.num = n * format->positionCount;
                        p2ParticleDrawUnpackV3.immediate = format->positionAddress | P2_VIF_UNPACK_RELATIVE;
                        *(p2VifCode *)p++ = p2ParticleDrawUnpackV3;
                    }
                    p2GetParticlePosition(format, index + i, positions[0], positions[1], positions[2]);
                    switch (format->positionCount) {
                    case 3:
                        ((float *)p)[6] = positions[2][0];
                        ((float *)p)[7] = positions[2][1];
                        ((float *)p)[8] = positions[2][2];
                    case 2:
                        ((float *)p)[3] = positions[1][0];
                        ((float *)p)[4] = positions[1][1];
                        ((float *)p)[5] = positions[1][2];
                    case 1:
                        ((float *)p)[0] = positions[0][0];
                        ((float *)p)[1] = positions[0][1];
                        ((float *)p)[2] = positions[0][2];
                    }
                    p += format->positionCount * 3;
                }
            }
            if (format->colourCount) {
                for (i = 0; i < n; i++) {
                    if (i == 0) {
                        p2ParticleDrawUnpackV4.num = n * format->colourCount;
                        p2ParticleDrawUnpackV4.immediate = format->colourAddress | P2_VIF_UNPACK_RELATIVE;
                        *(p2VifCode *)p++ = p2ParticleDrawUnpackV4;
                    }
                    p2GetParticleColour(format, index + i, colours[0], colours[1], colours[2]);
                    switch (format->colourCount) {
                    case 3:
                        ((float *)p)[8] = 255.0f * colours[2][0];
                        ((float *)p)[9] = 255.0f * colours[2][1];
                        ((float *)p)[10] = 255.0f * colours[2][2];
                        ((float *)p)[11] = 255.0f * colours[2][3];
                    case 2:
                        ((float *)p)[4] = 255.0f * colours[1][0];
                        ((float *)p)[5] = 255.0f * colours[1][1];
                        ((float *)p)[6] = 255.0f * colours[1][2];
                        ((float *)p)[7] = 255.0f * colours[1][3];
                    case 1:
                        ((float *)p)[0] = 255.0f * colours[0][0];
                        ((float *)p)[1] = 255.0f * colours[0][1];
                        ((float *)p)[2] = 255.0f * colours[0][2];
                        ((float *)p)[3] = 255.0f * colours[0][3];
                    }
                    p += format->colourCount * 4;
                }
            }
            if (format->sizeWords) {
                sizeWords = format->sizeWords;
                for (i = 0; i < n; i++) {
                    /* the rotation is not decoded: what is packed for it is the word behind the term's size */
                    p2GetParticleSize(format, index + i, sizes[0], sizes[1], sizes[2]);
                    if (sizeWords == 1) {
                        if (i == 0) {
                            p2ParticleDrawUnpackS.num = n * sizeTerms;
                            p2ParticleDrawUnpackS.immediate = format->sizeAddress | P2_VIF_UNPACK_RELATIVE;
                            *(p2VifCode *)p++ = p2ParticleDrawUnpackS;
                        }
                        switch (sizeTerms) {
                        case 3:
                            ((float *)p)[2] = 0.5f * sizes[2][0];
                        case 2:
                            ((float *)p)[1] = 0.5f * sizes[1][0];
                        case 1:
                            ((float *)p)[0] = 0.5f * sizes[0][0];
                        }
                        p += sizeTerms;
                    } else if (sizeWords == 2) {
                        if (i == 0) {
                            p2ParticleDrawUnpackV2.num = n * sizeTerms;
                            p2ParticleDrawUnpackV2.immediate = format->sizeAddress | P2_VIF_UNPACK_RELATIVE;
                            *(p2VifCode *)p++ = p2ParticleDrawUnpackV2;
                        }
                        switch (sizeTerms) {
                        case 3:
                            ((float *)p)[4] = 0.5f * sizes[2][0];
                            ((float *)p)[5] = 0.5f * sizes[2][1];
                        case 2:
                            ((float *)p)[2] = 0.5f * sizes[1][0];
                            ((float *)p)[3] = 0.5f * sizes[1][1];
                        case 1:
                            ((float *)p)[0] = 0.5f * sizes[0][0];
                            ((float *)p)[1] = 0.5f * sizes[0][1];
                        }
                        p += sizeTerms * 2;
                    } else if (sizeWords == 3) {
                        if (i == 0) {
                            p2ParticleDrawUnpackV3.num = n * sizeTerms;
                            p2ParticleDrawUnpackV3.immediate = format->sizeAddress | P2_VIF_UNPACK_RELATIVE;
                            *(p2VifCode *)p++ = p2ParticleDrawUnpackV3;
                        }
                        switch (sizeTerms) {
                        case 3:
                            ((float *)p)[6] = 0.5f * sizes[2][0];
                            ((float *)p)[7] = 0.5f * sizes[2][1];
                            ((float *)p)[8] = P2_TURNS_PER_RADIAN * sizes[2][2];
                        case 2:
                            ((float *)p)[3] = 0.5f * sizes[1][0];
                            ((float *)p)[4] = 0.5f * sizes[1][1];
                            ((float *)p)[5] = P2_TURNS_PER_RADIAN * sizes[1][2];
                        case 1:
                            ((float *)p)[0] = 0.5f * sizes[0][0];
                            ((float *)p)[1] = 0.5f * sizes[0][1];
                            ((float *)p)[2] = P2_TURNS_PER_RADIAN * sizes[0][2];
                        }
                        p += sizeTerms * 3;
                    } else {
                        p2GetParticleLifetime(format, index + i, &lifetime[0], &lifetime[1]);
                        if (i == 0) {
                            p2ParticleDrawUnpackV4.num = n * sizeTerms;
                            p2ParticleDrawUnpackV4.immediate = format->sizeAddress | P2_VIF_UNPACK_RELATIVE;
                            *(p2VifCode *)p++ = p2ParticleDrawUnpackV4;
                        }
                        switch (sizeTerms) {
                        case 3:
                            ((float *)p)[8] = 0.5f * sizes[2][0];
                            ((float *)p)[9] = 0.5f * sizes[2][1];
                            ((float *)p)[10] = P2_TURNS_PER_RADIAN * sizes[2][2];
                            ((float *)p)[11] = 0.0f;
                        case 2:
                            ((float *)p)[4] = 0.5f * sizes[1][0];
                            ((float *)p)[5] = 0.5f * sizes[1][1];
                            ((float *)p)[6] = P2_TURNS_PER_RADIAN * sizes[1][2];
                            ((float *)p)[7] = lifetime[1];
                        case 1:
                            ((float *)p)[0] = 0.5f * sizes[0][0];
                            ((float *)p)[1] = 0.5f * sizes[0][1];
                            ((float *)p)[2] = P2_TURNS_PER_RADIAN * sizes[0][2];
                            ((float *)p)[3] = lifetime[0];
                        }
                        p += sizeTerms * 4;
                    }
                }
            }
            if (format->texCoordCount) {
                for (i = 0; i < n; i++) {
                    if (i == 0) {
                        p2ParticleDrawUnpackV2.num = n * format->texCoordCount;
                        p2ParticleDrawUnpackV2.immediate = format->texCoordAddress | P2_VIF_UNPACK_RELATIVE;
                        *(p2VifCode *)p++ = p2ParticleDrawUnpackV2;
                    }
                    p2GetParticleTexCoord(format, index + i, texCoord);
                    switch (format->texCoordCount) {
                    case 1:
                        ((float *)p)[0] = texCoord[0];
                        ((float *)p)[1] = texCoord[1];
                    }
                    p += format->texCoordCount * 2;
                }
            }
            /* the particles in the buffer and whether they are the first, then the terms of each attribute */
            *(p2VifCode *)p++ = p2ParticleDrawBatchCodes[0];
            *p++ = n | (index == first) << 16;
            *(p2VifCode *)p++ = p2ParticleDrawBatchCodes[1];
            *p = (unsigned char)(format->positionCount - 2);
            *p |= (unsigned char)(format->colourCount - 2) << 8;
            *p |= (unsigned char)(sizeTerms - 2) << 16;
            p++;
            *(p2VifCode *)p++ = p2ParticleDrawMscal;
            while ((unsigned int)p & 0xF) {
                *(p2VifCode *)p++ = p2ParticleDrawNop;
            }
            batch->qwc = ((int)p - (int)batch) / 16 - 1;
            p2EndVif1Write(p);
            index += n;
            n = count - (index - first);
            if (format->keysPerRow + 1 < n) {
                n = format->keysPerRow;
            }
            n = p2WholePrimitives(format, n);
            p = (unsigned int *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
            batch = (p2DmaTag *)p;
            *p2NextTag(p) = p2ParticleDrawBatchTag;
        }
    }
    p2SpriteBytes = spriteBytes;
    p2CurrentParticleFormat = 0;
}
