/* libipu.c - pausing and resuming the image processing unit's DMA, and waiting for the unit (libipu.a libipu.o).
 * libmpeg uses them around its colour-space conversion. */
#include "dw4/sony/eeregs.h"
#include "dw4/sony/libipu.h"
#include "dw4/sony/libkernl.h"

static void setD3_CHCR(unsigned int chcr)
{
    int intr = DIntr();

    D_ENABLEW = D_ENABLER | D_ENABLE_CPND;
    D3_CHCR = chcr;
    D_ENABLEW = D_ENABLER & ~D_ENABLE_CPND;
    if (intr) EIntr();
}

static void setD4_CHCR(unsigned int chcr)
{
    int intr = DIntr();

    D_ENABLEW = D_ENABLER | D_ENABLE_CPND;
    D4_CHCR = chcr;
    D_ENABLEW = D_ENABLER & ~D_ENABLE_CPND;
    if (intr) EIntr();
}

void sceIpuStopDMA(sceIpuDmaEnv *env)
{
    setD4_CHCR(D_CHCR_DIR);
    env->d4madr = D4_MADR;
    env->d4tadr = D4_TADR;
    env->d4qwc = D4_QWC;
    env->d4chcr = D4_CHCR;
    while (IPU_CTRL & IPU_CTRL_IFC_FP_MASK);
    setD3_CHCR(0);
    env->d3madr = D3_MADR;
    env->d3qwc = D3_QWC;
    env->d3chcr = D3_CHCR;
    env->ipubp = IPU_BP;
    env->ipuctrl = IPU_CTRL;
}

/* Goes on where sceIpuStopDMA stopped. IPU_BP says how far the unit had read: the bit position in its present
 * quadword (bits 0 to 6) and the quadwords that waited behind it, in the input FIFO (bits 8 to 11) and in the
 * decoder (bits 16 and 17). Those are lost, so channel 4 sends them again, and the unit starts at the bit position
 * it had. */
void sceIpuRestartDMA(sceIpuDmaEnv *env)
{
    unsigned int bp = env->ipubp & 0x7f;
    unsigned int unread = ((env->ipubp >> 16) & 0x3) + ((env->ipubp >> 8) & 0xf);
    unsigned int madr = env->d4madr - (unread << 4);
    unsigned int qwc = env->d4qwc + unread;

    /* channel 3 takes the output, channel 4 brings the input; each only if it had something left */
    if (env->d3madr && env->d3qwc) {
        D3_MADR = env->d3madr;
        D3_QWC = env->d3qwc;
        setD3_CHCR(env->d3chcr | D_CHCR_STR);
    }
    while ((int)IPU_CTRL < 0); /* busy */
    IPU_CMD = bp; /* BCLR, command 0: empties the input FIFO and sets the bit position */
    while ((int)IPU_CTRL < 0);
    if (madr && qwc) {
        D4_MADR = madr;
        D4_TADR = env->d4tadr;
        D4_QWC = qwc;
        setD4_CHCR(env->d4chcr | D_CHCR_STR);
    }
}

int sceIpuSync(int mode, unsigned short timeout)
{
    int busy = 0;

    switch (mode) {
    case 0:
        while ((int)IPU_CTRL < 0);
        busy = 0;
        break;
    case 1:
        busy = IPU_CTRL >> 31;
        break;
    }
    return busy;
}
