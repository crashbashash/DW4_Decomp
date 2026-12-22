/* CRI LSC (link stream controller): plays a queue of file ranges into one SJ stream, one after another. */
#include "dw4/cri/lsc.h"
#include <string.h>
#include "dw4/cri/adxstm.h"
#include "dw4/newlib/newlib_stdio.h"

#define LSC_MAX_OBJ 32
#define LSC_MAX_STM_ID 0x7FFFFFFF   /* after it the numbers start again at 0 */

/* What LSC_LockCrs could save for LSC_UnlockCrs; the PS2 needs nothing. */
typedef struct LscCrs {
    int word[4];
} LscCrs;

static LscObj lsc_obj[LSC_MAX_OBJ];

void LSC_LockCrs(LscCrs *crs);
void LSC_UnlockCrs(LscCrs *crs);
void lsc_ExecHndl(LscObj *lsc);

LscObj *lsc_Alloc(void)
{
    LscObj *found = 0;
    int i;

    for (i = 0; i < LSC_MAX_OBJ; i++) {
        if (lsc_obj[i].used == 0) {
            found = &lsc_obj[i];
            break;
        }
    }
    return found;
}

LscObj *LSC_Create(SjObj *sj)
{
    LscCrs crs;
    LscObj *lsc;
    int size;
    int i;

    if (sj == 0) {
        LSC_CallErrFunc("E0001: Illigal parameter=sj (LSC_Create)\n");
        return 0;
    }
    LSC_LockCrs(&crs);
    lsc = lsc_Alloc();
    if (lsc == 0) {
        LSC_CallErrFunc("E0002: Not enough instance (LSC_Create)\n");
    } else {
        lsc->stat = LSC_STAT_STOP;
        lsc->sj = sj;
        size = SJ_GetNumData(sj, SJ_LIN_FREE) + SJ_GetNumData(sj, SJ_LIN_DATA);
        lsc->bsize = size;
        lsc->bufmin = size * 8 / 10;
        for (i = LSC_MAX_STM - 1; i >= 0; i--) {
            lsc->sinfo[i].stat = LSC_STM_STAT_WAIT;
        }
        lsc->used = 1;
    }
    LSC_UnlockCrs(&crs);
    return lsc;
}

void LSC_Destroy(LscObj *lsc)
{
    if (lsc != 0) {
        LSC_Stop(lsc);
        lsc->used = 0;
        memset(lsc, 0, sizeof(LscObj));
    }
}

void LSC_SetStmHndl(LscObj *lsc, AdxStmObj *stm)
{
    lsc->fp = stm;
}

int LSC_EntryFname(LscObj *lsc, const char *fname)
{
    return LSC_EntryFileRange(lsc, fname, 0, 0, ADXSTM_NSCT_ALL);
}

int LSC_EntryFileRange(LscObj *lsc, const char *fname, void *dir, int ofst, int nsct)
{
    LscStm *stm;
    int last;
    unsigned int len;
    unsigned int i;
    int prev;
    int id;

    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return -1;
    }
    if (lsc->nstm >= LSC_MAX_STM) {
        return -1;
    }
    if (fname == 0) {
        LSC_CallErrFunc("E0011: Illigal parameter fname=%s\n", fname);
        return -1;
    }
    last = (lsc->wpos + LSC_MAX_STM - 1) % LSC_MAX_STM;
    stm = &lsc->sinfo[lsc->wpos];
    stm->fname = fname;
    prev = lsc->sinfo[last].id;
    id = 0;
    if (prev != LSC_MAX_STM_ID) {
        id = prev + 1;
    }
    stm->id = id;
    len = strlen(fname);
    stm->fname_sum = 0;
    for (i = 0; i < len; i++) {
        stm->fname_sum += (unsigned char)fname[i];
    }
    stm->ofst = ofst;
    stm->nsct = nsct;
    stm->rdsct = 0;
    stm->stat = LSC_STM_STAT_WAIT;
    stm->dir = dir;
    lsc->wpos = (lsc->wpos + 1) % LSC_MAX_STM;
    lsc->nstm++;
    if (lsc->stat == LSC_STAT_WAIT) {
        lsc->stat = LSC_STAT_EXEC;
    }
    return id;
}

void LSC_ResetEntry(LscObj *lsc)
{
    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return;
    }
    if (lsc->stat == LSC_STAT_STOP) {
        lsc->wpos = 0;
        lsc->rpos = 0;
        lsc->nstm = 0;
    }
}

void LSC_Start(LscObj *lsc)
{
    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return;
    }
    if (lsc->stat != LSC_STAT_STOP) {
        LSC_Stop(lsc);
    }
    if (lsc->nstm > 0) {
        lsc->stat = LSC_STAT_EXEC;
    } else {
        lsc->stat = LSC_STAT_WAIT;
    }
}

void LSC_Stop(LscObj *lsc)
{
    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return;
    }
    if (lsc->stat != LSC_STAT_STOP) {
        lsc->stat = LSC_STAT_STOP;
        if (lsc->fp != 0 && lsc->rdflg == 1) {
            ADXSTM_Stop(lsc->fp);
            lsc->rdflg = 0;
        }
        lsc->fsct = 0;
        LSC_ResetEntry(lsc);
        lsc->errcnt = 0;
    }
}

void LSC_Pause(LscObj *lsc, int sw)
{
    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return;
    }
    if (sw == 1) {
        lsc->pause = sw;
    } else {
        lsc->pause = 0;
    }
}

void LSC_ExecServer(void)
{
    LscObj *lsc = lsc_obj;
    int i;

    for (i = LSC_MAX_OBJ - 1; i >= 0; i--, lsc++) {
        if (lsc->used == 1) {
            lsc_ExecHndl(lsc);
        }
    }
}

int LSC_GetStat(LscObj *lsc)
{
    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return -1;
    }
    return lsc->stat;
}

int LSC_GetNumStm(LscObj *lsc)
{
    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return -1;
    }
    return lsc->nstm;
}

int LSC_GetStmId(LscObj *lsc, int no)
{
    int pos;

    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return -1;
    }
    if (no < 0 || no >= lsc->nstm) {
        LSC_CallErrFunc("E0009: Illigal parameter no=%d\n", no);
        return -1;
    }
    pos = (lsc->rpos + no) % LSC_MAX_STM;
    return lsc->sinfo[pos].id;
}

const char *LSC_GetStmFname(LscObj *lsc, int id)
{
    int i;

    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return 0;
    }
    for (i = 0; i < LSC_MAX_STM; i++) {
        if (lsc->sinfo[i].id == id) {
            break;
        }
    }
    if (i == LSC_MAX_STM) {
        LSC_CallErrFunc("E0012: Can not find stream ID =%d\n", id);
        return 0;
    }
    return lsc->sinfo[i].fname;
}

int LSC_GetStmStat(LscObj *lsc, int id)
{
    int i;

    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return -1;
    }
    for (i = 0; i < LSC_MAX_STM; i++) {
        if (lsc->sinfo[i].id == id) {
            break;
        }
    }
    if (i == LSC_MAX_STM) {
        LSC_CallErrFunc("E0012: Can not find stream ID =%d\n", id);
        return -1;
    }
    return lsc->sinfo[i].stat;
}

int LSC_GetStmRdSct(LscObj *lsc, int id)
{
    int i;

    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return 0;
    }
    for (i = 0; i < LSC_MAX_STM; i++) {
        if (lsc->sinfo[i].id == id) {
            break;
        }
    }
    if (i == LSC_MAX_STM) {
        LSC_CallErrFunc("E0012: Can not find stream ID =%d\n", id);
        return 0;
    }
    return lsc->sinfo[i].rdsct;
}

void LSC_SetFlowLimit(LscObj *lsc, int min)
{
    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return;
    }
    if (min < 0 || lsc->bsize < min) {
        LSC_CallErrFunc("E0010: Illigal parameter min_val=%d\n", min);
        return;
    }
    lsc->bufmin = min;
}

int LSC_GetFlowLimit(LscObj *lsc)
{
    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return -1;
    }
    return lsc->bufmin;
}

static LscStatFunc lsc_stat_func = 0;
static void *lsc_stat_obj = 0;
static void *lsc_stat_usr = 0;
static int lsc_stat_reserved = 0; /* no function reads it */
static LscErrFunc lsc_err_func = 0;
static void *lsc_err_obj = 0;
static char lsc_err_msg[256] = {0};
static char *volatile lsc_build = "\nLSC/PS2EE Ver.2.18 Build:Oct  6 2004 11:47:43\n";
static char lsc_objs_tag[] = "MARK:lsc_obj";
static int lsc_init_cnt = 0;
static LscObj lsc_obj[LSC_MAX_OBJ] = {0};

void LSC_EntryChgStatFunc(LscStatFunc func, void *obj, void *usr)
{
    if (func == 0) {
        lsc_stat_func = 0;
        lsc_stat_obj = 0;
        lsc_stat_usr = 0;
        return;
    }
    lsc_stat_func = func;
    lsc_stat_obj = obj;
    lsc_stat_usr = usr;
}

void LSC_CallStatFunc(void)
{
    if (lsc_stat_func != 0) {
        lsc_stat_func(lsc_stat_obj, lsc_stat_usr);
    }
}

void LSC_SetLpFlg(LscObj *lsc, int loop)
{
    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return;
    }
    lsc->lpflg = loop;
}

/* matching construct: a statement macro; natural (the bare call): 5 words differ */
#define LSC_LOCK() do { SJCRS_Lock(); } while (0)

void LSC_LockCrs(LscCrs *crs)
{
    LSC_LOCK();
}

void LSC_UnlockCrs(LscCrs *crs)
{
    SJCRS_Unlock();
}

void LSC_EntryErrFunc(LscErrFunc func, void *obj)
{
    if (func == 0) {
        lsc_err_func = 0;
        lsc_err_obj = 0;
        return;
    }
    lsc_err_func = func;
    lsc_err_obj = obj;
}

void LSC_CallErrFunc(const char *format, ...)
{
    va_list args;

    va_start(args, format);
    vsprintf(lsc_err_msg, format, args);
    va_end(args);
    if (lsc_err_func != 0) {
        lsc_err_func(lsc_err_obj, lsc_err_msg);
    }
}

/* LSC_Init and LSC_Finish call these where, by their names, the library's server would be put into an interrupt and taken out. They are
 * empty here: ADXT's server calls LSC_ExecServer. */
void lsc_EntrySvrInt(void)
{
}

void lsc_DeleteSvrInt(void)
{
}

void LSC_Init(void)
{
    LscCrs crs;

    lsc_build;
    LSC_LockCrs(&crs);
    if (lsc_init_cnt == 0) {
        memset(lsc_obj, 0, sizeof(lsc_obj));
        lsc_EntrySvrInt();
        LSC_EntryErrFunc(0, 0);
    }
    lsc_init_cnt++;
    LSC_UnlockCrs(&crs);
}

void LSC_Finish(void)
{
    LscObj *lsc;
    int i;

    if (--lsc_init_cnt == 0) {
        lsc = lsc_obj;
        for (i = 0; i < LSC_MAX_OBJ; i++, lsc++) {
            if (lsc->used == 1) {
                LSC_Destroy(lsc);
            }
        }
        memset(lsc_obj, 0, sizeof(lsc_obj));
        lsc_DeleteSvrInt();
        LSC_EntryErrFunc(0, 0);
    }
}

/* Gives the next queued file to the stream, unless its name has changed since it was queued. */
void lsc_StatWait(LscObj *lsc)
{
    LscStm *stm = &lsc->sinfo[lsc->rpos];
    const char *fname;
    unsigned int len;
    unsigned int i;
    int sum;

    if (lsc->nstm <= 0) {
        return;
    }
    ADXSTM_StopNw(lsc->fp);
    ADXSTM_ReleaseFileNw(lsc->fp);
    fname = stm->fname;
    len = strlen(fname);
    sum = 0;
    for (i = 0; i < len; i++) {
        sum += (unsigned char)fname[i];
    }
    if (sum != stm->fname_sum) {
        LSC_CallErrFunc("E0013: '%s' is different from entry file name.(LSC_ExecServer)\n", stm->fname);
        return;
    }
    ADXSTM_BindFileNw(lsc->fp, stm->fname, stm->dir, stm->ofst, stm->nsct);
    ADXSTM_SetEos(lsc->fp, stm->nsct);
    lsc->fsct = stm->nsct;
    stm->rdsct = 0;
    lsc->rdflg = 0;
    ADXSTM_SetBufSize(lsc->fp, lsc->bufmin, lsc->bsize);
    ADXSTM_Seek(lsc->fp, 0);
    ADXSTM_Start(lsc->fp);
    lsc->rdflg = 1;
    stm->stat = LSC_STM_STAT_READ;
}

void lsc_StatRead(LscObj *lsc)
{
    LscStm *stm;

    if (lsc->fp == 0) {
        LSC_CallErrFunc("E0007: lsc->fp=NULL\n");
        return;
    }
    stm = &lsc->sinfo[lsc->rpos];
    switch (ADXSTM_GetStat(lsc->fp)) {
    case ADXSTM_STAT_READ:
        stm->rdsct = ADXSTM_Tell(lsc->fp);
        break;
    case ADXSTM_STAT_READEND:
        stm->rdsct = lsc->fsct;
        stm->stat = LSC_STM_STAT_END;
        break;
    case ADXSTM_STAT_ERROR:
        lsc->stat = LSC_STAT_ERROR;
        break;
    }
}

/* Takes the finished file off the queue; a looping queue gets it again at its end. */
void lsc_EndStm(LscObj *lsc)
{
    const char *fname = 0;
    void *dir = 0;
    int ofst = 0;
    int nsct = 0;
    LscStm *stm;

    if (lsc->fp == 0) {
        return;
    }
    if (lsc->lpflg == 1) {
        stm = &lsc->sinfo[lsc->rpos];
        fname = stm->fname;
        dir = stm->dir;
        ofst = stm->ofst;
        nsct = stm->nsct;
    }
    lsc->rpos = (lsc->rpos + 1) % LSC_MAX_STM;
    if (--lsc->nstm <= 0) {
        LSC_CallStatFunc();
        lsc->stat = LSC_STAT_WAIT;
    }
    if (lsc->lpflg == 1) {
        LSC_EntryFileRange(lsc, fname, dir, ofst, nsct);
    }
}

void lsc_ExecHndl(LscObj *lsc)
{
    if (lsc->pause != 1 && lsc->stat == LSC_STAT_EXEC && lsc->nstm > 0) {
        if (lsc->sinfo[lsc->rpos].stat == LSC_STM_STAT_READ) {
            lsc_StatRead(lsc);
        }
        if (lsc->sinfo[lsc->rpos].stat == LSC_STM_STAT_END) {
            lsc_EndStm(lsc);
        }
        if (lsc->sinfo[lsc->rpos].stat == LSC_STM_STAT_WAIT) {
            lsc_StatWait(lsc);
        }
    }
}
