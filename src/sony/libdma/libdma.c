/* libdma.c - the DMA controller: its channels and their environment (libdma.a libdma.o). The renderer sends its
 * lists with it. */
#include "dw4/sony/eeregs.h"
#include "dw4/sony/libdma.h"
#include "dw4/sony/libkernl.h"

/* Dn_CHCR's MOD and DIR fields */
enum { DMA_MOD_NORMAL, DMA_MOD_CHAIN, DMA_MOD_INTERLEAVE };
enum { DMA_DIR_TO_MEMORY, DMA_DIR_FROM_MEMORY };

unsigned int sceDmaPause(sceDmaChan *d);
int sceDmaPutEnv(sceDmaEnv *env);

static char __ps2_libinfo__[16] = "PsIIlibdma  2800";

static sceDmaChan *dch[DMAC_CHANNELS] = {
    (sceDmaChan *)0x10008000, /* DMAC_VIF0 */
    (sceDmaChan *)0x10009000, /* DMAC_VIF1 */
    (sceDmaChan *)0x1000a000, /* DMAC_GIF */
    (sceDmaChan *)0x1000b000, /* DMAC_IPU_FROM */
    (sceDmaChan *)0x1000b400, /* DMAC_IPU_TO */
    (sceDmaChan *)0x1000c000, /* DMAC_SIF0 */
    (sceDmaChan *)0x1000c400, /* DMAC_SIF1 */
    (sceDmaChan *)0x1000c800, /* DMAC_SIF2 */
    (sceDmaChan *)0x1000d000, /* DMAC_SPR_FROM */
    (sceDmaChan *)0x1000d400, /* DMAC_SPR_TO */
};

static sceDmaEnv sceDmaCurrentEnv;

/* polls before a wait takes too long */
#define DMA_TIMEOUT 0x1000000

/* Spins while the channel runs; when it takes too long, says so and pauses it. */
static void WaitDma(sceDmaChan *d)
{
    int polls = DMA_TIMEOUT;

    while (*(volatile unsigned int *)&d->chcr.word & D_CHCR_STR) {
        if (--polls < 0) {
            scePrintf("libdma: sync timeout\n");
            sceDmaPause(d);
        }
    }
}

/* Spins until the channel's address reaches addr. After `limit` polls, or with 0 after as many as WaitDma, it says so
 * and pauses the channel.
 * A bug of the original: it does not leave the loop then. A paused channel's address stands still, so it never returns,
 * and says so again on every turn. WaitDma is right: a pause ends what it waits for. */
static void WatchDma(sceDmaChan *d, unsigned int addr, int limit)
{
    int polls = limit ? limit : DMA_TIMEOUT;

    while (*(volatile unsigned int *)&d->madr < addr) {
        if (--polls < 0) {
            scePrintf("libdma: sync timeout\n");
            sceDmaPause(d);
        }
    }
}

/* Channels sceDmaReset clears: not SIF0..SIF2 (5..7), which the IOP side owns. */
static const int isclr[DMAC_CHANNELS] = {1, 1, 1, 1, 1, 0, 0, 0, 1, 1};
/* D_CTRL STS, STD and MFD field codes for a channel number. */
static const unsigned char ststbl[DMAC_CHANNELS] = {0, 0, 0, 3, 0, 1, 0, 0, 2, 0};
static const unsigned char stdtbl[DMAC_CHANNELS] = {0, 1, 2, 0, 0, 0, 3, 0, 0, 0};
static const unsigned char mfdtbl[DMAC_CHANNELS] = {0, 2, 3, 0, 0, 0, 0, 0, 0, 0};

/* An address for the controller, which writes the scratchpad (0x70000000) as bit 31. */
static unsigned int CheckAddress(unsigned int addr)
{
    if ((addr >> 28) == 7) {
        addr &= 0x0fffffff;
        addr |= DMA_ADDR_SPR;
    }
    return addr;
}

static void memclr(char *p, int size)
{
    while (size--) {
        *p++ = 0;
    }
}

sceDmaChan *sceDmaGetChan(unsigned int id)
{
    if (id < DMAC_CHANNELS) {
        return dch[id];
    }
    return 0;
}

int sceDmaReset(int enable)
{
    int was_enabled = D_CTRL & D_CTRL_DMAE;
    int i;
    sceDmaEnv env;

    for (i = 0; i < DMAC_CHANNELS; i++) {
        if (isclr[i]) {
            sceDmaChan *d = dch[i];

            d->chcr.word = 0;
            d->madr = d->tadr = 0;
            d->as0 = d->as1 = 0;
            d->sadr = 0;
        }
    }
    /* clear what is pending, then write back the enabled interrupts, which turns them off */
    D_STAT = 0xff1f;
    D_STAT = D_STAT & 0xff1f0000;
    memclr((char *)&env, sizeof(env));
    sceDmaPutEnv(&env);
    if (enable == 1) {
        D_CTRL = D_CTRL | D_CTRL_DMAE;
    }
    return was_enabled;
}

/* Puts the environment into the controller's registers and remembers it for sceDmaGetEnv. Returns 0, or -1 to -4 for a
 * channel or a release cycle that does not exist; the registers stay as they are then. */
int sceDmaPutEnv(sceDmaEnv *env)
{
    unsigned int ctrl, pcr, sqwc, rbor, rbsr;

    ctrl = D_CTRL;
    pcr = D_PCR;
    sqwc = D_SQWC;
    rbor = D_RBOR;
    rbsr = D_RBSR;
    if (env->sts >= DMAC_CHANNELS) {
        return -1;
    }
    if (env->std >= DMAC_CHANNELS) {
        return -2;
    }
    if (env->mfd >= DMAC_CHANNELS) {
        return -3;
    }
    if (env->rcycle >= 7) { /* 0: the bus is never released */
        return -4;
    }
    /* the stall control's source and drain and the drain of the memory ring, two bits each */
    ctrl = (ctrl & ~(3 << D_CTRL_STS_SHIFT)) | (ststbl[env->sts] << D_CTRL_STS_SHIFT);
    ctrl = (ctrl & ~(3 << D_CTRL_STD_SHIFT)) | (stdtbl[env->std] << D_CTRL_STD_SHIFT);
    ctrl = (ctrl & ~(3 << D_CTRL_MFD_SHIFT)) | (mfdtbl[env->mfd] << D_CTRL_MFD_SHIFT);
    if (env->rcycle) {
        ctrl |= D_CTRL_RELE;
        /* the field has a third bit, which this does not clear */
        ctrl = (ctrl & ~(3 << D_CTRL_RCYC_SHIFT)) | ((env->rcycle - 1) << D_CTRL_RCYC_SHIFT);
    } else {
        ctrl &= ~D_CTRL_RELE;
    }
    /* the channels that go first and those whose end the processor waits for; how many quadwords the interleaved
     * transfer takes and skips in turn; the ring in memory: its address and its size as a mask */
    pcr = (env->express << 16) | env->notify;
    sqwc = (env->tqwc << 16) | env->sqwc;
    rbor = (unsigned int)env->rbadr;
    rbsr = env->rbmsk;
    D_CTRL = ctrl;
    D_PCR = pcr;
    D_SQWC = sqwc;
    D_RBOR = rbor;
    D_RBSR = rbsr;
    sceDmaCurrentEnv = *env;
    return 0;
}

sceDmaEnv *sceDmaGetEnv(sceDmaEnv *env)
{
    *env = sceDmaCurrentEnv;
    return env;
}

unsigned int sceDmaPutStallAddr(unsigned int addr)
{
    unsigned int old = D_STADR;

    D_STADR = addr;
    return old;
}

/* The transfers below leave an address register alone that reads as all ones. None does: its lowest four bits are
 * always 0. */
#define ADDR_ALL_ONES 0xffffffff

/* Sends the chain that starts with the tag at `tag`. */
void sceDmaSend(sceDmaChan *d, void *tag)
{
    unsigned int addr = CheckAddress((unsigned int)tag);

    WaitDma(d);
    if (d->tadr != ADDR_ALL_ONES) {
        d->tadr = addr;
    }
    d->qwc = 0;
    d->chcr.f.MOD = DMA_MOD_CHAIN;
    d->chcr.f.DIR = DMA_DIR_FROM_MEMORY;
    d->chcr.f.STR = 1;
}

/* Sends `qwc` quadwords from `addr`. */
void sceDmaSendN(sceDmaChan *d, void *addr, int qwc)
{
    unsigned int madr = CheckAddress((unsigned int)addr);

    WaitDma(d);
    if (d->madr != ADDR_ALL_ONES) {
        d->madr = madr;
    }
    d->qwc = qwc;
    d->chcr.f.MOD = DMA_MOD_NORMAL;
    d->chcr.f.DIR = DMA_DIR_FROM_MEMORY;
    d->chcr.f.STR = 1;
}

/* Sends `qwc` quadwords in interleave mode, which D_SQWC sets: some sent, some skipped, in turn. */
void sceDmaSendI(sceDmaChan *d, void *addr, int qwc)
{
    unsigned int madr = CheckAddress((unsigned int)addr);

    WaitDma(d);
    if (d->madr != ADDR_ALL_ONES) {
        d->madr = madr;
    }
    d->qwc = qwc;
    d->chcr.f.MOD = DMA_MOD_INTERLEAVE;
    d->chcr.f.DIR = DMA_DIR_FROM_MEMORY;
    d->chcr.f.STR = 1;
}

/* Receives a chain: each destination tag arrives with the data. */
void sceDmaRecv(sceDmaChan *d)
{
    WaitDma(d);
    d->qwc = 0;
    d->chcr.f.MOD = DMA_MOD_CHAIN;
    d->chcr.f.DIR = DMA_DIR_TO_MEMORY;
    d->chcr.f.STR = 1;
}

/* Receives `qwc` quadwords to `addr`. */
void sceDmaRecvN(sceDmaChan *d, void *addr, int qwc)
{
    unsigned int madr = CheckAddress((unsigned int)addr);

    WaitDma(d);
    if (d->madr != ADDR_ALL_ONES) {
        d->madr = madr;
    }
    d->qwc = qwc;
    d->chcr.f.MOD = DMA_MOD_NORMAL;
    d->chcr.f.DIR = DMA_DIR_TO_MEMORY;
    d->chcr.f.STR = 1;
}

/* Receives `qwc` quadwords in interleave mode. */
void sceDmaRecvI(sceDmaChan *d, void *addr, int qwc)
{
    unsigned int madr = CheckAddress((unsigned int)addr);

    WaitDma(d);
    if (d->madr != ADDR_ALL_ONES) {
        d->madr = madr;
    }
    d->qwc = qwc;
    d->chcr.f.MOD = DMA_MOD_INTERLEAVE;
    d->chcr.f.DIR = DMA_DIR_TO_MEMORY;
    d->chcr.f.STR = 1;
}

/* mode 1 polls once: nonzero while the channel runs; otherwise waits for it. */
int sceDmaSync(sceDmaChan *d, int mode, int timeout)
{
    if (mode == 1) {
        return d->chcr.f.STR;
    }
    WaitDma(d);
    return 0;
}

/* Waits until the channel's address has reached `addr` (`limit`: see WatchDma) and returns 0. With mode 1 it does not
 * wait: it returns 1 while the address is still below `addr`, else 0. */
int sceDmaWatch(sceDmaChan *d, unsigned int addr, int mode, int limit)
{
    if (mode == 1) {
        return d->madr < addr;
    }
    WatchDma(d, addr, limit);
    return 0;
}

/* Stops the channel, with interrupts off and all channels held meanwhile; returns its control word for
 * sceDmaRestart. */
unsigned int sceDmaPause(sceDmaChan *d)
{
    int intr;
    unsigned int enable;
    unsigned int old;

    intr = DIntr();
    enable = D_ENABLER;
    if (!(enable & D_ENABLE_CPND)) {
        D_ENABLEW = enable | D_ENABLE_CPND;
    }
    D_CTRL; /* a read, so that the hold has reached the controller */
    old = *(volatile unsigned int *)&d->chcr.word;
    d->chcr.word = old & ~D_CHCR_STR;
    D_ENABLEW = enable;
    if (intr) {
        EIntr();
    }
    return old;
}

/* Writes back the control word sceDmaPause returned; the result is whether the channel was running. */
unsigned int sceDmaRestart(sceDmaChan *d, unsigned int stat)
{
    unsigned int old = d->chcr.word;

    d->chcr.word = stat;
    return (old >> 8) & 1; /* STR */
}
