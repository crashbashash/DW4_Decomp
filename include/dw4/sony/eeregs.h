/* eeregs.h - the Emotion Engine's registers that Sony's libraries drive, under the names of the EE and GS User's
 * Manuals, with the bits those libraries use. */
#ifndef DW4_SONY_EEREGS_H
#define DW4_SONY_EEREGS_H

/* the same memory past the data cache, which the DMA controller and the IOP do not see */
#define UNCACHED(p) ((void *)((unsigned int)(p) | 0x20000000))
#define UNCACHED_WORD(p) (*(int *)UNCACHED(p))
/* an address as the DMA controller takes it: the segment bits gone, bit 31 set for the scratchpad */
#define DMA_ADDR(p) ((unsigned int)(p) & 0x0fffffff)
#define DMA_ADDR_SPR 0x80000000

/* COP0 Status */
#define GET_SR(status) __asm__ volatile("mfc0 %0, $12" : "=r"(status))
#define SR_IE 0x1
#define SR_EXL 0x2
#define SR_ERL 0x4
#define SR_EIE 0x10000

/* timers: Tn_MODE */
#define T2_COUNT (*(volatile unsigned int *)0x10001000)
#define T2_MODE (*(volatile unsigned int *)0x10001010)
#define T3_MODE (*(volatile int *)0x10001810)
#define T_MODE_CLKS 0x3U /* the clock: bus clock, /16, /256, HBLANK */
#define T_MODE_CUE 0x80U /* count */
#define T_MODE_CMPE 0x100U /* interrupt on compare */
#define T_MODE_OVFE 0x200U /* interrupt on overflow */
#define T_MODE_EQUF 0x400U /* compare reached; writing 1 clears it */
#define T_MODE_OVFF 0x800U /* overflowed; writing 1 clears it */

/* INTC: writing a cause's bit to INTC_STAT clears it */
#define INTC_STAT (*(volatile int *)0x1000f000)
enum { INTC_VBLANK_START = 2, INTC_TIM2 = 11 };

/* the serial port */
#define SIO_ISR (*(volatile int *)0x1000f130)
#define SIO_TXFIFO (*(volatile char *)0x1000f180)
#define SIO_ISR_TX_FULL 0x8000

/* the image processing unit */
#define IPU_CMD (*(volatile unsigned int *)0x10002000)
#define IPU_CMD64 (*(volatile long long *)0x10002000) /* a command's result; bit 63: still busy */
#define IPU_CTRL (*(volatile unsigned int *)0x10002010)
#define IPU_BP (*(volatile unsigned int *)0x10002020)
#define IPU_TOP64 (*(long long *)0x10002030) /* the next 32 bits; bit 63: not valid yet */
#define IPU_CTRL_IFC_FP_MASK 0xf0 /* quadwords in the output FIFO */
#define IPU_CTRL_ECD 0x4000 /* an error code was found */
#define IPU_CTRL_IDP_SHIFT 16 /* intra DC precision */
#define IPU_CTRL_AS_SHIFT 20 /* alternate scan */
#define IPU_CTRL_IVF_SHIFT 21 /* intra VLC format */
#define IPU_CTRL_QST_SHIFT 22 /* quantiser scale type */
#define IPU_CTRL_MP1_SHIFT 23 /* an MPEG-1 stream */
#define IPU_CTRL_PCT_SHIFT 24 /* picture coding type */
#define IPU_CTRL_RST 0x40000000
#define IPU_CTRL_BUSY 0x80000000
/* its commands, by the top four bits */
#define IPU_BCLR 0x00000000
#define IPU_BDEC 0x20000000
#define IPU_VDEC 0x30000000
#define IPU_FDEC 0x40000000
#define IPU_SETIQ_INTRA 0x50000000
#define IPU_SETIQ_NON_INTRA 0x58000000
#define IPU_SETVQ 0x60000000
#define IPU_CSC 0x70000000
#define IPU_SETTH 0x90000000

/* the DMA controller */
enum {
    DMAC_VIF0, DMAC_VIF1, DMAC_GIF, DMAC_IPU_FROM, DMAC_IPU_TO, DMAC_SIF0, DMAC_SIF1, DMAC_SIF2, DMAC_SPR_FROM,
    DMAC_SPR_TO, DMAC_CHANNELS
};
#define D3_CHCR (*(volatile unsigned int *)0x1000b000)
#define D3_MADR (*(volatile unsigned int *)0x1000b010)
#define D3_QWC (*(volatile unsigned int *)0x1000b020)
#define D4_CHCR (*(volatile unsigned int *)0x1000b400)
#define D4_MADR (*(volatile unsigned int *)0x1000b410)
#define D4_QWC (*(volatile unsigned int *)0x1000b420)
#define D4_TADR (*(volatile unsigned int *)0x1000b430)
#define D5_CHCR (*(volatile unsigned int *)0x1000c000)
#define D8_CHCR (*(volatile unsigned int *)0x1000d000)
#define D8_MADR (*(volatile unsigned int *)0x1000d010)
#define D8_QWC (*(volatile unsigned int *)0x1000d020)
#define D8_SADR (*(volatile unsigned int *)0x1000d080)
#define D9_CHCR (*(volatile unsigned int *)0x1000d400)
#define D9_MADR (*(volatile unsigned int *)0x1000d410)
#define D9_QWC (*(volatile unsigned int *)0x1000d420)
#define D9_TADR (*(volatile unsigned int *)0x1000d430)
#define D9_SADR (*(volatile unsigned int *)0x1000d480)
#define D_CHCR_DIR 0x1 /* from memory */
#define D_CHCR_MOD_CHAIN 0x4
#define D_CHCR_STR 0x100 /* start, and running */
#define D_CHCR_RUNNING(chcr) (((chcr) >> 8) & 1)
#define D_CTRL (*(volatile unsigned int *)0x1000e000)
#define D_STAT (*(volatile unsigned int *)0x1000e010) /* writing a channel's bit clears it */
#define D_PCR (*(volatile unsigned int *)0x1000e020)
#define D_SQWC (*(volatile unsigned int *)0x1000e030)
#define D_RBSR (*(volatile unsigned int *)0x1000e040)
#define D_RBOR (*(volatile unsigned int *)0x1000e050)
#define D_STADR (*(volatile unsigned int *)0x1000e060)
#define D_ENABLER (*(volatile unsigned int *)0x1000f520)
#define D_ENABLEW (*(volatile unsigned int *)0x1000f590)
#define D_CTRL_DMAE 0x1
#define D_CTRL_RELE 0x2 /* cycle stealing: the controller lets the processor on the bus now and then */
#define D_CTRL_MFD_SHIFT 2 /* the channel that drains the ring in memory */
#define D_CTRL_STS_SHIFT 4 /* the channel whose address the stall control watches */
#define D_CTRL_STD_SHIFT 6 /* the channel that waits for it */
#define D_CTRL_RCYC_SHIFT 8 /* how long it lets go: 8 cycles, doubled for each step */
#define D_ENABLE_CPND 0x10000 /* every channel held */
/* source-chain tags: the id in bits 28-30, the quadword count in the low half, the address above */
enum { DMA_TAG_REFE = 0, DMA_TAG_REF = 3 };

#endif
