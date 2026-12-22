#ifndef DW4_DMACHANNEL_H
#define DW4_DMACHANNEL_H

#include "dw4/p2/p2dma.h"

#ifdef __cplusplus
extern "C" {
#endif

extern p2DmaPacket *p2DmaCurrentPacket[P2_DMA_CHANNEL_COUNT];
extern p2DmaPacket *p2DmaLastPacket[P2_DMA_CHANNEL_COUNT];
/* Packets of each channel's ring free to fill. */
extern int p2DmaFreePackets[P2_DMA_CHANNEL_COUNT];
extern int p2DmaHandlerIds[P2_DMA_CHANNEL_COUNT];
extern p2DmaPredicate *p2DmaPredicatePool;
extern p2DmaCompletion *p2DmaCompletionPool;
/* Statistics: packets submitted per channel, those submitted before they filled, the time each
 * channel's transfers took and the time VIF1 and GIF transferred together. */
extern long long p2StatVif1DmaCount;
extern long long p2StatVif1PartialPackets;
extern long long p2StatVif1DmaTime;
extern long long p2StatGifDmaCount;
extern long long p2StatGifPartialPackets;
extern long long p2StatGifDmaTime;
extern long long p2StatDmaOverlapTime;
/* Statistics the visual context reports as VIF1 and GIF interrupt counts and DMA sizes (in
 * quadwords). No code in this build writes them. */
extern int p2StatVif1InterruptCount;
extern int p2StatGifInterruptCount;
extern long long p2StatVif1DmaQuadwords;
extern long long p2StatGifDmaQuadwords;
void p2AddDmaCompletion(int channel, void (*func)(void *), void *arg);
void p2AddDmaPredicate(int channel, int (*predicate)(long long), long long arg);
long long p2AddPreviousFinishFuncPredicate(void);
/* Whether the channel has finished the transfer `sequence`. */
int p2DmaSequenceDone(int channel, long long sequence);
/* Whether the packet waits in the channel's ring: submitted, not started. */
int p2DmaPacketQueued(int channel, p2DmaPacket *packet);
int p2DmaSequenceLastCompleted(int channel, long long sequence);
long long p2GetVif1WaitSequence(void);
void p2InitDmaChannels(void);
void p2RegisterPredicateName(int (*predicate)(long long), const char *name);
void p2ReserveDmaCompletions(int count);
void p2ReserveDmaPredicates(int count);
void p2ShutdownDmaChannels(void);
void p2TryStartDmaPacket(int channel);
void p2WaitDmaSequence(int channel, long long sequence);
int textureDeferredPredicate(long long sequence);
int textureLoadedPredicate(long long sequence);

/* Gives a packet its chain buffer: size quadwords, reserve of them kept back below the end. */
void p2InitDmaPacket(p2DmaPacket *packet, int size, int reserve, int softLimit);
/* Closes the current packet of `channel` and makes the next packet of its ring current. */
void p2SubmitDmaPacket(int channel);
/* Reads the GS transfer a VIF1 packet queued into its storeImageTarget; also a packet completion. */
void p2StoreImage(p2DmaPacket *packet);

#ifdef __cplusplus
}
#endif

#endif
