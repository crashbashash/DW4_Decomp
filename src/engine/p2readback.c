/* Reading a GS buffer back into main memory.
 *
 * A VIF1 packet carries a local-to-host transfer of a rectangle of a frame, depth or texture buffer
 * (a GIF A+D list that sets BITBLTBUF, TRXPOS, TRXREG and TRXDIR); p2StoreImage reads the pixels once
 * the packet has gone. The caller either waits for the data, or passes a pointer that receives the
 * finish sequence to wait on. */
#include <stdio.h>
#include "dw4/p2/p2core.h"
#include "dw4/p2/p2dma.h"
#include "dw4/p2/dmaChannel.h"
#include "dw4/p2/p2swap.h"
#include "dw4/p2/p2texture.h"
#include "dw4/p2/p2textureCalls.h"

/* A VIF code, written to the packet as one word. */
typedef union p2VifCode {
    struct {
        unsigned short immediate;
        unsigned char num;
        unsigned char command;
    } field;
    unsigned int word;
} p2VifCode;

/* A DMA tag with its quadword count in the low half, written to the packet as four words. */
typedef union p2DmaTag {
    unsigned short qwc;
    unsigned int word[4];
} p2DmaTag;

/* A GIF tag whose loop count is set per packet. */
typedef union p2GifTag {
    struct {
        unsigned short nloop : 15;
        unsigned short eop : 1;
    } field;
    unsigned int word[4];
} p2GifTag;

/* A packet write position, stepped by quadwords. */
typedef union p2PacketPointer {
    unsigned int *w;
    unsigned __int128 *q;
} p2PacketPointer;

/* The GS registers of a transfer. */
enum {
    P2_GS_BITBLTBUF = 0x50,
    P2_GS_TRXPOS = 0x51,
    P2_GS_TRXREG = 0x52,
    P2_GS_TRXDIR = 0x53,
    P2_GS_SIGNAL_REGISTER = 0x60
};

/* Appends one A+D register write at the doubleword cursor `write`: the data, written as its two words,
 * then the register's address. */
#define P2_PUT_GS_REGISTER(write, low, high, address) \
    ((unsigned int *)(write))[0] = (low);              \
    ((unsigned int *)(write))[1] = (high);             \
    (write)++;                                         \
    *(write)++ = (address)

extern p2DmaTag p2BufferReadTag;
extern p2GifTag p2BufferReadGifTag;
extern p2VifCode p2BufferReadDirect;
extern p2VifCode p2BufferReadFlush;
extern p2VifCode p2BufferReadMskpath3;
extern p2VifCode p2BufferReadNop;

extern p2DmaTag p2TextureReadTag;
extern p2GifTag p2TextureReadGifTag;
extern p2VifCode p2TextureReadDirect;
extern p2VifCode p2TextureReadFlush;
extern p2VifCode p2TextureReadMskpath3;
extern p2VifCode p2TextureReadNop;

/* GS pixel storage modes. */
enum {
    P2_PSM_CT32 = 0x00,
    P2_PSM_CT24 = 0x01,
    P2_PSM_CT16 = 0x02,
    P2_PSM_CT16S = 0x0A,
    P2_PSM_T8 = 0x13,
    P2_PSM_T4 = 0x14,
    P2_PSM_T8H = 0x1B,
    P2_PSM_T4HL = 0x24,
    P2_PSM_T4HH = 0x2C,
    P2_PSM_Z32 = 0x30,
    P2_PSM_Z24 = 0x31,
    P2_PSM_Z16 = 0x32,
    P2_PSM_Z16S = 0x3A
};

/* The quadwords of `pixels` pixels of a frame buffer format. */
static inline int p2BufferQwc(int pixels, int psm) {
    switch (psm) {
    case P2_PSM_CT16:
    case P2_PSM_CT16S:
        pixels = (pixels * 16) >> 7;
        break;
    case P2_PSM_CT24:
        pixels = (pixels * 24) >> 7;
        break;
    case P2_PSM_CT32:
        pixels = (pixels * 32) >> 7;
        break;
    }
    return pixels;
}

/* The quadwords of `pixels` pixels of a depth buffer format. */
static inline int p2DepthQwc(int pixels, int psm) {
    switch (psm) {
    case P2_PSM_Z16:
    case P2_PSM_Z16S:
        pixels = (pixels * 16) >> 7;
        break;
    case P2_PSM_Z24:
        pixels = (pixels * 24) >> 7;
        break;
    case P2_PSM_Z32:
        pixels = (pixels * 32) >> 7;
        break;
    }
    return pixels;
}

/* Reads the width x height rectangle at (x, y) of a frame or depth buffer into `pixels` (16-byte aligned);
 * returns its size in bytes, or -1. */
int p2ReadBuffer(int x, int y, int width, int height, int buffer, void *pixels, int *finish) {
    int qwc;
    int psm;
    int sequence;
    int base;
    int antialias;
    int sixteenBitFront;
    int framePsm;
    p2PacketPointer p;
    unsigned long long *write;
    int deferred;

    sequence = 0;
    psm = 0;
    base = 0;
    deferred = finish != 0;
    /* matching construct: hand search — the flag narrowed to a byte keeps it in its stack slot */
    antialias = (unsigned char)((p2GetDisplayFlags() & P2_DISPLAY_ANTIALIAS) != 0 && buffer == P2_READ_BACK_BUFFER);
    sixteenBitFront = (p2GetDisplayFlags() & P2_DISPLAY_32_BACK_16_FRONT) != 0;
    if (pixels != 0 && ((unsigned int)pixels & 0xF)) {
        return -1;
    }
    if (width <= 0 || height <= 0) {
        return -1;
    }
    qwc = width * height;
    if (buffer == P2_READ_FRONT_BUFFER) {
        qwc = p2BufferQwc(qwc, sixteenBitFront ? P2_PSM_CT16S : p2CurrentGsRegisters->frame[0].field.psm);
        psm = sixteenBitFront ? P2_PSM_CT16S : p2CurrentGsRegisters->frame[0].field.psm;
        if (p2Display.frameCount == 1) {
            base = 0;
        } else {
            base = p2CurrentGsRegisters->frame[0].field.fbp && !antialias && !sixteenBitFront
                       ? 0
                       : p2Display.secondBufferPage << 5;
        }
    } else if (buffer == P2_READ_BACK_BUFFER) {
        framePsm = p2CurrentGsRegisters->frame[0].field.psm;
        qwc = p2BufferQwc(qwc, framePsm);
        /* matching construct: hand search — the mode narrowed to a byte */
        psm = (unsigned char)framePsm;
        if (p2Display.frameCount == 1) {
            base = 0;
        } else {
            base = p2CurrentGsRegisters->frame[0].field.fbp && !antialias && !sixteenBitFront
                       ? p2Display.secondBufferPage << 5
                       : 0;
        }
    } else if (buffer == P2_READ_DEPTH_BUFFER) {
        psm = p2CurrentGsRegisters->zbuf[0].field.psm | P2_PSM_Z32;
        qwc = p2DepthQwc(qwc, psm);
        base = p2CurrentGsRegisters->zbuf[0].field.zbp << 5;
    }
    if (!deferred) {
        p2WaitFinishSequence(p2NewFinishSequence(1));
        p2SetSingleFrameLatency();
        p2BufferReadTag.qwc = 7;
        p2BufferReadDirect.field.immediate = 6;
        p2BufferReadGifTag.field.nloop = 5;
    } else {
        p2BufferReadTag.qwc = 6;
        p2BufferReadDirect.field.immediate = 5;
        p2BufferReadGifTag.field.nloop = 4;
    }
    p.w = (unsigned int *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    p.w[0] = p2BufferReadTag.word[0];
    p.w[1] = p2BufferReadTag.word[1];
    p.w[2] = p2BufferReadTag.word[2];
    p.w[3] = p2BufferReadTag.word[3];
    p.q++;
    p.w[0] = p2BufferReadNop.word;
    p2BufferReadMskpath3.field.immediate = 0x8000;
    p.w[1] = p2BufferReadMskpath3.word;
    p.w[2] = p2BufferReadFlush.word;
    p.w[3] = p2BufferReadDirect.word;
    p.q++;
    p.w[0] = p2BufferReadGifTag.word[0];
    p.w[1] = p2BufferReadGifTag.word[1];
    p.w[2] = p2BufferReadGifTag.word[2];
    p.w[3] = p2BufferReadGifTag.word[3];
    write = (unsigned long long *)(p.q + 1);
    P2_PUT_GS_REGISTER(write,
                       base | ((psm << 24) | (((antialias ? p2Display.antialiasWidth : p2Display.width) >> 6) << 16)), 0,
                       P2_GS_BITBLTBUF);
    P2_PUT_GS_REGISTER(write, (y << 16) | x, 0, P2_GS_TRXPOS);
    P2_PUT_GS_REGISTER(write, width, height, P2_GS_TRXREG);
    if (!deferred) {
        sequence = p2NewFinishSequence(0);
        P2_PUT_GS_REGISTER(write, sequence, ((unsigned int *)&p2CurrentGsRegisters->signal)[1],
                           P2_GS_SIGNAL_REGISTER);
    }
    *write++ = 1;
    *write++ = P2_GS_TRXDIR;
    p2DmaCurrentPacket[P2_DMA_VIF1]->cursor = (unsigned int)write;
    if (!deferred) {
        p2WaitFinishSequence(sequence);
        p2DmaCurrentPacket[P2_DMA_VIF1]->storeImageTarget.addr = (unsigned int)pixels;
        p2DmaCurrentPacket[P2_DMA_VIF1]->storeImageTarget.qwc = qwc;
        p2DmaCurrentPacket[P2_DMA_VIF1]->storeImage = 0;
        p2StoreImage(p2DmaCurrentPacket[P2_DMA_VIF1]);
    } else {
        p2DmaCurrentPacket[P2_DMA_VIF1]->storeImageTarget.addr = (unsigned int)pixels;
        p2DmaCurrentPacket[P2_DMA_VIF1]->storeImageTarget.qwc = qwc;
        p2DmaCurrentPacket[P2_DMA_VIF1]->storeImage = 1;
        p2AddDmaCompletion(P2_DMA_VIF1, (void (*)(void *))p2StoreImage, p2DmaCurrentPacket[P2_DMA_VIF1]);
        p2FlushVif1Packet();
    }
    p.w = (unsigned int *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    p2BufferReadTag.qwc = 1;
    p.w[0] = p2BufferReadTag.word[0];
    p.w[1] = p2BufferReadTag.word[1];
    p.w[2] = p2BufferReadTag.word[2];
    p.w[3] = p2BufferReadTag.word[3];
    p.q++;
    p2BufferReadMskpath3.field.immediate = 0;
    p.w[0] = p2BufferReadNop.word;
    p.w[1] = p2BufferReadNop.word;
    p.w[2] = p2BufferReadNop.word;
    p.w[3] = p2BufferReadMskpath3.word;
    p.q++;
    p2DmaCurrentPacket[P2_DMA_VIF1]->cursor = (unsigned int)p.w;
    if (deferred) {
        *finish = p2NewFinishSequence(1);
    }
    p2FlushVif1Packet();
    return qwc * 16;
}

/* Reads the width x height rectangle at (x, y) of a texture's buffer into `pixels` (16-byte aligned);
 * returns its size in bytes, or -1. */
int p2ReadTexture(int x, int y, int width, int height, int target, void *pixels, int *finish) {
    int qwc;
    P2Texture *texture;
    short psm;
    int sequence;
    int deferred;
    p2PacketPointer p;
    unsigned long long *write;

    sequence = 0;
    psm = 0;
    deferred = finish != 0;
    texture = (P2Texture *)target;
    if (pixels != 0 && ((unsigned int)pixels & 0xF)) {
        printf("Buffer not aligned\n");
        return -1;
    }
    qwc = width * height;
    switch (texture->format) {
    case 0:
        psm = P2_PSM_CT32;
        qwc = (qwc * 32) >> 7;
        break;
    case 1:
        psm = P2_PSM_CT24;
        qwc = (qwc * 24) >> 7;
        break;
    case 2:
        psm = P2_PSM_CT16;
        qwc = (qwc * 16) >> 7;
        break;
    case 4:
        qwc = qwc >> 7;
        psm = P2_PSM_T8;
        break;
    case 6:
        qwc = qwc >> 7;
        psm = P2_PSM_T8H;
        break;
    case 5:
        psm = P2_PSM_T4;
        qwc = (qwc * 4) >> 7;
        break;
    case 8:
        psm = P2_PSM_T4HH;
        qwc = (qwc * 4) >> 7;
        break;
    case 7:
        psm = P2_PSM_T4HL;
        qwc = (qwc * 4) >> 7;
        break;
    }
    if (!deferred) {
        p2WaitFinishSequence(p2NewFinishSequence(1));
        p2SetSingleFrameLatency();
        p2TextureReadTag.qwc = 7;
        p2TextureReadDirect.field.immediate = 6;
        p2TextureReadGifTag.field.nloop = 5;
    } else {
        p2TextureReadTag.qwc = 6;
        p2TextureReadDirect.field.immediate = 5;
        p2TextureReadGifTag.field.nloop = 4;
    }
    p.w = (unsigned int *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    p.w[0] = p2TextureReadTag.word[0];
    p.w[1] = p2TextureReadTag.word[1];
    p.w[2] = p2TextureReadTag.word[2];
    p.w[3] = p2TextureReadTag.word[3];
    p.q++;
    p.w[0] = p2TextureReadNop.word;
    p2TextureReadMskpath3.field.immediate = 0x8000;
    p.w[1] = p2TextureReadMskpath3.word;
    p.w[2] = p2TextureReadFlush.word;
    p.w[3] = p2TextureReadDirect.word;
    p.q++;
    p.w[0] = p2TextureReadGifTag.word[0];
    p.w[1] = p2TextureReadGifTag.word[1];
    p.w[2] = p2TextureReadGifTag.word[2];
    p.w[3] = p2TextureReadGifTag.word[3];
    write = (unsigned long long *)(p.q + 1);
    P2_PUT_GS_REGISTER(write, texture->address | ((psm << 24) | ((texture->width >> 6) << 16)), 0, P2_GS_BITBLTBUF);
    P2_PUT_GS_REGISTER(write, (y << 16) | x, 0, P2_GS_TRXPOS);
    P2_PUT_GS_REGISTER(write, width, height, P2_GS_TRXREG);
    if (!deferred) {
        sequence = p2NewFinishSequence(0);
        P2_PUT_GS_REGISTER(write, sequence, ((unsigned int *)&p2CurrentGsRegisters->signal)[1],
                           P2_GS_SIGNAL_REGISTER);
    }
    *write++ = 1;
    *write++ = P2_GS_TRXDIR;
    p2DmaCurrentPacket[P2_DMA_VIF1]->cursor = (unsigned int)write;
    if (!deferred) {
        p2WaitFinishSequence(sequence);
        p2DmaCurrentPacket[P2_DMA_VIF1]->storeImageTarget.addr = (unsigned int)pixels;
        p2DmaCurrentPacket[P2_DMA_VIF1]->storeImageTarget.qwc = qwc;
        p2DmaCurrentPacket[P2_DMA_VIF1]->storeImage = 0;
        p2StoreImage(p2DmaCurrentPacket[P2_DMA_VIF1]);
    } else {
        p2DmaCurrentPacket[P2_DMA_VIF1]->storeImageTarget.addr = (unsigned int)pixels;
        p2DmaCurrentPacket[P2_DMA_VIF1]->storeImageTarget.qwc = qwc;
        p2DmaCurrentPacket[P2_DMA_VIF1]->storeImage = 1;
        p2AddDmaCompletion(P2_DMA_VIF1, (void (*)(void *))p2StoreImage, p2DmaCurrentPacket[P2_DMA_VIF1]);
        p2FlushVif1Packet();
    }
    p.w = (unsigned int *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    p2TextureReadTag.qwc = 1;
    p.w[0] = p2TextureReadTag.word[0];
    p.w[1] = p2TextureReadTag.word[1];
    p.w[2] = p2TextureReadTag.word[2];
    p.w[3] = p2TextureReadTag.word[3];
    p.q++;
    p2TextureReadMskpath3.field.immediate = 0;
    p.w[0] = p2TextureReadMskpath3.word;
    p.w[1] = p2TextureReadNop.word;
    p.w[2] = p2TextureReadNop.word;
    p.w[3] = p2TextureReadNop.word;
    p.q++;
    p2DmaCurrentPacket[P2_DMA_VIF1]->cursor = (unsigned int)p.w;
    if (deferred) {
        *finish = p2NewFinishSequence(1);
    }
    p2FlushVif1Packet();
    return qwc * 16;
}
