/* Reads and writes the attributes of the particles in an igPsx2ParticleArray's block, and draws the particles.
 * The block holds the attributes as the VU1 program takes them: colours in GS units, half sizes, rotations in
 * turns. Each function takes one attribute's terms: its value, its velocity and its acceleration. */
#include "dw4/p2/p2core.h"
#include "dw4/p2/p2dma.h"
#include "dw4/p2/dmaChannel.h"
#include "dw4/p2/p2draw.h"
#include "dw4/p2/p2packet.h"
#include "dw4/p2/p2vif.h"
#include "dw4/p2/psx2ParticleFormat.h"
#include "dw4/p2/renderState.h"
#include "dw4/maths/igMath.h"

#define P2_TURNS_PER_RADIAN (0.5 / IGPI)
#define P2_RADIANS_PER_TURN (2.0 * IGPI)

/* One term of an attribute, as VU1 takes it: three floats, */
static inline void p2PutVectorTerm(float *term, const float *vector) {
    term[0] = vector[0];
    term[1] = vector[1];
    term[2] = vector[2];
}

/* a colour in the GS's units, */
static inline void p2PutColourTerm(float *term, const float *colour) {
    term[0] = P2_COLOUR_ONE * colour[0];
    term[1] = P2_COLOUR_ONE * colour[1];
    term[2] = P2_COLOUR_ONE * colour[2];
    term[3] = P2_ALPHA_ONE * colour[3];
}

/* half a width and half a height. */
static inline void p2PutSizeTerm(float *term, const float *size) {
    term[0] = 0.5f * size[0];
    term[1] = 0.5f * size[1];
}

/* The packets p2DrawParticles writes, from templates that keep their constant words. */
p2DmaTag p2ParticleDrawBlockTag = { 0, 0, 0, P2_DMA_TAG_REF };
p2DmaTag p2ParticleDrawHeaderTag = { 2, 0, 0, P2_DMA_TAG_CNT };
p2DmaTag p2ParticleDrawBatchTag = { 0, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2ParticleDrawFlushe = { 0, 0, P2_VIF_FLUSHE };
p2VifCode p2ParticleDrawLightProgramUnpack = { P2_VU_PARTICLE_TIME, 1, P2_VIF_UNPACK_S };
p2VifCode p2ParticleDrawStmask = { 0, 0, P2_VIF_STMASK };
p2VifCode p2ParticleDrawTimeUnpack = { P2_VIF_UNPACK_RELATIVE, 1, P2_VIF_UNPACK_V2 | P2_VIF_UNPACK_MASKED };
p2VifCode p2ParticleDrawLifeUnpack = { 3 | P2_VIF_UNPACK_RELATIVE, 1, P2_VIF_UNPACK_V2 };
p2VifCode p2ParticleDrawUnpackV4 = { 0, 0, P2_VIF_UNPACK_V4 };
p2VifCode p2ParticleDrawUnpackV3 = { 0, 0, P2_VIF_UNPACK_V3 };
p2VifCode p2ParticleDrawUnpackV2 = { 0, 0, P2_VIF_UNPACK_V2 };
p2VifCode p2ParticleDrawUnpackS = { 0, 0, P2_VIF_UNPACK_S };
/* A batch's two unpacks and the MSCAL behind them; the rest of the array is unused. */
p2VifCode p2ParticleDrawBatchCodes[5] = {
    { P2_VIF_UNPACK_RELATIVE | P2_VIF_UNPACK_UNSIGNED, 1, P2_VIF_UNPACK_V4 | P2_VIF_UNPACK_BYTES | P2_VIF_UNPACK_MASKED },
    { 2 | P2_VIF_UNPACK_RELATIVE, 1, P2_VIF_UNPACK_V4 | P2_VIF_UNPACK_BYTES },
    { 0, 0, P2_VIF_MSCAL }
};
p2VifCode p2ParticleDrawNop;

/* What the words of a size term are. A format has only as many of them as it needs (sizeWords). */
enum {
    P2_SIZE_WIDTH,
    P2_SIZE_HEIGHT,
    P2_SIZE_ROTATION,
    P2_SIZE_LIFETIME            /* with the value the offset of the age, with the velocity its scale */
};

/* A term of a size array's entry: 0 the value, 1 the velocity, 2 the acceleration, `words` floats each. */
static inline float *p2SizeTerm(char *entry, int words, int term) {
    return (float *)(entry + words * term * sizeof(float));
}

/* Where the terms of particle `index` start in an array `offset` bytes into each row, with `count` terms to a particle. */
static inline float *p2ParticleTerms(const Psx2ParticleFormat *format, int index, int offset, int count, int termBytes) {
    char *data = format->data + P2_PARTICLE_HEADER_BYTES;
    int row = index / format->keysPerRow;
    data += row * format->rowStride;
    data += offset;
    int column = index % format->keysPerRow;
    data += column * count * termBytes;
    return (float *)data;
}

/* The three setters below write as many terms as the format has: the cases fall through from the last term to the first. */
void p2SetParticlePosition(Psx2ParticleFormat *format, int index, const float *position, const float *velocity, const float *acceleration) {
    float *terms = p2ParticleTerms(format, index, format->positionOffset, format->positionCount, 3 * sizeof(float));
    switch (format->positionCount) {
    case 3:
        p2PutVectorTerm(terms + 6, acceleration);
    case 2:
        p2PutVectorTerm(terms + 3, velocity);
    case 1:
        p2PutVectorTerm(terms, position);
    }
}

void p2SetParticleColour(Psx2ParticleFormat *format, int index, const float *colour, const float *velocity, const float *acceleration) {
    float *terms = p2ParticleTerms(format, index, format->colourOffset, format->colourCount, 4 * sizeof(float));
    switch (format->colourCount) {
    case 3:
        p2PutColourTerm(terms + 8, acceleration);
    case 2:
        p2PutColourTerm(terms + 4, velocity);
    case 1:
        p2PutColourTerm(terms, colour);
    }
}

/* `size` is the width and the height. The array has 1 to 4 words a term: with one it is the width alone, and with more than
 * two the rotation and the lifetime stand behind the size. */
void p2SetParticleSize(Psx2ParticleFormat *format, int index, const float *size, const float *velocity, const float *acceleration) {
    char *data = format->data + P2_PARTICLE_HEADER_BYTES;
    int words = format->sizeWords;
    int row = index / format->keysPerRow;
    int column = index % format->keysPerRow;
    int count = p2ParticleSizeTerms(format);
    data += row * format->rowStride;
    data += format->sizeOffset;
    data += words * (column * count) * sizeof(float);
    float *terms = (float *)data;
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
            p2PutSizeTerm(terms + 4, acceleration);
        case 2:
            p2PutSizeTerm(terms + 2, velocity);
        case 1:
            p2PutSizeTerm(terms, size);
        }
    } else if (words >= 3) {
        switch (count) {
        case 3:
            p2PutSizeTerm(p2SizeTerm(data, words, 2), acceleration);
        case 2:
            p2PutSizeTerm(p2SizeTerm(data, words, 1), velocity);
        case 1:
            p2PutSizeTerm(terms, size);
        }
    }
}

void p2SetParticleRotation(Psx2ParticleFormat *format, int index, const float *angle, const float *velocity, const float *acceleration) {
    char *data = format->data + P2_PARTICLE_HEADER_BYTES;
    int words = format->sizeWords;
    int row = index / format->keysPerRow;
    int column = index % format->keysPerRow;
    int count = p2ParticleSizeTerms(format);
    data += row * format->rowStride;
    data += format->sizeOffset;
    data += format->sizeWords * (column * count) * 4;
    float *terms = (float *)data;
    switch (count) {
    case 3:
        p2SizeTerm(data, words, 2)[P2_SIZE_ROTATION] = *acceleration * P2_TURNS_PER_RADIAN;
    case 2:
        p2SizeTerm(data, words, 1)[P2_SIZE_ROTATION] = *velocity * P2_TURNS_PER_RADIAN;
    case 1:
        terms[P2_SIZE_ROTATION] = *angle * P2_TURNS_PER_RADIAN;
    }
}

/* The lifetime stands in the fourth word of the size terms: the offset of the particle's age with the value, its
 * scale with the velocity. The program multiplies the scale by the time and adds the offset. */
void p2SetParticleLifetime(Psx2ParticleFormat *format, int index, const float *offset, const float *scale) {
    char *data = format->data + P2_PARTICLE_HEADER_BYTES;
    int words = format->sizeWords;
    int row = index / format->keysPerRow;
    int column = index % format->keysPerRow;
    int count = p2ParticleSizeTerms(format);
    data += row * format->rowStride;
    data += format->sizeOffset;
    data += words * (column * count) * sizeof(float);
    float *terms = (float *)data;
    switch (count) {
    case 3:
        p2SizeTerm(data, words, 2)[P2_SIZE_LIFETIME] = 0.0f;
    case 2:
        p2SizeTerm(data, words, 1)[P2_SIZE_LIFETIME] = *scale;
    case 1:
        terms[P2_SIZE_LIFETIME] = *offset;
    }
}

void p2SetParticleTexCoord(Psx2ParticleFormat *format, int index, const float *texCoord) {
    float *terms = p2ParticleTerms(format, index, format->texCoordOffset, format->texCoordCount, 2 * sizeof(float));
    switch (format->texCoordCount) {
    case 1:
        terms[0] = texCoord[0];
        terms[1] = texCoord[1];
    }
}

void p2GetParticlePosition(Psx2ParticleFormat *format, int index, float *position, float *velocity, float *acceleration) {
    float *terms = p2ParticleTerms(format, index, format->positionOffset, format->positionCount, 3 * sizeof(float));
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

/* p2PutColourTerm the other way round. */
static inline void p2GetColourTerm(const float *term, float *colour) {
    colour[0] = (1.0f / P2_COLOUR_ONE) * term[0];
    colour[1] = (1.0f / P2_COLOUR_ONE) * term[1];
    colour[2] = (1.0f / P2_COLOUR_ONE) * term[2];
    colour[3] = (1.0f / P2_ALPHA_ONE) * term[3];
}

void p2GetParticleColour(Psx2ParticleFormat *format, int index, float *colour, float *velocity, float *acceleration) {
    float *terms = p2ParticleTerms(format, index, format->colourOffset, format->colourCount, 4 * sizeof(float));
    switch (format->colourCount) {
    case 3:
        p2GetColourTerm(terms + 8, acceleration);
    case 2:
        p2GetColourTerm(terms + 4, velocity);
    case 1:
        p2GetColourTerm(terms, colour);
    }
}

void p2GetParticleSize(Psx2ParticleFormat *format, int index, float *size, float *velocity, float *acceleration) {
    char *data = format->data + P2_PARTICLE_HEADER_BYTES;
    int words = format->sizeWords;
    int row = index / format->keysPerRow;
    int column = index % format->keysPerRow;
    int count = p2ParticleSizeTerms(format);
    data += row * format->rowStride;
    data += format->sizeOffset;
    data += words * (column * count) * sizeof(float);
    float *terms = (float *)data;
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
            acceleration[0] = 2.0f * p2SizeTerm(data, words, 2)[0];
            acceleration[1] = 2.0f * p2SizeTerm(data, words, 2)[1];
        case 2:
            velocity[0] = 2.0f * p2SizeTerm(data, words, 1)[0];
            velocity[1] = 2.0f * p2SizeTerm(data, words, 1)[1];
        case 1:
            size[0] = 2.0f * terms[0];
            size[1] = 2.0f * terms[1];
        }
    }
}

void p2GetParticleRotation(Psx2ParticleFormat *format, int index, float *angle, float *velocity, float *acceleration) {
    char *data = format->data + P2_PARTICLE_HEADER_BYTES;
    int words = format->sizeWords;
    int row = index / format->keysPerRow;
    int column = index % format->keysPerRow;
    int count = p2ParticleSizeTerms(format);
    data += row * format->rowStride;
    data += format->sizeOffset;
    data += words * (column * count) * sizeof(float);
    float *terms = (float *)data;
    switch (count) {
    case 3:
        *acceleration = p2SizeTerm(data, words, 2)[P2_SIZE_ROTATION] * P2_RADIANS_PER_TURN;
    case 2:
        *velocity = p2SizeTerm(data, words, 1)[P2_SIZE_ROTATION] * P2_RADIANS_PER_TURN;
    case 1:
        *angle = terms[P2_SIZE_ROTATION] * P2_RADIANS_PER_TURN;
    }
}

/* Reads what p2SetParticleLifetime wrote for particle `index`: finds its row in the block, its column in the row, and
 * there the first of its size terms. The offset stands in that term, the scale in the second. The cases fall through:
 * three terms hold no more of the lifetime than two, and with a single term `scale` is left as it is. */
void p2GetParticleLifetime(Psx2ParticleFormat *format, int index, float *offset, float *scale) {
    int row;

    char *data = format->data + P2_PARTICLE_HEADER_BYTES;
    int words = format->sizeWords;
    row = index / format->keysPerRow;
    int column = index % format->keysPerRow;
    int count = p2ParticleSizeTerms(format);
    data += row * format->rowStride;
    data += format->sizeOffset;
    data += words * (column * count) * sizeof(float);
    float *terms = (float *)data;
    switch (count) {
    case 3:
    case 2:
        *scale = p2SizeTerm(data, words, 1)[P2_SIZE_LIFETIME];
    case 1:
        *offset = terms[P2_SIZE_LIFETIME];
    }
}

void p2GetParticleTexCoord(Psx2ParticleFormat *format, int index, float *texCoord) {
    float *terms = p2ParticleTerms(format, index, format->texCoordOffset, format->texCoordCount, 2 * sizeof(float));
    switch (format->texCoordCount) {
    case 1:
        texCoord[0] = terms[0];
        texCoord[1] = terms[1];
    }
}

/* Draws `count` particles from particle `first` on, at `time`. The VU1 program works out each particle's place, size
 * and colour from its terms: value + velocity * time + acceleration * time * time. So the format's block can be sent
 * again and again as it is, by reference, when all particles are drawn. For a part of them the block does not fit;
 * their terms are then read out of it and packed into batches of their own, laid out like its rows. */
void p2DrawParticles(Psx2ParticleFormat *format, unsigned int count, unsigned int first, float time) {
    /* matching construct: the order of the declarations; declared at first use, spriteRotations takes another stack slot or n
     * another register */
    unsigned int *packet;
    int index;
    float lifetime[2];
    float texCoord[2];
    float positions[3][3];
    float colours[3][4];
    float sizes[3][2];

    const float *spriteRotations = p2SpriteRotations;
    /* what differs from the last draw: the primitive, whether particles bring a colour, the arrays, the kind of
     * program */
    p2CurrentParticleFormat = format;
    if (p2CurrentPrimitive != format->primitive) {
        p2CurrentPrimitive = format->primitive;
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_GIF_TAGS;
    }
    if (p2ConstantColour ^ (format->colourCount == 0)) {
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT;
        p2ConstantColour = format->colourCount == 0;
    }
    if ((p2VertexFormat ^ format->vertexFormat) & P2_FORMAT_LAYOUT) {
        p2DirtyFlags |= P2_DIRTY_VU_BUFFERS;
        if ((p2VertexFormat & P2_FORMAT_SPRITE_ROTATIONS) != (format->vertexFormat & P2_FORMAT_SPRITE_ROTATIONS)) {
            p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_GIF_TAGS;
        }
    }
    if (p2DrawPipeline != P2_PIPELINE_PARTICLES) {
        p2DrawPipeline = P2_PIPELINE_PARTICLES;
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT | P2_DIRTY_VU_BUFFERS;
    }
    if (p2DirtyFlags != 0) {
        int vertexBlend = p2ProgramHas(p2CurrentProgram, P2_CAP_VERTEX_BLEND);

        /* particles are not skinned: the render state is worked out with the switch off */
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
            if (p2VertexFormat & P2_FORMAT_SPRITE_ROTATIONS) {
                p2SpriteRotations = (const float *)1;
            } else {
                p2SpriteRotations = 0;
            }
        }
        p2PrepareRenderState(P2_DIRTY_ALL);
        p2SendRenderState(P2_DIRTY_ALL);
        p2VertexFormat &= ~P2_FORMAT_RECORDING;
        if (vertexBlend) {
            p2ProgramFlags[p2CurrentProgram] |= 1 << P2_CAP_VERTEX_BLEND;
        }
    }
    packet = (unsigned int *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    /* the program that takes up new lights and matrices runs ahead of the particles' own */
    if (p2LightCalcPending == 1) {
        p2ParticleDrawHeaderTag.qwc = 1;
        *(p2DmaTag *)packet = p2ParticleDrawHeaderTag;
        p2ParticleDrawHeaderTag.qwc = 2;
        *(p2VifCode *)&packet[4] = p2ParticleDrawNop;
        *(p2VifCode *)&packet[5] = p2ParticleDrawFlushe;
        *(p2VifCode *)&packet[6] = p2ParticleDrawLightProgramUnpack;
        packet[7] = p2TakeLightProgramAddress();
        packet += 8;
    }
    /* the header: the span of ages that are drawn, and the time, which the mask lets into one word of its vector */
    *(p2DmaTag *)packet = p2ParticleDrawHeaderTag;
    *(p2VifCode *)&packet[4] = p2ParticleDrawLifeUnpack;
    ((float *)packet)[5] = format->lifeStart;
    ((float *)packet)[6] = format->lifeEnd;
    *(p2VifCode *)&packet[7] = p2ParticleDrawStmask;
    packet[8] = P2_VIF_MASK_KEEP_XZW;
    *(p2VifCode *)&packet[9] = p2ParticleDrawTimeUnpack;
    ((float *)packet)[10] = time;
    ((float *)packet)[11] = time;
    packet += 12;
    unsigned int i;
    unsigned int batchSize;
    if (count == format->count) {
        p2ParticleDrawBlockTag.addr = (unsigned int)format->data;
        p2ParticleDrawBlockTag.qwc = format->size >> 4;
        /* matching construct: an lvalue cast, which only MWCC takes: the stores go through the pointer before the step.
         * p2NextTag, or the step as a statement of its own, gives 4 bytes less */
        *((p2DmaTag *)packet)++ = p2ParticleDrawBlockTag;
        p2EndVif1Write(packet);
    } else {
        /* Batches of a row's particles, or of what is left when that is at most one more. Each is a DMA tag with the arrays behind
         * it; the first has the block's header before them. */
        index = first;
        int sizeTerms = p2ParticleSizeTerms(format);
        batchSize = format->keysPerRow + 1 < count ? format->keysPerRow : (int)count;
        batchSize = p2WholePrimitives(format, batchSize);
        p2DmaTag *batch = (p2DmaTag *)packet;
        *p2NextTag(packet) = p2ParticleDrawBatchTag;
        for (i = 0; i < 3; i++) {
            packet[i] = ((unsigned int *)format->data)[i];
        }
        packet += i;
        while (index - first < count) {
            /* the positions: an UNPACK for all of the batch, then each particle's terms */
            if (format->positionCount) {
                for (i = 0; i < batchSize; i++) {
                    if (i == 0) {
                        p2ParticleDrawUnpackV3.num = batchSize * format->positionCount;
                        p2ParticleDrawUnpackV3.immediate = format->positionAddress | P2_VIF_UNPACK_RELATIVE;
                        *(p2VifCode *)packet++ = p2ParticleDrawUnpackV3;
                    }
                    p2GetParticlePosition(format, index + i, positions[0], positions[1], positions[2]);
                    switch (format->positionCount) {
                    case 3:
                        p2PutVectorTerm((float *)packet + 6, positions[2]);
                    case 2:
                        p2PutVectorTerm((float *)packet + 3, positions[1]);
                    case 1:
                        p2PutVectorTerm((float *)packet, positions[0]);
                    }
                    packet += format->positionCount * 3;
                }
            }
            /* the colours */
            if (format->colourCount) {
                for (i = 0; i < batchSize; i++) {
                    if (i == 0) {
                        p2ParticleDrawUnpackV4.num = batchSize * format->colourCount;
                        p2ParticleDrawUnpackV4.immediate = format->colourAddress | P2_VIF_UNPACK_RELATIVE;
                        *(p2VifCode *)packet++ = p2ParticleDrawUnpackV4;
                    }
                    p2GetParticleColour(format, index + i, colours[0], colours[1], colours[2]);
                    switch (format->colourCount) {
                    /* A bug of the original: the alpha is scaled by 255 too, twice what p2SetParticleColour writes. */
                    case 3:
                        ((float *)packet)[8] = P2_COLOUR_ONE * colours[2][0];
                        ((float *)packet)[9] = P2_COLOUR_ONE * colours[2][1];
                        ((float *)packet)[10] = P2_COLOUR_ONE * colours[2][2];
                        ((float *)packet)[11] = P2_COLOUR_ONE * colours[2][3];
                    case 2:
                        ((float *)packet)[4] = P2_COLOUR_ONE * colours[1][0];
                        ((float *)packet)[5] = P2_COLOUR_ONE * colours[1][1];
                        ((float *)packet)[6] = P2_COLOUR_ONE * colours[1][2];
                        ((float *)packet)[7] = P2_COLOUR_ONE * colours[1][3];
                    case 1:
                        ((float *)packet)[0] = P2_COLOUR_ONE * colours[0][0];
                        ((float *)packet)[1] = P2_COLOUR_ONE * colours[0][1];
                        ((float *)packet)[2] = P2_COLOUR_ONE * colours[0][2];
                        ((float *)packet)[3] = P2_COLOUR_ONE * colours[0][3];
                    }
                    packet += format->colourCount * 4;
                }
            }
            /* the sizes with what shares their terms: 1 word the width; 2 the height too; 3 a rotation; 4 the
             * lifetime */
            if (format->sizeWords) {
                int sizeWords = format->sizeWords;
                for (i = 0; i < batchSize; i++) {
                    /* the rotation is not decoded: what is packed for it is the word behind the term's size */
                    p2GetParticleSize(format, index + i, sizes[0], sizes[1], sizes[2]);
                    if (sizeWords == 1) {
                        if (i == 0) {
                            p2ParticleDrawUnpackS.num = batchSize * sizeTerms;
                            p2ParticleDrawUnpackS.immediate = format->sizeAddress | P2_VIF_UNPACK_RELATIVE;
                            *(p2VifCode *)packet++ = p2ParticleDrawUnpackS;
                        }
                        switch (sizeTerms) {
                        case 3:
                            ((float *)packet)[2] = 0.5f * sizes[2][0];
                        case 2:
                            ((float *)packet)[1] = 0.5f * sizes[1][0];
                        case 1:
                            ((float *)packet)[0] = 0.5f * sizes[0][0];
                        }
                        packet += sizeTerms;
                    } else if (sizeWords == 2) {
                        if (i == 0) {
                            p2ParticleDrawUnpackV2.num = batchSize * sizeTerms;
                            p2ParticleDrawUnpackV2.immediate = format->sizeAddress | P2_VIF_UNPACK_RELATIVE;
                            *(p2VifCode *)packet++ = p2ParticleDrawUnpackV2;
                        }
                        switch (sizeTerms) {
                        case 3:
                            p2PutSizeTerm((float *)packet + 4, sizes[2]);
                        case 2:
                            p2PutSizeTerm((float *)packet + 2, sizes[1]);
                        case 1:
                            p2PutSizeTerm((float *)packet, sizes[0]);
                        }
                        packet += sizeTerms * 2;
                    } else if (sizeWords == 3) {
                        if (i == 0) {
                            p2ParticleDrawUnpackV3.num = batchSize * sizeTerms;
                            p2ParticleDrawUnpackV3.immediate = format->sizeAddress | P2_VIF_UNPACK_RELATIVE;
                            *(p2VifCode *)packet++ = p2ParticleDrawUnpackV3;
                        }
                        switch (sizeTerms) {
                        case 3:
                            p2PutSizeTerm((float *)packet + 6, sizes[2]);
                            ((float *)packet)[8] = P2_TURNS_PER_RADIAN * sizes[2][2];
                        case 2:
                            p2PutSizeTerm((float *)packet + 3, sizes[1]);
                            ((float *)packet)[5] = P2_TURNS_PER_RADIAN * sizes[1][2];
                        case 1:
                            p2PutSizeTerm((float *)packet, sizes[0]);
                            ((float *)packet)[2] = P2_TURNS_PER_RADIAN * sizes[0][2];
                        }
                        packet += sizeTerms * 3;
                    } else {
                        p2GetParticleLifetime(format, index + i, &lifetime[0], &lifetime[1]);
                        if (i == 0) {
                            p2ParticleDrawUnpackV4.num = batchSize * sizeTerms;
                            p2ParticleDrawUnpackV4.immediate = format->sizeAddress | P2_VIF_UNPACK_RELATIVE;
                            *(p2VifCode *)packet++ = p2ParticleDrawUnpackV4;
                        }
                        switch (sizeTerms) {
                        case 3:
                            p2PutSizeTerm((float *)packet + 8, sizes[2]);
                            ((float *)packet)[10] = P2_TURNS_PER_RADIAN * sizes[2][2];
                            ((float *)packet)[11] = 0.0f;
                        case 2:
                            p2PutSizeTerm((float *)packet + 4, sizes[1]);
                            ((float *)packet)[6] = P2_TURNS_PER_RADIAN * sizes[1][2];
                            ((float *)packet)[7] = lifetime[1];
                        case 1:
                            p2PutSizeTerm((float *)packet, sizes[0]);
                            ((float *)packet)[2] = P2_TURNS_PER_RADIAN * sizes[0][2];
                            ((float *)packet)[3] = lifetime[0];
                        }
                        packet += sizeTerms * 4;
                    }
                }
            }
            /* the texture coordinates, which have no velocity */
            if (format->texCoordCount) {
                for (i = 0; i < batchSize; i++) {
                    if (i == 0) {
                        p2ParticleDrawUnpackV2.num = batchSize * format->texCoordCount;
                        p2ParticleDrawUnpackV2.immediate = format->texCoordAddress | P2_VIF_UNPACK_RELATIVE;
                        *(p2VifCode *)packet++ = p2ParticleDrawUnpackV2;
                    }
                    p2GetParticleTexCoord(format, index + i, texCoord);
                    switch (format->texCoordCount) {
                    case 1:
                        ((float *)packet)[0] = texCoord[0];
                        ((float *)packet)[1] = texCoord[1];
                    }
                    packet += format->texCoordCount * 2;
                }
            }
            /* the particles in the buffer and whether they are the first, then the terms of each attribute */
            *(p2VifCode *)packet++ = p2ParticleDrawBatchCodes[0];
            *packet++ = batchSize | (index == first) << 16;
            *(p2VifCode *)packet++ = p2ParticleDrawBatchCodes[1];
            *packet = (unsigned char)(format->positionCount - 2);
            *packet |= (unsigned char)(format->colourCount - 2) << 8;
            *packet |= (unsigned char)(sizeTerms - 2) << 16;
            packet++;
            *(p2VifCode *)packet++ = p2ParticleDrawBatchCodes[2];
            while ((unsigned int)packet & 0xF) {
                *(p2VifCode *)packet++ = p2ParticleDrawNop;
            }
            batch->qwc = ((int)packet - (int)batch) / 16 - 1;
            p2EndVif1Write(packet);
            index += batchSize;
            batchSize = count - (index - first);
            if (format->keysPerRow + 1 < batchSize) {
                batchSize = format->keysPerRow;
            }
            batchSize = p2WholePrimitives(format, batchSize);
            packet = (unsigned int *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
            batch = (p2DmaTag *)packet;
            *p2NextTag(packet) = p2ParticleDrawBatchTag;
        }
    }
    p2SpriteRotations = spriteRotations;
    p2CurrentParticleFormat = 0;
}
