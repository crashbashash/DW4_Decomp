/* What the VIF1 row and mask registers hold, so a draw writes STROW or STMASK only when its values
 * differ. p2InitVifRegisters loads both at start-up. */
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

p2DmaTag p2VifInitTag = { 0, 0, 0, P2_DMA_TAG_CNT };
p2DmaTag p2VifInitRefTag = { 0, 0, 0, P2_DMA_TAG_REF };
p2VifCode p2VifInitMark = { 0, 0, P2_VIF_MARK };
p2VifCode p2VifInitMpg = { 0, 0, P2_VIF_MPG };
p2VifCode p2VifInitStcycl = { 0, 0, P2_VIF_STCYCL };
p2VifCode p2VifInitMskpath3 = { 0, 0, P2_VIF_MSKPATH3 };
p2VifCode p2VifInitBase = { 0xA9, 0, P2_VIF_BASE };
p2VifCode p2VifInitOffset = { 0xE9, 0, P2_VIF_OFFSET };
p2VifCode p2VifInitUnpack = { 0x49, 1, P2_VIF_UNPACK_V4 };
p2VifCode p2VifInitUnpackVector3 = { 0x1C, 1, P2_VIF_UNPACK_V3 };
p2VifCode p2VifInitStrow = { 0, 0, P2_VIF_STROW };
p2VifCode p2VifInitStmask = { 0, 0, P2_VIF_STMASK };
p2VifCode p2VifInitUnpackMasked = { 0x49, 1, P2_VIF_UNPACK_V4 | P2_VIF_UNPACK_MASKED };

float p2VifRowScale;
int p2VifMask;
p2VifCode p2VifNop;

/* Puts VIF1 into a known state: the cycle, base and offset registers, the VU1 constants the
 * programs expect, then the row and mask registers. */
void p2InitVifRegisters(void) {
    p2PacketQuad *p;
    p2PacketQuad *tag;

    p = (p2PacketQuad *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    p2VifInitStcycl.immediate = 0xFFFF;
    p2VifInitTag.qwc = 1;
    p->tag = p2VifInitTag;
    p++;
    p2VifInitMark.immediate = 8;
    p->code[0] = p2VifInitBase;
    p->code[1] = p2VifInitOffset;
    p->code[2] = p2VifInitMskpath3;
    p->code[3] = p2VifInitStcycl;
    p++;
    p2SetVifMask(0);

    p2VifInitMpg.num = 0;
    p2VifInitRefTag.qwc = 1;
    p2VifCode unpack = p2VifInitUnpack;
    p2VifInitTag.qwc = 2;
    p->tag = p2VifInitTag;
    p++;
    p->code[0] = p2VifNop;
    p->code[1] = p2VifNop;
    p->code[2] = p2VifNop;
    p->code[3] = unpack;
    p++;
    p->word[0] = 0x8000;
    p->word[1] = 0;
    p->word[2] = 0;
    p->word[3] = 0;
    p++;

    tag = p++;
    p2VifCode unpackVector3 = p2VifInitUnpackVector3;
    p2VifInitTag.qwc = 1;
    tag->tag = p2VifInitTag;
    p->code[0] = unpackVector3;
    p->real[1] = 0.2f;
    p->word[2] = 0;
    p->word[3] = 1;
    p++;

    /* the row register supplies w; the rows are 1 */
    tag = p++;
    p2VifInitTag.qwc = 2;
    p2VifCode mask;
    *(unsigned int *)&mask = 0x40404040;
    tag->tag = p2VifInitTag;
    p->code[0] = p2VifInitStmask;
    p->code[1] = mask;
    p->code[2] = p2VifNop;
    p->code[3] = p2VifInitStrow;
    p++;
    p->real[0] = 1.0f;
    p->real[1] = 1.0f;
    p->real[2] = 1.0f;
    p->real[3] = 1.0f;
    p++;
    p2SetVifRowScale(1.0f);

    /* only x is written */
    p->tag = p2VifInitTag;
    p++;
    p->code[0] = p2VifNop;
    p->code[1] = p2VifInitStmask;
    p->word[2] = 0xFCFCFCFC;
    p->code[3] = p2VifInitUnpackMasked;
    p++;
    p->word[0] = 0x8000;
    p->word[1] = 0;
    p->word[2] = 0;
    p->word[3] = 0;
    p++;
    *VIF1_ERR = P2_VIF_ERR_MASK_DMATAG;
    p2EndVif1Write((unsigned int *)p);
}

void p2SetVifRowScale(float scale) {
    p2VifRowScale = scale;
}

float p2GetVifRowScale(void) {
    return p2VifRowScale;
}

void p2SetVifMask(int mask) {
    p2VifMask = mask;
}

int p2GetVifMask(void) {
    return p2VifMask;
}
