/* sceGsResetPath.c - sceGsResetPath: resets VIF1, VU1 and the GIF, the way from memory to the GS (libgraph.a). */
#include "dw4/sony/libgraph.h"

typedef int quadword __attribute__((mode(TI)));

#define VIF1_FBRST (*(volatile unsigned int *)0x10003c10)
#define VIF1_ERR (*(volatile unsigned int *)0x10003c20)
#define VIF1_FIFO (*(volatile quadword *)0x10005000)
#define GIF_CTRL (*(volatile unsigned int *)0x10003000)
#define VIF_FBRST_RST 1
#define VIF_ERR_ME0 2 /* no stall on a DMA tag mismatch */
#define GIF_CTRL_RST 1

/* VIF codes that set VIF1's registers to their defaults */
static unsigned int init_vif_regs[8] = {
    0x01000404, /* STCYCL: write 4, skip none of 4 */
    0x20000000, 0, /* STMASK 0 */
    0x05000000, /* STMOD: no addition */
    0x06000000, /* MSKPATH3: not masked */
    0x03000000, /* BASE 0 */
    0x02000000, /* OFFSET 0 */
    0x04000000, /* ITOP 0 */
};

void sceGsResetPath(void)
{
    unsigned int status = 0;

    VIF1_FBRST = VIF_FBRST_RST;
    VIF1_ERR = VIF_ERR_ME0;
    __asm__("sync.l");
    /* reset VU1: bit 9 of FBRST */
    __asm__("cfc2 %0, $vi28\n"
            "ori  %0, %0, 0x0200\n"
            "ctc2 %0, $vi28\n"
            "sync.p\n"
            : : "r"(status));
    VIF1_FIFO = *(quadword *)&init_vif_regs[0];
    VIF1_FIFO = *(quadword *)&init_vif_regs[4];
    GIF_CTRL = GIF_CTRL_RST;
}
