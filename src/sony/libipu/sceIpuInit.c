/* sceIpuInit.c - sceIpuInit: resets the image processing unit and loads its tables with defaults (libipu.a). */
#include "dw4/sony/eeregs.h"
#include "dw4/sony/libipu.h"
#include "dw4/sony/libkernl.h"

typedef int quadword __attribute__((mode(TI)));

/* the top bit of IPU_CTRL is set while a command runs */
#define IPU_WAIT_IDLE() while ((int)IPU_CTRL < 0)
#define IPU_IN_FIFO (*(volatile quadword *)0x10007010)

static char __ps2_libinfo__[16] = "PsIIlibipu  2800";

/* MPEG's default quantiser matrices: the intra matrix in zigzag order, and two rows of the
 * non-intra matrix, whose rows are all alike */
static unsigned char iqval[80] __attribute__((aligned(16))) = {
    8, 16, 16, 19, 16, 19, 22, 22, 22, 22, 22, 22, 26, 24, 26, 27,
    27, 27, 26, 26, 26, 26, 27, 27, 27, 29, 29, 29, 34, 34, 34, 29,
    29, 29, 27, 27, 29, 29, 32, 32, 34, 34, 37, 38, 37, 35, 35, 34,
    35, 38, 38, 40, 40, 40, 48, 48, 46, 46, 56, 56, 58, 69, 69, 83,
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
};

/* 16-colour VQ palette, RGB555 */
static unsigned short vqval[16] __attribute__((aligned(16))) = {
    0x0000, 0x0421, 0x0842, 0x03e0, 0x1084, 0x14a5, 0x18c6, 0x1ce7,
    0x001f, 0x2529, 0x294a, 0x7c00, 0x318c, 0x35ad, 0x7fff, 0x39ce,
};

static void setD4_CHCR(unsigned int chcr)
{
    int intr = DIntr();

    D_ENABLEW = D_ENABLER | D_ENABLE_CPND;
    D4_CHCR = chcr;
    D_ENABLEW = D_ENABLER & ~D_ENABLE_CPND;
    if (intr) EIntr();
}

/* Resets the unit, empties its input and loads its tables: both quantiser matrices, the palette and the thresholds. */
void sceIpuInit(void)
{
    /* matching construct: set at once to iqval the function is a word shorter */
    quadword *rows = 0;

    /* the DMA channel into the unit is stopped, its direction set to from memory */
    setD4_CHCR(D_CHCR_DIR);
    IPU_CTRL = IPU_CTRL_RST;
    IPU_WAIT_IDLE();
    IPU_CMD = IPU_BCLR;
    IPU_WAIT_IDLE();

    /* eight rows of 8 numbers for each matrix, two rows to a quadword; the last quadword of iqval serves four times */
    rows = (quadword *)iqval;
    IPU_IN_FIFO = rows[0];
    IPU_IN_FIFO = rows[1];
    IPU_IN_FIFO = rows[2];
    IPU_IN_FIFO = rows[3];
    IPU_IN_FIFO = rows[4];
    IPU_IN_FIFO = rows[4];
    IPU_IN_FIFO = rows[4];
    IPU_IN_FIFO = rows[4];
    IPU_CMD = IPU_SETIQ_INTRA;
    IPU_WAIT_IDLE();
    IPU_CMD = IPU_SETIQ_NON_INTRA;
    IPU_WAIT_IDLE();

    /* the palette, then the thresholds of the conversion to RGB: 0 */
    IPU_IN_FIFO = ((quadword *)vqval)[0];
    IPU_IN_FIFO = ((quadword *)vqval)[1];
    IPU_CMD = IPU_SETVQ;
    IPU_WAIT_IDLE();
    IPU_CMD = IPU_SETTH;
    IPU_WAIT_IDLE();

    /* and once more from the start, now with the tables loaded */
    IPU_CTRL = IPU_CTRL_RST;
    IPU_WAIT_IDLE();
    IPU_CMD = IPU_BCLR;
    IPU_WAIT_IDLE();
}
