/* p2draw.cpp - the p2 renderer's vertex-array draws.
 *
 * The visual context binds its vertex arrays here, then asks for a primitive. A draw brings the
 * GS primitive and the vertex format up to date, then hands the vertices to the submit function
 * in batches no longer than one packet holds; strips and fans repeat their shared vertices at
 * each batch boundary. While a display list is recorded the format follows the bound arrays and
 * every draw goes through the recording submit. */

#include "dw4/p2/p2dma.h"
#include "dw4/p2/p2core.h"
#include "dw4/p2/dmaChannel.h"
#include "dw4/p2/p2draw.h"
#include "dw4/p2/p2multipass.h"
#include "dw4/p2/p2packet.h"
#include "dw4/p2/p2vif.h"
#include "dw4/p2/renderState.h"
#include "dw4/p2/p2stateCache.h"

/* STMOD: what an UNPACK writes, the elements alone or the row registers added to them. */
enum {
    P2_VIF_MODE_NORMAL = 0,
    P2_VIF_MODE_OFFSET = 1
};

/* What announces one strip of a batch of triangle strips to the vertex program: an UNPACK of
 * one vector to the strip's slot, and the first three words of its GIF tag, vertex count first. */
typedef struct p2StripHeader {
    unsigned int slot : 16;             /* the UNPACK's address */
    unsigned int num : 8;
    unsigned int command : 7;
    unsigned int interrupt : 1;
    unsigned int vertexCount;
    unsigned int gifTag1;
    unsigned int gifTag2;
} p2StripHeader;

enum {
    P2_STRIPS_PER_BATCH = 16,
    P2_STRIP_PACKET_MARGIN = 0x110 /* room a batch of strip headers needs in the packet */
};

/* STMASK patterns, two bits for each component of four vectors: write the element, take the row register or
 * keep what is there. */
enum {
    P2_VIF_MASK_W_ROW = 0x40404040,
    P2_VIF_MASK_KEEP_XY = 0x0F0F0F0F,
    P2_VIF_MASK_KEEP_ZW = 0xF0F0F0F0,
    P2_VIF_MASK_KEEP_FIRST = 0x000000FF /* the whole of the first vector */
};

typedef void (*p2VertexSubmit)(unsigned int count, int first);

extern "C" {
void p2SubmitVertices(unsigned int count, int first);
void p2SubmitIndexedVertices(unsigned int count, int first, const short *indices);
void p2SubmitRecordedVertices(unsigned int count, int first);
/* These write at the cursor and step it. */
void p2UnpackByteTriples(unsigned int count, const char *data, int first, p2PacketCursor *p);
void p2UnpackBytePairs(unsigned int count, const short *data, int first, p2PacketCursor *p);
void p2UnpackBytes(unsigned int count, const char *data, int first, p2PacketCursor *p);
void p2AlignVifPacket(p2PacketCursor *p);
/* matching construct: offsetMode is a char, which gives retail's argument order here and its sign extension in
 * p2SubmitVertices; as a bool p2SubmitVertices is 32 bytes longer. */
void p2UnpackElements(unsigned int count, const short *indices, const char *data, int address, p2PacketCursor *p,
                      unsigned int size, p2VifCode code, char offsetMode, int withTag);
void p2WriteVifRow(p2PacketCursor *p, int value, float scale);
void p2BeginComponentUnpack(int fixedPoint, int component, const char **elements, const void *data, p2VifCode *code,
                            int command, char *offsetMode, p2PacketCursor *p, int first, int count, int withTag);
}

int p2PolygonMode = 2;
int p2BatchStripCount = 1;

p2DmaTag p2QuadArrayRef = { 0, 0, 0, P2_DMA_TAG_REF };
p2VifCode p2QuadArrayUnpack = { 0, 0, P2_VIF_UNPACK_V4 };
p2DmaTag p2TripleArrayRef = { 0, 0, 0, P2_DMA_TAG_REF };
p2VifCode p2TripleArrayUnpack = { 0, 0, P2_VIF_UNPACK_V3 | P2_VIF_UNPACK_MASKED };
p2DmaTag p2PairArrayRef = { 0, 0, 0, P2_DMA_TAG_REF };
p2VifCode p2PairArrayUnpack = { 0, 0, P2_VIF_UNPACK_V2 | P2_VIF_UNPACK_MASKED };
p2DmaTag p2WordArrayRef = { 0, 0, 0, P2_DMA_TAG_REF };
p2VifCode p2WordArrayUnpack = { 0, 0, P2_VIF_UNPACK_S | P2_VIF_UNPACK_MASKED };
p2DmaTag p2ByteQuadArrayRef = { 0, 0, 0, P2_DMA_TAG_REF };
p2VifCode p2ByteQuadArrayUnpack = { 0, 0, P2_VIF_UNPACK_V4 | P2_VIF_UNPACK_BYTES | P2_VIF_UNPACK_MASKED };

p2VifCode p2UnpackByteTriplesCode = { 0, 0, P2_VIF_UNPACK_V3 | P2_VIF_UNPACK_BYTES };
p2DmaTag p2UnpackByteTriplesTag = { 1, 0, 0, P2_DMA_TAG_CNT };

p2VifCode p2UnpackBytePairsCode = { 0, 0, P2_VIF_UNPACK_V2 | P2_VIF_UNPACK_BYTES };
p2DmaTag p2UnpackBytePairsTag = { 1, 0, 0, P2_DMA_TAG_CNT };

p2VifCode p2UnpackBytesCode = { 0, 0, P2_VIF_UNPACK_S | P2_VIF_UNPACK_BYTES };
p2DmaTag p2UnpackBytesTag = { 1, 0, 0, P2_DMA_TAG_CNT };

p2DmaTag p2StripTag = { 0, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2StripUnpackCode = { 2 | P2_VIF_UNPACK_RELATIVE, 1, P2_VIF_UNPACK_V3 };
/* A strip's GIF tag as words: a Gouraud textured triangle strip of ST, RGBAQ and XYZ2. */
unsigned int p2StripGifTag[4] = { 0, 0x30024000, 0xFFFFF412, 0xFFFFFFFF };

p2DmaTag p2UnpackElementsTag = { 1, 0, 0, P2_DMA_TAG_CNT };

p2VifCode p2VifModeCode = { 0, 0, P2_VIF_STMOD };

p2VifCode p2VifRowCommand = { 0, 0, P2_VIF_STROW };

p2DmaTag p2ComponentUnpackTag = { 1, 0, 0, P2_DMA_TAG_CNT };

/* p2SubmitVertices' packet codes. */
p2DmaTag p2SubmitTag = { 1, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2SubmitCountsUnpack = {
    P2_VIF_UNPACK_RELATIVE | P2_VIF_UNPACK_UNSIGNED, 1, P2_VIF_UNPACK_V4 | P2_VIF_UNPACK_BYTES
};
p2VifCode p2SubmitUnpackCode = { 0, 0, P2_VIF_UNPACK_V3 | P2_VIF_UNPACK_MASKED };
p2VifCode p2SubmitProgramCall = { 0, 0, P2_VIF_MSCAL };
p2VifCode p2SubmitMark = { 5, 0, P2_VIF_MARK };
p2VifCode p2SubmitRecordedProgramCall = { 0, 0, P2_VIF_MSCAL };
p2VifCode p2SubmitMaskCode = { 0, 0, P2_VIF_STMASK };
int p2SubmitNeedsProgramAddress = 1;

/* p2SubmitIndexedVertices' packet codes. */
p2DmaTag p2IndexedTag = { 2, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2IndexedCountsUnpack = {
    P2_VIF_UNPACK_RELATIVE | P2_VIF_UNPACK_UNSIGNED, 1, P2_VIF_UNPACK_V4 | P2_VIF_UNPACK_BYTES
};
p2VifCode p2IndexedUnpackCode = { 0, 0, P2_VIF_UNPACK_V3 | P2_VIF_UNPACK_MASKED };
p2VifCode p2IndexedProgramCall = { 0, 0, P2_VIF_MSCAL };
p2VifCode p2IndexedRecordedProgramCall = { 0, 0, P2_VIF_MSCAL };
p2VifCode p2IndexedMaskCode = { 0, 0, P2_VIF_STMASK };
int p2IndexedNeedsProgramAddress = 1;

/* What the unpacks by reference write, for each element format: the tag of the codes, the codes, and the tag that
 * sends the array. */
const p2DmaTag p2QuadArrayTag = { 1, 0, 0, P2_DMA_TAG_CNT };
const p2VifCode p2QuadArrayNop = { 0 };
const p2VifCode p2QuadArrayMark = { 0x14, 0, P2_VIF_MARK };
const p2DmaTag p2TripleArrayTag = { 2, 0, 0, P2_DMA_TAG_CNT };
const p2VifCode p2TripleArrayCodes[4] = { { 0 }, { 0 }, { 0x15, 0, P2_VIF_MARK }, { 0, 0, P2_VIF_STMASK } };
const unsigned char p2TripleArrayPadding[4] = { 0, 2, 1, 0 };
const p2DmaTag p2PairArrayTag = { 1, 0, 0, P2_DMA_TAG_CNT };
const p2VifCode p2PairArrayMask = { 0, 0, P2_VIF_STMASK };
const p2VifCode p2PairArrayMark = { 0x16, 0, P2_VIF_MARK };
const unsigned int p2SkippedVectorMasks[4] = { 0, 0xFF, 0xFFFF, 0xFFFFFF };
const p2DmaTag p2WordArrayTag = { 1, 0, 0, P2_DMA_TAG_CNT };
const p2VifCode p2WordArrayMask = { 0, 0, P2_VIF_STMASK };
const p2VifCode p2WordArrayMark = { 0x17, 0, P2_VIF_MARK };
const unsigned char p2WordArrayTails[4] = { 0, 3, 2, 1 };
const p2DmaTag p2ByteQuadArrayTag = { 1, 0, 0, P2_DMA_TAG_CNT };
const p2VifCode p2ByteQuadArrayMask = { 0, 0, P2_VIF_STMASK };
const p2VifCode p2ByteQuadArrayMark = { 0x18, 0, P2_VIF_MARK };
const unsigned char p2ByteQuadArrayTails[4] = { 0, 3, 2, 1 };

const p2VifCode p2UnpackByteTriplesNop = { 0 };

const p2VifCode p2UnpackBytePairsNop = { 0 };

const p2VifCode p2UnpackBytesNop = { 0 };

const p2VifCode p2AlignNop = { 0 };

int p2SpriteSizeMode;
int p2VertexFormat;
int p2DrawPipeline;
p2VertexSubmit p2VertexSubmitter;
int p2ConstantColour;
unsigned long long p2IndexedVertexCount;
unsigned long long p2VertexCount;
unsigned long long p2PrimitiveCount;
long long p2StatDisplayListVertices;
long long p2StatDisplayListPrimitives;
unsigned long long p2StatVertexCount1;
unsigned long long p2StatVertexCount4;
unsigned long long p2StatVertexCount2;
unsigned long long p2StatVertexCount8;
unsigned long long p2StatVertexCount16;
unsigned long long p2ColourModeChanges;
unsigned long long p2PrimitiveChanges;
const float *p2PositionArray;
const float *p2NormalArray;
const float *p2TexCoordArrays[16];
const unsigned int *p2ColourArray;
const unsigned char *p2SpriteBytes;
p2StripHeader p2NextStripHeader;

char p2StripHeaderReset = 1;

/* The three unpack writers append a DMA tag and a VIF UNPACK of count byte vectors read from
 * element first of data, padded to a quadword; the tag is written last, once the length is known. */
void p2UnpackByteTriples(unsigned int count, const char *data, int first, p2PacketCursor *p) {
    const char *src = data + first * 3;
    unsigned int i;
    p2DmaTag *tag = p->tag;

    p->word += 4;
    p2UnpackByteTriplesCode.num = count;
    p2UnpackByteTriplesCode.immediate = p2VuBuffers.blendIndices | P2_VIF_UNPACK_RELATIVE | P2_VIF_UNPACK_UNSIGNED;
    *p->code++ = p2UnpackByteTriplesCode;
    for (i = 0; i < count; i++) {
        *p->byte++ = *src++;
        *p->byte++ = *src++;
        *p->byte++ = *src++;
    }
    while (p->address & 3) {
        *p->byte++ = 0;
    }
    while (p->address & 0xF) {
        *p->code++ = p2UnpackByteTriplesNop;
    }
    p2UnpackByteTriplesTag.qwc = (p->byte - (char *)tag) / 16 - 1;
    *tag = p2UnpackByteTriplesTag;
}

void p2UnpackBytePairs(unsigned int count, const short *data, int first, p2PacketCursor *p) {
    const short *src = data + first;
    unsigned int i;
    p2DmaTag *tag = p->tag;

    p->word += 4;
    p2UnpackBytePairsCode.num = count;
    p2UnpackBytePairsCode.immediate = p2VuBuffers.blendIndices | P2_VIF_UNPACK_RELATIVE | P2_VIF_UNPACK_UNSIGNED;
    *p->code++ = p2UnpackBytePairsCode;
    for (i = 0; i < count; i++) {
        *p->half++ = *src++;
    }
    while (p->address & 3) {
        *p->byte++ = 0;
    }
    while (p->address & 0xF) {
        *p->code++ = p2UnpackBytePairsNop;
    }
    p2UnpackBytePairsTag.qwc = (p->byte - (char *)tag) / 16 - 1;
    *tag = p2UnpackBytePairsTag;
}

void p2UnpackBytes(unsigned int count, const char *data, int first, p2PacketCursor *p) {
    const char *src = data + first;
    unsigned int i;
    p2DmaTag *tag = p->tag;

    p->word += 4;
    p2UnpackBytesCode.num = count;
    p2UnpackBytesCode.immediate = p2VuBuffers.blendIndices | P2_VIF_UNPACK_RELATIVE | P2_VIF_UNPACK_UNSIGNED;
    *p->code++ = p2UnpackBytesCode;
    for (i = 0; i < count; i++) {
        *p->byte++ = *src++;
    }
    while (p->address & 3) {
        *p->byte++ = 0;
    }
    while (p->address & 0xF) {
        *p->code++ = p2UnpackBytesNop;
    }
    p2UnpackBytesTag.qwc = (p->byte - (char *)tag) / 16 - 1;
    *tag = p2UnpackBytesTag;
}

void p2SetTexCoordArray(int unit, const float *texCoords) {
    p2TexCoordArrays[unit] = texCoords;
}

void p2SetSpriteByteArray(const unsigned char *bytes) {
    p2SpriteBytes = bytes;
}

void p2SetVertexArrays(const float *positions, const float *normals, const unsigned int *colours,
                       const float *texCoords) {
    p2PositionArray = positions;
    p2NormalArray = normals;
    p2TexCoordArrays[0] = texCoords;
    p2ColourArray = colours;
}

/* Selects the primitive, the colour mode, the vertex format and the submit function. */
static inline void p2BeginDraw(enum p2Primitive primitive, int sprites) {
    unsigned int programFlags = p2ProgramFlags[p2CurrentProgram];
    int fixedPoint = (programFlags >> P2_CAP_FIXED_POINT) & 1;
    const unsigned int *colours;
    int constantColour;

    if (p2CurrentPrimitive != primitive) {
        p2CurrentPrimitive = primitive;
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_GIF_TAGS;
        p2PrimitiveChanges += 1;
    }
    colours = p2ColourArray;
    constantColour = colours == 0;
    if ((p2ConstantColour ^ constantColour) != 0) {
        p2ConstantColour = constantColour;
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT;
        p2ColourModeChanges += 1;
    }
    if (p2VertexFormat & P2_FORMAT_RECORDING) {
        p2VertexFormat &= ~P2_FORMAT_ARRAY_BITS;
        p2VertexFormat |= colours ? P2_FORMAT_COLOURS : 0;
        p2VertexFormat |= p2TexCoordArrays[0] ? P2_FORMAT_TEXCOORDS : 0;
        if (sprites) {
            p2VertexFormat |= p2SpriteBytes ? P2_FORMAT_SPRITE_BYTES : 0;
            if (p2NormalArray != 0) {
                switch (p2SpriteSizeMode) {
                case 0:
                    p2VertexFormat |= P2_FORMAT_SPRITE_SIZE_MODE0;
                    break;
                case 1:
                    p2VertexFormat |= P2_FORMAT_SPRITE_SIZE_MODE1;
                    break;
                }
            }
        } else if (p2NormalArray != 0) {
            p2VertexFormat |= P2_FORMAT_NORMALS;
        }
        p2BuildVertexFormat();
        p2BuildFunctionTables();
        p2LayoutVuBuffers();
        p2VertexSubmitter = p2SubmitRecordedVertices;
    } else {
        if ((programFlags >> P2_CAP_ARRAY_FORMAT) & 1) {
            p2VertexFormat &= ~P2_FORMAT_ARRAY_BITS;
            p2VertexFormat |= colours ? P2_FORMAT_COLOURS : 0;
            p2VertexFormat |= p2NormalArray ? P2_FORMAT_NORMALS : 0;
            p2VertexFormat |= p2TexCoordArrays[0] ? P2_FORMAT_TEXCOORDS : 0;
        }
        p2DrawPipeline = P2_PIPELINE_VERTEX_ARRAYS;
        p2VertexSubmitter = p2SubmitVertices;
        if (p2DirtyFlags != 0) {
            p2PrepareRenderState(P2_DIRTY_ALL);
            p2SendRenderState(P2_DIRTY_ALL);
        }
    }
    if (fixedPoint) {
        p2UploadComponentScales();
    }
}

/* Adds a batch to the vertex counters p2StatMask selects. */
static inline void p2CountStatVertices(unsigned long long count) {
    int stats = p2StatMask;

    if (stats & 1) {
        p2StatVertexCount1 += count;
    }
    if (stats & 2) {
        p2StatVertexCount2 += count;
    }
    if (stats & 4) {
        p2StatVertexCount4 += count;
    }
    if (stats & 8) {
        p2StatVertexCount8 += count;
    }
    if (stats & 0x10) {
        p2StatVertexCount16 += count;
    }
}

void p2DrawPoints(unsigned int count) {
    int first;
    unsigned int limit;
    unsigned int batch;

    p2BeginDraw(P2_PRIM_POINT, 0);
    p2VertexCount += count;
    p2CountStatVertices(count);
    first = 0;
    limit = p2VuBuffers.batchVertexLimit;
    while (count != 0) {
        batch = count;
        if (limit < count) {
            batch = limit;
        }
        p2VertexSubmitter(batch, first);
        first += batch;
        count -= batch;
    }
}

void p2DrawLines(unsigned int count) {
    int first;
    unsigned int batch;
    unsigned int limit;

    p2BeginDraw(P2_PRIM_LINE, 0);
    p2VertexCount += count;
    p2CountStatVertices(count);
    first = 0;
    limit = p2VuBuffers.batchVertexLimit & ~1;
    while (count != 0) {
        batch = count;
        if (limit < count) {
            batch = limit;
        }
        p2VertexSubmitter(batch, first);
        first += batch;
        count -= batch;
    }
}

void p2DrawLineStrip(unsigned int count) {
    int first;
    unsigned int batch;
    unsigned int limit;

    p2BeginDraw(P2_PRIM_LINE_STRIP, 0);
    first = 0;
    limit = p2VuBuffers.batchVertexLimit & ~1;
    while (count >= 2) {
        batch = count;
        if (limit < count) {
            batch = limit;
        }
        p2VertexSubmitter(batch, first);
        first += batch - 1;
        p2VertexCount += batch;
        p2CountStatVertices(batch);
        count -= batch - 1;
    }
}

void p2DrawTriangles(unsigned int count) {
    unsigned int batch;
    unsigned int limit;
    int first;

    p2BeginDraw(P2_PRIM_TRIANGLE, 0);
    p2VertexCount += count;
    p2PrimitiveCount += count / 3;
    p2CountStatVertices(count);
    first = 0;
    limit = (p2VuBuffers.batchVertexLimit / 3U) * 3;
    while (count != 0) {
        batch = count;
        if (limit < count) {
            batch = limit;
        }
        p2VertexSubmitter(batch, first);
        first += batch;
        count -= batch;
    }
}

void p2DrawTriangleStrip(unsigned int count) {
    int first;
    unsigned int limit;
    unsigned int batch;

    p2BeginDraw(P2_PRIM_TRIANGLE_STRIP, 0);
    limit = p2VuBuffers.batchVertexLimit;
    first = 0;
    while (count >= 3) {
        batch = count;
        if (limit < count) {
            batch = limit;
        }
        p2VertexSubmitter(batch, first);
        first += batch - 2;
        p2VertexCount += batch;
        p2PrimitiveCount += batch - 2;
        p2CountStatVertices(batch);
        count -= batch - 2;
    }
}

void p2DrawTriangleFan(unsigned int count) {
    unsigned int batch;

    p2BeginDraw(P2_PRIM_TRIANGLE_FAN, 0);
    batch = p2VuBuffers.batchVertexLimit < count ? p2VuBuffers.batchVertexLimit : count;
    p2VertexSubmitter(batch, 0);
    p2VertexCount += batch;
    p2PrimitiveCount += batch - 2;
    p2CountStatVertices(batch);
}

/* Draws a list of triangle strips, as many as fit one batch at a time. The strips of a batch are
 * announced to the vertex program by a header each: an UNPACK to the next header slot and the start of
 * the strip's GIF tag. A strip that does not fit is split at an even length with its last two vertices
 * drawn again in the next batch; a split shorter than a triangle waits for the next batch. */
void p2DrawTriangleStrips(int count, const int *lengths) {
    int first = 0;
    int done = 0;
    int total; /* matching construct: the order of the declarations; declared at first use they give 4 bytes less */
    int limit;
    int length;
    int i;
    int strips;
    p2StripHeader *header;
    int batch[P2_STRIPS_PER_BATCH];

    if (p2StripHeaderReset) {
        p2StripHeaderReset = 0;
        *(p2VifCode *)&p2NextStripHeader = p2StripUnpackCode;
        p2NextStripHeader.vertexCount = p2StripGifTag[0];
        p2NextStripHeader.gifTag1 = p2StripGifTag[1];
        p2NextStripHeader.gifTag2 = p2StripGifTag[2];
    }
    p2BeginDraw(P2_PRIM_TRIANGLE_STRIPS, 0);
    limit = p2VuBuffers.batchVertexLimit;
    p2ReserveVif1(P2_STRIP_PACKET_MARGIN);
    total = 0;
    strips = 0;
    while (count != 0) {
        length = *lengths - done;
        if (total + length <= limit) {
            total += length;
            batch[strips++] = length;
            lengths++;
            count--;
            done = 0;
        } else {
            batch[strips] = limit - total;
            total = limit;
            if (batch[strips] & 1) {
                batch[strips] -= 1;
                total = limit - 1;
                if (batch[strips] > 2) {
                    done += batch[strips++] - 2;
                } else {
                    done = 0;
                    total = limit - 3;
                }
            } else {
                done += batch[strips++] - 2;
            }
        }
        if (total >= limit - 3 || strips >= P2_STRIPS_PER_BATCH || count == 0) {
            header = (p2StripHeader *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
            p2StripTag.qwc = strips;
            p2BatchStripCount = strips;
            *(p2DmaTag *)header++ = p2StripTag;
            *(p2VifCode *)&p2NextStripHeader = p2StripUnpackCode;
            for (i = 0; i < strips; i++) {
                p2NextStripHeader.vertexCount = batch[i];
                *header++ = p2NextStripHeader;
                p2NextStripHeader.slot++;
                p2PrimitiveCount += batch[i] - 2;
            }
            p2DmaCurrentPacket[P2_DMA_VIF1]->cursor = (unsigned int)header;
            p2VertexSubmitter(total, first);
            p2VertexCount += total;
            p2CountStatVertices(total);
            first += total;
            p2ReserveVif1(P2_STRIP_PACKET_MARGIN);
            total = 0;
            strips = 0;
            if (done != 0) {
                first -= 2;
            }
        }
    }
    p2BatchStripCount = 1;
}

void p2DrawIndexedTriangleStrip(unsigned int count, unsigned short *indices) {
    int limit;
    unsigned int batch;

    p2BeginDraw(P2_PRIM_TRIANGLE_STRIP, 0);
    limit = p2VuBuffers.batchVertexLimit;
    while (count >= 3) {
        batch = (unsigned int)limit < count ? limit : count;
        p2SubmitIndexedVertices(batch, 0, (const short *)indices);
        p2VertexCount += batch;
        p2IndexedVertexCount += batch;
        p2PrimitiveCount += batch - 2;
        p2CountStatVertices(batch);
        indices += batch - 2;
        count -= batch - 2;
    }
}

void p2DrawIndexedTriangles(unsigned int count, unsigned short *indices) {
    unsigned int batch;
    unsigned int limit;

    p2BeginDraw(P2_PRIM_TRIANGLE, 0);
    p2VertexCount += count;
    p2IndexedVertexCount += count;
    p2PrimitiveCount += count / 3;
    p2CountStatVertices(count);
    limit = (p2VuBuffers.batchVertexLimit / 3U) * 3;
    while (count >= 3) {
        batch = count;
        if (limit < count) {
            batch = limit;
        }
        p2SubmitIndexedVertices(batch, 0, (const short *)indices);
        count -= batch;
        indices += batch;
    }
}

void p2DrawIndexedTriangleFan(unsigned int count, unsigned short *indices) {
    unsigned int batch;

    p2BeginDraw(P2_PRIM_TRIANGLE_FAN, 0);
    batch = p2VuBuffers.batchVertexLimit < count ? p2VuBuffers.batchVertexLimit : count;
    p2SubmitIndexedVertices(batch, 0, (const short *)indices);
    p2VertexCount += batch;
    p2IndexedVertexCount += batch;
    p2PrimitiveCount += batch - 2;
    p2CountStatVertices(batch);
}

void p2DrawSprites(unsigned int count) {
    int first;
    unsigned int limit;
    unsigned int batch;

    p2BeginDraw(P2_PRIM_SPRITE, 1);
    p2VertexCount += count;
    p2CountStatVertices(count);
    limit = p2VuBuffers.batchVertexLimit;
    first = 0;
    while (count != 0) {
        batch = count;
        if (limit < count) {
            batch = limit;
        }
        p2VertexSubmitter(batch, first);
        first += batch;
        count -= batch;
    }
}

void p2DrawIndexedSprites(unsigned int count, unsigned short *indices) {
    int limit;
    unsigned int batch;

    p2BeginDraw(P2_PRIM_SPRITE, 1);
    p2VertexCount += count;
    p2IndexedVertexCount += count;
    p2CountStatVertices(count);
    limit = p2VuBuffers.batchVertexLimit;
    while (count != 0) {
        batch = (unsigned int)limit < count ? limit : count;
        p2SubmitIndexedVertices(batch, 0, (const short *)indices);
        count -= batch;
    }
}

void p2SubmitRecordedVertices(unsigned int count, int first) {
    if (p2DisplayListMode == 1) {
        p2SubmitIndexedVertices(count, first, 0);
    } else {
        p2SubmitVertices(count, first);
    }
}

/* Pads the packet to a quadword boundary with VIF no-ops. */
void p2AlignVifPacket(p2PacketCursor *p) {
    while (p->address & 0xF) {
        *p->code++ = p2AlignNop;
    }
}

/* Closes the DMA tag at `tag` once the packet is aligned; a tag with nothing behind it is dropped again. */
static inline void p2CloseVifTag(p2DmaTag *tag, p2PacketCursor *p) {
    p2AlignVifPacket(p);
    tag->qwc = (p->byte - (char *)tag) / 16 - 1;
    if (tag->qwc == 0) {
        p->word -= 4;
    }
}

/* Appends a VIF UNPACK of count elements of size bytes each, read in order from data or, with an
 * index list, from the indexed elements, padded to a word. With withTag it opens a DMA tag first
 * and closes it once the packet is aligned, dropping the tag again when it holds nothing. */
void p2UnpackElements(unsigned int count, const short *indices, const char *data, int address, p2PacketCursor *p,
                      unsigned int size, p2VifCode code, char offsetMode, int withTag) {
    p2DmaTag *tag = p->tag;
    unsigned int i;
    unsigned int j;
    const char *src = data;

    if (withTag) {
        *p->tag++ = p2UnpackElementsTag;
    }
    code.num = count;
    code.immediate = address | P2_VIF_UNPACK_RELATIVE | (offsetMode ? P2_VIF_UNPACK_UNSIGNED : 0);
    *p->code++ = code;
    for (i = 0; i < count; i++) {
        if (indices != 0) {
            src = data + size * indices[i];
        }
        for (j = 0; j < size; j++) {
            *p->byte++ = *src++;
        }
    }
    while (p->address & 3) {
        *p->byte++ = 0;
    }
    if (withTag) {
        p2CloseVifTag(tag, p);
    }
}

/* Loads the VIF row registers when the value or the scale differs from what they hold. */
void p2WriteVifRow(p2PacketCursor *p, int value, float scale) {
    if (value != 0 || scale != p2GetVifRowScale()) {
        *p->code++ = p2VifRowCommand;
        *p->word++ = value;
        *p->word++ = value;
        *p->word++ = value;
        if (scale == 1.0f) {
            *p->real++ = 1.0f;
        } else {
            *p->word++ = value;
        }
        p2SetVifRowScale(scale);
    }
}

/* Writes a VIF STMOD when the mode differs from the one VIF1 is in. */
static inline void p2SetVifMode(p2PacketCursor *p, int mode) {
    if (p2GetVifMask() ^ mode) {
        p2SetVifMask(mode);
        p2VifModeCode.immediate = mode;
        *p->code++ = p2VifModeCode;
    }
}

/* Picks the unpack command of a vertex component and the VIF mode for it. Fixed-point data of a
 * component with a fixed scale is unpacked from bytes, or from halfwords when the component has
 * fewer of them than the count, with the scale loaded into the row registers and added in offset
 * mode; other data is unpacked as it is. */
static inline void p2SelectComponentUnpack(int fixedPoint, int component, const char **elements,
                                           const void *data, p2VifCode *code, int command,
                                           char *offsetMode, p2PacketCursor *p, int first, int count) {
    int scale;

    if (fixedPoint && p2GetComponentFixedScale(component, &scale)) {
        if (count == p2GetComponentSize(component)) {
            code->command = command + P2_VIF_UNPACK_BYTES;
            *elements = (const char *)data + first * count;
        } else {
            code->command = command + P2_VIF_UNPACK_HALFWORDS;
            *elements = (const char *)data + first * count * 2;
        }
        p2WriteVifRow(p, scale, count == 4 ? 0.0f : 1.0f);
        p2SetVifMode(p, P2_VIF_MODE_OFFSET);
        *offsetMode = 1;
    } else {
        *offsetMode = 0;
        code->command = command;
        p2SetVifMode(p, P2_VIF_MODE_NORMAL);
    }
}

/* Sets up the unpack of a vertex component, by default as count words; with withTag inside a DMA
 * tag of its own, dropped again when it holds nothing. */
void p2BeginComponentUnpack(int fixedPoint, int component, const char **elements, const void *data, p2VifCode *code,
                            int command, char *offsetMode, p2PacketCursor *p, int first, int count, int withTag) {
    p2DmaTag *tag;

    if (command == 0) {
        command = P2_VIF_UNPACK_S + (count - 1) * 4;
    }
    if (withTag) {
        tag = p->tag;
        *p->tag++ = p2ComponentUnpackTag;
        p2SelectComponentUnpack(fixedPoint, component, elements, data, code, command, offsetMode, p, first, count);
        if (p->tag == tag + 1) {
            p->word -= 4;
        } else {
            p2CloseVifTag(tag, p);
        }
    } else {
        p2SelectComponentUnpack(fixedPoint, component, elements, data, code, command, offsetMode, p, first, count);
    }
}

/* The unpacks by reference send an array to the vertex program without copying it: a tag with the codes, then a tag
 * that refers to the array itself. DMA reads whole quadwords, so the words ahead of the first element (`skip`) and
 * behind the last (`tail`) are unpacked too. The address steps back by the vectors the skipped words take, and the
 * mask keeps those from being written. */

/* Four words an element: always whole quadwords. */
static inline void p2ReferenceQuads(int count, const void *data, int address, int first, p2PacketCursor *p) {
    const char *src = (const char *)data + first * 16;

    *p->tag++ = p2QuadArrayTag;
    p2QuadArrayUnpack.immediate = address | P2_VIF_UNPACK_RELATIVE;
    p2QuadArrayUnpack.num = count;
    p->code[0] = p2QuadArrayNop;
    p->code[1] = p2QuadArrayNop;
    p->code[2] = p2QuadArrayMark;
    p->code[3] = p2QuadArrayUnpack;
    p->word += 4;
    p2QuadArrayRef.qwc = count;
    p2QuadArrayRef.addr = (unsigned int)src;
    *p->tag++ = p2QuadArrayRef;
}

/* Three words an element. Padding behind the UNPACK fills the skipped words up to a whole vector; NOPs ahead of it
 * put it there. `mask` is the mask of the elements. */
static inline void p2ReferenceTriples(int count, const void *data, int address, int first, p2PacketCursor *p,
                                      unsigned int mask) {
    int skip;
    int tail;
    int total;
    const char *src;
    int nops;

    src = (const char *)data + first * 12;
    skip = ((unsigned int)src >> 2) & 3;
    tail = (int)(src + count * 12);
    tail = (tail >> 2) & 3;
    total = tail + (count + (skip ? 1 : 0));

    *p->tag++ = p2TripleArrayTag;
    p2TripleArrayUnpack.num = total;
    p2TripleArrayUnpack.immediate = (address - (skip ? 1 : 0)) | P2_VIF_UNPACK_RELATIVE;
    *p->quad = *(const unsigned __int128 *)p2TripleArrayCodes;
    p->quad++;
    nops = 2 - p2TripleArrayPadding[skip];
    *p->quad = 0;
    *p->word = (skip ? P2_VIF_MASK_KEEP_FIRST : 0) | mask;
    p->code[nops + 1] = p2TripleArrayUnpack;
    p->quad++;
    p2TripleArrayRef.addr = (unsigned int)src & ~0xF;
    p2TripleArrayRef.qwc = (total * 3) >> 2;
    *p->tag++ = p2TripleArrayRef;
}

/* Two words an element. */
static inline void p2ReferencePairs(int count, const void *data, int address, int first, p2PacketCursor *p) {
    int skip;
    int tail;
    int total;
    const char *src;

    src = (const char *)data + first * 8;
    skip = ((unsigned int)src >> 3) & 1;
    tail = (int)(src + count * 8);
    tail = (tail >> 3) & 1;
    total = tail + (count + skip);

    *p->tag++ = p2PairArrayTag;
    p2PairArrayUnpack.num = total;
    p2PairArrayUnpack.immediate = (address - skip) | P2_VIF_UNPACK_RELATIVE;
    p->code[0] = p2PairArrayMask;
    p->word[1] = skip ? P2_VIF_MASK_KEEP_ZW | P2_VIF_MASK_KEEP_FIRST : P2_VIF_MASK_KEEP_ZW;
    p->code[2] = p2PairArrayMark;
    p->code[3] = p2PairArrayUnpack;
    p->word += 4;
    p2PairArrayRef.addr = (unsigned int)src & ~0xF;
    p2PairArrayRef.qwc = (total * 2) >> 2;
    *p->tag++ = p2PairArrayRef;
}

/* One word an element. */
static inline void p2ReferenceWords(int count, const void *data, int address, int first, p2PacketCursor *p,
                                    unsigned int mask) {
    int skip;
    int tail;
    int total;
    const char *src;

    src = (const char *)data + first * 4;
    skip = ((unsigned int)src >> 2) & 3;
    tail = (int)(src + count * 4);
    tail = p2WordArrayTails[(tail >> 2) & 3];
    total = tail + (count + skip);

    *p->tag++ = p2WordArrayTag;
    p2WordArrayUnpack.num = total;
    p2WordArrayUnpack.immediate = (address - skip) | P2_VIF_UNPACK_RELATIVE;
    p->code[0] = p2WordArrayMask;
    p->word[1] = p2SkippedVectorMasks[skip] | mask;
    p->code[2] = p2WordArrayMark;
    p->code[3] = p2WordArrayUnpack;
    p->word += 4;
    p2WordArrayRef.addr = (unsigned int)src & ~0xF;
    p2WordArrayRef.qwc = total >> 2;
    *p->tag++ = p2WordArrayRef;
}

/* Four unsigned bytes an element. */
static inline void p2ReferenceByteQuads(int count, const void *data, int address, int first, p2PacketCursor *p) {
    int skip;
    int tail;
    int total;
    const char *src;

    src = (const char *)data + first * 4;
    skip = ((unsigned int)src >> 2) & 3;
    tail = (int)(src + count * 4);
    tail = p2ByteQuadArrayTails[(tail >> 2) & 3];
    total = tail + (count + skip);

    *p->tag++ = p2ByteQuadArrayTag;
    p2ByteQuadArrayUnpack.num = total;
    p2ByteQuadArrayUnpack.immediate = (address - skip) | P2_VIF_UNPACK_RELATIVE | P2_VIF_UNPACK_UNSIGNED;
    p->code[0] = p2ByteQuadArrayMask;
    p->word[1] = p2SkippedVectorMasks[skip];
    p->code[2] = p2ByteQuadArrayMark;
    p->code[3] = p2ByteQuadArrayUnpack;
    p->word += 4;
    p2ByteQuadArrayRef.addr = (unsigned int)src & ~0xF;
    p2ByteQuadArrayRef.qwc = total >> 2;
    *p->tag++ = p2ByteQuadArrayRef;
}

/* Leaves offset mode, in a tag of its own. */
static inline void p2ResetVifMode(p2PacketCursor *p) {
    if (p2GetVifMask()) {
        *p->tag++ = p2SubmitTag;
        p2SetVifMode(p, P2_VIF_MODE_NORMAL);
        p2AlignVifPacket(p);
    }
}

/* Ends a batch: sends its counts and starts the vertex program. */
static inline void p2EndBatch(p2PacketCursor *p, unsigned int count, p2VifCode *programCall) {
    *p->tag++ = p2SubmitTag;
    p->code[0] = p2SubmitCountsUnpack;
    p->word[1] = count | (p2BatchStripCount << 8);
    p->code[2] = p2SubmitMark;
    p->code[3] = *programCall;
    p->word += 4;
}

/* Builds the VIF1 packets of one batch of consecutive vertices. An array the VIF can read as it is goes by reference;
 * fixed-point components are copied in offset mode. A multipass draw runs the program once more for each further pass,
 * with that pass's texture coordinates. */
void p2SubmitVertices(unsigned int count, int first) {
    unsigned int flags = p2ProgramFlags[p2CurrentProgram];
    int multipass = (flags >> P2_CAP_MULTIPASS) & 1;
    int fixedPoint = (flags >> P2_CAP_FIXED_POINT) & 1;
    char offsetMode;
    p2PacketCursor cursor;
    const char *positions = 0;
    const char *normals = 0;
    const char *texCoords = 0;
    const char *weights = 0;
    p2VifCode *programCall;
    p2DmaTag *tag;
    int pass;

    cursor.address = p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    if (p2SubmitNeedsProgramAddress) {
        p2SubmitRecordedProgramCall.immediate = p2GetVuProgramAddress(p2VariantsBit30[6]);
        p2SubmitNeedsProgramAddress = 0;
    }
    if (p2DisplayListMode != 0) {
        programCall = &p2SubmitRecordedProgramCall;
    } else {
        programCall = &p2SubmitProgramCall;
        p2SubmitProgramCall.immediate = p2TakeLightProgramAddress();
    }
    p2BeginComponentUnpack(fixedPoint, P2_COMPONENT_POSITION, &positions, p2PositionArray, &p2SubmitUnpackCode,
                           P2_VIF_UNPACK_V3 | P2_VIF_UNPACK_MASKED, &offsetMode, &cursor, first, 3, 1);
    if (!offsetMode) {
        p2ReferenceTriples(count, p2PositionArray, p2VuBuffers.positions, first, &cursor, P2_VIF_MASK_W_ROW);
    } else {
        tag = cursor.tag;
        *cursor.tag++ = p2SubmitTag;
        *cursor.code++ = p2SubmitMaskCode;
        *cursor.word++ = P2_VIF_MASK_W_ROW;
        p2UnpackElements(count, 0, positions, p2VuBuffers.positions, &cursor, p2GetComponentSize(P2_COMPONENT_POSITION),
                         p2SubmitUnpackCode, (int)offsetMode, 0);
        p2AlignVifPacket(&cursor);
        tag->qwc = (cursor.byte - (char *)tag) / 16 - 1;
    }
    if (p2VertexFormat & P2_FORMAT_TEXCOORDS) {
        p2BeginComponentUnpack(fixedPoint, P2_COMPONENT_TEXCOORD, &texCoords, p2TexCoordArrays[0], &p2SubmitUnpackCode,
                               P2_VIF_UNPACK_V2, &offsetMode, &cursor, first, 2, 1);
        if (!offsetMode) {
            p2ReferencePairs(count, p2TexCoordArrays[0], p2VuBuffers.texCoords, first, &cursor);
        } else {
            p2UnpackElements(count, 0, texCoords, p2VuBuffers.texCoords, &cursor,
                             p2GetComponentSize(P2_COMPONENT_TEXCOORD), p2SubmitUnpackCode, (int)offsetMode, 1);
        }
    }
    if (p2VertexFormat & P2_FORMAT_BLEND_WEIGHTS) {
        if (!(p2VertexFormat & P2_FORMAT_BLEND)) {
            p2BeginComponentUnpack(fixedPoint, P2_COMPONENT_TEXCOORD, &texCoords, p2TexCoordArrays[1],
                                   &p2SubmitUnpackCode, P2_VIF_UNPACK_V2, &offsetMode, &cursor, first, 2, 1);
            if (!offsetMode) {
                p2ReferencePairs(count, p2TexCoordArrays[1], p2VuBuffers.blendWeights, first, &cursor);
            } else {
                p2UnpackElements(count, 0, texCoords, p2VuBuffers.blendWeights, &cursor,
                                 p2GetComponentSize(P2_COMPONENT_TEXCOORD), p2SubmitUnpackCode, (int)offsetMode, 1);
            }
        } else {
            p2BeginComponentUnpack(fixedPoint, P2_COMPONENT_BLEND_WEIGHT, &weights, p2BlendWeightArray,
                                   &p2SubmitUnpackCode, 0, &offsetMode, &cursor, first, p2BlendWeightCount, 1);
            if (!offsetMode) {
                switch (p2BlendWeightCount) {
                case 4:
                    p2ReferenceQuads(count, p2BlendWeightArray, p2VuBuffers.blendWeights, first, &cursor);
                    break;
                case 3:
                    p2ReferenceTriples(count, p2BlendWeightArray, p2VuBuffers.blendWeights, first, &cursor,
                                       P2_VIF_MASK_W_ROW);
                    break;
                case 2:
                    p2ReferencePairs(count, p2BlendWeightArray, p2VuBuffers.blendWeights, first, &cursor);
                    break;
                }
            } else {
                p2UnpackElements(count, 0, weights, p2VuBuffers.blendWeights, &cursor,
                                 p2GetComponentSize(P2_COMPONENT_BLEND_WEIGHT), p2SubmitUnpackCode, (int)offsetMode, 1);
            }
        }
    }
    if ((p2VertexFormat & P2_FORMAT_NORMALS) && p2NormalArray != 0) {
        p2BeginComponentUnpack(fixedPoint, P2_COMPONENT_NORMAL, &normals, p2NormalArray, &p2SubmitUnpackCode,
                               P2_VIF_UNPACK_V3, &offsetMode, &cursor, first, 3, 1);
        if (!offsetMode) {
            p2ReferenceTriples(count, p2NormalArray, p2VuBuffers.normals, first, &cursor, P2_VIF_MASK_W_ROW);
        } else {
            p2UnpackElements(count, 0, normals, p2VuBuffers.normals, &cursor, p2GetComponentSize(P2_COMPONENT_NORMAL),
                             p2SubmitUnpackCode, (int)offsetMode, 1);
        }
    } else {
        if (p2VertexFormat & P2_FORMAT_SPRITE_SIZE_MODE0) {
            p2BeginComponentUnpack(fixedPoint, P2_COMPONENT_SPRITE_SIZE, &normals, p2NormalArray, &p2SubmitUnpackCode,
                                   P2_VIF_UNPACK_S, &offsetMode, &cursor, first, 1, 1);
            if (!offsetMode) {
                p2ReferenceWords(count, p2NormalArray, p2VuBuffers.normals, first, &cursor, 0);
            } else {
                p2UnpackElements(count, 0, normals, p2VuBuffers.normals, &cursor,
                                 p2GetComponentSize(P2_COMPONENT_SPRITE_SIZE), p2SubmitUnpackCode, (int)offsetMode, 1);
            }
        } else if (p2VertexFormat & P2_FORMAT_SPRITE_SIZE_MODE1) {
            p2BeginComponentUnpack(fixedPoint, P2_COMPONENT_SPRITE_SIZE, &normals, p2NormalArray, &p2SubmitUnpackCode,
                                   P2_VIF_UNPACK_S, &offsetMode, &cursor, first, 2, 1);
            if (!offsetMode) {
                p2ReferencePairs(count, p2NormalArray, p2VuBuffers.normals, first, &cursor);
            } else {
                p2UnpackElements(count, 0, normals, p2VuBuffers.normals, &cursor,
                                 p2GetComponentSize(P2_COMPONENT_SPRITE_SIZE), p2SubmitUnpackCode, (int)offsetMode, 1);
            }
        }
        if (p2VertexFormat & P2_FORMAT_SPRITE_BYTES) {
            p2ResetVifMode(&cursor);
            p2ReferenceWords(count, p2SpriteBytes, p2VuBuffers.normals, first, &cursor, P2_VIF_MASK_KEEP_XY);
        }
    }
    if (p2VertexFormat & P2_FORMAT_COLOURS) {
        p2ResetVifMode(&cursor);
        p2ReferenceByteQuads(count, p2ColourArray, p2VuBuffers.colours, first, &cursor);
    }
    if (p2VertexFormat & P2_FORMAT_BLEND) {
        p2ResetVifMode(&cursor);
        switch (p2BlendWeightCount) {
        case 4:
            p2ReferenceByteQuads(count, p2BlendIndexArray, p2VuBuffers.blendIndices, first, &cursor);
            break;
        case 3:
            p2UnpackByteTriples(count, (const char *)p2BlendIndexArray, first, &cursor);
            break;
        case 2:
            p2UnpackBytePairs(count, (const short *)p2BlendIndexArray, first, &cursor);
            break;
        case 1:
            p2UnpackBytes(count, (const char *)p2BlendIndexArray, first, &cursor);
            break;
        }
    }
    p2EndBatch(&cursor, count, programCall);
    if (multipass) {
        programCall->command = P2_VIF_MSCNT;
        for (pass = 1; pass <= p2ExtraPassCount; pass++) {
            int combined = (p2ProgramFlags[pass] >> P2_CAP_TEXTURE_COMBINE) & 1;

            if (pass == 1) {
                *cursor.tag++ = p2SubmitTag;
                *cursor.code++ = p2SubmitMaskCode;
                *cursor.word++ = P2_VIF_MASK_KEEP_ZW;
                p2AlignVifPacket(&cursor);
            }
            if (pass > 1) {
                p2WritePassPacket(&cursor, pass, 1);
            }
            if (p2TexCoordArrays[pass] != 0 && !combined) {
                p2BeginComponentUnpack(fixedPoint, P2_COMPONENT_TEXCOORD, &texCoords, p2TexCoordArrays[pass],
                                       &p2SubmitUnpackCode, P2_VIF_UNPACK_V2 | P2_VIF_UNPACK_MASKED, &offsetMode,
                                       &cursor, first, 2, 1);
                if (!offsetMode) {
                    p2ReferencePairs(count, p2TexCoordArrays[pass], p2VuBuffers.texCoords, first, &cursor);
                } else {
                    p2UnpackElements(count, 0, texCoords, p2VuBuffers.texCoords, &cursor,
                                     p2GetComponentSize(P2_COMPONENT_TEXCOORD), p2SubmitUnpackCode, (int)offsetMode, 1);
                }
            }
            p2EndBatch(&cursor, count, programCall);
        }
        if (p2ExtraPassCount > 1) {
            p2WritePassPacket(&cursor, 1, 1);
        }
        if (p2CurrentPassState.paletted.stages == P2_STAGES_BOTH_PALETTED) {
            p2WritePassPacket(&cursor, 0, 1);
        }
        programCall->command = P2_VIF_MSCAL;
    }
    p2ResetVifMode(&cursor);
    if (p2GetVifRowScale() != 1.0f) {
        *cursor.tag = p2SubmitTag;
        cursor.tag->qwc = 2;
        cursor.tag++;
        p2WriteVifRow(&cursor, 0, 1.0f);
        p2AlignVifPacket(&cursor);
    }
    p2EndVif1Write(cursor.word);
}
/* The same for the vertices an index list picks, or without a list for a display list being recorded: every element is
 * copied, into one DMA tag. */
void p2SubmitIndexedVertices(unsigned int count, int first, const short *indices) {
    unsigned int flags = p2ProgramFlags[p2CurrentProgram];
    int multipass = (flags >> P2_CAP_MULTIPASS) & 1;
    int fixedPoint = (flags >> P2_CAP_FIXED_POINT) & 1;
    char offsetMode;
    const char *positions = (const char *)p2PositionArray;
    const char *normals = (const char *)p2NormalArray;
    const char *texCoords = (const char *)p2TexCoordArrays[0];
    p2PacketCursor cursor;
    const char *colours = (const char *)p2ColourArray;
    const char *sprites = (const char *)p2SpriteBytes;
    p2VifCode *programCall;
    p2DmaTag *tag;
    int format;
    int pass;

    if (p2IndexedNeedsProgramAddress) {
        p2IndexedRecordedProgramCall.immediate = p2GetVuProgramAddress(p2VariantsBit30[6]);
        p2IndexedNeedsProgramAddress = 0;
    }
    if (indices == 0) {
        positions += first * 12;
        normals += first * 12;
        texCoords += first * 8;
        colours += first * 4;
        sprites += first * 4;
    }
    if (p2DisplayListMode != 0) {
        programCall = &p2IndexedRecordedProgramCall;
    } else {
        programCall = &p2IndexedProgramCall;
        p2IndexedProgramCall.immediate = p2TakeLightProgramAddress();
    }
    tag = (p2DmaTag *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    *tag = p2IndexedTag;
    cursor.tag = tag + 1;
    *cursor.code++ = p2IndexedMaskCode;
    *cursor.word++ = P2_VIF_MASK_W_ROW;
    p2BeginComponentUnpack(fixedPoint, P2_COMPONENT_POSITION, &positions, p2PositionArray, &p2IndexedUnpackCode,
                           P2_VIF_UNPACK_V3 | P2_VIF_UNPACK_MASKED, &offsetMode, &cursor, first, 3, 0);
    p2UnpackElements(count, indices, positions, p2VuBuffers.positions, &cursor,
                     p2GetComponentSize(P2_COMPONENT_POSITION), p2IndexedUnpackCode, (int)offsetMode, 0);
    format = p2VertexFormat;
    if (format & P2_FORMAT_SPRITE_BYTES) {
        p2SetVifMode(&cursor, P2_VIF_MODE_NORMAL);
        p2IndexedUnpackCode.command = P2_VIF_UNPACK_S;
        p2UnpackElements(count, indices, sprites, p2VuBuffers.normals, &cursor, 4, p2IndexedUnpackCode, 0, 0);
    }
    *cursor.code++ = p2IndexedMaskCode;
    *cursor.word++ = P2_VIF_MASK_KEEP_ZW;
    if ((format & P2_FORMAT_NORMALS) || (format & P2_FORMAT_SPRITE_SIZE_MODE0) ||
        (format & P2_FORMAT_SPRITE_SIZE_MODE1)) {
        if (p2NormalArray != 0) {
            int component;
            int command;
            int components;

            if (format & P2_FORMAT_SPRITE_SIZE_MODE0) {
                component = P2_COMPONENT_SPRITE_SIZE;
                command = P2_VIF_UNPACK_S | P2_VIF_UNPACK_MASKED;
                components = 1;
            } else if (format & P2_FORMAT_SPRITE_SIZE_MODE1) {
                component = P2_COMPONENT_SPRITE_SIZE;
                command = P2_VIF_UNPACK_V2 | P2_VIF_UNPACK_MASKED;
                components = 2;
            } else {
                component = P2_COMPONENT_NORMAL;
                command = P2_VIF_UNPACK_V3;
                components = 3;
            }
            p2BeginComponentUnpack(fixedPoint, component, &normals, p2NormalArray, &p2IndexedUnpackCode, command,
                                   &offsetMode, &cursor, first, components, 0);
            p2UnpackElements(count, indices, normals, p2VuBuffers.normals, &cursor, p2GetComponentSize(component),
                             p2IndexedUnpackCode, (int)offsetMode, 0);
        }
    }
    if (format & P2_FORMAT_COLOURS) {
        p2SetVifMode(&cursor, P2_VIF_MODE_NORMAL);
        p2IndexedUnpackCode.command = P2_VIF_UNPACK_V4 | P2_VIF_UNPACK_BYTES;
        p2UnpackElements(count, indices, colours, p2VuBuffers.colours, &cursor, 4, p2IndexedUnpackCode, 1, 0);
    }
    if (format & P2_FORMAT_BLEND) {
        const char *blendIndices = (const char *)p2BlendIndexArray + (indices == 0 ? first * p2BlendWeightCount : 0);
        int command;

        if (p2BlendWeightCount > 1) {
            const char *weights =
                (const char *)((const float *)p2BlendWeightArray + (indices == 0 ? first * p2BlendWeightCount : 0));

            p2BeginComponentUnpack(fixedPoint, P2_COMPONENT_BLEND_WEIGHT, &weights, p2BlendWeightArray,
                                   &p2IndexedUnpackCode, 0, &offsetMode, &cursor, first, p2BlendWeightCount, 0);
            p2UnpackElements(count, indices, weights, p2VuBuffers.blendWeights, &cursor,
                             p2GetComponentSize(P2_COMPONENT_BLEND_WEIGHT), p2IndexedUnpackCode, (int)offsetMode, 0);
        }
        switch (p2BlendWeightCount) {
        default:
        case 4:
            command = P2_VIF_UNPACK_V4 | P2_VIF_UNPACK_BYTES;
            break;
        case 3:
            command = P2_VIF_UNPACK_V3 | P2_VIF_UNPACK_BYTES;
            break;
        case 2:
            command = P2_VIF_UNPACK_V2 | P2_VIF_UNPACK_BYTES;
            break;
        case 1:
            command = P2_VIF_UNPACK_S | P2_VIF_UNPACK_BYTES;
            break;
        }
        p2SetVifMode(&cursor, P2_VIF_MODE_NORMAL);
        p2IndexedUnpackCode.command = command;
        p2UnpackElements(count, indices, blendIndices, p2VuBuffers.blendIndices, &cursor, p2BlendWeightCount,
                         p2IndexedUnpackCode, 1, 0);
    }
    if (format & P2_FORMAT_TEXCOORDS) {
        p2BeginComponentUnpack(fixedPoint, P2_COMPONENT_TEXCOORD, &texCoords, p2TexCoordArrays[0], &p2IndexedUnpackCode,
                               P2_VIF_UNPACK_V2 | P2_VIF_UNPACK_MASKED, &offsetMode, &cursor, first, 2, 0);
        p2UnpackElements(count, indices, texCoords, p2VuBuffers.texCoords, &cursor,
                         p2GetComponentSize(P2_COMPONENT_TEXCOORD), p2IndexedUnpackCode, (int)offsetMode, 0);
        if ((p2VertexFormat & P2_FORMAT_BLEND_WEIGHTS) && !(p2VertexFormat & P2_FORMAT_BLEND)) {
            const char *secondTexCoords = (const char *)(p2TexCoordArrays[1] + (indices ? 0 : first * 2));

            p2BeginComponentUnpack(fixedPoint, P2_COMPONENT_TEXCOORD, &secondTexCoords, p2TexCoordArrays[1],
                                   &p2IndexedUnpackCode, P2_VIF_UNPACK_V2, &offsetMode, &cursor, first, 2, 0);
            p2UnpackElements(count, indices, secondTexCoords, p2VuBuffers.blendWeights, &cursor,
                             p2GetComponentSize(P2_COMPONENT_TEXCOORD), p2IndexedUnpackCode, (int)offsetMode, 0);
        }
    }
    *cursor.code++ = p2IndexedCountsUnpack;
    cursor.batchEnd->counts = count | (p2BatchStripCount << 8);
    cursor.batchEnd++->programCall = *programCall;
    if (multipass) {
        programCall->command = P2_VIF_MSCNT;
        for (pass = 1; pass <= p2ExtraPassCount; pass++) {
            int combined = (p2ProgramFlags[pass] >> P2_CAP_TEXTURE_COMBINE) & 1;

            if (pass > 1) {
                p2WritePassPacket(&cursor, pass, 0);
            }
            if (p2TexCoordArrays[pass] != 0 && !combined) {
                const char *passTexCoords = (const char *)(p2TexCoordArrays[pass] + (!indices ? first * 2 : 0));

                p2BeginComponentUnpack(fixedPoint, P2_COMPONENT_TEXCOORD, &passTexCoords, p2TexCoordArrays[pass],
                                       &p2IndexedUnpackCode, P2_VIF_UNPACK_V2 | P2_VIF_UNPACK_MASKED, &offsetMode,
                                       &cursor, first, 2, 0);
                p2UnpackElements(count, indices, passTexCoords, p2VuBuffers.texCoords, &cursor,
                                 p2GetComponentSize(P2_COMPONENT_TEXCOORD), p2IndexedUnpackCode, (int)offsetMode, 0);
            }
            *cursor.code++ = p2IndexedCountsUnpack;
            cursor.batchEnd->counts = count | (p2BatchStripCount << 8);
            cursor.batchEnd++->programCall = *programCall;
        }
        if (p2ExtraPassCount > 1) {
            p2WritePassPacket(&cursor, 1, 0);
        }
        if (p2CurrentPassState.paletted.stages == P2_STAGES_BOTH_PALETTED) {
            p2WritePassPacket(&cursor, 0, 0);
        }
        programCall->command = P2_VIF_MSCAL;
    }
    p2WriteVifRow(&cursor, 0, 1.0f);
    p2SetVifMode(&cursor, P2_VIF_MODE_NORMAL);
    p2AlignVifPacket(&cursor);
    unsigned int *end = cursor.word;
    tag->qwc = ((char *)end - (char *)tag) / 16 - 1;
    p2EndVif1Write(end);
}
