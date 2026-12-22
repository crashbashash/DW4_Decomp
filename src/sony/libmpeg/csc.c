/* csc.c - what libmpeg moves by DMA (libmpeg.a csc.o): reference blocks into the scratchpad, cleared coefficients,
 * and the colour-space conversion of a finished picture. */
#include "dw4/sony/eeregs.h"
#include "dw4/sony/libmpeg.h"
#include "dw4/support/eekernel.h"
#include "dw4/sony/libkernl.h"

int AddDmacHandler2(int channel, int (*handler)(int, void *), int next, void *arg);
void _doCSC2(_sceMpegDecoder *dec, unsigned int addr, int count);

/* The most macroblocks one CSC command converts, and what one becomes: 256 pixels of RGB32, 64 quadwords. */
#define CSC_MAX_MB 1023
#define MB_RGB32_QWC 64
#define CSC_MAX_BYTES (CSC_MAX_MB * MB_RGB32_QWC * 16)
/* a decoded macroblock: 384 bytes of Y, Cb and Cr */
#define MB_YUV_QWC 24
/* the most quadwords one transfer sends */
#define DMA_MAX_QWC 0xffff
#define DMA_MAX_BYTES (DMA_MAX_QWC * 16)
#define CHCR_START_FROM_MEMORY (D_CHCR_STR | D_CHCR_DIR)

/* The progress of a colour-space conversion that takes several CSC commands. */
typedef struct {
    volatile int count; /* commands finished */
    int failed; /* a transfer ended early */
    int remain; /* macroblocks */
    unsigned int addr;
    int total; /* commands */
} CscDmaState;

/* What the channel-4 handler still has to send to the IPU. */
typedef struct {
    unsigned int qwc;
    unsigned int addr;
} DmaChunk;

/* what is read of each reference picture for one prediction: two blocks of two macroblocks, one above the other */
#define REF_BLOCK_QWC 48

/* Pulls each prediction's reference blocks into the scratchpad with one source chain, two
 * tags to a prediction. */
void _dmaRefImage(_sceMpegDecoder *dec)
{
    static unsigned long long _sprtagdata[64] __attribute__((aligned(64)));
    unsigned long long *tag = (unsigned long long *)UNCACHED(DMA_ADDR(_sprtagdata));
    int count = dec->spr[dec->mb_buffer].pred_count;
    int intr = 0;
    int i;

    for (i = 0; i < count; i++) {
        unsigned long long addr;
        unsigned long long id;

        tag[0] = ((unsigned long long)DMA_ADDR(dec->spr[dec->mb_buffer].block[i]) << 32) | (DMA_TAG_REF << 28)
            | REF_BLOCK_QWC;
        addr = DMA_ADDR(dec->spr[dec->mb_buffer].block_right[i]);
        id = i == count - 1 ? DMA_TAG_REFE : DMA_TAG_REF;
        tag[2] = (addr << 32) | (id << 28) | REF_BLOCK_QWC;
        tag += 4;
    }
    intr = DIntr();
    __asm__("sync");
    D9_SADR = dec->spr[dec->mb_buffer].src;
    D9_TADR = (unsigned int)_sprtagdata;
    D9_QWC = 0;
    D9_CHCR = D_CHCR_STR | D_CHCR_MOD_CHAIN | D_CHCR_DIR;
    if (intr) {
        EIntr();
    }
}

/* Clears `size` bytes at `addr` in the scratchpad with an IPU-to-memory transfer. */
void _sprClear(unsigned int addr, int size) {
    int intr = DIntr();
    D3_MADR = DMA_ADDR(addr) | DMA_ADDR_SPR;
    D3_QWC = size >> 4;
    D3_CHCR = D_CHCR_STR;
    if (intr) {
        EIntr();
    }
}

/* Converts `count` macroblocks to RGB32 at `addr` in one transfer, running the background callback
 * while the IPU works. */
void _doCSC(_sceMpegDecoder *dec, unsigned int addr, int count) {
    sceMpegCbData cbdata;
    int intr;

    while ((int)IPU_CTRL < 0);
    intr = DIntr();
    D3_MADR = DMA_ADDR(addr);
    D3_QWC = count * MB_RGB32_QWC;
    D3_CHCR = D_CHCR_STR;
    if (intr) {
        EIntr();
    }
    _ipuCommand(dec, count | IPU_CSC);
    cbdata.type = sceMpegCbBackground;
    _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
    while (D_CHCR_RUNNING(D3_CHCR));
    while ((int)IPU_CTRL < 0);
}

int _ch3dmaCSC(int channel, void *arg) {
    CscDmaState *state = arg;
    D_STAT = 1 << DMAC_IPU_FROM;
    state->count++;
    if (D3_QWC != 0 || (D3_CHCR & D_CHCR_STR)) {
        state->failed = 1;
        __asm__("sync");
        __asm__ volatile("ei");
        return 0;
    }
    if (state->count < state->total - 1) {
        D3_MADR = state->addr;
        D3_QWC = CSC_MAX_MB * MB_RGB32_QWC;
        D3_CHCR = D_CHCR_STR;
        IPU_CMD = IPU_CSC | CSC_MAX_MB;
        state->addr = DMA_ADDR(state->addr + CSC_MAX_BYTES);
    } else if (state->count == state->total - 1) {
        state->remain -= state->count * CSC_MAX_MB;
        D3_MADR = state->addr;
        D3_QWC = state->remain * MB_RGB32_QWC;
        D3_CHCR = D_CHCR_STR;
        IPU_CMD = state->remain | IPU_CSC;
    }
    __asm__("sync");
    __asm__ volatile("ei");
    return 0;
}

/* Converts more macroblocks than one command takes: starts the first, and the handler of the channel that brings the
 * result starts each of the others. */
void _doCSC2(_sceMpegDecoder *dec, unsigned int addr, int count)
{
    sceMpegCbData cbdata;
    CscDmaState state;
    int handler;
    int intr;
    unsigned int qwc = CSC_MAX_MB * MB_RGB32_QWC;

    state.total = count / CSC_MAX_MB + 1;
    state.failed = 0;
    state.count = 0;
    state.remain = count;
    state.addr = DMA_ADDR(addr + CSC_MAX_BYTES);
    while ((int)IPU_CTRL < 0);
    handler = AddDmacHandler2(DMAC_IPU_FROM, _ch3dmaCSC, 0, &state);
    D_STAT = 1 << DMAC_IPU_FROM;
    EnableDmac(DMAC_IPU_FROM);
    intr = DIntr();
    D3_MADR = DMA_ADDR(addr);
    D3_QWC = qwc;
    D3_CHCR = D_CHCR_STR;
    if (intr) {
        EIntr();
    }
    IPU_CMD = IPU_CSC | CSC_MAX_MB;
    cbdata.type = sceMpegCbBackground;
    _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
    while (state.count < state.total);
    if (state.failed) {
        _sceMpegError(dec, "CSC handler error\n");
    }
    while ((int)IPU_CTRL < 0);
    DisableDmac(3);
    RemoveDmacHandler(DMAC_IPU_FROM, handler);
}

int _ch4dma(int channel, void *arg) {
    DmaChunk *chunk = arg;
    D_STAT = 1 << DMAC_IPU_TO;
    if (chunk->qwc == 0) {
        __asm__("sync");
        __asm__ volatile("ei");
        return 1;
    }
    if (chunk->qwc > DMA_MAX_QWC) {
        D4_MADR = chunk->addr;
        D4_QWC = DMA_MAX_QWC;
        D4_CHCR = CHCR_START_FROM_MEMORY;
        chunk->addr = DMA_ADDR(chunk->addr + DMA_MAX_BYTES);
        chunk->qwc -= DMA_MAX_QWC;
    } else {
        D4_MADR = chunk->addr;
        D4_QWC = chunk->qwc;
        D4_CHCR = CHCR_START_FROM_MEMORY;
        chunk->qwc = 0;
    }
    __asm__("sync");
    __asm__ volatile("ei");
    return 0;
}

/* Converts a decoded picture to RGB32 in the image buffer: one channel feeds the picture to
 * the IPU while another drains it. What one transfer cannot send, the channel's handler sends. */
void _cscStoreImage(_sceMpegDecoder *dec, _sceMpegPicture *picture) {
    sceMpegCbData cbdata;
    DmaChunk chunk;
    int count = picture->mb_width * picture->mb_height;
    int handler;
    int intr;

    cbdata.type = sceMpegCbStopDMA;
    _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
    if (IPU_CTRL & IPU_CTRL_ECD) {
        IPU_CTRL = IPU_CTRL_RST;
    }
    while ((int)IPU_CTRL < 0);
    _ipuCommand(dec, IPU_BCLR);
    while ((int)IPU_CTRL < 0);
    chunk.addr = DMA_ADDR(picture->base);
    chunk.qwc = count * MB_YUV_QWC;
    if (chunk.qwc > DMA_MAX_QWC) {
        handler = AddDmacHandler2(DMAC_IPU_TO, _ch4dma, 0, &chunk);
        D_STAT = 1 << DMAC_IPU_TO;
        EnableDmac(DMAC_IPU_TO);
        intr = DIntr();
        D4_MADR = chunk.addr;
        D4_QWC = DMA_MAX_QWC;
        D4_CHCR = CHCR_START_FROM_MEMORY;
        if (intr) {
            EIntr();
        }
        chunk.addr = DMA_ADDR(chunk.addr + DMA_MAX_BYTES);
        chunk.qwc -= DMA_MAX_QWC;
        if (count <= CSC_MAX_MB) {
            _doCSC(dec, dec->image_buff, count);
        } else {
            _doCSC2(dec, dec->image_buff, count);
        }
        DisableDmac(DMAC_IPU_TO);
        RemoveDmacHandler(DMAC_IPU_TO, handler);
    } else {
        intr = DIntr();
        D4_MADR = DMA_ADDR(picture->base);
        D4_QWC = chunk.qwc;
        D4_CHCR = CHCR_START_FROM_MEMORY;
        if (intr) {
            EIntr();
        }
        chunk.qwc = 0;
        if (count <= CSC_MAX_MB) {
            _doCSC(dec, dec->image_buff, count);
        } else {
            _doCSC2(dec, dec->image_buff, count);
        }
    }
    cbdata.type = sceMpegCbRestartDMA;
    _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
}
