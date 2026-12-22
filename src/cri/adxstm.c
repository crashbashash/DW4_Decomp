/* CRI ADXSTM: file streams that read sectors through cvFs into an SJ, served from the file-system thread. */
#include "dw4/cri/adxstm.h"
#include <string.h>
#include "dw4/cri/svm.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/cri_cvfs.h"
#include "dw4/cri/cri_srd.h"
#include "dw4/cri/sj.h"

#define ADXSTM_DEF_REQ_RD_SCT 512

/* The handles for real-time streams (ADXT plays while it reads) start the table, the normal ones (ADXF loads files) end it. */
static int adxstmf_rtim_ofst = 0;
static int adxstmf_rtim_num = 16;
static int adxstmf_nrml_ofst = 16;
static int adxstmf_nrml_num = 24;
/* Set while a server pass runs. */
static int adxstmf_svr_busy = 0;
/* Failed reads in a row before a stream gives up; negative retries forever. */
static int adxstm_max_retry = -1;
static int adxstmf_nosj_cnt = 0;  /* reads asked for without a joint; never read */
static AdxStmObj adxstmf_obj[ADXSTM_MAX_OBJ] = {0};

/* Leaves the first `num` handles of the table to real-time streams. */
void ADXT_SetupRtimeNumStm(int num)
{
    adxstmf_rtim_num = num;
}

/* Leaves the last `num` handles of the table to normal streams. */
void ADXT_SetupNrmlNumStm(int num)
{
    adxstmf_nrml_ofst = ADXSTM_MAX_OBJ - num;
    adxstmf_nrml_num = num;
}

int ADXSTM_Init(void)
{
    memset(adxstmf_obj, 0, sizeof(adxstmf_obj));
    return 1;
}

/* Both are empty: the handles need nothing when the library ends, and Reset is not called at all. */
void ADXSTM_Reset(void)
{
}

void ADXSTM_Finish(void)
{
}

void ADXSTMF_SetupHandleMember(AdxStmObj *stm, CvFsHandle *fd, int fofst, int fsize, SjObj *sj)
{
    int nsct;
    int buflen;

    ADXCRS_Lock();
    stm->sj = sj;
    nsct = fsize / ADXSTM_SCT_LEN;
    stm->fsize = fsize;
    stm->fp = fd;
    nsct += (fsize - nsct * ADXSTM_SCT_LEN) > 0;
    stm->fsct = nsct;
    stm->stpos = fofst;
    stm->rdsct = ADXSTM_DEF_REQ_RD_SCT;
    stm->maxsct = ADXSTM_NO_MAXSCT;
    stm->esct = nsct;
    stm->stat = ADXSTM_STAT_STOP;
    stm->rdflg = 0;
    stm->curpos = 0;
    if (sj != 0) {
        buflen = SJ_GetNumData(sj, SJ_LIN_FREE);
        buflen += SJ_GetNumData(sj, SJ_LIN_DATA);
        stm->bsize = buflen;
        stm->maxsize = buflen;
        stm->minsize = buflen;
    }
    stm->used = 1;
    stm->pauseflg = 0;
    ADXCRS_Unlock();
}

AdxStmObj *ADXSTMF_CreateCvfsRt(CvFsHandle *fd, int fofst, int fsize, SjObj *sj)
{
    AdxStmObj *stm = 0;
    int i;

    for (i = 0; i < adxstmf_rtim_num; i++) {
        stm = &adxstmf_obj[adxstmf_rtim_ofst + i];
        if (stm->used == 0) {
            break;
        }
    }
    if (i == adxstmf_rtim_num) {
        return 0;
    }
    ADXSTMF_SetupHandleMember(stm, fd, fofst, fsize, sj);
    stm->rtimflg = 1;
    return stm;
}

AdxStmObj *ADXSTMF_CreateCvfs(CvFsHandle *fd, int fofst, int fsize, SjObj *sj)
{
    AdxStmObj *stm = 0;
    int i;

    for (i = 0; i < adxstmf_nrml_num; i++) {
        stm = &adxstmf_obj[adxstmf_nrml_ofst + i];
        if (stm->used == 0) {
            break;
        }
    }
    if (i == adxstmf_nrml_num) {
        return 0;
    }
    ADXSTMF_SetupHandleMember(stm, fd, fofst, fsize, sj);
    stm->rtimflg = 0;
    return stm;
}

/* A real-time stream, or a normal one when the buffer holds ADXSTM_NRML_NSCT sectors or more. */
AdxStmObj *ADXSTM_Create(SjObj *sj, int maxsct)
{
    AdxStmObj *stm;

    if (maxsct < ADXSTM_NRML_NSCT) {
        stm = ADXSTMF_CreateCvfsRt(0, 0, 0, sj);
    } else {
        stm = ADXSTMF_CreateCvfs(0, 0, 0, sj);
    }
    return stm;
}

void ADXSTM_Destroy(AdxStmObj *stm)
{
    if (stm != 0) {
        ADXSTM_Stop(stm);
        ADXSTM_ReleaseFile(stm);
        stm->used = 0;
        memset(stm, 0, sizeof(AdxStmObj));
    }
}

void ADXSTM_BindFileNw(AdxStmObj *stm, const char *fname, void *dir, int ofst, int nsct)
{
    SVM_Lock();
    stm->fsize = nsct * ADXSTM_SCT_LEN;
    stm->stpos = ofst;
    stm->fsct = nsct;
    stm->fname = fname;
    stm->dir = dir;
    stm->open_req = 1;
    SVM_Unlock();
}

void ADXSTM_BindFile(AdxStmObj *stm, const char *fname, void *dir, int ofst, int nsct)
{
    ADXSTM_BindFileNw(stm, fname, dir, ofst, nsct);
    do {
        ADXT_ExecFsSvr();
    } while (stm->open_req != 0);
}

void ADXSTM_ReleaseFileNw(AdxStmObj *stm)
{
    signed char opened;

    ADXSTM_StopNw(stm);
    SVM_Lock();
    opened = stm->opened;
    if (opened == 1) {
        stm->close_req = opened;
    }
    stm->open_req = 0;
    SVM_Unlock();
}

void ADXSTM_ReleaseFile(AdxStmObj *stm)
{
    ADXSTM_Stop(stm);
    ADXSTM_ReleaseFileNw(stm);
    while (stm->opened != 0) {
        ADXT_ExecFsSvr();
    }
}

int ADXSTM_IsOpenedFile(AdxStmObj *stm)
{
    return stm->opened;
}

int ADXSTM_GetStat(AdxStmObj *stm)
{
    return stm->stat;
}

int ADXSTM_Seek(AdxStmObj *stm, int pos)
{
    int nsct = stm->fsct;

    stm->curpos = pos;
    if (nsct < pos) {
        stm->curpos = nsct;
    }
    return stm->curpos;
}

int ADXSTM_Tell(AdxStmObj *stm)
{
    if (stm->fp == 0) {
        return 0;
    }
    return stm->curpos;
}

void adxstm_start_sub(AdxStmObj *stm)
{
    stm->tbyte = 0;
    stm->errcnt = 0;
    if (stm->fsct == 0) {
        stm->stat = ADXSTM_STAT_READEND;
    } else {
        stm->stat = ADXSTM_STAT_READ;
    }
    stm->rdflg = 0;
    stm->reqck.data = 0;
    stm->reqck.len = 0;
    stm->start_req = 1;
}

int ADXSTM_Start(AdxStmObj *stm)
{
    ADXCRS_Lock();
    adxstm_start_sub(stm);
    stm->maxsct = ADXSTM_NO_MAXSCT;
    ADXCRS_Unlock();
    return 1;
}

int ADXSTM_Start2(AdxStmObj *stm, int maxsct)
{
    ADXCRS_Lock();
    adxstm_start_sub(stm);
    stm->maxsct = maxsct;
    ADXCRS_Unlock();
    return 1;
}

/* A stream with a read in flight stops once the read ends; any other stops at once. */
void ADXSTM_StopNw(AdxStmObj *stm)
{
    SVM_Lock();
    if (stm->stat == ADXSTM_STAT_READ && stm->rdflg == 1) {
        stm->stop_req = 1;
        if (stm->start_req == 1) {
            stm->start_req = 0;
        }
    } else {
        stm->stat = ADXSTM_STAT_STOP;
    }
    SVM_Unlock();
}

void ADXSTM_Stop(AdxStmObj *stm)
{
    ADXSTM_StopNw(stm);
    do {
        ADXT_ExecFsSvr();
    } while (stm->stat != ADXSTM_STAT_STOP || stm->reqck.data != 0);
}

void ADXSTM_EntryEosFunc(AdxStmObj *stm, void (*func)(void *obj), void *obj)
{
    stm->eosfunc = func;
    stm->eosobj = obj;
}

/* A negative sector puts the end of the stream at the end of the file. */
void ADXSTM_SetEos(AdxStmObj *stm, int eos)
{
    if (eos >= 0) {
        stm->esct = eos;
        return;
    }
    stm->esct = stm->fsct;
}

void adxstm_sj_internal_error(void)
{
    adxstmf_nosj_cnt++;
}

/* One read step: completes the read in flight, handing its sectors to the SJ, then starts the next one
 * into the free part of the SJ while the SJ holds less than minsize bytes. */
void adxstmf_stat_exec(AdxStmObj *stm)
{
    SjObj *sj;
    int fsstat;
    int nbyte;
    int nsct;
    int fsctsz;
    int rmode;
    SjChunk ckrd;
    SjChunk ck;

    sj = stm->sj;
    fsstat = cvFsGetStat(stm->fp);
    SVM_Lock();
    if (stm->rdflg == 1) {
        if (fsstat == CVFS_STAT_COMPLETE) {
            stm->rdflg = 0;
            SVM_Unlock();
            nbyte = stm->reqsct * ADXSTM_SCT_LEN;
            SJ_SplitChunk(&stm->reqck, nbyte, &ckrd, &ck);
            SJ_PutChunk(sj, SJ_LIN_DATA, &ckrd);
            SJ_UngetChunk(sj, SJ_LIN_FREE, &ck);
            stm->curpos += stm->reqsct;
            stm->tbyte += nbyte;
            stm->reqck.data = 0;
            stm->reqck.len = 0;
            fsctsz = stm->fsct;
            if (stm->curpos == stm->esct && stm->eosfunc != 0) {
                stm->eosfunc(stm->eosobj);
            }
            if (stm->curpos >= fsctsz
                || ((unsigned int)stm->tbyte / ADXSTM_SCT_LEN >= (unsigned int)stm->maxsct
                    && (unsigned int)stm->maxsct < ADXSTM_NO_MAXSCT)) {
                stm->stat = ADXSTM_STAT_READEND;
            }
            stm->errcnt = 0;
        } else if (fsstat == CVFS_STAT_ERROR) {
            stm->rdflg = 0;
            SVM_Unlock();
            SJ_UngetChunk(sj, SJ_LIN_FREE, &stm->reqck);
            stm->reqck.data = 0;
            stm->reqck.len = 0;
            if (adxstm_max_retry >= 0) {
                if (stm->errcnt >= adxstm_max_retry) {
                    stm->stat = ADXSTM_STAT_ERROR;
                } else {
                    stm->errcnt++;
                }
            }
        } else {
            SVM_Unlock();
        }
    }
    if (stm->rdflg != 0) {
        return;
    }
    /* Claim the stream for the next read. */
    stm->reqck.data = 0;
    stm->rdflg = 1;
    stm->reqck.len = 0;
    SVM_Unlock();
    if (stm->pauseflg == 1 || stm->stop_req == 1) {
        stm->rdflg = 0;
        return;
    }
    if (stm->fsct == 0) {
        stm->reqsct = 0;
        stm->stat = ADXSTM_STAT_READEND;
        stm->rdflg = 0;
        return;
    }
    if (sj == 0 || sj->vtbl == 0) {
        stm->rdflg = 0;
        adxstm_sj_internal_error();
        return;
    }
    if (stm->bsize - SJ_GetNumData(sj, SJ_LIN_FREE) >= stm->minsize) {
        stm->rdflg = 0;
        return;
    }
    SJ_GetChunk(sj, SJ_LIN_FREE, stm->maxsize, &ck);
    nsct = ck.len / ADXSTM_SCT_LEN;
    if (nsct >= stm->esct - stm->curpos) {
        nsct = stm->esct - stm->curpos;
    }
    if (nsct >= stm->fsct - stm->curpos) {
        nsct = stm->fsct - stm->curpos;
    }
    if (nsct >= stm->rdsct) {
        nsct = stm->rdsct;
    }
    cvFsSeek(stm->fp, stm->stpos + stm->curpos, CVFS_SEEK_SET);
    /* The disc's spindle speed: 0, the one for streaming, for real-time streams, and 1, the nominal one, for the others. */
    rmode = adxt_srd_rmode_sw;
    if (rmode == 1) {
        srd_spindlctrl_sw = rmode;
        if (stm->rtimflg == 1) {
            srd_spindlctrl = 0;
        } else {
            srd_spindlctrl = rmode;
        }
    }
    if (stm->maxsct != ADXSTM_NO_MAXSCT) {
        if (nsct >= stm->maxsct - stm->tbyte / ADXSTM_SCT_LEN) {
            nsct = stm->maxsct - stm->tbyte / ADXSTM_SCT_LEN;
        }
    }
    stm->reqsct = cvFsReqRd(stm->fp, nsct, ck.data);
    stm->reqck.data = ck.data;
    stm->reqck.len = ck.len;
    if (stm->reqsct <= 0) {
        SJ_UngetChunk(sj, SJ_LIN_FREE, &stm->reqck);
        stm->reqck.data = 0;
        stm->reqck.len = 0;
        stm->rdflg = 0;
        if (cvFsGetStat(stm->fp) == CVFS_STAT_ERROR && adxstm_max_retry >= 0) {
            if (stm->errcnt >= adxstm_max_retry) {
                stm->stat = ADXSTM_STAT_ERROR;
            } else {
                stm->errcnt++;
            }
        }
    }
}

void ADXSTMF_ExecHndl(AdxStmObj *stm)
{
    CvFsHandle *fd;
    int nsct;
    int nbyte;

    if (stm->rdflg == 0) {
        if (stm->stop_req == 1) {
            stm->stop_req = 0;
            if (stm->start_req == 0) {
                stm->stat = ADXSTM_STAT_STOP;
            }
        }
        if (stm->close_req == 1) {
            fd = stm->fp;
            if (fd != 0) {
                stm->fp = 0;
                cvFsClose(fd);
            }
            stm->close_req = 0;
            stm->opened = 0;
        }
        SVM_Lock();
        if (stm->open_req == 1) {
            stm->opened = 1;
            SVM_Unlock();
            if (stm->fp == 0) {
                stm->fp = cvFsOpen(stm->fname, stm->dir, CVFS_OPEN_RD);
                if (stm->fp == 0) {
                    ADXERR_CallErrFunc2("E02110501 adxstmf_stat_exec: can't open ", stm->fname);
                    stm->stat = ADXSTM_STAT_ERROR;
                    stm->opened = 0;
                    stm->open_req = 0;
                    return;
                }
                cvFsSeek(stm->fp, 0, CVFS_SEEK_END);
                nsct = cvFsTell(stm->fp);
                nbyte = nsct * ADXSTM_SCT_LEN;
                if (stm->dir == 0) {
                    nbyte = cvFsGetFileSize(stm->fname);
                }
                cvFsSeek(stm->fp, 0, CVFS_SEEK_SET);
                if (stm->fsize == ADXSTM_FSIZE_UNKNOWN) {
                    stm->fsize = nbyte;
                    stm->fsct = nsct;
                }
                if (nsct < stm->stpos) {
                    stm->stpos = nsct;
                }
                if (nsct < stm->fsct + stm->stpos) {
                    stm->fsct = nsct - stm->stpos;
                    stm->fsize = stm->fsct * ADXSTM_SCT_LEN;
                }
                ADXSTM_Seek(stm, 0);
                stm->open_req = 0;
            }
        } else {
            SVM_Unlock();
        }
        if (stm->start_req == 1) {
            stm->start_req = 0;
        }
    }
    if (stm->stat == ADXSTM_STAT_READ && stm->opened == 1) {
        adxstmf_stat_exec(stm);
    }
}

void ADXSTM_ExecServer(void)
{
    int i;

    if (SVM_TestAndSet(&adxstmf_svr_busy) != 0) {
        for (i = 0; i < ADXSTM_MAX_OBJ; i++) {
            if (adxstmf_obj[i].used == 1) {
                ADXSTMF_ExecHndl(&adxstmf_obj[i]);
            }
        }
        *(volatile int *)&adxstmf_svr_busy = 0;
    }
}

int ADXSTM_GetCurSct(AdxStmObj *stm, int *nsct)
{
    *nsct = ADXSTM_Tell(stm);
    return 1;
}

int ADXSTM_GetBufSize(AdxStmObj *stm, int *min, int *max)
{
    *min = stm->minsize;
    *max = stm->maxsize;
    return 1;
}

SjObj *ADXSTM_GetSj(AdxStmObj *stm)
{
    return stm->sj;
}

int ADXSTM_SetBufSize(AdxStmObj *stm, int min, int max)
{
    stm->minsize = min;
    stm->maxsize = max;
    return 1;
}

int ADXSTM_SetReqRdSize(AdxStmObj *stm, int nsct)
{
    stm->rdsct = nsct;
    return 1;
}

/* Empty, and nothing calls it. The name says a function for errors, the parameters do not fit that; what was meant is not known. */
void ADXSTM_EntryErrFunc(AdxStmObj *stm, int prio)
{
}

int ADXSTM_GetFileLen(AdxStmObj *stm)
{
    return stm->fsize;
}

int ADXSTM_GetFileSct(AdxStmObj *stm)
{
    return stm->fsct;
}

void ADXSTM_SetPause(AdxStmObj *stm, int sw)
{
    stm->pauseflg = sw;
}

int ADXSTM_GetPause(AdxStmObj *stm)
{
    return stm->pauseflg;
}

void ADXSTM_GetCvdfsStat(AdxStmObj *stm, int *stat)
{
    *stat = cvFsGetStat(stm->fp);
}

/* PS2 discs have no frame address to report. */
int ADXSTM_GetFad(AdxStmObj *stm, int *fad)
{
    *fad = 0;
    return 1;
}

int ADXSTM_GetFsizeSct(const char *fname, int *nsct)
{
    int nbyte = cvFsGetFileSize(fname);
    int whole = nbyte / ADXSTM_SCT_LEN;

    *nsct = whole;
    if (nbyte - whole * ADXSTM_SCT_LEN > 0) {
        *nsct = whole + 1;
    }
    return 1;
}

int ADXSTM_GetFsizeByte(const char *fname, int *nbyte)
{
    *nbyte = cvFsGetFileSize(fname);
    return 1;
}

void ADXSTM_SetSj(AdxStmObj *stm, SjObj *sj)
{
    int nfree;

    stm->sj = sj;
    ADXCRS_Lock();
    nfree = SJ_GetNumData(sj, SJ_LIN_FREE);
    stm->bsize = nfree + SJ_GetNumData(sj, SJ_LIN_DATA);
    ADXCRS_Unlock();
    stm->minsize = stm->maxsize = stm->bsize;
}

void ADXSTM_SetRdSct(AdxStmObj *stm, int nsct)
{
    stm->fsct = nsct;
    stm->fsize = nsct * ADXSTM_SCT_LEN;
}

void ADXSTM_SetOfst(AdxStmObj *stm, int ofst)
{
    stm->stpos = ofst;
    ADXSTM_Seek(stm, 0);
}

void ADXT_SetNumRetry(int num)
{
    adxstm_max_retry = num;
}

int ADXSTM_GetReadFlg(AdxStmObj *stm)
{
    return stm->rdflg;
}

/* Opens the bound file now, running the server step on this stream until the open is done. */
void ADXSTM_OpenCvfs(AdxStmObj *stm)
{
    if (stm->fname != 0 && stm->fp == 0) {
        stm->open_req = 1;
        do {
            if (SVM_TestAndSet(&adxstmf_svr_busy) == 1) {
                ADXSTMF_ExecHndl(stm);
                adxstmf_svr_busy = 0;
            }
        } while (stm->open_req != 0);
    }
}
