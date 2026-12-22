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
#include "dw4/p2/p2packet.h"
#include "dw4/p2/p2swap.h"
#include "dw4/p2/p2texture.h"
#include "dw4/p2/p2textureCalls.h"

/* A GIF tag as words: the loop count is set per packet, the rest is constant. */
struct p2GifTagWords {
    unsigned int nloop : 15;
    unsigned int eop : 1;
    unsigned int pad : 16;
    unsigned int format;
    unsigned int regsLow;
    unsigned int regsHigh;
};

/* The GS registers of a transfer. */
enum {
    P2_GS_REG_BITBLTBUF = 0x50,
    P2_GS_REG_TRXPOS = 0x51,
    P2_GS_REG_TRXREG = 0x52,
    P2_GS_REG_TRXDIR = 0x53,
    P2_GS_SIGNAL_REGISTER = 0x60
};

/* Appends one A+D register write at the doubleword cursor `write`: the data, written as its two words,
 * then the register's address. */
#define P2_PUT_GS_REGISTER(write, low, high, address) \
    ((unsigned int *)(write))[0] = (low);              \
    ((unsigned int *)(write))[1] = (high);             \
    (write)++;                                         \
    *(write)++ = (address)

p2DmaTag p2BufferReadTag = { 6, 0, 0, P2_DMA_TAG_CNT };
p2GifTagWords p2BufferReadGifTag = { 6, 1, 0, 0x10000000, 0xE };
p2VifCode p2BufferReadDirect = { 6, 0, P2_VIF_DIRECT };
p2VifCode p2BufferReadFlush = { 0, 0, P2_VIF_FLUSHA };
p2VifCode p2BufferReadMskpath3 = { 0x8000, 0, P2_VIF_MSKPATH3 };

p2DmaTag p2TextureReadTag = { 6, 0, 0, P2_DMA_TAG_CNT, 1 };
p2GifTagWords p2TextureReadGifTag = { 6, 1, 0, 0x10000000, 0xE };
p2VifCode p2TextureReadDirect = { 6, 0, P2_VIF_DIRECT };
p2VifCode p2TextureReadFlush = { 0, 0, P2_VIF_FLUSHA };
p2VifCode p2TextureReadMskpath3 = { 0x8000, 0, P2_VIF_MSKPATH3 };

p2VifCode p2BufferReadNop;
p2VifCode p2TextureReadNop;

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
    p2PacketCursor packet;
    unsigned long long *write;

    sequence = 0;
    psm = 0;
    base = 0;
    int deferred = finish != 0;
    int antialias = (p2GetDisplayFlags() & P2_DISPLAY_ANTIALIAS) && buffer == P2_READ_BACK_BUFFER;
    int sixteenBitFront = (p2GetDisplayFlags() & P2_DISPLAY_32_BACK_16_FRONT) != 0;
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
        int framePsm = p2CurrentGsRegisters->frame[0].field.psm;
        qwc = p2BufferQwc(qwc, framePsm);
        /* matching construct: the mode narrowed to a byte; without the cast, or read to psm directly, it stays in the
         * saved register of psm from the load on */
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
        p2BufferReadDirect.immediate = 6;
        p2BufferReadGifTag.nloop = 5;
    } else {
        p2BufferReadTag.qwc = 6;
        p2BufferReadDirect.immediate = 5;
        p2BufferReadGifTag.nloop = 4;
    }
    packet.word = (unsigned int *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    *packet.tag = p2BufferReadTag;
    packet.quad++;
    packet.code[0] = p2BufferReadNop;
    p2BufferReadMskpath3.immediate = 0x8000;
    packet.code[1] = p2BufferReadMskpath3;
    packet.code[2] = p2BufferReadFlush;
    packet.code[3] = p2BufferReadDirect;
    packet.quad++;
    *(p2GifTagWords *)packet.word = p2BufferReadGifTag;
    write = (unsigned long long *)(packet.quad + 1);
    P2_PUT_GS_REGISTER(write,
                       base | ((psm << 24) | (((antialias ? p2Display.antialiasWidth : p2Display.width) >> 6) << 16)), 0,
                       P2_GS_REG_BITBLTBUF);
    P2_PUT_GS_REGISTER(write, (y << 16) | x, 0, P2_GS_REG_TRXPOS);
    P2_PUT_GS_REGISTER(write, width, height, P2_GS_REG_TRXREG);
    if (!deferred) {
        sequence = p2NewFinishSequence(0);
        P2_PUT_GS_REGISTER(write, sequence, p2CurrentGsRegisters->signal.field.mask,
                           P2_GS_SIGNAL_REGISTER);
    }
    *write++ = 1;
    *write++ = P2_GS_REG_TRXDIR;
    p2DmaCurrentPacket[P2_DMA_VIF1]->cursor = (char *)write;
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
    packet.word = (unsigned int *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    p2BufferReadTag.qwc = 1;
    *packet.tag = p2BufferReadTag;
    packet.quad++;
    p2BufferReadMskpath3.immediate = 0;
    packet.code[0] = p2BufferReadNop;
    packet.code[1] = p2BufferReadNop;
    packet.code[2] = p2BufferReadNop;
    packet.code[3] = p2BufferReadMskpath3;
    packet.quad++;
    p2DmaCurrentPacket[P2_DMA_VIF1]->cursor = (char *)packet.word;
    if (deferred) {
        *finish = p2NewFinishSequence(1);
    }
    p2FlushVif1Packet();
    return qwc * 16;
}

/* Reads the width x height rectangle at (x, y) of a texture's buffer into `pixels` (16-byte aligned);
 * returns its size in bytes, or -1. */
int p2ReadTexture(int x, int y, int width, int height, void *source, void *pixels, int *finish) {
    int qwc;
    P2Texture *texture;
    p2PacketCursor packet;

    int sequence = 0;
    short psm = 0;
    int deferred = finish != 0;
    texture = (P2Texture *)source;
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
        p2TextureReadDirect.immediate = 6;
        p2TextureReadGifTag.nloop = 5;
    } else {
        p2TextureReadTag.qwc = 6;
        p2TextureReadDirect.immediate = 5;
        p2TextureReadGifTag.nloop = 4;
    }
    packet.word = (unsigned int *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    *packet.tag = p2TextureReadTag;
    packet.quad++;
    packet.code[0] = p2TextureReadNop;
    p2TextureReadMskpath3.immediate = 0x8000;
    packet.code[1] = p2TextureReadMskpath3;
    packet.code[2] = p2TextureReadFlush;
    packet.code[3] = p2TextureReadDirect;
    packet.quad++;
    *(p2GifTagWords *)packet.word = p2TextureReadGifTag;
    unsigned long long *write = (unsigned long long *)(packet.quad + 1);
    P2_PUT_GS_REGISTER(write, texture->address | ((psm << 24) | ((texture->width >> 6) << 16)), 0, P2_GS_REG_BITBLTBUF);
    P2_PUT_GS_REGISTER(write, (y << 16) | x, 0, P2_GS_REG_TRXPOS);
    P2_PUT_GS_REGISTER(write, width, height, P2_GS_REG_TRXREG);
    if (!deferred) {
        sequence = p2NewFinishSequence(0);
        P2_PUT_GS_REGISTER(write, sequence, p2CurrentGsRegisters->signal.field.mask,
                           P2_GS_SIGNAL_REGISTER);
    }
    *write++ = 1;
    *write++ = P2_GS_REG_TRXDIR;
    p2DmaCurrentPacket[P2_DMA_VIF1]->cursor = (char *)write;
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
    packet.word = (unsigned int *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    p2TextureReadTag.qwc = 1;
    *packet.tag = p2TextureReadTag;
    packet.quad++;
    p2TextureReadMskpath3.immediate = 0;
    packet.code[0] = p2TextureReadMskpath3;
    packet.code[1] = p2TextureReadNop;
    packet.code[2] = p2TextureReadNop;
    packet.code[3] = p2TextureReadNop;
    packet.quad++;
    p2DmaCurrentPacket[P2_DMA_VIF1]->cursor = (char *)packet.word;
    if (deferred) {
        *finish = p2NewFinishSequence(1);
    }
    p2FlushVif1Packet();
    return qwc * 16;
}
