/* Frame swapping and the GS FINISH queue.
 *
 * A swap toggles the draw buffer and, unless the display flips at the next vertical blank, shows the
 * buffer just drawn at once. Swapping waits while the frames drawn run more than p2SwapLatency ahead
 * of the frames shown, and the VIF1 packet of a new frame waits until the buffer it draws into is off
 * the screen (swapbuffersDrawPredicate).
 *
 * Code that must run once the GS has drawn what was submitted before it queues a finish function;
 * the packets submitted after it wait for the GS FINISH handler, which calls the functions queued
 * before them. A finish sequence is a GS SIGNAL id written behind the submitted work: the signal
 * handler records each id the GS reaches, so a thread can wait for everything up to one. */
#include "dw4/core/igMemory.h"
#include "dw4/support/eekernel.h"
#include "dw4/sony/libkernl.h"
#include "dw4/p2/p2core.h"
#include "dw4/p2/p2dma.h"
#include "dw4/p2/dmaChannel.h"
#include "dw4/p2/p2gs.h"

#include "dw4/p2/p2pool.h"
#include "dw4/p2/p2semaphore.h"
#include "dw4/p2/p2swap.h"
#include "dw4/p2/p2texture.h"
#include "dw4/p2/p2timer.h"
#include "dw4/p2/p2viewport.h"
#include "dw4/p2/p2watchdog.h"
#include "dw4/core/igMemoryPoolHandles.h"

enum {
    P2_DISPLAY_PACKET_SIZE = 0x360
};

/* What the display packet holds, a doubleword at a time: VIF codes, the data of a GS register or the address of the
 * register the data before it goes to. */
union p2DisplayPacketData {
    unsigned long long word;
    p2GsBitField dthe;
    p2GsTestField test;
    p2GsZbufField zbuf;
    p2GsPrmodeField prmode;
    p2GsFrameField frame;
    p2GsScissorField scissor;
    p2GsXyoffsetField xyoffset;
    p2GsTex1Field tex1;
    p2GsUvField uv;
    p2GsXyz xyz;
};

extern "C" {
void p2RecordFrameTime(p2FinishFunc *finish, int arg);
int swapbuffersPredicate(long long frame);
void p2QueueDisplayPacket(void);
}

unsigned long long p2FrameTimeMin = 0xFFFFFFFF;

p2DmaTag p2DisplayPacketTag = { 0, 0, 0, P2_DMA_TAG_REF };

int p2PreviousFinishFuncDone;
p2FinishFunc *p2FinishTail;
p2FinishFunc *p2FinishHead;
p2FinishFunc *p2FreeFinishFuncs;

/* Set by the vertical-blank and FINISH handlers and cleared by thread code. */
volatile int p2VsyncSwapPending;
volatile int p2FrameDrawn;
int p2LastDrawBuffer;

/* The vertical-blank handler counts these while thread code waits on the count. */
volatile long long p2FramesShown;
long long p2FramesSwapped;
int p2FinishSema;
int p2FinishFuncSema;
int p2SwapSema;
long long p2VsyncsWaited;
long long p2Vsyncs;
p2DisplayPacketData *p2DisplayPacket;
int p2DisplayPacketQwc;
int p2FinishSequence;
unsigned int p2FinishSequenceDone;
int p2SwapLatency;
int p2SwapOnVsync;
int p2FinishesPending;
long long p2FrameStartTime;
long long p2FramesTimed;
long long p2FrameTimeTotal;
unsigned long long p2FrameTimeMax;
int p2SwapInterval;
int p2VsyncsSinceSwap;
int p2GsSignalCount;

/* Queued at the end of a frame: the GS has drawn it. */
void p2RecordFrameTime(p2FinishFunc *finish, int arg) {
    long long now;

    p2FrameDrawn = 1;
    p2ReadClock(&now);
    unsigned long long elapsed = now - p2FrameStartTime;
    p2FrameTimeTotal += elapsed;
    p2FramesTimed += 1;
    if (elapsed < p2FrameTimeMin) {
        p2FrameTimeMin = elapsed;
    }
    if (p2FrameTimeMax < elapsed) {
        p2FrameTimeMax = elapsed;
    }
}

/* The four VIF codes of the quadword that begins at a doubleword of the packet. */
static inline p2VifCode *p2DisplayPacketCodes(int doubleword) {
    return (p2VifCode *)&p2DisplayPacket[doubleword];
}

/* The size of the buffer drawn into. */
static inline short p2DrawBufferWidth(bool antialias) {
    return antialias ? p2Display.antialiasWidth : p2Display.width;
}

static inline short p2DrawBufferHeight(bool antialias) {
    return antialias ? p2Display.antialiasHeight : p2Display.height;
}

static inline void p2SetXyz(p2GsXyz &xyz, short x, short y) {
    xyz.field.x = x;
    xyz.field.y = y;
    xyz.field.z = 0;
}

/* How many signals the semaphores of the swap and of the finish sequences can hold, and how many frames drawing may be ahead
 * of the screen. */
#define P2_SWAP_SIGNALS 5
#define P2_NORMAL_SWAP_LATENCY 2

/* The registers p2BuildDisplayPacket sets once, in the packet's order, and how many it sets for a sprite: texture and position
 * of two corners. */
enum {
    P2_SETUP_DTHE, P2_SETUP_TEX0, P2_SETUP_TEST, P2_SETUP_ZBUF, P2_SETUP_PRMODE, P2_SETUP_FRAME, P2_SETUP_SCISSOR,
    P2_SETUP_XYOFFSET, P2_SETUP_TEX1, P2_SETUP_CLAMP, P2_SETUP_TEXFLUSH, P2_DISPLAY_SETUP_REGISTERS
};
/* The packet in doublewords: the VIF codes, the GIF tag, and then a value and its register's address for each register. */
#define P2_DISPLAY_GIF_TAG 2
#define P2_SETUP_VALUE(setup) (P2_DISPLAY_GIF_TAG + 2 + (setup) * 2)
#define P2_SETUP_ADDRESS(setup) (P2_SETUP_VALUE(setup) + 1)
/* The doublewords ahead of the sprites. */
#define P2_DISPLAY_SETUP_ENTRIES P2_SETUP_VALUE(P2_DISPLAY_SETUP_REGISTERS)
#define P2_SPRITE_REGISTERS 4

/* Builds the packet that shows a drawn frame: the frame buffer just drawn becomes the texture of sprites that cover the
 * display buffer, filtered down when antialiasing draws into a larger buffer. The buffer is copied whole or in strips
 * as wide as it is cleared in. The packet is built once and sent at every swap that copies (p2GetDisplayFlags); without a copy
 * the display changes to the other buffer. */
void p2BuildDisplayPacket(void) {
    int registers[P2_DISPLAY_SETUP_REGISTERS] = {
        P2_GS_REG_DTHE, P2_GS_REG_TEX0_1, P2_GS_REG_TEST_1, P2_GS_REG_ZBUF_1, P2_GS_REG_PRMODE, P2_GS_REG_FRAME_1,
        P2_GS_REG_SCISSOR_1, P2_GS_REG_XYOFFSET_1, P2_GS_REG_TEX1_1, P2_GS_REG_CLAMP_1, P2_GS_REG_TEXFLUSH
    };
    int spriteRegisters[P2_SPRITE_REGISTERS] = { P2_GS_REG_UV, P2_GS_REG_XYZ3, P2_GS_REG_UV, P2_GS_REG_XYZ2 };
    p2GifTag tag = { 1, 1, 0, 0, 1, P2_PRIM_SPRITE, 0, 0, 0xEEEEEEEEEEEEEEEEULL };
    p2VifCode unpack = { P2_VIF_UNPACK_RELATIVE, 0, P2_VIF_UNPACK_V4 };
    p2VifCode nop = { P2_VIF_NOP };
    p2VifCode programCall = { 0, 0, P2_VIF_MSCAL };
    p2VifCode flusha = { 0, 0, P2_VIF_FLUSHA };
    int strips;
    int next;

    bool antialias = (p2GetDisplayFlags() & P2_DISPLAY_ANTIALIAS) != 0;
    strips = p2ClearWidth != 0 && !antialias ? p2Display.width / p2ClearWidth : 1;

    /* the display buffer is centred in the drawing space, in 12.4 fixed point */
    const int origin[2] = { p2CentredOffset(p2Display.width), p2CentredOffset(p2Display.height) };
    /* the registers as they are, to change only the fields that matter below */
    p2GsBitField dthe = p2CurrentGsRegisters->dthe.field;
    p2GsTex0 tex0 = p2CurrentGsRegisters->tex0[0];
    p2GsTex1Field tex1 = p2CurrentGsRegisters->tex1[0].field;
    p2GsTestField test = p2CurrentGsRegisters->test[0].field;
    p2GsZbufField zbuf = p2CurrentGsRegisters->zbuf[0].field;
    p2GsPrmodeField prmode = p2CurrentGsRegisters->prmode.field;
    p2GsFrameField frame = p2CurrentGsRegisters->frame[0].field;
    p2GsScissorField scissor = p2CurrentGsRegisters->scissor[0].field;
    p2GsXyoffsetField xyoffset = p2CurrentGsRegisters->xyoffset[0].field;
    p2GsClamp clamp = p2CurrentGsRegisters->clamp[0];

    next = 0;
    if (p2DisplayPacket == 0) {
        p2DisplayPacket =
            (p2DisplayPacketData *)Memory_AllocateAligned16(P2_DISPLAY_PACKET_SIZE, kIGMemoryPoolHandleDriverDataID);
    }
    int size;
    for (size = 1; size < p2DrawBufferWidth(antialias); size <<= 1) {
    }
    int width = size;
    for (size = 1; size < p2DrawBufferHeight(antialias); size <<= 1) {
    }
    int height = size;

    /* the codes, and a GIF tag for the setup registers and the sprites behind them, each an address and its data */
    unpack.num = strips * P2_SPRITE_REGISTERS + P2_DISPLAY_SETUP_REGISTERS + 1;
    p2DisplayPacketCodes(0)[0] = nop;
    p2DisplayPacketCodes(0)[1] = nop;
    p2DisplayPacketCodes(0)[2] = nop;
    p2DisplayPacketCodes(0)[3] = unpack;
    tag.nreg = 1;
    tag.nloop = strips * P2_SPRITE_REGISTERS + P2_DISPLAY_SETUP_REGISTERS;
    *(p2GifTag *)&p2DisplayPacket[P2_DISPLAY_GIF_TAG] = tag;

    /* dithering on, as the display buffer may have fewer bits */
    dthe.on = 1;
    p2DisplayPacket[P2_SETUP_VALUE(P2_SETUP_DTHE)].dthe = dthe;
    p2DisplayPacket[P2_SETUP_ADDRESS(P2_SETUP_DTHE)].word = registers[P2_SETUP_DTHE];

    /* the texture is the drawn buffer */
    tex0.field.tbp0 = 0;
    tex0.field.tbw = p2CurrentGsRegisters->frame[0].field.fbw;
    tex0.field.psm = p2CurrentGsRegisters->frame[0].field.psm;
    tex0.field.tw = p2Log2(width);
    tex0.field.th = p2Log2(height);
    tex0.field.tfx = P2_TFX_DECAL;
    p2DisplayPacket[P2_SETUP_VALUE(P2_SETUP_TEX0)].word = tex0.word;
    p2DisplayPacket[P2_SETUP_ADDRESS(P2_SETUP_TEX0)].word = registers[P2_SETUP_TEX0];

    /* depth is neither tested nor written */
    test.zte = 1;
    test.ztst = P2_ZTST_ALWAYS;
    p2DisplayPacket[P2_SETUP_VALUE(P2_SETUP_TEST)].test = test;
    p2DisplayPacket[P2_SETUP_ADDRESS(P2_SETUP_TEST)].word = registers[P2_SETUP_TEST];

    zbuf.zmsk = 1;
    p2DisplayPacket[P2_SETUP_VALUE(P2_SETUP_ZBUF)].zbuf = zbuf;
    p2DisplayPacket[P2_SETUP_ADDRESS(P2_SETUP_ZBUF)].word = registers[P2_SETUP_ZBUF];

    /* textured by pixels, without fog */
    prmode.iip = 1;
    prmode.tme = 1;
    prmode.fge = 0;
    prmode.fst = 1;
    p2DisplayPacket[P2_SETUP_VALUE(P2_SETUP_PRMODE)].prmode = prmode;
    p2DisplayPacket[P2_SETUP_ADDRESS(P2_SETUP_PRMODE)].word = registers[P2_SETUP_PRMODE];

    /* into all of the display buffer */
    frame.fbp = p2Display.secondBufferPage;
    frame.fbw = p2Display.width / P2_GS_PAGE_PIXELS;
    if (p2GetDisplayFlags() & P2_DISPLAY_32_BACK_16_FRONT) {
        frame.psm = P2_PSM_CT16S;
    }
    p2DisplayPacket[P2_SETUP_VALUE(P2_SETUP_FRAME)].frame = frame;
    p2DisplayPacket[P2_SETUP_ADDRESS(P2_SETUP_FRAME)].word = registers[P2_SETUP_FRAME];

    scissor.scax0 = 0;
    scissor.scay0 = 0;
    scissor.scax1 = p2Display.width - 1;
    scissor.scay1 = p2Display.height - 1;
    p2DisplayPacket[P2_SETUP_VALUE(P2_SETUP_SCISSOR)].scissor = scissor;
    p2DisplayPacket[P2_SETUP_ADDRESS(P2_SETUP_SCISSOR)].word = registers[P2_SETUP_SCISSOR];

    xyoffset.ofx = origin[0];
    xyoffset.ofy = origin[1];
    p2DisplayPacket[P2_SETUP_VALUE(P2_SETUP_XYOFFSET)].xyoffset = xyoffset;
    p2DisplayPacket[P2_SETUP_ADDRESS(P2_SETUP_XYOFFSET)].word = registers[P2_SETUP_XYOFFSET];

    /* filtered, and not across the edges */
    tex1.mmag = P2_FILTER_LINEAR;
    tex1.mmin = P2_FILTER_LINEAR;
    p2DisplayPacket[P2_SETUP_VALUE(P2_SETUP_TEX1)].tex1 = tex1;
    p2DisplayPacket[P2_SETUP_ADDRESS(P2_SETUP_TEX1)].word = registers[P2_SETUP_TEX1];

    clamp.field.wms = P2_WRAP_CLAMP;
    clamp.field.wmt = P2_WRAP_CLAMP;
    p2DisplayPacket[P2_SETUP_VALUE(P2_SETUP_CLAMP)].word = clamp.word;
    p2DisplayPacket[P2_SETUP_ADDRESS(P2_SETUP_CLAMP)].word = registers[P2_SETUP_CLAMP];

    /* any value written there empties the texture buffer */
    p2DisplayPacket[P2_SETUP_VALUE(P2_SETUP_TEXFLUSH)].word = 0;
    p2DisplayPacket[P2_SETUP_ADDRESS(P2_SETUP_TEXFLUSH)].word = registers[P2_SETUP_TEXFLUSH];
    next += P2_DISPLAY_SETUP_ENTRIES;

    /* a sprite for each strip: texture and screen position of its lower left and its upper right corner */
    p2GsUvField uv;
    if (strips > 1) {
        for (int i = 0; i < strips; i++) {
            uv.u = (p2ClearWidth * i) << P2_GS_SUBPIXEL_BITS;
            uv.v = p2Display.height << P2_GS_SUBPIXEL_BITS;
            p2DisplayPacket[next].uv = uv;
            p2DisplayPacket[next + 1].word = spriteRegisters[0];
            next += 2;
            p2SetXyz(p2DisplayPacket[next].xyz, origin[0] + ((p2ClearWidth * i) << P2_GS_SUBPIXEL_BITS),
                     (p2Display.height << P2_GS_SUBPIXEL_BITS) + origin[1]);
            p2DisplayPacket[next + 1].word = spriteRegisters[1];
            next += 2;
            uv.u = (p2ClearWidth + p2ClearWidth * i) << P2_GS_SUBPIXEL_BITS;
            uv.v = 0;
            p2DisplayPacket[next].uv = uv;
            p2DisplayPacket[next + 1].word = spriteRegisters[2];
            next += 2;
            p2SetXyz(p2DisplayPacket[next].xyz, origin[0] + ((p2ClearWidth + p2ClearWidth * i) << P2_GS_SUBPIXEL_BITS), origin[1]);
            p2DisplayPacket[next + 1].word = spriteRegisters[3];
            next += 2;
        }
    } else {
        uv.u = 0;
        uv.v = (p2DrawBufferHeight(antialias) - 1) << P2_GS_SUBPIXEL_BITS;
        p2DisplayPacket[next].uv = uv;
        p2DisplayPacket[next + 1].word = spriteRegisters[0];
        next += 2;
        p2SetXyz(p2DisplayPacket[next].xyz, origin[0], (p2Display.height << P2_GS_SUBPIXEL_BITS) + origin[1]);
        p2DisplayPacket[next + 1].word = spriteRegisters[1];
        next += 2;
        uv.u = (p2DrawBufferWidth(antialias) - 1) << P2_GS_SUBPIXEL_BITS;
        uv.v = 0;
        p2DisplayPacket[next].uv = uv;
        p2DisplayPacket[next + 1].word = spriteRegisters[2];
        next += 2;
        p2SetXyz(p2DisplayPacket[next].xyz, (p2Display.width << P2_GS_SUBPIXEL_BITS) + origin[0], origin[1]);
        p2DisplayPacket[next + 1].word = spriteRegisters[3];
        next += 2;
    }

    /* the program that hands the registers to the GS */
    programCall.immediate = p2GetVuProgramAddress(p2GsRegisterProgram);
    p2DisplayPacketCodes(next)[0] = nop;
    p2DisplayPacketCodes(next)[1] = flusha;
    p2DisplayPacketCodes(next)[2] = programCall;
    p2DisplayPacketCodes(next)[3] = flusha;
    p2DisplayPacketQwc = (unsigned int)(next + 2) >> 1;     /* the codes are the last two doublewords */
}

/* Starts frame counting and swapping. The semaphores, the predicates' names and the display packet are made only the
 * first time the display is opened. */
void p2InitSwap(void) {
    struct SemaParam param = { 0, P2_SWAP_SIGNALS, 0, 2, 0, 0 };

    if (p2FirstOpen != 0) {
        param.maxCount = P2_SWAP_SIGNALS;
        param.initCount = 0;
        p2FinishSema = CreateSema(&param);
        param.maxCount = P2_SWAP_SIGNALS;
        param.initCount = 1;
        p2SwapSema = CreateSema(&param);
        param.maxCount = 1;
        param.initCount = 1;
        p2FinishFuncSema = CreateSema(&param);
        p2RegisterPredicateName(swapbuffersPredicate, "swapbuffersPredicate");
        p2RegisterPredicateName(swapbuffersDrawPredicate, "swapbuffersDrawPredicate");
        p2BuildDisplayPacket();
    }
    if (p2Display.singleBuffered != 0) {
        p2Display.displayBuffer = 0;
        p2Display.drawBuffer = 0;
    } else {
        p2Display.drawBuffer = 0;
        p2Display.displayBuffer = 1;
    }
    p2FinishTail = 0;
    p2FinishHead = 0;
    p2FreeFinishFuncs = 0;
    p2GrowPool(P2_POOL_FINISH, &p2FreeFinishFuncs);
    p2FinishesPending = 0;
    p2SwapLatency = P2_NORMAL_SWAP_LATENCY;
    p2SwapOnVsync = 1;
    p2FrameTimeTotal = 0;
    p2PreviousFinishFuncDone = 1;
    p2VsyncSwapPending = 1;
    p2FrameDrawn = 0;
    p2LastDrawBuffer = 0;
    p2FramesShown = 0;
    p2FramesSwapped = 1;
    p2VsyncsWaited = 0;
    p2FinishSequence = 1;
    p2FinishSequenceDone = 0;
    p2NewFinishSequence(1);
}

void p2EndFrame(void) {
    p2LastDrawBuffer = p2Display.drawBuffer;
    p2AddFinishFunc(p2RecordFrameTime, 0);
    p2FlushVif1Packet();
}

/* The swap of frame `frame` may go ahead once the frame before it is on the screen. */
int swapbuffersPredicate(long long frame) {
    return p2FramesShown + 1 >= frame;
}

/* A frame drawing into `buffer` may start once that buffer is off the screen. */
int swapbuffersDrawPredicate(long long buffer) {
    return buffer != p2Display.displayBuffer;
}

void p2SetSingleFrameLatency(void) {
    p2SwapLatency = 1;
}

void p2SetSwapInterval(int vsyncs) {
    p2SwapInterval = vsyncs;
    p2VsyncsSinceSwap = 0;
}

/* Sends the packet p2BuildDisplayPacket made, which copies the frame just drawn into the display buffer. It changes GS registers
 * behind the back of the current set, so those are marked to be sent again. */
void p2QueueDisplayPacket(void) {
    p2FlushVif1Packet();
    p2DmaTag *tag = (p2DmaTag *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    p2DisplayPacketTag.addr = (unsigned int)p2DisplayPacket & ~0xF;
    p2DisplayPacketTag.qwc = p2DisplayPacketQwc;
    *tag++ = p2DisplayPacketTag;
    p2DmaCurrentPacket[P2_DMA_VIF1]->cursor = (char *)tag;
    p2MarkGsRegisters(P2_GS_BIT(P2_GS_TEX0_1) | P2_GS_BIT(P2_GS_CLAMP_1) | P2_GS_BIT(P2_GS_TEX1_1) |
                      P2_GS_BIT(P2_GS_XYOFFSET_1) | P2_GS_BIT(P2_GS_PRMODE) | P2_GS_BIT(P2_GS_TEXFLUSH) |
                      P2_GS_BIT(P2_GS_SCISSOR_1) | P2_GS_BIT(P2_GS_DTHE) | P2_GS_BIT(P2_GS_TEST_1) |
                      P2_GS_BIT(P2_GS_FRAME_1) | P2_GS_BIT(P2_GS_ZBUF_1));
}

static inline int p2ShownBufferPage(void) {
    return p2Display.displayBuffer ? p2Display.secondBufferPage : 0;
}

/* p2GsScanmskField.msk: the GS leaves out every second line. */
enum { P2_SCANMSK_SKIP_EVEN = 2, P2_SCANMSK_SKIP_ODD = 3 };

/* Ends the frame and makes the other buffer the one that is drawn into.
 *
 * What a buffer is depends on the display: there are two in memory, except in frame mode with frameCount 1. There the frame is
 * in memory once, and its even lines are the one buffer and its odd ones the other. */
void p2SwapBuffers(void) {
    int displayFlags = p2GetDisplayFlags();
    p2FramesSwapped += 1;
    if (displayFlags != 0) {
        p2QueueDisplayPacket();
    }
    /* The display: the vertical-blank handler shows the new frame, and the CPU waits here while it is too far ahead of it. Without
     * the handler the new frame is shown at once. */
    if (p2SwapOnVsync != 0) {
        DIntr();
        p2DmaWatchFlags.busy |= P2_WATCH_SWAPBUFFERS;
        EIntr();
        while (p2FramesSwapped > p2FramesShown + p2SwapLatency) {
            long long start;
            long long end;
            p2ReadClock(&start);
            p2BlockOnSema(p2SwapSema);
            p2ReadClock(&end);
            p2WaitTimes[P2_WAIT_SWAP] += (int)(end - start);
        }
        p2SwapLatency = P2_NORMAL_SWAP_LATENCY;
        DIntr();
        p2DmaWatchFlags.busy &= ~P2_WATCH_SWAPBUFFERS;
        p2DmaWatchFlags.seen &= ~P2_WATCH_SWAPBUFFERS;
        EIntr();
        p2AddDmaPredicate(P2_DMA_VIF1, swapbuffersPredicate, p2FramesSwapped);
    } else {
        p2FrameDrawn = 0;
        if (displayFlags == 0) {
            p2Display.displayBuffer ^= 1;
            p2GsDispfb2.field.fbp = p2ShownBufferPage();
            p2GsDispfb1.field.fbp = p2ShownBufferPage();
            p2writeGSPrivRegister(GSPRIV_DISPFB2);
            p2writeGSPrivRegister(GSPRIV_DISPFB1);
        }
    }
    /* The drawing: the next frame goes into the other buffer. */
    if (p2Display.singleBuffered == 0) {
        p2Display.drawBuffer = !p2Display.drawBuffer;
        /* its packets wait until that buffer is off the screen */
        if (p2Display.interlaced != 0 && (p2Display.frameCount == 1 || p2Display.frameMode == 0)) {
            p2AddDmaPredicate(P2_DMA_VIF1, swapbuffersDrawPredicate, p2Display.drawBuffer);
        }
        if (p2Display.frameMode != 0 && p2Display.frameCount == 1) {
            if (p2Display.drawBuffer == 0) {
                p2CurrentGsRegisters->scanmsk.field.msk = P2_SCANMSK_SKIP_ODD;
            } else {
                p2CurrentGsRegisters->scanmsk.field.msk = P2_SCANMSK_SKIP_EVEN;
            }
            p2SendGsRegister(P2_GS_SCANMSK);
        }
        if (displayFlags == 0) {
            if (p2Display.frameMode != 0 && p2Display.frameCount == 1) {
                p2CurrentGsRegisters->frame[0].field.fbp = 0;
            } else {
                p2CurrentGsRegisters->frame[0].field.fbp = p2Display.drawBuffer != 0 ? p2Display.secondBufferPage : 0;
            }
        }
        /* both GS contexts draw into it */
        p2GsRegisterSet *registers = p2CurrentGsRegisters;
        registers->frame[1].half[0] = registers->frame[0].half[0];
        registers->frame[1].half[1] = registers->frame[0].half[1];
        p2SendGsRegister(P2_GS_FRAME_1);
        p2SendGsRegister(P2_GS_FRAME_2);
        if (p2Display.frameMode == 0 && p2Display.frameCount == 2) {
            p2UploadViewport(); /* it is half a line lower in the second buffer */
        }
    }
}

/* Takes the frame drawn last as shown, from the second vertical blank after a swap on, or at any without a swap
 * interval. */
static inline void p2ShowDueFrame(void) {
    if (p2FrameDrawn != 0 && (p2VsyncsSinceSwap >= 2 || p2SwapInterval == 0)) {
        p2VsyncsSinceSwap = 0;
        p2FramesShown += 1;
        p2VsyncSwapPending = 1;
        p2FrameDrawn = 0;
        p2ReadClock(&p2FrameStartTime);
    }
}

/* The vertical-blank handler: counts the vertical blanks and, when the display flips here, shows the
 * frame drawn last once the swap interval has passed. */
void p2VsyncHandler(void) {
    p2VsyncsWaited += 1;
    p2VsyncsSinceSwap += 1;
    p2Vsyncs += 1;
    if (p2SwapOnVsync != 0) {
        long long csr = p2readGSPrivRegister(GSPRIV_CSR);
        if (p2Display.singleBuffered != 0) {
            p2ShowDueFrame();
        } else if (p2Display.frameCount == 1) {
            if (p2Display.frameMode != 0) {
                p2Display.displayBuffer = csr & P2_GS_CSR_FIELD;
                p2GsDispfb2.field.fbp = 0;
                p2GsDispfb1.field.fbp = 0;
                p2ShowDueFrame();
            }
        } else if (p2Display.frameMode != 0 || p2Display.interlaced == 0) {
            if (p2FrameDrawn != 0 && (p2VsyncsSinceSwap >= 2 || p2SwapInterval == 0)) {
                p2VsyncsSinceSwap = 0;
                p2FramesShown += 1;
                p2Display.displayBuffer ^= 1;
                if (p2GetDisplayFlags() == 0) {
                    p2GsDispfb2.field.fbp = p2ShownBufferPage();
                    p2GsDispfb1.field.fbp = p2ShownBufferPage();
                }
                p2VsyncSwapPending = 1;
                p2FrameDrawn = 0;
                p2ReadClock(&p2FrameStartTime);
            }
        } else if ((p2Display.displayBuffer == 1 && (csr & P2_GS_CSR_FIELD)) ||
                   (p2Display.displayBuffer == 0 && !(csr & P2_GS_CSR_FIELD))) {
            p2Display.displayBuffer ^= 1;
            if (p2GetDisplayFlags() == 0) {
                p2GsDispfb2.field.fbp = p2ShownBufferPage();
                p2GsDispfb1.field.fbp = p2ShownBufferPage();
            }
            p2ShowDueFrame();
        }
        p2SignalSemaFromHandler(p2SwapSema);
        p2writeGSPrivRegister(GSPRIV_DISPFB2);
        p2writeGSPrivRegister(GSPRIV_DISPFB1);
        p2TryStartDmaPacket(P2_DMA_VIF1);
    }
}

/* The GS FINISH handler: calls the finish functions queued behind the packet that just finished. */
void p2FinishHandler(void) {
    if (p2FinishHead != 0) {
        long long sequence = p2FinishHead->sequence;
        while (p2FinishHead && sequence == p2FinishHead->sequence) {
            p2FinishHead->func(p2FinishHead, p2FinishHead->arg);
            p2FinishFunc *finish = p2FinishHead;
            if (finish == p2FinishTail) {
                p2FinishTail = 0;
                p2FinishHead = 0;
            } else {
                p2FinishHead = finish->next;
            }
            finish->next = p2FreeFinishFuncs;
            p2FreeFinishFuncs = finish;
        }
    }
    p2PreviousFinishFuncDone = 1;
    p2SignalSemaFromHandler(p2FinishFuncSema);
    p2TryStartDmaPacket(P2_DMA_VIF1);
    p2TryStartDmaPacket(P2_DMA_GIF);
}

void p2AddFinishFunc(void (*func)(p2FinishFunc *finish, int arg), int arg) {
    if (p2FreeFinishFuncs == 0) {
        p2GrowPool(P2_POOL_FINISH, &p2FreeFinishFuncs);
    }
    DIntr();
    p2FinishFunc *finish = p2FreeFinishFuncs;
    p2FreeFinishFuncs = finish->next;
    EIntr();
    finish->sequence = p2AddPreviousFinishFuncPredicate();
    finish->func = func;
    finish->arg = arg;
    finish->next = 0;
    DIntr();
    if (p2FinishTail != 0) {
        p2FinishTail->next = finish;
    } else {
        p2FinishHead = finish;
    }
    p2FinishTail = finish;
    EIntr();
}

/* Starts a new finish sequence: the id goes into the GS SIGNAL register image, sent with the next
 * register update. Returns the sequence. */
int p2NewFinishSequence(int signal) {
    int sequence = ++p2FinishSequence;
    p2CurrentGsRegisters->signal.field.id = sequence;
    p2CurrentGsRegisters->signal.field.mask = -1;
    p2FinishesPending += 1;
    if (signal != 0) {
        p2SendGsRegister(P2_GS_SIGNAL);
    }
    return p2FinishSequence;
}

/* Waits until the GS has reached finish sequence `sequence`. */
void p2WaitFinishSequence(unsigned int sequence) {

    p2FlushVif1Packet();
    DIntr();
    p2DmaWatchFlags.busy |= P2_WATCH_FINISH_SEQUENCE;
    EIntr();
    while (p2FinishSequenceDone < sequence) {
        long long start;
        long long end;
        p2ReadClock(&start);
        p2BlockOnSema(p2FinishSema);
        p2ReadClock(&end);
        p2WaitTimes[P2_WAIT_FINISH] += (int)(end - start);
    }
    DIntr();
    p2DmaWatchFlags.busy &= ~P2_WATCH_FINISH_SEQUENCE;
    p2DmaWatchFlags.seen &= ~P2_WATCH_FINISH_SEQUENCE;
    EIntr();
    p2FinishesPending -= 1;
}

/* The GS SIGNAL handler: the GS has reached the finish sequence in SIGLBLID. */
void p2GsSignalHandler(void) {
    p2GsSignalCount += 1;
    p2FinishSequenceDone = (int)p2readGSPrivRegister(GSPRIV_SIGLBLID);
    p2SignalSemaFromHandler(p2FinishSema);
}

/* Submits the current VIF1 packet if anything was written to it or it carries the finish predicate. */
void p2FlushVif1Packet(void) {
    p2DmaPacket *packet = p2DmaCurrentPacket[P2_DMA_VIF1];

    if (packet->chain != packet->cursor || packet->finishPredicate != 0) {
        p2SubmitDmaPacket(P2_DMA_VIF1);
    }
}
