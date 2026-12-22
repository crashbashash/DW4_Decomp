#ifndef DW4_P2_P2WATCHDOG_H
#define DW4_P2_P2WATCHDOG_H

#include "dw4/p2/p2dma.h"

#ifdef __cplusplus
extern "C" {
#endif

/* The waits p2DmaWatchFlags tells apart, by the names the watchdog prints. */
enum p2WatchFlag {
    P2_WATCH_PACKET_BUFFER = 0x1,
    P2_WATCH_DMA_FINISH_SEQUENCE = 0x2,
    P2_WATCH_SWAPBUFFERS = 0x4,
    P2_WATCH_FINISH_SEQUENCE = 0x8,
    P2_WATCH_TEXTURE_UNBIND = 0x10,
    P2_WATCH_DMA_VIF0 = 0x20,
    P2_WATCH_DMA_VIF1 = 0x40,
    P2_WATCH_DMA_GIF = 0x80,
    P2_WATCH_VSYNC = 0x100,
    P2_WATCH_VU0_UCODE_LOAD = 0x200,
    P2_WATCH_VU0_LOCK = 0x400
};

extern int p2WatchdogThread;
/* reset by p2SubmitDmaPacket on every packet while the watchdog thread counts it up to 60 */
extern volatile int p2WatchdogTicks;
/* written by thread code and the DMAC handlers while the watchdog thread reads it */
extern volatile p2DmaWatch p2DmaWatchFlags;
void p2StartWatchdog(void);

#ifdef __cplusplus
}
#endif

#endif
