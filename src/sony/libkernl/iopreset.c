/* iopreset.c - resetting and rebooting the IOP over SIF, and waiting until it is up again. */
#include "dw4/sony/sif.h"
#include "dw4/sony/sifdev.h"
#include "dw4/sony/libkernl.h"

#define RESET_ARG_MAX 80
/* the boot ROM's module that loads the IOP image named after it */
#define UDNL "rom0:UDNL "

/* SIF_CMD_RESET: the arguments the IOP reboots with */
typedef struct {
    sceSifCmdHdr hdr;
    int size;
    int mode;
    char arg[RESET_ARG_MAX];
} __attribute__((aligned(8))) SifResetPacket;

void sceSifStopDma(void);

static SifResetPacket rdata __attribute__((aligned(64)));

int sceSifResetIop(const char *arg, int mode)
{
    sceSifDmaData dma;
    unsigned int dest;
    int i;
    sceSifExecNotifyHandler(0, 0);
    sceSifExecNotifyHandler(1, 0);
    sceSifStopDma();
    dest = sceSifGetReg(SIF_SYSREG_SUBADDR);
    rdata.mode = mode;
    for (i = 0; arg[i] != 0; i++) {
        rdata.arg[i] = arg[i];
    }
    rdata.hdr.dest = 0;
    rdata.hdr.dsize = 0;
    rdata.hdr.psize = sizeof(SifResetPacket);
    rdata.size = i;
    rdata.hdr.cid = SIF_CMD_RESET;
    dma.data = (unsigned int)&rdata;
    dma.addr = dest;
    dma.size = sizeof(SifResetPacket);
    dma.mode = SIF_DMA_ERT | SIF_DMA_INT_O;
    sceSifWriteBackDCache(&rdata, sizeof(SifResetPacket));
    sceSifSetReg(SIF_REG_SMFLAG, SIF_STAT_BOOTEND);
    if (sceSifSetDma(&dma, 1) != 0) {
        sceSifSetReg(SIF_REG_SMFLAG, SIF_STAT_SIFINIT);
        sceSifSetReg(SIF_REG_SMFLAG, SIF_STAT_CMDINIT);
        sceSifSetReg(SIF_SYSREG_RPCINIT, 0);
        sceSifSetReg(SIF_SYSREG_SUBADDR, 0);
        return 1;
    }
    return 0;
}

int sceSifIsAliveIop(void)
{
    if (sceSifGetReg(SIF_REG_SMFLAG) & SIF_STAT_SIFINIT) {
        return 1;
    }
    return 0;
}

int sceSifSyncIop(void)
{
    if (!(sceSifGetReg(SIF_REG_SMFLAG) & SIF_STAT_BOOTEND)) {
        return 0;
    }
    sceResetttyinit();
    sceSifExecNotifyHandler(1, (void *)1);
    sceSifExecNotifyHandler(0, (void *)1);
    return 1;
}

/* Reboots the I/O processor with the image `arg` names. */
int sceSifRebootIop(const char *arg)
{
    char param[RESET_ARG_MAX];
    const char *udnl = UDNL;
    const char *end;
    char *out;
    for (end = arg; *end; end++);
    if ((unsigned int)(end + sizeof(UDNL) - arg) > RESET_ARG_MAX) {
        scePrintf("too long parameter '%s'\n", arg);
        return 0;
    }
    sceSifInitRpc(0);
    sceSifExitRpc();
    out = param;
    while (*udnl) *out++ = *udnl++;
    while (*arg) *out++ = *arg++;
    *out = 0;
    return sceSifResetIop(param, 0);
}
