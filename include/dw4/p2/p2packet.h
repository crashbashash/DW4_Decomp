/* p2packet.h - writing the current VIF1 packet. The types of what a packet holds are in p2dma.h. */
#ifndef DW4_P2_P2PACKET_H
#define DW4_P2_P2PACKET_H

#include "dw4/p2/dmaChannel.h"
#include "dw4/p2/p2core.h"
#include "dw4/p2/p2dma.h"
#include "dw4/p2/p2lighting.h"
#include "dw4/p2/renderState.h"

/* The tag at p; steps p past it. */
inline p2DmaTag *p2NextTag(unsigned int *&p) {
    p2DmaTag *tag = (p2DmaTag *)p;

    p += 4;
    return tag;
}

/* Hands the current VIF1 packet over when less than `room` bytes are left in it; the display list being recorded
 * grows by a block instead. */
inline void p2ReserveVif1(unsigned int room) {
    if (p2DmaCurrentPacket[P2_DMA_VIF1]->cursor + room >= p2DmaCurrentPacket[P2_DMA_VIF1]->limit) {
        if (p2DisplayListMode != 0) {
            p2GrowDisplayList();
        } else {
            p2SubmitDmaPacket(P2_DMA_VIF1);
        }
    }
}

/* The same when the packet of `channel` is full. */
inline void p2HandOverFullPacket(int channel) {
    if (p2DmaCurrentPacket[channel]->cursor >= p2DmaCurrentPacket[channel]->limit) {
        if (p2DisplayListMode != 0) {
            p2GrowDisplayList();
        } else {
            p2SubmitDmaPacket(channel);
        }
    }
}

/* Ends a write to the current VIF1 packet at p. */
inline void p2EndVif1Write(unsigned int *p) {
    p2DmaCurrentPacket[P2_DMA_VIF1]->cursor = (char *)p;
    p2ReserveVif1(0);
}

/* The VU1 address of the program that starts a light calculation: the full one while one is pending, which it
 * then no longer is. */
inline int p2TakeLightProgramAddress(void) {
    int address;

    switch (p2LightCalcPending) {
    case 0:
        address = p2CachedProgramAddresses[0];
        break;
    default:
        p2MatricesChanged = 0;
        p2LightCalcPending--;
        address = p2CachedProgramAddresses[1];
        break;
    }
    return address;
}

#endif
