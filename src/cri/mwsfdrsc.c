/* MWSFDRSC: while a server of Sofdec runs, the game's 16 KB of scratchpad are kept in one buffer and Sofdec's come from another.
 * MWSFSEE, at the end, is the seek module, empty in this build. */
#include <string.h>
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/sony/libdma.h"

#define MWSFD_SPR_SIZE 0x4000
#define MWSFD_SPR_ADDR 0x70000000
#define DMA_CH_FROM_SPR 8
#define DMA_CH_TO_SPR 9

/* Called with a player handle and the scratchpad-swap enable. */
typedef void (*MwsfdSprCbFn)(void *ply, int sprEnable);

static int mwsfd_enable = 1;
static MwsfdSprCbFn mwsfd_spr_cb = 0;
static int mwsfd_spr_swapped = 0;
static int mwsfd_spr_cpu_copy = 0;
static char mwsfd_spr_save_buf[MWSFD_SPR_SIZE];
static char mwsfd_spr_work_buf[MWSFD_SPR_SIZE];

void mwrsc_InitVal(void);
int MWSFD_GetUseSPR(void);
void mwrsc_WaitSprDmaEnd(void);
int MWSPR_SaveSprMem(int sprOfs, int size, void *dst);
int MWSPR_RestoreSprMem(void *src, int size, int sprOfs);
int MWSPR_SaveSprByCpu(int sprOfs, int size, void *dst);
int MWSPR_SaveSprByDma(int sprOfs, int size, void *dst);
int MWSPR_RestoreSprByCpu(void *src, int size, int sprOfs);
int MWSPR_RestoreSprByDma(void *src, int size, int sprOfs);
void MWDMA_WaitEnd(int id);

void MWSFD_InitRsc(void) {
    mwrsc_InitVal();
}

void MWSFD_FinishRsc(void) {
    mwrsc_InitVal();
}

void MWRSC_SaveRsc(void) {
    int enable = MWSFD_GetUseSPR();
    if (enable == 1 && mwsfd_spr_swapped != enable) {
        mwrsc_WaitSprDmaEnd();
        MWSPR_SaveSprMem(0, MWSFD_SPR_SIZE, mwsfd_spr_save_buf);
        MWDMA_WaitEnd(DMA_CH_FROM_SPR);
        MWSPR_RestoreSprMem(mwsfd_spr_work_buf, MWSFD_SPR_SIZE, 0);
        MWDMA_WaitEnd(DMA_CH_TO_SPR);
        mwsfd_spr_swapped = enable;
    }
}

void MWRSC_RestoreRsc(void) {
    if (MWSFD_GetUseSPR() == 1 && mwsfd_spr_swapped != 0) {
        mwrsc_WaitSprDmaEnd();
        MWSPR_SaveSprMem(0, MWSFD_SPR_SIZE, mwsfd_spr_work_buf);
        MWDMA_WaitEnd(DMA_CH_FROM_SPR);
        MWSPR_RestoreSprMem(mwsfd_spr_save_buf, MWSFD_SPR_SIZE, 0);
        MWDMA_WaitEnd(DMA_CH_TO_SPR);
        mwsfd_spr_swapped = 0;
    }
}

void MWSFD_SetUseSPR(int enable) {
    if (enable == 0) {
        mwsfd_enable = 0;
        return;
    }
    mwsfd_enable = 1;
}

int MWSFD_GetUseSPR(void) {
    return mwsfd_enable;
}

void MWSFD_SetSprCbFn(MwsfdSprCbFn fn) {
    mwsfd_spr_cb = fn;
}

void MWSFD_ExecSprCbFn(void *ply) {
    int enable = MWSFD_GetUseSPR();
    if (mwsfd_spr_cb != 0) {
        mwsfd_spr_cb(ply, enable);
    }
}

void mwrsc_InitVal(void) {
    mwsfd_enable = 1;
    mwsfd_spr_cb = 0;
    mwsfd_spr_swapped = 0;
    mwsfd_spr_cpu_copy = 0;
}

void mwrsc_WaitSprDmaEnd(void) {
    MWDMA_WaitEnd(DMA_CH_FROM_SPR);
    MWDMA_WaitEnd(DMA_CH_TO_SPR);
}

int MWSPR_SaveSprMem(int sprOfs, int size, void *dst) {
    int result;

    if (mwsfd_spr_cpu_copy == 0) {
        result = MWSPR_SaveSprByDma(sprOfs, size, dst);
    } else {
        result = MWSPR_SaveSprByCpu(sprOfs, size, dst);
    }
    return result;
}

int MWSPR_SaveSprByCpu(int sprOfs, int size, void *dst) {
    memcpy(dst, (void *)(sprOfs + MWSFD_SPR_ADDR), size);
    return 0;
}

int MWSPR_SaveSprByDma(int sprOfs, int size, void *dst) {
    sceDmaChan *ch = sceDmaGetChan(DMA_CH_FROM_SPR);
    ch->sadr = sprOfs;
    sceDmaRecvN(ch, dst, size / 16);
    return 0;
}

int MWSPR_RestoreSprMem(void *src, int size, int sprOfs) {
    int result;

    if (mwsfd_spr_cpu_copy == 0) {
        result = MWSPR_RestoreSprByDma(src, size, sprOfs);
    } else {
        result = MWSPR_RestoreSprByCpu(src, size, sprOfs);
    }
    return result;
}

int MWSPR_RestoreSprByCpu(void *src, int size, int sprOfs) {
    memcpy((void *)(sprOfs + MWSFD_SPR_ADDR), src, size);
    return 0;
}

int MWSPR_RestoreSprByDma(void *src, int size, int sprOfs) {
    sceDmaChan *ch = sceDmaGetChan(DMA_CH_TO_SPR);
    ch->sadr = sprOfs;
    sceDmaSendN(ch, src, size / 16);
    return 0;
}

/* Non-zero: the scratchpad swap copies with memcpy instead of DMA channels 8/9. */
void MWSFD_SetSprCpMode(int on) {
    mwsfd_spr_cpu_copy = on;
}

int MWSFD_GetSprCpMode(void) {
    return mwsfd_spr_cpu_copy;
}

/* Both ask only whether the channel is still running: that is mode 1 of sceDmaSync, which does not look at its last argument. */
void MWDMA_WaitEnd(int id) {
    sceDmaChan *ch = sceDmaGetChan(id);
    while (sceDmaSync(ch, 1, 30) != 0) {
    }
}

void MWDMA_GetStat(int id, int *stat) {
    *stat = sceDmaSync(sceDmaGetChan(id), 1, 30);
}

void mwPlySwitchToIdle(void) {
    ADXM_ExecVsyncFrame();
}

void mwPlySaveRsc(void) {
    MWRSC_SaveRsc();
}

void mwPlyRestoreRsc(void) {
    MWRSC_RestoreRsc();
}

/* Places for a part of the library that is not in this build: its name is all that is left of it. The first two are called when a
 * file has been started, the last at the end of each server pass of a player. */
void MWSFSEE_StartFnameSub1(void *ply, int ofst, int nsct) {
}

void MWSFSEE_StartFnameSub2(void *ply, int ofst, int nsct) {
}

void MWSFSEE_ChkSupply(void *ply) {
}
