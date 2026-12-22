#include "dw4/p2/p2dma.h"
#include "dw4/p2/dmaChannel.h"
#include "dw4/p2/p2core.h"
#include "dw4/p2/p2gs.h"
#include "dw4/p2/p2pool.h"
#include "dw4/p2/p2semaphore.h"
#include "dw4/p2/p2swap.h"
#include "dw4/p2/p2timer.h"
#include "dw4/p2/p2watchdog.h"
#include "dw4/support/eekernel.h"
#include "dw4/sony/libkernl.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igMemoryPoolHandles.h"
#define D_CTRL ((unsigned int *)0x1000e000)
#define D0_CHCR ((unsigned int *)0x10008000)
#define D0_QWC ((unsigned int *)0x10008020)
#define D0_TADR ((unsigned int *)0x10008030)
#define D1_CHCR ((unsigned int *)0x10009000)
#define D1_QWC ((unsigned int *)0x10009020)
#define D1_TADR ((unsigned int *)0x10009030)
#define D2_CHCR ((unsigned int *)0x1000a000)
#define D2_QWC ((unsigned int *)0x1000a020)
#define D2_TADR ((unsigned int *)0x1000a030)

/* D_CTRL: the DMAC runs. */
#define D_CTRL_DMAE 1
/* Dn_CHCR: from memory; a chain of tags; end on a tag's interrupt bit; start. */
#define CHCR_DIR 0x1
#define CHCR_CHAIN 0x4
#define CHCR_TIE 0x80
#define CHCR_STR 0x100

/* Register writes the assembler must leave in the order written: CHCR starts a channel, so everything
 * else the channel needs comes before it. */
#define P2_IN_ORDER(writes)       \
    asm { .set noreorder }        \
    writes                        \
    asm { .set reorder }

typedef struct p2PredicateName {
    int (*predicate)(long long arg);
    const char *name;
} p2PredicateName;

typedef struct p2DmaCallback {
    void (*func)(void *arg);
    void *arg;
} p2DmaCallback;

extern "C" {
int AddDmacHandler(int channel, int (*handler)(int channel), int next);

void p2CompleteDmaPacket(int channel, p2DmaPacket *packet);
void p2SignalDmaWait(int unused);
int p2DmaPredicatesSatisfied(int channel);
void p2FreeDmaCompletions(int channel);
int p2Vif0DmaHandler(int channel);
int p2Vif1DmaHandler(int channel);
int p2GifDmaHandler(int channel);
void p2InitDmaChannel(int channel);
void p2InitDmaPredicatePool(void);
static void p2FreeDmaPredicates(int channel);
void p2InitDmaCompletionPool(void);
int p2PreviousFinishFuncDonePredicate(long long arg);
int p2DmaSequenceDone(int channel, long long sequence);
void p2StartDmaPacket(int channel);
static void p2WaitDmaCondition(void);
}

#define P2_DEFAULT_PACKET_COUNT 20

/* In quadwords; -1 takes p2InitDmaChannels' choice. */
p2DmaPacketSize p2DmaPacketSizes[P2_DMA_CHANNEL_COUNT] = {
    { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }
};
int p2DmaPacketCount[P2_DMA_CHANNEL_COUNT] = { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };

p2DmaTag p2DmaEndTag = { 0, 0, 0, P2_DMA_TAG_END, 1 };

int p2BlockedSema;
long long p2Vif1DmaStartTime;
long long p2GifDmaStartTime;
long long p2Vif1DmaEndTime;
long long p2GifDmaEndTime;
long long p2DmaOverlapStartTime;
p2DmaPacket *p2DmaCurrentPacket[P2_DMA_CHANNEL_COUNT];
p2DmaPacket *p2DmaLastPacket[P2_DMA_CHANNEL_COUNT];
p2DmaPacket *p2DmaActivePacket[P2_DMA_CHANNEL_COUNT];
long long p2DmaStartedSequence[P2_DMA_CHANNEL_COUNT];
long long p2DmaCompletedSequence[P2_DMA_CHANNEL_COUNT];
int p2DmaWaitSema;
long long p2DmaWaitSequence[P2_DMA_CHANNEL_COUNT];
int p2DmaFreePacketSema[P2_DMA_RENDER_CHANNELS];
char p2DmaWaitingForPacket[P2_DMA_RENDER_CHANNELS];
int p2StatDmaInterruptCount[P2_DMA_RENDER_CHANNELS];
char p2DmaChannelIdle[P2_DMA_CHANNEL_COUNT];
p2DmaCallback p2DmaCompletionCallbacks[P2_DMA_CHANNEL_COUNT];
int p2DmaFreePackets[P2_DMA_CHANNEL_COUNT];
long long p2StatVif1DmaCount;
long long p2StatVif1PartialPackets;
long long p2StatVif1DmaQuadwords;
long long p2StatVif1DmaTime;
long long p2StatGifDmaCount;
long long p2StatGifPartialPackets;
long long p2StatGifDmaQuadwords;
long long p2StatGifDmaTime;
long long p2StatDmaOverlapTime;
int p2DmaHandlerIds[P2_DMA_CHANNEL_COUNT];
p2DmaPredicate *p2DmaPredicatePool;
p2DmaCompletion *p2DmaCompletionPool;
#define P2_PREDICATE_NAME_COUNT 10
p2PredicateName p2PredicateNames[P2_PREDICATE_NAME_COUNT];

char p2StoreImagePending;

static inline int p2HasFinishPredicate(const p2DmaPacket *packet) {
    return packet->finishPredicate;
}

static inline void p2EndDmaChain(int channel) {
    p2DmaPacket *const *current = p2DmaCurrentPacket;

    *(p2DmaTag *)current[channel]->cursor = p2DmaEndTag;
}

/* Signals a semaphore from an interrupt handler, unless it is at its limit. */
static inline void p2WakeFromHandler(const int &sema) {
    struct SemaParam info;
    iReferSemaStatus(sema, &info);
    if (info.currentCount != info.maxCount) {
        iSignalSema(sema);
    }
}

void p2SubmitDmaPacket(int channel) {
    p2DmaPacket *packet;

    p2DmaPacket **current = p2DmaCurrentPacket + channel;
    packet = *current;
    if (channel == P2_DMA_VIF1) {
        p2StatVif1DmaCount++;
    }
    if (channel == P2_DMA_VIF1 && packet->cursor < packet->limit) {
        p2StatVif1PartialPackets++;
    }
    if (channel == P2_DMA_GIF) {
        p2StatGifDmaCount++;
    }
    if (channel == P2_DMA_GIF && packet->cursor < packet->limit) {
        p2StatGifPartialPackets++;
    }
    p2WatchdogTicks = 0;
    if (channel == P2_DMA_VIF1) {
        if (p2HasFinishPredicate(packet)) {
            p2CurrentGsRegisters->label.field.id = packet->sequence;
            p2CurrentGsRegisters->label.field.mask = 0xFFFF;
            p2AppendGsFinish();
        } else if (packet->restartProgram) {
            p2AppendProgramRestart();
            p2AppendProgramRestart();
        }
    }
    p2EndDmaChain(channel);
    FlushCache(0);
    DIntr();
    packet->ready = 1;
    if (p2DmaChannelIdle[channel] && *current == p2DmaActivePacket[channel] &&
        p2DmaPredicatesSatisfied(channel) && p2StoreImagePending == 0) {
        p2StartDmaPacket(channel);
    }
    EIntr();
    if (p2DmaFreePackets[channel] < 2) {
        p2GrowPool(channel, &(*current)->next);
        FlushCache(0);
        DIntr();
        if (p2DmaFreePackets[channel] < 2) {
            p2DmaWaitingForPacket[channel] = 1;
            EIntr();
            p2BlockOnSema(p2DmaFreePacketSema[channel]);
        } else {
            EIntr();
        }
    }
    DIntr();
    p2DmaFreePackets[channel]--;
    EIntr();
    long long sequence = packet->sequence;
    p2DmaLastPacket[channel] = packet;
    p2DmaPacket *next = packet->next;
    *current = next;
    next->cursor = next->chain;
    next->sequence = sequence + 1;
}

void p2CompleteDmaPacket(int channel, p2DmaPacket *packet) {
    packet->ready = 0;
    packet->waitSequence = -1;
    p2DmaOverlapStartTime = 0;
    p2DmaChannelIdle[channel] = 1;
    p2DmaCompletedSequence[channel] = p2DmaStartedSequence[channel];
    if (p2DmaCompletionCallbacks[channel].func != 0) {
        p2DmaCompletionCallbacks[channel].func(p2DmaCompletionCallbacks[channel].arg);
    }
    for (p2DmaCompletion *node = packet->completions; node != 0; node = node->next) {
        node->func(node->arg);
    }
    if (packet->signalWait) {
        p2SignalDmaWait(0);
        packet->signalWait = 0;
    } else if (p2DmaWaitSequence[channel] > 0 && p2DmaWaitSequence[channel] <= p2DmaCompletedSequence[channel]) {
        p2WakeFromHandler(p2DmaWaitSema);
    }
    if (p2DmaWaitingForPacket[channel]) {
        p2WakeFromHandler(p2DmaFreePacketSema[channel]);
        p2DmaWaitingForPacket[channel] = 0;
    }
    p2FreeDmaCompletions(channel);
    p2DmaFreePackets[channel]++;
    packet = packet->next;
    p2DmaActivePacket[channel] = packet;
    if (packet->ready && p2DmaPredicatesSatisfied(channel) && p2StoreImagePending == 0) {
        p2StartDmaPacket(channel);
    }
}

/* The DMAC handler of channel 0 (VIF0): the transfer of the active packet has ended. */
int p2Vif0DmaHandler(int channel) {
    p2DmaPacket *packet = p2DmaActivePacket[P2_DMA_VIF0];
    if (packet != 0) {
        p2DmaWatchFlags.busy &= ~P2_WATCH_DMA_VIF0;
        p2DmaWatchFlags.seen &= ~P2_WATCH_DMA_VIF0;
        p2CompleteDmaPacket(channel, packet);
    }
    asm { sync }
    asm { ei }
    return 0;
}

/* The hardware counter of p2ReadClock has 16 bits; an interrupt counts its overflows. Read between the two, the time is one
 * round behind. */
#define P2_CLOCK_ROUND 0x10000

/* Adds the clock ticks from start to end to total. */
static inline void p2AddDmaTime(long long *total, unsigned long long *start, unsigned long long *end) {
    if (*end < *start) {
        *total += *end + P2_CLOCK_ROUND - *start;
    }
    if (*end > *start) {
        *total += *end - *start;
    }
}

/* The same for the time VIF1 and GIF transfer at once: `start` is when the second of them began, 0 when they do not overlap. */
static inline void p2AddDmaOverlapTime(long long *total, unsigned long long *start, unsigned long long *end) {
    if (*start != 0 && *end < *start) {
        *total += *end + P2_CLOCK_ROUND - *start;
    }
    if (*start != 0 && *end > *start) {
        *total += *end - *start;
    }
}

/* The DMAC handler of channel 1 (VIF1): adds the transfer's time to the statistics, ends the
 * packet and lets a waiting GIF packet start. */
int p2Vif1DmaHandler(int channel) {
    p2DmaPacket *packet = p2DmaActivePacket[P2_DMA_VIF1];
    if (packet != 0) {
        p2DmaWatchFlags.busy &= ~P2_WATCH_DMA_VIF1;
        p2DmaWatchFlags.seen &= ~P2_WATCH_DMA_VIF1;
        p2ReadClock(&p2Vif1DmaEndTime);
        p2AddDmaTime(&p2StatVif1DmaTime, (unsigned long long *)&p2Vif1DmaStartTime,
                     (unsigned long long *)&p2Vif1DmaEndTime);
        p2AddDmaOverlapTime(&p2StatDmaOverlapTime, (unsigned long long *)&p2DmaOverlapStartTime,
                            (unsigned long long *)&p2Vif1DmaEndTime);
        p2CompleteDmaPacket(channel, packet);
        p2TryStartDmaPacket(P2_DMA_GIF);
    }
    asm { sync }
    asm { ei }
    return 0;
}

/* The DMAC handler of channel 2 (GIF), the same for the GIF side. */
int p2GifDmaHandler(int channel) {
    p2DmaPacket *packet = p2DmaActivePacket[P2_DMA_GIF];
    if (packet != 0) {
        p2DmaWatchFlags.busy &= ~P2_WATCH_DMA_GIF;
        p2DmaWatchFlags.seen &= ~P2_WATCH_DMA_GIF;
        p2ReadClock(&p2GifDmaEndTime);
        p2AddDmaTime(&p2StatGifDmaTime, (unsigned long long *)&p2GifDmaStartTime,
                     (unsigned long long *)&p2GifDmaEndTime);
        p2AddDmaOverlapTime(&p2StatDmaOverlapTime, (unsigned long long *)&p2DmaOverlapStartTime,
                            (unsigned long long *)&p2GifDmaEndTime);
        p2CompleteDmaPacket(channel, packet);
        p2TryStartDmaPacket(P2_DMA_VIF1);
    }
    asm { sync }
    asm { ei }
    return 0;
}

/* Gives a packet its chain buffer: size quadwords from the driver heap, 128-byte aligned and reached
 * through the uncached-accelerated segment, with reserve quadwords kept back below the end. */
void p2InitDmaPacket(p2DmaPacket *packet, int size, int reserve, int softLimit) {
    packet->memory = Memory_AllocateAligned16(size * sizeof(p2PacketQuad) + 127, kIGMemoryPoolHandleDMAID);
    packet->chain = (char *)((((unsigned int)packet->memory + 127) & ~127) | EE_UNCACHED_ACCELERATED);
    packet->cursor = packet->chain;
    packet->end = packet->chain + size * 16 - 16;
    packet->limit = packet->end - reserve * 16;
    packet->softLimit = packet->chain + softLimit * 16;
    packet->sequence = 0;
    packet->predicates = 0;
    packet->completions = 0;
    packet->ready = 0;
    packet->blockHead = 0;
    packet->storeImage = 0;
    packet->finishPredicate = 0;
    packet->restartProgram = 0;
    packet->signalWait = 0;
    packet->storeImageTarget.qwc = 0;
    packet->storeImageTarget.addr = 0;
    packet->waitSequence = -1;
    ((p2DmaTag *)packet->chain)->id = P2_DMA_TAG_END;
    ((p2DmaTag *)packet->chain)->qwc = 0;
}

/* Sets up one channel's packet ring and installs its DMAC handler. */
void p2InitDmaChannel(int channel) {
    if (p2DmaPacketCount[channel] == -1) {
        p2DmaPacketCount[channel] = P2_DEFAULT_PACKET_COUNT;
    }
    p2DmaFreePackets[channel] = -1;
    p2DmaCurrentPacket[channel] = 0;
    p2DmaLastPacket[channel] = 0;
    p2GrowPool(channel, &p2DmaCurrentPacket[channel]);
    p2DmaCompletedSequence[channel] = -1;
    p2DmaStartedSequence[channel] = -1;
    p2DmaWaitSequence[channel] = 0;
    p2DmaActivePacket[channel] = p2DmaCurrentPacket[channel];
    p2DmaChannelIdle[channel] = 1;
    if (channel == P2_DMA_VIF1) {
        p2DmaHandlerIds[channel] = AddDmacHandler(channel, p2Vif1DmaHandler, 0);
    } else if (channel == P2_DMA_GIF) {
        p2DmaHandlerIds[channel] = AddDmacHandler(channel, p2GifDmaHandler, 0);
    } else if (channel == P2_DMA_VIF0) {
        p2DmaHandlerIds[channel] = AddDmacHandler(channel, p2Vif0DmaHandler, 0);
    }
    EnableDmac(channel);
}

/* A packet's size where nobody has chosen one, and what is kept back at its end, in quadwords. */
#define P2_VIF0_PACKET_SIZE 256
#define P2_VIF1_PACKET_SIZE 2048
#define P2_GIF_PACKET_SIZE 256
#define P2_VIF0_PACKET_RESERVE 64
#define P2_VIF1_PACKET_RESERVE 320
#define P2_GIF_PACKET_RESERVE 96

/* The signals p2DmaWaitSema can hold. */
#define P2_DMA_WAIT_SIGNALS 50

/* Creates the wait semaphores, sets the packet sizes and brings up VIF1, GIF and (when it has packets)
 * VIF0, then enables the DMAC. The fourth word of a semaphore's description, the number of threads that wait, only means
 * something when the kernel fills it in. */
void p2InitDmaChannels(void) {
    struct SemaParam wait = { 0, P2_DMA_WAIT_SIGNALS, 1, 3, 0, 0 };     /* a wait for what has been sent (p2DmaWaitSema) */
    struct SemaParam freePacket = { 0, 1, 0, 3, 0, 0 };                 /* a wait for a packet to write into */

    if (p2FirstOpen != 0) {
        p2DmaWaitSema = CreateSema(&wait);
        p2DmaFreePacketSema[P2_DMA_VIF0] = 0;
        p2DmaFreePacketSema[P2_DMA_VIF1] = CreateSema(&freePacket);
        p2DmaFreePacketSema[P2_DMA_GIF] = CreateSema(&freePacket);
    }
    p2DmaPacketSizes[P2_DMA_VIF0].reserve = P2_VIF0_PACKET_RESERVE;
    p2DmaPacketSizes[P2_DMA_VIF1].reserve = P2_VIF1_PACKET_RESERVE;
    p2DmaPacketSizes[P2_DMA_GIF].reserve = P2_GIF_PACKET_RESERVE;
    p2StoreImagePending = 0;
    p2DmaWaitingForPacket[P2_DMA_VIF0] = 0;
    p2DmaWaitingForPacket[P2_DMA_VIF1] = 0;
    p2DmaWaitingForPacket[P2_DMA_GIF] = 0;
    if (p2DmaPacketSizes[P2_DMA_VIF0].size == -1) p2DmaPacketSizes[P2_DMA_VIF0].size = P2_VIF0_PACKET_SIZE;
    if (p2DmaPacketSizes[P2_DMA_VIF1].size == -1) p2DmaPacketSizes[P2_DMA_VIF1].size = P2_VIF1_PACKET_SIZE;
    if (p2DmaPacketSizes[P2_DMA_GIF].size == -1) p2DmaPacketSizes[P2_DMA_GIF].size = P2_GIF_PACKET_SIZE;
    p2InitDmaPredicatePool();
    p2InitDmaCompletionPool();
    p2InitDmaChannel(P2_DMA_VIF1);
    p2InitDmaChannel(P2_DMA_GIF);
    if (p2DmaPacketSizes[P2_DMA_VIF0].size != 0 && p2DmaPacketCount[P2_DMA_VIF0] != 0) {
        p2InitDmaChannel(P2_DMA_VIF0);
    } else {
        p2DmaHandlerIds[P2_DMA_VIF0] = -1;
    }
    *D_CTRL = D_CTRL_DMAE;
}

void p2InitDmaPredicatePool(void) {
    p2DmaPredicatePool = 0;
    p2GrowPool(P2_POOL_DMA_PREDICATE, &p2DmaPredicatePool);
    if (p2FirstOpen != 0) {
        p2RegisterPredicateName(p2PreviousFinishFuncDonePredicate, "p2PreviousFinishFuncDonePredicate");
    }
}

void p2ReserveDmaPredicates(int count) {
    int i = 0;
    p2DmaPredicate *node = p2DmaPredicatePool;
    for (; i < count; i++) {
        if (node == 0) {
            break;
        }
        node = node->next;
    }
    if (i != count) {
        p2GrowPool(P2_POOL_DMA_PREDICATE, &p2DmaPredicatePool);
    }
}

/* The status register's EIE and IE bits, both set: interrupts are on, so this is not a handler. */
static inline unsigned int p2InterruptsEnabled(void) {
    unsigned int status;
    __asm__("mfc0 %0, $12\n\tsrl $6, %0, 16\n\tand %0, %0, $6" : "=r"(status) : : "$6");
    return status & 1;
}

void p2AddDmaPredicate(int channel, int (*predicate)(long long), long long arg) {
    p2DmaPacket *packet = p2DmaCurrentPacket[channel];
    p2DmaPredicate *node;
    if (p2DmaPredicatePool == 0) {
        p2GrowPool(P2_POOL_DMA_PREDICATE, &p2DmaPredicatePool);
    }
    if (p2InterruptsEnabled()) {
        DIntr();
        node = p2DmaPredicatePool;
        p2DmaPredicatePool = node->next;
        EIntr();
    } else {
        node = p2DmaPredicatePool;
        p2DmaPredicatePool = node->next;
    }
    node->test = predicate;
    node->arg = arg;
    node->next = packet->predicates;
    if (packet->predicates == 0) {
        packet->lastPredicate = node;
    }
    packet->predicates = node;
}

static void p2FreeDmaPredicates(int channel) {
    p2DmaPacket *packet = p2DmaActivePacket[channel];
    if (packet->predicates != 0) {
        packet->lastPredicate->next = p2DmaPredicatePool;
        p2DmaPredicatePool = packet->predicates;
        packet->predicates = 0;
    }
}

int p2DmaPredicatesSatisfied(int channel) {
    p2DmaPredicate *node = p2DmaActivePacket[channel]->predicates;
    int satisfied = 1;
    for (; node != 0; node = node->next) {
        satisfied &= node->test(node->arg) ? 1 : 0;
        if (!satisfied) {
            break;
        }
    }
    return satisfied;
}

void p2InitDmaCompletionPool(void) {
    p2DmaCompletionPool = 0;
    p2GrowPool(P2_POOL_DMA_COMPLETION, &p2DmaCompletionPool);
}

void p2ReserveDmaCompletions(int count) {
    int i = 0;
    p2DmaCompletion *node = p2DmaCompletionPool;
    for (; i < count; i++) {
        if (node == 0) {
            break;
        }
        node = node->next;
    }
    if (i != count) {
        p2GrowPool(P2_POOL_DMA_COMPLETION, &p2DmaCompletionPool);
    }
}

void p2AddDmaCompletion(int channel, void (*func)(void *), void *arg) {
    p2DmaPacket *packet = p2DmaCurrentPacket[channel];
    p2DmaCompletion *node;
    if (p2DmaCompletionPool == 0) {
        p2GrowPool(P2_POOL_DMA_COMPLETION, &p2DmaCompletionPool);
    }
    if (p2InterruptsEnabled()) {
        DIntr();
        node = p2DmaCompletionPool;
        p2DmaCompletionPool = node->next;
        EIntr();
    } else {
        node = p2DmaCompletionPool;
        p2DmaCompletionPool = node->next;
    }
    node->func = func;
    node->arg = arg;
    node->next = packet->completions;
    packet->completions = node;
}

void p2FreeDmaCompletions(int channel) {
    p2DmaPacket *packet = p2DmaActivePacket[channel];
    p2DmaCompletion *node = packet->completions;
    while (node != 0) {
        p2DmaCompletion *next = node->next;
        node->next = p2DmaCompletionPool;
        p2DmaCompletionPool = node;
        node = next;
    }
    packet->completions = 0;
}

/* Starts the transfer of a channel's active packet. */
void p2StartDmaPacket(int channel) {
    p2DmaPacket *packet = p2DmaActivePacket[channel];

    p2FreeDmaPredicates(channel);
    p2DmaChannelIdle[channel] = 0;
    if (packet->finishPredicate) {
        p2PreviousFinishFuncDone = 0;
        packet->finishPredicate = 0;
    }
    packet->restartProgram = 0;
    packet->ready = 0;
    if (packet->storeImage) {
        p2StoreImagePending = 1;
    }
    p2DmaStartedSequence[channel] = packet->sequence;
    asm { sync }
    switch (channel) {
    case P2_DMA_VIF0:
        p2DmaWatchFlags.busy |= P2_WATCH_DMA_VIF0;
        P2_IN_ORDER(
            *D0_QWC = 0;
            *D0_TADR = (unsigned int)packet->chain & EE_PHYSICAL_ADDRESS;
            *D0_CHCR = CHCR_DIR | CHCR_CHAIN | CHCR_TIE | CHCR_STR;
        )
        break;
    case P2_DMA_VIF1:
        p2DmaWatchFlags.busy |= P2_WATCH_DMA_VIF1;
        p2ReadClock(&p2Vif1DmaStartTime);
        if (p2DmaChannelIdle[P2_DMA_VIF1] == 0 && p2DmaChannelIdle[P2_DMA_GIF] == 0) {
            p2DmaOverlapStartTime = p2Vif1DmaStartTime;
        }
        P2_IN_ORDER(
            *D1_QWC = 0;
            *D1_TADR = (unsigned int)packet->chain & EE_PHYSICAL_ADDRESS;
            *D1_CHCR = CHCR_DIR | CHCR_CHAIN | CHCR_TIE | CHCR_STR;
        )
        break;
    case P2_DMA_GIF:
        p2DmaWatchFlags.busy |= P2_WATCH_DMA_GIF;
        p2ReadClock(&p2GifDmaStartTime);
        if (p2DmaChannelIdle[P2_DMA_VIF1] == 0 && p2DmaChannelIdle[P2_DMA_GIF] == 0) {
            p2DmaOverlapStartTime = p2GifDmaStartTime;
        }
        P2_IN_ORDER(
            *D2_QWC = 0;
            *D2_TADR = (unsigned int)packet->chain & EE_PHYSICAL_ADDRESS;
            *D2_CHCR = CHCR_DIR | CHCR_CHAIN | CHCR_TIE | CHCR_STR;
        )
        break;
    }
}

void p2TryStartDmaPacket(int channel) {
    p2DmaPacket *packet = p2DmaActivePacket[channel];
    if (p2DmaChannelIdle[channel] != 0 && packet->ready && p2DmaPredicatesSatisfied(channel) != 0 &&
        p2StoreImagePending == 0) {
        p2StartDmaPacket(channel);
    }
}

int p2PreviousFinishFuncDonePredicate(long long arg) {
    return p2PreviousFinishFuncDone;
}

long long p2AddPreviousFinishFuncPredicate(void) {
    p2DmaPacket *packet = p2DmaCurrentPacket[P2_DMA_VIF1];
    if (p2HasFinishPredicate(packet) != 1) {
        packet->finishPredicate = 1;
        p2AddDmaPredicate(P2_DMA_VIF1, p2PreviousFinishFuncDonePredicate, 0);
    }
    return packet->sequence;
}

void p2RegisterPredicateName(int (*predicate)(long long), const char *name) {
    int i;
    for (i = 0; i < P2_PREDICATE_NAME_COUNT && p2PredicateNames[i].predicate != 0; i++) {
    }
    p2PredicateNames[i].predicate = predicate;
    p2PredicateNames[i].name = name;
}

int textureDeferredPredicate(long long sequence) {
    return p2DmaCompletedSequence[P2_DMA_VIF1] >= sequence;
}

int textureLoadedPredicate(long long sequence) {
    return p2DmaCompletedSequence[P2_DMA_GIF] >= sequence;
}

/* Whether a packet that is closed still waits for its turn: the channel is at an earlier one, and that one is closed too. */
int p2DmaPacketQueued(int channel, p2DmaPacket *packet) {
    p2DmaPacket *active = p2DmaActivePacket[channel];
    int queued = 0;
    if (active != 0 && packet != 0 && p2DmaCurrentPacket[channel] != active && packet != active) {
        queued = 1;
    }
    return queued;
}

int p2DmaSequenceLastCompleted(int channel, long long sequence) {
    return sequence == p2DmaCompletedSequence[channel];
}

void p2SignalDmaWait(int unused) {
    p2WakeFromHandler(p2DmaWaitSema);
}

long long p2GetVif1WaitSequence(void) {
    p2DmaPacket *packet = p2DmaCurrentPacket[P2_DMA_VIF1];
    long long sequence = packet->sequence;
    if (packet->cursor == packet->chain) {
        packet = p2DmaLastPacket[P2_DMA_VIF1];
        sequence = packet->sequence;
    }
    packet->signalWait = 1;
    return sequence;
}

void p2WaitDmaSequence(int channel, long long sequence) {
    DIntr();
    int wait = 0;
    if (p2DmaCompletedSequence[channel] < sequence) {
        wait = 1;
        p2DmaWaitSequence[channel] = sequence;
    }
    EIntr();
    if (wait) {
        DIntr();
        p2DmaWatchFlags.busy |= P2_WATCH_DMA_FINISH_SEQUENCE;
        EIntr();
        p2FlushVif1Packet();
        const long long *completed = p2DmaCompletedSequence;
        while (sequence > completed[channel]) {
            long long start;
            long long end;
            p2ReadClock(&start);
            p2BlockOnSema(p2DmaWaitSema);
            p2ReadClock(&end);
            p2WaitTimes[P2_WAIT_DMA] += (int)(end - start);
        }
        DIntr();
        p2DmaWatchFlags.busy &= ~P2_WATCH_DMA_FINISH_SEQUENCE;
        p2DmaWatchFlags.seen &= ~P2_WATCH_DMA_FINISH_SEQUENCE;
        EIntr();
        p2DmaWaitSequence[channel] = 0;
    }
}

int p2DmaSequenceDone(int channel, long long sequence) {
    return p2DmaCompletedSequence[channel] >= sequence;
}

void p2ShutdownDmaChannels(void) {
    int channel;
    p2DmaPacket *head;
    FlushCache(0);
    channel = 0;
    do {
        p2ResetDmaPacketCount(channel);
        p2DmaPacketCount[channel] = -1;
        p2DmaFreePackets[channel] = -1;
        p2DmaPacket **current = &p2DmaCurrentPacket[channel];
        p2DmaPacket *packet = *current;
        do {
            Memory_FreeToSelector(packet->memory, kIGMemoryPoolHandleDMAID);
            packet->memory = 0;
            if (packet->predicates == 0 && channel == P2_DMA_GIF) p2FreeDmaPredicates(channel);
            packet = packet->next;
            head = *current;
        } while (packet != head);
        while (!head->blockHead) head = head->next;
        packet = head->next;
        p2DmaPacket *keep = head;
        do {
            if (keep != 0 && keep->blockHead && !packet->blockHead) keep->next = packet->next;
            else if (keep != 0 && keep->blockHead && packet->blockHead) keep = packet;
            packet = packet->next;
        } while (packet != head);
        do {
            p2DmaPacket *block = packet;
            packet = packet->next;
            Memory_FreeToSelector(block, kIGMemoryPoolHandleDMAID);
        } while (packet != head);
        *current = 0;
        p2DmaCompletedSequence[channel] = -1;
        p2DmaStartedSequence[channel] = -1;
        p2DmaWaitSequence[channel] = 0;
        p2DmaChannelIdle[channel] = 1;
        p2DmaActivePacket[channel] = 0;
        channel++;
    } while (channel <= P2_DMA_GIF);
}

/* Waits until the channels D_PCR names have ended: that is the condition bc0f tests. */
static void p2WaitDmaCondition(void)
{
    asm {
    wait:
        nop
        nop
        nop
        nop
        nop
        bc0f    wait
        nop
    }
}

#define GIF_STAT ((volatile unsigned int *)0x10003020)
#define VIF1_STAT ((volatile unsigned int *)0x10003c00)
#define VIF1_FIFO ((unsigned __int128 *)0x10005000)
#define D1_MADR ((unsigned int *)0x10009010)
#define D_STAT ((unsigned int *)0x1000e010)
#define D_PCR ((unsigned int *)0x1000e020)

/* GIF_STAT when nothing is on its way: no path busy or waiting and the FIFO empty. The two bits that are set say that
 * PATH3 is masked by VIF1 and gives way to the others between its packets, as the renderer has it. */
#define GIF_STAT_IDLE_MASK 0x1F001FE6
#define GIF_STAT_IDLE 6
/* VIF1_STAT: the quadwords in the FIFO, and the bit that turns it round to read from the GS */
#define VIF1_STAT_FQC ((*VIF1_STAT >> 24) & 0x1F)
#define VIF1_STAT_FDR 0x800000

#define P2_STORE_IMAGE_TIMEOUT 100000
/* What one DMA transfer can count, and what is left of a number of quadwords when only whole eights are taken. */
#define P2_STORE_IMAGE_MAX_QWC 0xFFFF
#define P2_STORE_IMAGE_EIGHTS 0xFFF8
#define P2_STORE_IMAGE_EIGHT 8

/* Reads back the GS transfer a packet queued. VIF1 and the bus are turned round, so that the GS writes to memory, and
 * turned back at the end. DMA channel 1 moves the image in whole eights of quadwords, in up to three pieces, as it counts
 * no more than 65,535 at once; the processor takes the quadwords left over from the VIF1 FIFO by hand. It runs both in
 * and outside an interrupt handler, which take different kernel calls: `interrupts` is whether they are allowed now.
 * A bug of the original: when the second piece is under 16 quadwords, `remaining` leaves `third` out. So the last quadwords
 * of an image of up to 65,535 are never read, unless their number is a multiple of eight. */
void p2StoreImage(p2DmaPacket *packet) {
    unsigned int status;
    p2StoreImageTarget *target;
    unsigned __int128 *fifo = VIF1_FIFO;
    unsigned __int128 *dest;

    __asm__ volatile("mfc0 %0, $12\n\tsrl $6, %0, 16\n\tand %0, %0, $6" : "=r"(status) : : "$6");
    char interrupts = status & 1;
    int timeout = 0;
    target = &packet->storeImageTarget;
    *D_PCR = 1 << P2_DMA_VIF1;
    /* the GS must be done with everything before */
    while ((*GIF_STAT & GIF_STAT_IDLE_MASK) != GIF_STAT_IDLE) {
        if (++timeout >= P2_STORE_IMAGE_TIMEOUT) {
            p2DebugBreak();
            break;
        }
    }
    if (interrupts) {
        DisableDmac(P2_DMA_VIF1);
    } else {
        iDisableDmac(P2_DMA_VIF1);
    }
    *VIF1_STAT = VIF1_STAT_FDR;
    p2GsBusdir = 1;
    p2writeGSPrivRegister(GSPRIV_BUSDIR);
    if (interrupts) {
        FlushCache(0);
    } else {
        iFlushCache(0);
    }
    unsigned int remaining = target->qwc;
    if (remaining >= P2_STORE_IMAGE_EIGHT) {
        remaining = remaining < P2_STORE_IMAGE_MAX_QWC ? remaining : P2_STORE_IMAGE_MAX_QWC;
        int first = remaining & P2_STORE_IMAGE_EIGHTS;
        unsigned int size = target->qwc - first;
        size = size < P2_STORE_IMAGE_MAX_QWC ? size : P2_STORE_IMAGE_MAX_QWC;
        int second = size & P2_STORE_IMAGE_EIGHTS;
        int third = target->qwc - (first + second);
        P2_IN_ORDER(
            *D1_QWC = first;
            *D1_MADR = target->addr & EE_PHYSICAL_ADDRESS;
            *D1_CHCR = CHCR_STR;
        )
        asm { sync }
        asm { sync.p }
        p2WaitDmaCondition();
        if (second >= 2 * P2_STORE_IMAGE_EIGHT) {
            P2_IN_ORDER(
                *D_STAT = 1 << P2_DMA_VIF1;
                *D1_QWC = second & P2_STORE_IMAGE_EIGHTS;
                *D1_CHCR = CHCR_STR;
            )
            asm { sync }
            asm { sync.p }
            p2WaitDmaCondition();
            if (third >= 2 * P2_STORE_IMAGE_EIGHT) {
                P2_IN_ORDER(
                    *D_STAT = 1 << P2_DMA_VIF1;
                    *D1_QWC = third & P2_STORE_IMAGE_EIGHTS;
                    *D1_CHCR = CHCR_STR;
                )
                asm { sync }
                asm { sync.p }
                p2WaitDmaCondition();
                remaining = target->qwc - (first + second + third);
            } else {
                remaining = target->qwc - (first + second);
            }
        } else {
            remaining = second;
        }
        dest = (unsigned __int128 *)*D1_MADR;
    } else {
        dest = (unsigned __int128 *)target->addr;
    }
    while (remaining != 0) {
        int polls;

        /* wait for a quadword, take it, and wait until the FIFO holds no more than is left */

        for (polls = 0; VIF1_STAT_FQC == 0; ) {
            if (++polls == P2_STORE_IMAGE_TIMEOUT) {
                p2DebugBreak();
                break;
            }
        }
        remaining--;
        *dest++ = *fifo;
        for (polls = 0; VIF1_STAT_FQC > remaining; ) {
            if (++polls == P2_STORE_IMAGE_TIMEOUT) {
                p2DebugBreak();
                break;
            }
        }
    }
    *VIF1_STAT = 0;
    p2GsBusdir = 0;
    p2writeGSPrivRegister(GSPRIV_BUSDIR);
    *D_PCR = 0;
    if (target->qwc >= P2_STORE_IMAGE_EIGHT) {
        *D_STAT = 1 << P2_DMA_VIF1;
    }
    if (interrupts) {
        EnableDmac(P2_DMA_VIF1);
    } else {
        iEnableDmac(P2_DMA_VIF1);
        p2StoreImagePending = 0;
        packet->storeImage = 0;
    }
}
