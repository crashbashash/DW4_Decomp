/* What VIF1's row and mode registers hold, so that a draw writes STROW or STMOD only when it needs others.
 * p2InitVifRegisters loads VIF1 at start-up. */
#include "dw4/p2/p2core.h"
#include "dw4/p2/p2dma.h"
#include "dw4/p2/dmaChannel.h"
#include "dw4/p2/p2packet.h"
#include "dw4/p2/p2vif.h"

#define VIF1_ERR ((unsigned int *)0x10003c20)

/* VIF1_ERR: mask the DMAtag mismatch error */
enum {
    P2_VIF_ERR_MASK_DMATAG = 0x2
};

/* STCYCL: a write cycle as long as its block, so that an UNPACK writes one vector behind the other */
#define P2_VIF_CYCLE_WITHOUT_GAPS 0xFFFF
/* The first word of a GIF tag without data that ends its packet */
#define P2_GIF_TAG_END 0x8000
/* What half the size of a sprite is until somebody sets it */
#define P2_FIRST_SPRITE_HALF_SIZE 0.2f

p2DmaTag p2VifInitTag = { 0, 0, 0, P2_DMA_TAG_CNT };
p2DmaTag p2VifInitRefTag = { 0, 0, 0, P2_DMA_TAG_REF };
p2VifCode p2VifInitMark = { 0, 0, P2_VIF_MARK };
p2VifCode p2VifInitMpg = { 0, 0, P2_VIF_MPG };
p2VifCode p2VifInitStcycl = { 0, 0, P2_VIF_STCYCL };
p2VifCode p2VifInitMskpath3 = { 0, 0, P2_VIF_MSKPATH3 };
/* the first batch buffer, and how far behind it the second is */
p2VifCode p2VifInitBase = { 0xA9, 0, P2_VIF_BASE };
p2VifCode p2VifInitOffset = { 0xE9, 0, P2_VIF_OFFSET };
p2VifCode p2VifInitUnpack = { P2_VU_GIF_TAG, 1, P2_VIF_UNPACK_V4 };
p2VifCode p2VifInitUnpackVector3 = { P2_VU_SPRITE_SIZE, 1, P2_VIF_UNPACK_V3 };
p2VifCode p2VifInitStrow = { 0, 0, P2_VIF_STROW };
p2VifCode p2VifInitStmask = { 0, 0, P2_VIF_STMASK };
p2VifCode p2VifInitUnpackMasked = { P2_VU_GIF_TAG, 1, P2_VIF_UNPACK_V4 | P2_VIF_UNPACK_MASKED };

float p2VifRowScale;
int p2VifMode;
p2VifCode p2VifNop;

/* Puts VIF1 into a known state, and VU1's data memory as far as the programs expect something there before the
 * first draw. Five DMA tags follow each other in the packet, each with the VIF codes and data named below. */
void p2InitVifRegisters(void) {
    p2PacketQuad *packet = (p2PacketQuad *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    /* where the two batch buffers lie, path 3 open for textures, and unpacking without gaps */
    p2VifInitStcycl.immediate = P2_VIF_CYCLE_WITHOUT_GAPS;
    p2VifInitTag.qwc = 1;
    packet->tag = p2VifInitTag;
    packet++;
    p2VifInitMark.immediate = 8;                /* a number for VIF1_MARK, but neither this nor the two below is sent */
    packet->code[0] = p2VifInitBase;
    packet->code[1] = p2VifInitOffset;
    packet->code[2] = p2VifInitMskpath3;
    packet->code[3] = p2VifInitStcycl;
    packet++;
    p2SetVifMode(P2_VIF_MODE_NORMAL);

    /* the GIF tag the programs end their packets with */
    p2VifInitMpg.num = 0;
    p2VifInitRefTag.qwc = 1;
    p2VifCode unpack = p2VifInitUnpack;
    p2VifInitTag.qwc = 2;
    packet->tag = p2VifInitTag;
    packet++;
    packet->code[0] = p2VifNop;
    packet->code[1] = p2VifNop;
    packet->code[2] = p2VifNop;
    packet->code[3] = unpack;
    packet++;
    packet->word[0] = P2_GIF_TAG_END;
    packet->word[1] = 0;
    packet->word[2] = 0;
    packet->word[3] = 0;
    packet++;

    /* half the size of a sprite, until the first p2SetSpriteHalfSize */
    p2PacketQuad *tag = packet++;
    p2VifCode unpackVector3 = p2VifInitUnpackVector3;
    p2VifInitTag.qwc = 1;
    tag->tag = p2VifInitTag;
    packet->code[0] = unpackVector3;
    packet->real[1] = P2_FIRST_SPRITE_HALF_SIZE;
    packet->word[2] = 0;
    packet->word[3] = 1;                        /* the place's z: whether another pass follows */
    packet++;

    /* positions have three elements: the mask takes their w from the row registers, which are 1 */
    tag = packet++;
    p2VifInitTag.qwc = 2;
    p2VifCode mask;
    *(unsigned int *)&mask = P2_VIF_MASK_W_ROW;
    tag->tag = p2VifInitTag;
    packet->code[0] = p2VifInitStmask;
    packet->code[1] = mask;
    packet->code[2] = p2VifNop;
    packet->code[3] = p2VifInitStrow;
    packet++;
    packet->real[0] = 1.0f;
    packet->real[1] = 1.0f;
    packet->real[2] = 1.0f;
    packet->real[3] = 1.0f;
    packet++;
    p2SetVifRowScale(1.0f);

    /* the first word of the ending GIF tag again, under a mask that keeps the rest; why twice is not known */
    packet->tag = p2VifInitTag;
    packet++;
    packet->code[0] = p2VifNop;
    packet->code[1] = p2VifInitStmask;
    packet->word[2] = P2_VIF_MASK_KEEP_YZW;
    packet->code[3] = p2VifInitUnpackMasked;
    packet++;
    packet->word[0] = P2_GIF_TAG_END;
    packet->word[1] = 0;
    packet->word[2] = 0;
    packet->word[3] = 0;
    packet++;
    *VIF1_ERR = P2_VIF_ERR_MASK_DMATAG;
    p2EndVif1Write((unsigned int *)packet);
}

void p2SetVifRowScale(float scale) {
    p2VifRowScale = scale;
}

float p2GetVifRowScale(void) {
    return p2VifRowScale;
}

void p2SetVifMode(int mode) {
    p2VifMode = mode;
}

int p2GetVifMode(void) {
    return p2VifMode;
}
