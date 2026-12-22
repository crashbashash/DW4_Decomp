/* CRI DTR (data transfer): moves what a joint on the EE holds into a joint whose buffer is IOP memory, one SIF DMA
 * transfer at a time. PS2RNA runs one per channel. */
#include <string.h>
#include "dw4/cri/sj.h"
#include "dw4/cri/dtr.h"
#include "dw4/cri/dtx.h"
#include "dw4/cri/adxmsg.h"
#include "dw4/sony/libkernl.h"
#include "dw4/sony/sif.h"

#define DTR_MAX_OBJ 32
#define DTR_UNIT 64  /* a transfer's addresses and length are whole cache lines */

struct DtrObj {
    signed char used;       /* 0x00 */
    signed char stat;       /* 0x01: DtrStat */
    signed char trnflg;     /* 0x02: a DMA transfer runs */
    char rsv;               /* 0x03 */
    SjObj *sjsrc;           /* 0x04: the source joint, on the EE */
    SjObj *sjdst;           /* 0x08: the destination joint, over IOP memory */
    SjChunk cks;            /* 0x0c: the two chunks of the running transfer */
    SjChunk ckd;            /* 0x14 */
    sceSifDmaData dma;      /* 0x1c */
    unsigned int dma_id;    /* 0x2c */
    int srclin;             /* 0x30: the lines the data comes from and goes to; set, never read */
    int dstlin;             /* 0x34 */
    int blklen;             /* 0x38 */
    int total_tbyte;        /* 0x3c: bytes moved, meant to be; see dtr_end_transfer */
};

const char *dtr_build = "\nDTR Ver.1.06 Build:Oct  6 2004 11:47:40\n";
int dtr_init_cnt = 0;
DtrObj dtr_obj[DTR_MAX_OBJ] = {0};

/* Gives the source space back and hands the data on. */
static inline void dtr_end_transfer(DtrObj *dtr)
{
    SJ_PutChunk(dtr->sjsrc, SJ_LIN_FREE, &dtr->cks);
    dtr->cks.data = 0;
    dtr->cks.len = 0;
    SJ_PutChunk(dtr->sjdst, SJ_LIN_DATA, &dtr->ckd);
    dtr->ckd.data = 0;
    dtr->ckd.len = 0;
    dtr->total_tbyte += dtr->cks.len;  /* A bug of the original: always 0 here */
    dtr->trnflg = 0;
}

/* Ends a finished transfer and starts the next one: as many whole units as the source holds and the destination has
 * room for. Its caller has waited for the DMA. */
void DTR_ExecHndl(DtrObj *dtr)
{
    SjChunk cks;
    SjChunk cks_rest;
    SjChunk ckd;
    SjChunk ckd_rest;
    int len;

    if (dtr->stat != DTR_STAT_EXEC) {
        return;
    }
    if (dtr->trnflg == 1) {
        dtr_end_transfer(dtr);
        if (dtr->cks.len != 0) {
            ADXMSG_PrintErr("DTR_ExecHndl: Internal Error\n");
            for (;;) {
            }
        }
    }
    if (dtr->trnflg != 0) {
        return;
    }
    SJ_GetChunk(dtr->sjsrc, SJ_LIN_DATA, SJCK_LEN_MAX, &cks);
    SJ_GetChunk(dtr->sjdst, SJ_LIN_FREE, SJCK_LEN_MAX, &ckd);
    len = cks.len < ckd.len ? cks.len : ckd.len;
    len = len / dtr->blklen * dtr->blklen;
    SJ_SplitChunk(&cks, len, &cks, &cks_rest);
    SJ_UngetChunk(dtr->sjsrc, SJ_LIN_DATA, &cks_rest);
    SJ_SplitChunk(&ckd, len, &ckd, &ckd_rest);
    SJ_UngetChunk(dtr->sjdst, SJ_LIN_FREE, &ckd_rest);
    if (len <= 0) {
        return;
    }
    if (cks.len & (DTR_UNIT - 1)) {
        ADXMSG_PrintErr("DTR_ExecHndl: Internal Error len\n");
        ADXMSG_PrintErr("cks.data=%08x, ckd.data=%08x, cks.len=%d\n", cks.data, ckd.data, cks.len);
        for (;;) {
        }
    }
    if ((int)cks.data & (DTR_UNIT - 1)) {
        ADXMSG_PrintErr("DTR_ExecHndl: Internal Error cks.data\n");
        ADXMSG_PrintErr("cks.data=%08x, ckd.data=%08x, cks.len=%d\n", cks.data, ckd.data, cks.len);
        for (;;) {
        }
    }
    if ((int)ckd.data & (DTR_UNIT - 1)) {
        ADXMSG_PrintErr("DTR_ExecHndl: Internal Error ckd.data\n");
        ADXMSG_PrintErr("cks.data=%08x, ckd.data=%08x, cks.len=%d\n", cks.data, ckd.data, cks.len);
        for (;;) {
        }
    }
    SyncDCache(cks.data, cks.data + cks.len - 1);
    dtr->dma.data = DTX_DMA_ADDR(cks.data);
    dtr->dma.addr = (unsigned int)ckd.data;
    dtr->dma.size = cks.len;
    dtr->dma.mode = 0;
    dtr->dma_id = sceSifSetDma(&dtr->dma, 1);
    if (dtr->dma_id == 0) {
        ADXMSG_PrintErr("E0101701 DTR_ExecHndl: can't use DMA\n");
        SJ_UngetChunk(dtr->sjsrc, SJ_LIN_DATA, &cks);
        SJ_UngetChunk(dtr->sjdst, SJ_LIN_FREE, &ckd);
        return;
    }
    dtr->cks = cks;
    dtr->ckd = ckd;
    dtr->trnflg = 1;
}

signed char DTR_GetStat(DtrObj *dtr)
{
    return dtr->stat;
}

/* Does nothing while any transfer still runs. */
void DTR_ExecServer(void)
{
    int i;

    for (i = 0; i < DTR_MAX_OBJ; i++) {
        if (dtr_obj[i].stat == DTR_STAT_EXEC && dtr_obj[i].trnflg == 1) {
            if (sceSifDmaStat(dtr_obj[i].dma_id) >= 0) {
                return;
            }
        }
    }
    for (i = 0; i < DTR_MAX_OBJ; i++) {
        if (dtr_obj[i].used == 1) {
            DTR_ExecHndl(&dtr_obj[i]);
        }
    }
    DTX_ExecServer();
}

void DTR_Init(void)
{
    ADXMSG_PrintErr("DTR_Init: in (%d)\n", dtr_init_cnt);
    if (dtr_init_cnt == 0) {
        memset(dtr_obj, 0, sizeof(dtr_obj));
    }
    dtr_init_cnt++;
    ADXMSG_PrintErr("DTR_Init: out\n");
}

void DTR_Finish(void)
{
    dtr_init_cnt--;
}

DtrObj *DTR_Create(SjObj *sjs, SjObj *sjd)
{
    DtrObj *dtr;
    int i;

    SJCRS_Lock();
    for (i = 0; i < DTR_MAX_OBJ; i++) {
        dtr = &dtr_obj[i];
        if (dtr->used == 0) {
            break;
        }
    }
    if (i == DTR_MAX_OBJ) {
        ADXMSG_PrintErr("i:%d DTR_MAX_OBJ:%d\n", DTR_MAX_OBJ, DTR_MAX_OBJ);
        dtr = 0;
    } else {
        memset(dtr, 0, sizeof(DtrObj));
        dtr->stat = DTR_STAT_STOP;
        dtr->blklen = DTR_UNIT;
        dtr->sjsrc = sjs;
        dtr->sjdst = sjd;
        dtr->trnflg = 0;
        dtr->srclin = SJ_LIN_DATA;
        dtr->used = 1;
        dtr->dstlin = SJ_LIN_FREE;
    }
    SJCRS_Unlock();
    return dtr;
}

void DTR_Destroy(DtrObj *dtr)
{
    SJCRS_Lock();
    dtr->used = 0;
    SJCRS_Unlock();
}

void DTR_Start(DtrObj *dtr)
{
    dtr->total_tbyte = 0;
    dtr->stat = DTR_STAT_EXEC;
}

void DTR_Stop(DtrObj *dtr)
{
    dtr->stat = DTR_STAT_STOP;
    if (dtr->trnflg == 1) {
        while (sceSifDmaStat(dtr->dma_id) >= 0) {
        }
        dtr_end_transfer(dtr);
    }
}
