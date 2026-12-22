/* MWSFPLY: starting, stopping and pausing a player: from a file, a part of a file, a file in an AFS archive, memory, or a stream joint
 * the application fills. A start only sets the player up; the servers read and decode (mwsfsvr.c). */
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sj.h"
#include <stdio.h>
#include <string.h>
#include "dw4/cri/sfd.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/adxstm.h"

void mw_sfd_start_ex(MwsfdPly *ply);
void mwsfd_InitForStart(MwsfdPly *ply);
int mwPlySfdStandby(MwsfdPly *ply);
void mwSfdStartFnameSub(MwsfdPly *ply, char *fname, int ofst, int nsct);
void mwply_SetFnameAll(MwsfdPly *ply, char *fname);
void mwply_SetFnameRange(MwsfdPly *ply, char *fname, int ofst, int nsct);
void mwply_SetAfsRange(MwsfdPly *ply, int patid, int fid);

int mwPlySfdStandby(MwsfdPly *ply)
{
    int err = SFD_Standby(ply->sfd);

    if (err != 0) {
        MWSFLIB_SetErrCode(MWSFD_ERR_SFD_STANDBY);
        MWSFSVM_Error("E20010703F mwPlySfdStandby: ");
        err = MWSFD_ERR_SFD_STANDBY;
    }
    return err;
}

int mwPlySfdStart(MwsfdPly *ply)
{
    int err = SFD_Start(ply->sfd);

    if (err != 0) {
        MWSFLIB_SetErrCode(MWSFD_ERR_SFD_START);
        MWSFSVM_Error("E20010703G mwPlySfdStart: ");
        err = MWSFD_ERR_SFD_START;
    }
    return err;
}

void mwPlySfdGetWritePtr(MwsfdPly *ply, char **data, int *len, int *tailLen)
{
    SfdBufStat stat;

    SFD_GetWritePtr(ply->sfd, &stat);
    *data = stat.ck0.data;
    *len = stat.ck0.len;
    *tailLen = stat.tailLen;
}

void mwPlySfdAddWritePtr(MwsfdPly *ply, int len, int tailLen)
{
    void *sfd = ply->sfd;

    if (len >= 0) {
        SFD_AddWritePtr(sfd, len, tailLen);
    }
}

int mwPlyIsPause(MwsfdPly *ply)
{
    int stat = SFD_GetPaStat(ply->sfd);
    int result;

    if (stat == 0) {
        result = 0;
    } else if (stat == 1) {
        result = 1;
    } else {
        MWSFSVM_Error("E10821A : Invalid value of SFD_GetPaStat : %d", stat);
        result = 0;
    }
    return result;
}

void mwPlyTermSupply(MwsfdPly *ply)
{
    SFD_TermSupply(ply->sfd);
}

/* The part all starts have in common, for the stream joint in ply->sj. */
void mw_sfd_start_ex(MwsfdPly *ply)
{
    MwsfdSst *sst;

    MWSFLIB_GetLibWorkPtr();
    if (ply->sfd != 0) {
        if (MWSFCRE_ResetSfdHn(ply) != 0) {
            MWSFSVM_Error("E0203263: mw_sfd_start_ex: RESET failed.");
            return;
        }
        MWSST_Reset(ply);
        MWSFTAG_ResetAinfSj(ply);
        if (MWSFTAG_SetAinfSj(ply) != 0) {
            MWSFSVM_Error("E201213 mw_sfd_start_ex: can't set AddInfSJ");
            return;
        }
        MWSFTAG_InitTagInf(ply);
        MWSFFRM_InitSfhInfTable(ply);
    }
    mwsfd_InitForStart(ply);
    mwPlySfdStandby(ply);
    mwSfdPause(ply, ply->pause);
    sst = &ply->sst;
    MWSST_Pause(sst, 1);
    MWSST_StartSj(sst);
    ply->numSkipDisp = 0;
    ply->linkPrev = 0;
    ply->stat = MWSFD_STAT_PREP;
}

void mwsfd_InitForStart(MwsfdPly *ply)
{
    ply->frmGot = 0;
    ply->frmRel = 0;
}

void mwSfdStartFname(MwsfdPly *ply, char *fname)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122601: mwPlyStartFname: handle is invalid.");
        return;
    }
    if (fname == 0) {
        MWSFSVM_Error("E10915C: mwPlyStartFname: fname is NULL.");
        return;
    }
    mwSfdStartFnameSub(ply, fname, 0, -1);
}

/* Starts a file, or nsct sectors of it from sector ofst on (-1: to its end). The player goes back to its own ring for the input,
 * stops what it plays, keeps the name, and starts the read. */
void mwSfdStartFnameSub(MwsfdPly *ply, char *fname, int ofst, int nsct)
{
    ply->sj = ply->defSj;
    mwSfdStopDec(ply);
    mw_sfd_start_ex(ply);
    mwply_SetFnameAll(ply, fname);
    MWSFSEE_StartFnameSub1(ply, ofst, nsct);
    MWSFSEE_StartFnameSub2(ply, ofst, nsct);
}

void mwSfdStartMem(MwsfdPly *ply, char *buf, int size)
{
    SjObj *sj;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122610 mwSfdStartMem: handle is invalid.");
        return;
    }
    mwSfdStopDec(ply);
    SJ_Destroy(ply->memSj);
    sj = SJMEM_Create(buf, size);
    ply->memSj = sj;
    ply->sj = sj;
    ply->memBuf = buf;
    ply->memSize = size;
    mw_sfd_start_ex(ply);
    MWSFCRE_SetSupplySj(ply);
}

void mwSfdStartSj(MwsfdPly *ply, SjObj *sj)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122609 mwSfdStartSj: handle is invalid.");
        return;
    }
    mwSfdStopDec(ply);
    ply->sj = sj;
    ply->srcType = SFD_SUPPLY_USR;
    ply->srcBuf = 0;
    ply->srcSize = 0;
    ply->srcXSize = 0;
    mw_sfd_start_ex(ply);
    MWSFCRE_SetSupplySj(ply);
}

void mwSfdStopDec(MwsfdPly *ply)
{
    void *sfd = ply->sfd;

    if (sfd == 0) {
        return;
    }
    mwlSfdSleepDecSvr(ply);
    ply->stat = MWSFD_STAT_STOP;
    if (SFD_Stop(sfd) != 0) {
        MWSFLIB_SetErrCode(MWSFD_ERR_SFD_STOP);
        MWSFSVM_Error("E2003 mwSfdStop:can't stop SFD");
    }
    MWSST_Stop(&ply->sst);
    ply->rsv = 0;
    if (ply->stm != 0) {
        MWSTM_ReqStop(ply->stm);
    }
    LSC_Stop(ply->lsc);
}

void mwSfdStop(MwsfdPly *ply)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122602 mwSfdStop: handle is invalid.");
        return;
    }
    mwSfdStopDec(ply);
    mwPlyLinkStm(ply, 0);
    ply->nEntry = 0;
    LSC_Stop(ply->lsc);
}

void mwSfdPause(MwsfdPly *ply, int sw)
{
    void *sfd;
    int value;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122604 mwSfdPause; handle is invalid.");
        return;
    }
    sfd = ply->sfd;
    if (ply->pause == 0 && sw == 0)
        return;
    if (MWSFD_GetPauseBdr() == 1 && ply->cre.type == MWSFD_FTYPE_SFD) {
        if (SFD_GetCond(sfd, SFD_COND_AUDIO, &value) == 0) {
            if (value == 1)
                mwlSfdSleepDecSvr(ply);
        } else
            mwlSfdSleepDecSvr(ply);
    }
    if (SFD_Pause(sfd, sw) != 0) {
        MWSFLIB_SetErrCode(MWSFD_ERR_SFD_PAUSE);
        MWSFSVM_Error("E2007 mwSfdPause; can't pause (%s)", sw == 1 ? "ON" : "OFF");
    }
    MWSST_Pause(&ply->sst, sw);
    ply->pause = sw;
}

void mwPlyStartAfs(MwsfdPly *ply, int patid, int fid)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122638: mwPlyStartAfs: handle is invalid.");
        return;
    }
    ply->vtbl->setSj(ply, mwPlyGetInputSj(ply));
    mwply_SetAfsRange(ply, patid, fid);
}

/* sets the input buffer's refill threshold to 80% of its size */
void MWSFPLY_SetFlowLimit(MwsfdPly *ply)
{
    int size = ply->inputBufSize;

    MWSFD_SetFlowLimit(ply, size * 0.8, size);
}

void mwPlyChkSupply(MwsfdPly *ply)
{
    void *stm = ply->stm;
    void *sfd = ply->sfd;

    if (stm != 0 && MWSTM_GetStat(stm) == ADXSTM_STAT_READEND) {
        SFD_TermSupply(sfd);
    }
}

void MWSFPLY_RecordFname(MwsfdPly *ply, const char *fname)
{
    if (ply->fnameMax < (int)strlen(fname)) {
        MWSFSVM_Error("E211121: filename is longer.");
        strncpy(ply->fname, fname, ply->fnameMax);
        return;
    }
    strcpy(ply->fname, fname);
}

void mwply_SetFnameAll(MwsfdPly *ply, char *fname)
{
    mwply_SetFnameRange(ply, fname, 0, ADXSTM_NO_MAXSCT);
}

void mwply_SetFnameRange(MwsfdPly *ply, char *fname, int ofst, int nsct)
{
    MWSFPLY_RecordFname(ply, fname);
    ply->stmOfst = ofst;
    ply->stmNsct = nsct;
    ply->stmReq = 1;
    ply->stmDir = 0;
}

void mwply_SetAfsRange(MwsfdPly *ply, int patid, int fid)
{
    void *dir;
    int ofst;
    int nsct;

    if (ADXF_GetFnameRangeEx(patid, fid, ply->fname, &dir, &ofst, &nsct) == 0) {
        ply->stmDir = dir;
        ply->stmOfst = ofst;
        ply->stmNsct = nsct;
        ply->stmReq = 1;
    } else {
        MWSFSVM_Error("E211151: ADXF_GetFnameRangeEx() faild.");
    }
}

/* Plays sectors of the disc: their first and their number are the file name. */
void mwPlyStartSct(MwsfdPly *ply, int sct, unsigned int size)
{
    char name[20];

    sprintf(name, "%08x.%08x", sct, (size + 2047) / 2048);
    ply->vtbl->startFname(ply, name);
    memset(name, 0, sizeof(name));
}

void mwPlyStartFnameRange(MwsfdPly *ply, char *fname, int ofst, int nsct)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E407021: mwPlyStartFnameRange: handle is invalid.");
        return;
    }
    if (fname == 0) {
        MWSFSVM_Error("E407022: mwPlyStartFnameRange: fname is NULL.");
        return;
    }
    ply->vtbl->setSj(ply, mwPlyGetInputSj(ply));
    mwply_SetFnameRange(ply, fname, ofst, nsct);
}
