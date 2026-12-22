/* MWSFLSC: files played one behind the other without a break, or one in a loop. They are queued on the player's LSC, which reads them
 * into the input ring one after the other; SFD passes over the end codes between them (sfdsync.c). */
#include "dw4/cri/mwply.h"
#include "dw4/cri/lsc.h"
#include <stdio.h>
#include <string.h>
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/cri_adxf.h"

void mwPlyReleaseSeamless(MwsfdPly *ply);
int MWSFLSC_GetStmId(MwsfdPly *ply, int no);
const char *MWSFLSC_GetStmFname(MwsfdPly *ply, int id);

void mwPlyEntryFname(MwsfdPly *ply, const char *fname)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122633: mwPlyEntryFname: handle is invalid.");
        return;
    }
    if (fname == 0) {
        MWSFSVM_Error("E10915B: mwPlyEntryFname: fname is NULL.");
        return;
    }
    if (LSC_EntryFname(ply->lsc, fname) < 0) {
        ply->stat = MWSFD_STAT_ERROR;
        MWSFSVM_Error("E204021: mwPlyEntryFname: Can't entry file'%s'", fname);
        return;
    }
    ply->nEntry++;
}

void mwPlyStartSeamless(MwsfdPly *ply)
{
    SjObj *sj;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122634: mwPlyStartSeamless: handle is invalid.");
        return;
    }
    mwPlyLinkStm(ply, 1);
    mwSfdStartSj(ply, ply->defSj);
    MWSFPLY_SetFlowLimit(ply);
    LSC_Start(ply->lsc);
    sj = ply->sj;
    if (sj != 0) {
        SJ_Reset(sj);
    }
    MWSFCRE_SetSupplySj(ply);
}

void mwPlySetLpFlg(MwsfdPly *ply, int loop)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122641: mwPlySetLpFlg: handle is invalid.");
        return;
    }
    LSC_SetLpFlg(ply->lsc, loop);
}

void mwPlyStartFnameLp(MwsfdPly *ply, const char *fname)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122630: mwPlyStartFnameLp: handle is invalid.");
        return;
    }
    if (fname == 0) {
        MWSFSVM_Error("E10915A: mwPlyStartFnameLp: fname is NULL.");
        return;
    }
    MWSFPLY_RecordFname(ply, fname);
    LSC_Stop(ply->lsc);
    mwPlyEntryFname(ply, ply->fname);
    mwPlySetLpFlg(ply, 1);
    mwPlyStartSeamless(ply);
}

void mwPlyReleaseLp(MwsfdPly *ply)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122631: mwPlyReleaseLp: handle is invalid.");
        return;
    }
    mwPlySetLpFlg(ply, 0);
    mwPlyReleaseSeamless(ply);
}

void mwPlyReleaseSeamless(MwsfdPly *ply)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122635: mwPlyReleaseSeamless: handle is invalid.");
        return;
    }
    mwPlyLinkStm(ply, 0);
}

int mwPlyGetNumSlFiles(MwsfdPly *ply)
{
    return LSC_GetNumStm(ply->lsc);
}

void mwPlyEntryAfs(MwsfdPly *ply, int patid, int fid)
{
    void *dir;
    int ofst, nsct;
    LscObj *lsc;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122636: mwPlyEntryAfs: handle is invalid.");
        return;
    }
    lsc = ply->lsc;
    if (ADXF_GetFnameRangeEx(patid, fid, ply->fname, &dir, &ofst, &nsct) == 0)
        LSC_EntryFileRange(lsc, ADXF_GetFnameFromPt(patid), dir, ofst, nsct);
    else
        MWSFSVM_Error("E008311 mwPlyEntryAfs: can't entry pid=%d fid=%d", patid, fid);
}

void mwPlyStartAfsLp(MwsfdPly *ply, int patid, int fid)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122632: mwPlyStartAfsLp: handle is invalid.");
        return;
    }
    LSC_Stop(ply->lsc);
    mwPlyEntryAfs(ply, patid, fid);
    mwPlySetLpFlg(ply, 1);
    mwPlyStartSeamless(ply);
}

void mwPlyEntryFnameRange(MwsfdPly *ply, char *fname, int ofst, int nsct)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E407023: mwPlyEntryFnameRange: handle is invalid.");
        return;
    }
    LSC_EntryFileRange(ply->lsc, fname, 0, ofst, nsct);
}

void mwPlyStartFnameRangeLp(MwsfdPly *ply, char *fname, int ofst, int nsct)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E407024: mwPlyStartFnameRangeLp: handle is invalid.");
        return;
    }
    LSC_Stop(ply->lsc);
    mwPlyEntryFnameRange(ply, fname, ofst, nsct);
    mwPlySetLpFlg(ply, 1);
    mwPlyStartSeamless(ply);
}

const char *mwPlyGetSlFname(MwsfdPly *ply, int no)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122637: mwPlyGetSlFname: handle is invalid.");
        return 0;
    }
    if (no < mwPlyGetNumSlFiles(ply)) {
        if (no < 0) {
            MWSFSVM_Error("E10821B : Invalid value of stm_no : %d", no);
            return 0;
        }
        return MWSFLSC_GetStmFname(ply, MWSFLSC_GetStmId(ply, no));
    }
    return 0;
}

int MWSFLSC_GetStat(MwsfdPly *ply)
{
    return LSC_GetStat(ply->lsc);
}

int MWSFLSC_GetStmId(MwsfdPly *ply, int no)
{
    return LSC_GetStmId(ply->lsc, no);
}

const char *MWSFLSC_GetStmFname(MwsfdPly *ply, int id)
{
    return LSC_GetStmFname(ply->lsc, id);
}

int MWSFLSC_GetStmStat(MwsfdPly *ply, int id)
{
    return LSC_GetStmStat(ply->lsc, id);
}

int MWSFLSC_GetStmRdSct(MwsfdPly *ply, int id)
{
    return LSC_GetStmRdSct(ply->lsc, id);
}

int MWSFLSC_IsFsStatErr(LscObj *lsc)
{
    return LSC_GetStat(lsc) == LSC_STAT_ERROR;
}

void MWSFLSC_SetFlowLimit(MwsfdPly *ply, int min)
{
    LscObj *lsc = ply->lsc;

    if (lsc != 0) {
        LSC_SetFlowLimit(lsc, min);
    }
}

void MWSFLSC_GetFlowLimit(MwsfdPly *ply, int *min)
{
    *min = LSC_GetFlowLimit(ply->lsc);
}

/* sw 1: another file follows the one played; 0: the supply ends with the last one queued.
 * matching construct: a typed parameter keeps linkReq in a register (natural: 25 words differ) */
void mwPlyLinkStm(void *hn, int sw)
{
    MwsfdPly *ply;
    void *sfd;

    if (MWSFD_IsEnableHndl(hn) == 0) {
        MWSFSVM_Error("E1122642: mwPlyLinkStm: handle is invalid.");
        return;
    }
    ply = hn;
    sfd = ply->sfd;
    if (ply->linkReq == 1 && sw == 0)
        ply->linkPrev = 1;
    if (ply->linkReq == 0 && sw == 1 && SFD_SetConcatPlay(sfd) != 0)
        MWSFSVM_Error("E99072101 mwPlyLinkStm: can't link stream");
    ply->linkReq = sw;
}

/* Loops sectors of the disc: their first and their number are the file name. */
void mwPlyStartSctLp(MwsfdPly *ply, int sct, unsigned int size)
{
    char fname[20];

    sprintf(fname, "%08x.%08x", sct, (size + 2047) / 2048);
    mwPlyStartFnameLp(ply, fname);
    memset(fname, 0, sizeof(fname));
}
