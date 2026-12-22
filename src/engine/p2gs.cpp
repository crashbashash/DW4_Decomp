#include <stdio.h>
#include "dw4/p2/p2dma.h"
#include "dw4/p2/p2core.h"
#include "dw4/p2/p2draw.h"
#include "dw4/p2/p2gs.h"
#include "dw4/p2/p2lighting.h"
#include "dw4/p2/p2packet.h"
#include "dw4/p2/p2swap.h"
#include "dw4/p2/p2timer.h"
#include "dw4/p2/dmaChannel.h"
#include "dw4/p2/renderState.h"
#include "dw4/sony/libkernl.h"
#include "dw4/support/eekernel.h"
#include "dw4/p2/p2textureCalls.h"

extern "C" {
void p2PrintGsRevision(void);
int p2GsInterruptHandler(int cause);
void p2UploadDirtyGsRegisters(void);
}

p2DmaTag p2ColourTag = { 1, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2ColourFlushe = { 0, 0, P2_VIF_FLUSHE };
p2VifCode p2ColourUnpack = { 0, 1, P2_VIF_UNPACK_V4 | P2_VIF_UNPACK_BYTES };

p2DmaTag p2SpriteSizeTag = { 2, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2SpriteSizeFlushe = { 0, 0, P2_VIF_FLUSHE };
p2VifCode p2SpriteSizeUnpack = { P2_VU_SPRITE_SIZE, 1, P2_VIF_UNPACK_S | P2_VIF_UNPACK_MASKED };
p2VifCode p2SpriteSizeStmask = { 0, 0, P2_VIF_STMASK };

/* The registers one packet can hold: a GIF tag names at most 16. */
#define P2_GS_REGISTERS_PER_PACKET 16

p2PacketQuad p2GsRegisterGifTag = { { 1, 1, 0, 0, 0, 0, 0, 0, 0xEEEEEEEEEEEEEEEEULL } };
p2DmaTag p2GsRegisterDmaTag = { 0, 0, 0, P2_DMA_TAG_CNT };

/* The DMA and GIF tags of the packets p2UploadDirtyGsRegisters builds, a pair of their own. */
p2PacketQuad p2DirtyGsRegisterGifTag = { { 1, 1, 0, 0, 0, 0, 0, 0, 0xEEEEEEEEEEEEEEEEULL } };
p2DmaTag p2DirtyGsRegisterDmaTag = { 0, 0, 0, P2_DMA_TAG_CNT };

p2DmaTag p2FinishPacketTag = { 0, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2FinishPacketUnpack = { P2_VIF_UNPACK_RELATIVE, 0, P2_VIF_UNPACK_V4 };
p2VifCode p2FinishPacketMark = { 0, 0, P2_VIF_MARK };
p2VifCode p2FinishPacketMscal = { 0, 0, P2_VIF_MSCAL };
p2VifCode p2FinishPacketFlusha = { 0, 0, P2_VIF_FLUSHA };
p2GifTag p2FinishPacketGifTag = { 1, 1 };

p2DmaTag p2RestartPacketTag = { 3, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2RestartPacketUnpack = { P2_VIF_UNPACK_RELATIVE, 1, P2_VIF_UNPACK_V4 };
p2VifCode p2RestartPacketMark = { P2_MARK_GS_REGISTERS, 0, P2_VIF_MARK };
p2VifCode p2RestartPacketMscal = { 0, 0, P2_VIF_MSCAL };
p2GifTag p2RestartPacketGifTag = { 1, 1, 0, 0, 1, 0, 0, 1, 0xFFFFFFFFFFFFFFFFULL };

p2DmaTag p2GifCallTag = { 0, 0, 0, P2_DMA_TAG_CALL };

p2DmaTag p2GsRegisterGifDmaTag = { 0, 0, 0, P2_DMA_TAG_CNT };
p2GifTag p2GsRegisterGifBatchTag = { 1, 1 };

p2VifCode p2ColourNop;
p2VifCode p2SpriteSizeNop;
int p2CurrentProgram;
p2GsRegisterSet p2GsRegisterSets[15];
p2GsRegisterSet *p2CurrentGsRegisters;
long long p2GsUnusedRegister;

/* An image of each of the GS's privileged registers. Nothing sets or writes those of SMODE1, SRFSH, SYNCH1, SYNCH2 and
 * SYNCV: which of the five is which is not known. */
p2GsBgcolorImage p2GsBgcolor;
long long p2GsBusdir;
p2GsCsrImage p2GsCsr;
p2GsDispfbImage p2GsDispfb1;
p2GsDispfbImage p2GsDispfb2;
p2GsDisplayImage p2GsDisplay1;
p2GsDisplayImage p2GsDisplay2;
long long p2GsExtbuf;
long long p2GsSmode1;
long long p2GsExtwrite;
p2GsImrImage p2GsImr;
long long p2GsSrfsh;
p2GsPmodeImage p2GsPmode;
long long p2GsSynch1;
long long p2GsSiglblid;
long long p2GsSynch2;
p2GsSmode2Image p2GsSmode2;
long long p2GsSyncv;
long long p2GsExtdata;
int p2GsSignalInterrupts;
int p2GsVsyncInterrupts;

/* The newest VIF1 sequence the GS has finished drawing, as p2RecordFinishedSequence records it. */
long long p2FinishedSequence;
int p2GsRegisterProgram;
long long p2GsDirtyRegisters;
unsigned char p2GsRegisterAddresses[57];
int p2GsInterrupts;
p2PacketQuad p2GsRegisterPacketHead;
p2PacketQuad p2GsRegisterPacketTail;
p2VifCode p2FinishPacketNop;
p2VifCode p2RestartPacketNop;

/* Memory-mapped 64-bit registers. */
#define GS_PMODE    (*(long long *)0x12000000)
#define GS_SMODE2   (*(long long *)0x12000020)
#define GS_DISPFB1  (*(long long *)0x12000070)
#define GS_DISPLAY1 (*(long long *)0x12000080)
#define GS_DISPFB2  (*(long long *)0x12000090)
#define GS_DISPLAY2 (*(long long *)0x120000A0)
#define GS_EXTBUF   (*(long long *)0x120000B0)
#define GS_EXTDATA  (*(long long *)0x120000C0)
#define GS_EXTWRITE (*(long long *)0x120000D0)
#define GS_BGCOLOR  (*(long long *)0x120000E0)
#define GS_CSR      (*(long long *)0x12001000)
#define GS_IMR      (*(long long *)0x12001010)
#define GS_BUSDIR   (*(long long *)0x12001040)
#define GS_SIGLBLID (*(long long *)0x12001080)

#define GIF_MODE     (*(int *)0x10003010)
#define GIF_MODE_IMT 4 /* PATH3 image transfers yield to the other paths */

void p2GetStatistics(void *statistics) {
    p2Statistics *stats = (p2Statistics *)statistics;
    int textureSpace;

    stats->vertices = p2VertexCount;
    stats->primitives = p2PrimitiveCount;
    stats->displayListVertices = p2StatDisplayListVertices;
    stats->displayListPrimitives = p2StatDisplayListPrimitives;
    stats->textureBinds = p2StatTextureBinds;
    stats->textureMemoryUsed = p2StatTextureMemoryUsed;
    p2GetTextureBase(&textureSpace);
    textureSpace = (P2_GS_MEMORY_BLOCKS - textureSpace) * P2_GS_BLOCK_BYTES;
    stats->vif1InterruptCount = p2StatDmaInterruptCount[P2_DMA_VIF1];
    stats->gifInterruptCount = p2StatDmaInterruptCount[P2_DMA_GIF];
    stats->textureMemoryFree = textureSpace - p2StatTextureMemoryUsed;
    stats->framesTimed = p2FramesTimed;
    stats->vsyncs = p2Vsyncs;
    stats->stateSends = p2StatStateSends;
    stats->functionTablesSent = p2StatFunctionTablesSent;
    stats->lightingFunctionsSent = p2StatLightingFunctionsSent;
    stats->lightsSent = p2StatLightsSent;
    stats->gifTagsSent = p2StatGifTagsSent;
    stats->vertexFormatsSent = p2StatVertexFormatsSent;
    stats->blendMatricesSent = p2StatBlendMatricesSent;
    stats->gsRegistersSent = p2StatGsRegistersSent;
    stats->vuBufferLayoutsSent = p2StatVuBufferLayoutsSent;
    stats->passSetupsSent = p2StatPassSetupsSent;
    stats->lightingSwitches = p2StatLightingSwitches;
    stats->materialSets = p2StatMaterialSets;
    stats->lightingModeSets = p2StatLightingModeSets;
    stats->lightSets = p2StatLightSets;
    stats->lightSwitches = p2StatLightSwitches;
    stats->colourModeChanges = p2ColourModeChanges;
    stats->primitiveChanges = p2PrimitiveChanges;
    stats->capabilityChanges = p2StatCapabilityChanges;
    stats->vif1DmaCount = p2StatVif1DmaCount;
    stats->vif1PartialPackets = p2StatVif1PartialPackets;
    stats->vif1DmaQuadwords = p2StatVif1DmaQuadwords;
    stats->vif1DmaTime = p2StatVif1DmaTime;
    stats->gifDmaCount = p2StatGifDmaCount;
    stats->gifPartialPackets = p2StatGifPartialPackets;
    stats->gifDmaQuadwords = p2StatGifDmaQuadwords;
    stats->gifDmaTime = p2StatGifDmaTime;
    stats->dmaOverlapTime = p2StatDmaOverlapTime;
    stats->frameTimeTotal = p2FrameTimeTotal;
    stats->frameTimeMin = p2FrameTimeMin;
    stats->frameTimeMax = p2FrameTimeMax;
    stats->unusedWaitTime0 = p2WaitTimes[P2_WAIT_UNUSED_0];
    stats->unusedWaitTime1 = p2WaitTimes[P2_WAIT_UNUSED_1];
    stats->unusedWaitTime2 = p2WaitTimes[P2_WAIT_UNUSED_2];
    stats->dmaWaitTime = p2WaitTimes[P2_WAIT_DMA];
    stats->swapWaitTime = p2WaitTimes[P2_WAIT_SWAP];
    stats->finishWaitTime = p2WaitTimes[P2_WAIT_FINISH];
    stats->unusedWaitTime3 = p2WaitTimes[P2_WAIT_UNUSED_3];
    stats->sleepTime = p2WaitTimes[P2_WAIT_SLEEP];
    stats->fastPathVertices = p2StatFastPathVertices;
    stats->fastLitPathVertices = p2StatFastLitPathVertices;
    stats->litPathVertices = p2StatLitPathVertices;
    stats->vu1BlendVertices = p2StatVu1BlendVertices;
    stats->vu0BlendVertices = p2StatFourWeightBlendVertices;
    stats->vu1MultiPassVertices = p2StatVu1MultiPassVertices;
    stats->indexedVertices = p2IndexedVertexCount;
    p2FrameTimeMin = 0xFFFFFFFFLL;
    p2FrameTimeMax = 0;
}

/* Sends the current colour, packed RGBA, to VU1 data memory. */
void p2SetColour(unsigned int colour) {
    p2PacketCursor packet;
    packet.byte = p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    p2ColourUnpack.immediate = P2_VIF_UNPACK_UNSIGNED | P2_VU_COLOUR;
    *packet.tag = p2ColourTag;
    /* the tag is four words */
    packet.code[4] = p2ColourFlushe;
    packet.code[5] = p2ColourNop;
    packet.code[6] = p2ColourUnpack;
    packet.word += 7;
    *packet.word++ = colour;
    p2EndVif1Write(packet.word);
}

/* Called with the other parts of the renderer when the display is opened. The GS registers are set there and in p2InitGsInterrupt,
 * so nothing is left to do here. */
void p2InitGs(void)
{
}

void p2SetSpriteSizeMode(int mode) {
    p2SpriteSizeMode = mode;
    p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VERTEX_FORMAT;
}

int p2GetSpriteSizeMode(void)
{
    return p2SpriteSizeMode;
}

/* Sends half the size of a sprite to the first word of its VU1 vector; the STMASK keeps the other three. */
void p2SetSpriteHalfSize(float halfSize) {
    p2PacketQuad *packet = (p2PacketQuad *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    packet->tag = p2SpriteSizeTag;
    packet[1].code[0] = p2SpriteSizeFlushe;
    packet[1].code[1] = p2SpriteSizeStmask;
    packet[1].word[2] = 0xFCFCFCFC;
    packet[1].code[3] = p2SpriteSizeNop;
    packet[2].code[0] = p2SpriteSizeUnpack;
    packet[2].real[1] = halfSize;
    packet[2].code[2] = p2SpriteSizeNop;
    packet[2].code[3] = p2SpriteSizeNop;
    p2EndVif1Write(packet[3].word);
}

void p2SetPolygonMode(int mode) {
    p2PolygonMode = mode;
    p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_GIF_TAGS | P2_DIRTY_VERTEX_FORMAT;
}

void p2PrintGsRevision(void) {
    long long csr = p2readGSPrivRegister(GSPRIV_CSR);

    int id = (csr >> 24) & 0xFF;
    int revision = (csr >> 16) & 0xFF;
    printf("GS csr.id = %d, csr.rev = %d\n", id, revision);
}

int p2SequenceFinishedPredicate(long long sequence)
{
    return p2FinishedSequence >= sequence;
}

void p2RecordFinishedSequence(p2FinishFunc *finish, int arg) {
    long long sequence = finish->sequence;
    if (p2FinishedSequence < sequence) {
        p2FinishedSequence = sequence;
    }
}

/* Masks every GS interrupt while it answers the pending ones: the end of a drawing, the vertical blank and SIGNAL. */
int p2GsInterruptHandler(int cause) {
    p2GsImr.word = -1;
    p2writeGSPrivRegister(GSPRIV_IMR);
    long long status = p2readGSPrivRegister(GSPRIV_CSR);
    p2GsInterrupts++;
    p2GsCsr.field.finish = (status & P2_GS_CSR_FINISH) ? 1 : 0;
    p2GsCsr.field.vsint = (status & P2_GS_CSR_VSINT) ? 1 : 0;
    p2GsCsr.field.signal = (status & P2_GS_CSR_SIGNAL) ? 1 : 0;
    p2writeGSPrivRegister(GSPRIV_CSR);
    if (p2DisplayClosing == 0) {
        if (status & P2_GS_CSR_FINISH) {
            p2FinishHandler();
        }
        if (status & P2_GS_CSR_VSINT) {
            p2VsyncHandler();
            p2GsVsyncInterrupts++;
        }
        if (status & P2_GS_CSR_SIGNAL) {
            p2GsSignalHandler();
            p2GsSignalInterrupts++;
        }
    }
    p2GsImr.word = ~(long long)(P2_GS_IMR_SIGMSK | P2_GS_IMR_FINISHMSK | P2_GS_IMR_VSMSK);
    p2writeGSPrivRegister(GSPRIV_IMR);
    __asm__ __volatile__("sync\nei\n");
    return 0;
}

/* Sends one register at once. */
void p2SendGsRegister(int registerIndex) {
    int registers = registerIndex;
    p2UploadGsRegisters(1, &registers);
}

/* Sends the `count` registers `regs` names (P2_GS_*) with their values of the current set. For the first program they
 * go the way of the vertices and so take effect between the draws around them: a VIF1 packet unpacks a GIF tag
 * and the registers into a batch buffer, and a VU1 program kicks them to the GS. Such a packet holds 16, as many as a
 * GIF tag can name. For the others they go through the GIF. */
void p2UploadGsRegisters(int count, int *regs) {
    if (p2CurrentProgram == 0) {
        int batchSize;
        p2GsRegisterPacketTail.code[2].immediate = p2GetVuProgramAddress(p2GsRegisterProgram);
        for (; count > 0; count -= batchSize, regs += batchSize) {
            int i;

            batchSize = count < P2_GS_REGISTERS_PER_PACKET ? count : P2_GS_REGISTERS_PER_PACKET;
            p2PacketQuad *packet = (p2PacketQuad *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
            int *next = regs;
            p2GsRegisterGifTag.gif.nreg = batchSize;
            /* the codes that unpack, the GIF tag, the registers, the codes that start the program */
            p2GsRegisterDmaTag.qwc = batchSize + 3;
            packet->tag = p2GsRegisterDmaTag;
            p2GsRegisterPacketHead.code[3].num = batchSize + 1;
            packet[1].quad = p2GsRegisterPacketHead.quad;
            (packet += 2)->quad = p2GsRegisterGifTag.quad;
            packet++;
            for (i = 0; i < batchSize; i++) {
                /* an A+D entry: the value, then the register's GS address */
                p2PacketQuad entry;
                int reg = *next++;
                entry.data[0] = ((unsigned long long *)p2CurrentGsRegisters)[reg];
                entry.data[1] = p2GsRegisterAddresses[reg];
                packet->quad = entry.quad;
                packet++;
            }
            (packet++)->quad = p2GsRegisterPacketTail.quad;
            p2EndVif1Write(packet->word);
        }
    } else {
        p2UploadGsRegistersGif(count, regs, 1);
    }
}

/*
 * Sends every register marked in p2GsDirtyRegisters, at most 16 to a packet, clearing each mark as it goes: first
 * those of the low word (0 to 31), then those of the high word, in each from the highest down. The scan finds the
 * highest set bit of a word with the EE's plzcw (leading sign bits of each 32-bit word, less one), which C cannot spell.
 */
void p2UploadDirtyGsRegisters(void) {
    int more;
    int count;
    long long bits;
    long long zeros;
    int top;
    int bit;

    more = 1;
    int reg;
    unsigned __int128 *data;
    long long *dirty;
    int base;
    if (p2CurrentProgram == 0) {
        p2GsRegisterPacketTail.code[2].immediate = p2GetVuProgramAddress(p2GsRegisterProgram);
        do {
            count = 0;
            /* top is the highest bit of a word */
            asm {
                la      dirty, p2GsDirtyRegisters
                li      top, 31
            }
            p2PacketQuad *packet = (p2PacketQuad *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
            data = (unsigned __int128 *)packet + 3;
            while (count < 16 && more) {
                /* reg = the highest marked register of the low word, or of the high one when the low has none. Its mark
                 * goes; more = 0 when there is none in either. bit is its place in its word, base what the word adds: -1 for the low one, 31 for the high one, as plzcw is one
                 * short. */
                asm {
                    ld      bits, 0(dirty)
                    plzcw   zeros, bits
                    sub     bit, top, zeros
                    li      base, -1
                    bne     bit, zero, found
                    dsrl32  zeros, zeros, 0
                    sub     bit, top, zeros
                    dmove   base, top
                    beq     bit, zero, none
                found:
                    add     reg, bit, base
                    li      zeros, 1
                    dsllv   zeros, zeros, reg
                    xor     bits, bits, zeros
                    sd      bits, 0(dirty)
                    b       done
                none:
                    and     more, zero, zero
                done:
                }
                if (more) {
                    p2PacketQuad entry;
                    entry.data[0] = ((unsigned long long *)p2CurrentGsRegisters)[reg];
                    entry.data[1] = p2GsRegisterAddresses[reg];
                    count++;
                    *data = entry.quad;
                    data++;
                }
            }
            if (count != 0) {
                p2DirtyGsRegisterGifTag.gif.nreg = count;
                p2DirtyGsRegisterDmaTag.qwc = count + 3;
                p2GsRegisterPacketHead.code[3].num = count + 1;
                packet->tag = p2DirtyGsRegisterDmaTag;
                unsigned __int128 *head = (unsigned __int128 *)packet;
                head++;
                *head++ = p2GsRegisterPacketHead.quad;
                *head = p2DirtyGsRegisterGifTag.quad;
                *data++ = p2GsRegisterPacketTail.quad;
                p2EndVif1Write((unsigned int *)data);
            }
        } while (more);
    }
}

void p2FlushGsRegisters(void) {
    if (p2GsDirtyRegisters != 0) {
        p2UploadDirtyGsRegisters();
    }
}

/* What ends a packet of draws for the GS: LABEL and FINISH. */
#define P2_FINISH_REGISTERS 2

/* Appends the end-of-packet marker: the VU1 program sets the GS LABEL register to the packet's
 * sequence and writes FINISH, through the GIF (A+D). A DMA tag, the VIF codes ahead of the GIF tag,
 * the GIF tag with its two register writes, then the VIF codes that start the program. */
void p2AppendGsFinish(void) {
    p2PacketCursor packet;

    packet.word = (unsigned int *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    p2GifTag tag = p2FinishPacketGifTag;
    p2FinishPacketMscal.immediate = p2GetVuProgramAddress(p2GsRegisterProgram);
    tag.nreg = P2_FINISH_REGISTERS;
    /* the codes in front, the GIF tag, the registers, the codes behind */
    p2FinishPacketTag.qwc = 1 + 1 + P2_FINISH_REGISTERS + 1;
    *packet.tag++ = p2FinishPacketTag;
    p2FinishPacketMark.immediate = P2_MARK_GS_REGISTERS;
    p2FinishPacketUnpack.num = 1 + P2_FINISH_REGISTERS;
    packet.code[0] = p2FinishPacketFlusha;
    packet.code[1] = p2FinishPacketNop;
    packet.code[2] = p2FinishPacketMark;
    packet.code[3] = p2FinishPacketUnpack;
    packet.quad++;
    *packet.gif = tag;
    p2PacketCursor write;
    write.quad = packet.quad + 1;
    *write.data++ = p2CurrentGsRegisters->label.word;
    *write.data++ = P2_GS_REG_LABEL;
    *write.data++ = p2CurrentGsRegisters->finish;
    *write.data++ = P2_GS_REG_FINISH;
    packet.gif->regs = (~0ULL << (4 * P2_FINISH_REGISTERS)) | P2_GIF_ADDRESS_DATA << 4 | P2_GIF_ADDRESS_DATA;
    p2FinishPacketMark.immediate = P2_MARK_GS_FINISH;
    write.code[0] = p2FinishPacketMark;
    write.code[1] = p2FinishPacketMscal;
    write.code[2] = p2FinishPacketNop;
    write.code[3] = p2FinishPacketFlusha;
    p2DmaCurrentPacket[P2_DMA_VIF1]->cursor = (char *)(write.code + 4);
}

/* Restarts the VU1 program: a DMA tag, the VIF codes around the program's GIF tag, then an MSCAL of
 * its entry address. */
void p2AppendProgramRestart(void) {
    p2PacketCursor packet;

    packet.word = (unsigned int *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    p2RestartPacketMscal.immediate = p2GetVuProgramAddress(p2GsRegisterProgram);
    *packet.tag++ = p2RestartPacketTag;
    *packet.code++ = p2RestartPacketNop;
    *packet.code++ = p2RestartPacketNop;
    *packet.code++ = p2RestartPacketMark;
    *packet.code++ = p2RestartPacketUnpack;
    *packet.gif++ = p2RestartPacketGifTag;
    *packet.code++ = p2RestartPacketMscal;
    *packet.code++ = p2RestartPacketNop;
    *packet.code++ = p2RestartPacketNop;
    *packet.code++ = p2RestartPacketNop;
    p2DmaCurrentPacket[P2_DMA_VIF1]->cursor = (char *)packet.word;
}

/* Has the GIF channel send a chain of DMA tags that stands elsewhere, by a CALL tag in the current packet. With `flush` the
 * packet is sent at once, otherwise only when it is full. */
void p2CallGifChain(void *chain, int unused, int flush) {
    p2DmaTag *tag = (p2DmaTag *)p2DmaCurrentPacket[P2_DMA_GIF]->cursor;
    p2GifCallTag.addr = (unsigned int)chain & P2_DMA_MAIN_MEMORY;
    *tag++ = p2GifCallTag;
    p2DmaCurrentPacket[P2_DMA_GIF]->cursor = (char *)tag;
    if (flush != 0) {
        p2SubmitDmaPacket(P2_DMA_GIF);
    } else {
        p2HandOverFullPacket(P2_DMA_GIF);
    }
}

/* Writes the GS registers listed in regs, in batches of at most 16, through the GIF channel: a DMA tag
 * and a GIF tag in A+D mode, then each register as its data and address doublewords. The tag's
 * register list names A+D (0xE) for each register sent and NOP (0xF) for the slots above them. A bug of the original:
 * with all 16 the shift by 64 does nothing, so every slot is a NOP and nothing is set. No caller sends more than 10. */
void p2UploadGsRegistersGif(int count, int *regs, int flush) {
    int batchSize;
    int i;
    unsigned long long *packet;
    p2GifTag *gif;

    while (count > 0) {
        batchSize = count < P2_GS_REGISTERS_PER_PACKET ? count : P2_GS_REGISTERS_PER_PACKET;
        packet = (unsigned long long *)p2DmaCurrentPacket[P2_DMA_GIF]->cursor;
        p2GifTag tag = p2GsRegisterGifBatchTag;
        long long descriptors = 0;
        tag.nreg = batchSize;
        p2GsRegisterGifDmaTag.qwc = batchSize + 1;
        *(p2DmaTag *)packet = p2GsRegisterGifDmaTag;
        gif = (p2GifTag *)(packet + 2);
        *gif = tag;
        packet += 4;
        for (i = 0; i < batchSize; i++) {
            int reg = regs[i];
            descriptors |= 0xELL << (i * 4);
            packet[0] = ((unsigned long long *)p2CurrentGsRegisters)[reg];
            packet[1] = p2GsRegisterAddresses[reg];
            packet += 2;
        }
        long long unused = -1;
        unused <<= batchSize * 4;
        descriptors |= unused;
        gif->regs = descriptors;
        p2DmaCurrentPacket[P2_DMA_GIF]->cursor = (char *)packet;
        if (flush != 0) {
            p2HandOverFullPacket(P2_DMA_GIF);
        }
        count -= batchSize;
        regs += batchSize;
    }
}

/* Reads one of the Graphics Synthesizer privileged registers by register number. The numbers are
 * the GS register-map indices; the memory-mapped address is 0x12000000 + (index << 4) for the
 * display block and 0x12001000 + ((index - 0x40) << 4) for the status block. An index the function
 * does not serve is reported through printf with the format string "p2readGSPrivRegister(%d)\n"
 * and reads as 0. */
long long p2readGSPrivRegister(int registerIndex) {
    switch (registerIndex) {
    case GSPRIV_PMODE:
        return GS_PMODE;
    case GSPRIV_SMODE2:
        return GS_SMODE2;
    case GSPRIV_DISPFB1:
        return GS_DISPFB1;
    case GSPRIV_DISPLAY1:
        return GS_DISPLAY1;
    case GSPRIV_DISPFB2:
        return GS_DISPFB2;
    case GSPRIV_DISPLAY2:
        return GS_DISPLAY2;
    case GSPRIV_EXTBUF:
        return GS_EXTBUF;
    case GSPRIV_EXTDATA:
        return GS_EXTDATA;
    case GSPRIV_EXTWRITE:
        return GS_EXTWRITE;
    case GSPRIV_BGCOLOR:
        return GS_BGCOLOR;
    case GSPRIV_CSR:
        return GS_CSR;
    case GSPRIV_IMR:
        return GS_IMR;
    case GSPRIV_BUSDIR:
        return GS_BUSDIR;
    case GSPRIV_SIGLBLID:
        return GS_SIGLBLID;
    default:
        printf("p2readGSPrivRegister(%d)\n", registerIndex);
        return 0;
    }
}

void p2writeGSPrivRegister(int registerIndex) {
    switch (registerIndex) {
    case GSPRIV_PMODE:
        GS_PMODE = p2GsPmode.word;
        break;
    case GSPRIV_SMODE2:
        GS_SMODE2 = p2GsSmode2.word;
        break;
    case GSPRIV_DISPFB1:
        GS_DISPFB1 = p2GsDispfb1.word;
        break;
    case GSPRIV_DISPLAY1:
        GS_DISPLAY1 = p2GsDisplay1.word;
        break;
    case GSPRIV_DISPFB2:
        GS_DISPFB2 = p2GsDispfb2.word;
        break;
    case GSPRIV_DISPLAY2:
        GS_DISPLAY2 = p2GsDisplay2.word;
        break;
    case GSPRIV_EXTBUF:
        GS_EXTBUF = p2GsExtbuf;
        break;
    case GSPRIV_EXTDATA:
        GS_EXTDATA = p2GsExtdata;
        break;
    case GSPRIV_EXTWRITE:
        GS_EXTWRITE = p2GsExtwrite;
        break;
    case GSPRIV_BGCOLOR:
        GS_BGCOLOR = p2GsBgcolor.word;
        break;
    case GSPRIV_CSR:
        GS_CSR = p2GsCsr.word;
        break;
    case GSPRIV_IMR:
        GS_IMR = p2GsImr.word;
        break;
    case GSPRIV_BUSDIR:
        GS_BUSDIR = p2GsBusdir;
        break;
    case GSPRIV_SIGLBLID:
        /* A bug of the original: 16 bytes past the register the read uses */
        *(long long *)0x12001090 = p2GsSiglblid;
        break;
    }
}

void p2InitGsSiglblid(void) {
    if (p2FirstOpen != 0) {
        p2readGSPrivRegister(GSPRIV_SIGLBLID);
    }
}

void p2InitGsInterrupt(void) {
    p2VifCode unpack = { P2_VIF_UNPACK_RELATIVE, 0, P2_VIF_UNPACK_V4 };
    p2VifCode nop = { 0 };
    p2VifCode mark = { P2_MARK_GS_REGISTERS, 0, P2_VIF_MARK };
    p2VifCode mscal = { 0, 0, P2_VIF_MSCAL };
    p2VifCode flusha = { 0, 0, P2_VIF_FLUSHA };

    p2IntcHandlerIds[P2_INTC_GS] = AddIntcHandler(P2_INTC_GS, p2GsInterruptHandler, 0);
    if (p2FirstOpen != 0) {
        p2PrintGsRevision();
    }
    EnableIntc(P2_INTC_GS);
    GIF_MODE = GIF_MODE_IMT;
    p2FinishedSequence = 0;
    p2GsRegisterPacketHead.code[0] = nop;
    p2GsRegisterPacketHead.code[1] = nop;
    p2GsRegisterPacketHead.code[2] = mark;
    p2GsRegisterPacketHead.code[3] = unpack;
    p2GsRegisterPacketTail.code[0] = mark;
    p2GsRegisterPacketTail.code[1] = flusha;
    p2GsRegisterPacketTail.code[2] = mscal;
    p2GsRegisterPacketTail.code[3] = flusha;
}

void p2InitGsRegisterAddresses(void) {
    p2GsRegisterAddresses[P2_GS_PRIM] = P2_GS_REG_PRIM;
    p2GsRegisterAddresses[P2_GS_RGBAQ] = P2_GS_REG_RGBAQ;
    p2GsRegisterAddresses[P2_GS_ST] = P2_GS_REG_ST;
    p2GsRegisterAddresses[P2_GS_UV] = P2_GS_REG_UV;
    p2GsRegisterAddresses[P2_GS_XYZF2] = P2_GS_REG_XYZF2;
    p2GsRegisterAddresses[P2_GS_XYZ2] = P2_GS_REG_XYZ2;
    p2GsRegisterAddresses[P2_GS_TEX0_1] = P2_GS_REG_TEX0_1;
    p2GsRegisterAddresses[P2_GS_TEX0_2] = P2_GS_REG_TEX0_2;
    p2GsRegisterAddresses[P2_GS_CLAMP_1] = P2_GS_REG_CLAMP_1;
    p2GsRegisterAddresses[P2_GS_CLAMP_2] = P2_GS_REG_CLAMP_2;
    p2GsRegisterAddresses[P2_GS_FOG] = P2_GS_REG_FOG;
    p2GsRegisterAddresses[P2_GS_XYZF3] = P2_GS_REG_XYZF3;
    p2GsRegisterAddresses[P2_GS_XYZ3] = P2_GS_REG_XYZ3;
    p2GsRegisterAddresses[P2_GS_TEX1_1] = P2_GS_REG_TEX1_1;
    p2GsRegisterAddresses[P2_GS_TEX1_2] = P2_GS_REG_TEX1_2;
    p2GsRegisterAddresses[P2_GS_TEX2_1] = P2_GS_REG_TEX2_1;
    p2GsRegisterAddresses[P2_GS_TEX2_2] = P2_GS_REG_TEX2_2;
    p2GsRegisterAddresses[P2_GS_XYOFFSET_1] = P2_GS_REG_XYOFFSET_1;
    p2GsRegisterAddresses[P2_GS_XYOFFSET_2] = P2_GS_REG_XYOFFSET_2;
    p2GsRegisterAddresses[P2_GS_PRMODECONT] = P2_GS_REG_PRMODECONT;
    p2GsRegisterAddresses[P2_GS_PRMODE] = P2_GS_REG_PRMODE;
    p2GsRegisterAddresses[P2_GS_TEXCLUT] = P2_GS_REG_TEXCLUT;
    p2GsRegisterAddresses[P2_GS_SCANMSK] = P2_GS_REG_SCANMSK;
    p2GsRegisterAddresses[P2_GS_MIPTBP1_1] = P2_GS_REG_MIPTBP1_1;
    p2GsRegisterAddresses[P2_GS_MIPTBP1_2] = P2_GS_REG_MIPTBP1_2;
    p2GsRegisterAddresses[P2_GS_MIPTBP2_1] = P2_GS_REG_MIPTBP2_1;
    p2GsRegisterAddresses[P2_GS_MIPTBP2_2] = P2_GS_REG_MIPTBP2_2;
    p2GsRegisterAddresses[P2_GS_TEXA] = P2_GS_REG_TEXA;
    p2GsRegisterAddresses[P2_GS_FOGCOL] = P2_GS_REG_FOGCOL;
    p2GsRegisterAddresses[P2_GS_TEXFLUSH] = P2_GS_REG_TEXFLUSH;
    p2GsRegisterAddresses[P2_GS_SCISSOR_1] = P2_GS_REG_SCISSOR_1;
    p2GsRegisterAddresses[P2_GS_SCISSOR_2] = P2_GS_REG_SCISSOR_2;
    p2GsRegisterAddresses[P2_GS_ALPHA_1] = P2_GS_REG_ALPHA_1;
    p2GsRegisterAddresses[P2_GS_ALPHA_2] = P2_GS_REG_ALPHA_2;
    p2GsRegisterAddresses[P2_GS_DIMX] = P2_GS_REG_DIMX;
    p2GsRegisterAddresses[P2_GS_DTHE] = P2_GS_REG_DTHE;
    p2GsRegisterAddresses[P2_GS_COLCLAMP] = P2_GS_REG_COLCLAMP;
    p2GsRegisterAddresses[P2_GS_TEST_1] = P2_GS_REG_TEST_1;
    p2GsRegisterAddresses[P2_GS_TEST_2] = P2_GS_REG_TEST_2;
    p2GsRegisterAddresses[P2_GS_PABE] = P2_GS_REG_PABE;
    p2GsRegisterAddresses[P2_GS_FBA_1] = P2_GS_REG_FBA_1;
    p2GsRegisterAddresses[P2_GS_FBA_2] = P2_GS_REG_FBA_2;
    p2GsRegisterAddresses[P2_GS_FRAME_1] = P2_GS_REG_FRAME_1;
    p2GsRegisterAddresses[P2_GS_FRAME_2] = P2_GS_REG_FRAME_2;
    p2GsRegisterAddresses[P2_GS_ZBUF_1] = P2_GS_REG_ZBUF_1;
    p2GsRegisterAddresses[P2_GS_ZBUF_2] = P2_GS_REG_ZBUF_2;
    p2GsRegisterAddresses[P2_GS_BITBLTBUF] = P2_GS_REG_BITBLTBUF;
    p2GsRegisterAddresses[P2_GS_TRXPOS] = P2_GS_REG_TRXPOS;
    p2GsRegisterAddresses[P2_GS_TRXREG] = P2_GS_REG_TRXREG;
    p2GsRegisterAddresses[P2_GS_TRXDIR] = P2_GS_REG_TRXDIR;
    p2GsRegisterAddresses[P2_GS_HWREG] = P2_GS_REG_HWREG;
    p2GsRegisterAddresses[P2_GS_SIGNAL] = P2_GS_REG_SIGNAL;
    p2GsRegisterAddresses[P2_GS_FINISH] = P2_GS_REG_FINISH;
    p2GsRegisterAddresses[P2_GS_LABEL] = P2_GS_REG_LABEL;
    p2GsRegisterAddresses[P2_GS_NOP] = P2_GS_REG_NOP;
}

int p2GetActiveLightCount(void)
{
    return p2ActiveLightCount;
}

int p2GetActivePointLightCount(void)
{
    return p2ActivePointLightCount;
}

void p2SetMaterialSpecularState(int enable) {
    p2MaterialSpecularState = enable;
    p2DirtyFlags |= P2_DIRTY_LIGHTS | P2_DIRTY_VU_BUFFERS;
    p2StatLightingModeSets += 1;
}
