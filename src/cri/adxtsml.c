/* CRI ADXT seamless playback: queues files in a handle's LSC, which plays them as one stream, looping when asked to. */
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/lsc.h"

#define ADXT_MAX_FLID 0x10000

void ADXT_EntryFname(AdxtObj *adxt, const char *fname)
{
    ADXT_EntryFnameRange(adxt, fname, 0, ADXSTM_NSCT_ALL);
}

void ADXT_EntryFnameRange(AdxtObj *adxt, const char *fname, int ofst, int nsct)
{
    LscObj *lsc = adxt->lsc;  /* read before the check, here and below, as the original does */

    if (adxt == 0) {
        ADXERR_CallErrFunc1("E02080848 ADXT_EntryFnameRange: parameter error");
        return;
    }
    if (LSC_EntryFileRange(lsc, fname, 0, ofst, nsct) < 0) {
        ADXERR_CallErrFunc2("E4063001:Can't entry file ", fname);
    }
}

void ADXT_EntryAfs(AdxtObj *adxt, int ptid, int flid)
{
    LscObj *lsc = adxt->lsc;
    char idstr[16];
    void *dir;
    int ofst;
    int nsct;

    if (adxt == 0) {
        ADXERR_CallErrFunc1("E02080855 ADXT_EntryAfs: parameter error");
        return;
    }
    if (ADXF_GetFnameRangeEx(ptid, flid, adxt->fnbuf, &dir, &ofst, &nsct) == 0) {
        LSC_EntryFileRange(lsc, ADXF_GetFnameFromPt(ptid), dir, ofst, nsct);
    } else {
        ADXERR_ItoA2(ptid, flid, idstr, sizeof(idstr));
        ADXERR_CallErrFunc2("E0071301 ADXT_EntryAfs: can't entry ", idstr);
    }
}

void ADXT_StartSeamless(AdxtObj *adxt)
{
    LscObj *lsc = adxt->lsc;
    SjObj *sji;

    if (adxt == 0) {
        ADXERR_CallErrFunc1("E02080850 ADXT_StartSeamless: parameter error");
        return;
    }
    ADXT_StopWithoutLsc(adxt);
    ADXCRS_Lock();
    adxt_start_sj(adxt, adxt->sjf);
    sji = adxt->sji;
    SJ_Reset(sji);
    adxt->pmode = ADXT_PMODE_SLFILE;
    LSC_SetFlowLimit(lsc, adxt->minsct * ADXT_SCT_LEN);
    ADXCRS_Unlock();
    LSC_Start(lsc);
    ADXT_SetLnkSw(adxt, 1);
}

void ADXT_SetSeamlessLp(AdxtObj *adxt, int sw)
{
    if (adxt == 0) {
        ADXERR_CallErrFunc1("E02080851 ADXT_SetSeamlessLp: parameter error");
        return;
    }
    LSC_SetLpFlg(adxt->lsc, sw);
}

void ADXT_StartFnameLp(AdxtObj *adxt, const char *fname)
{
    ADXT_StartFnameRangeLp(adxt, fname, 0, ADXSTM_NSCT_ALL);
}

void ADXT_StartFnameRangeLp(AdxtObj *adxt, const char *fname, int ofst, int nsct)
{
    LscObj *lsc;

    if (adxt == 0 || fname == 0) {
        ADXERR_CallErrFunc1("E02080852 ADXT_StartFnameRangeLp: parameter error");
        return;
    }
    lsc = adxt->lsc;
    LSC_Stop(lsc);
    ADXT_EntryFnameRange(adxt, fname, ofst, nsct);
    LSC_SetLpFlg(lsc, 1);
    ADXT_StartSeamless(adxt);
}

void ADXT_StartAfsLp(AdxtObj *adxt, int ptid, unsigned int flid)
{
    LscObj *lsc;

    if (adxt == 0 || ptid >= 1 || flid > ADXT_MAX_FLID) {
        ADXERR_CallErrFunc1("E0405100 ADXT_StartAfsLp: parameter error");
        return;
    }
    lsc = adxt->lsc;
    LSC_Stop(lsc);
    ADXT_EntryAfs(adxt, ptid, flid);
    LSC_SetLpFlg(lsc, 1);
    ADXT_StartSeamless(adxt);
}

void ADXT_ReleaseSeamless(void)
{
}

int ADXT_GetNumFiles(AdxtObj *adxt)
{
    if (adxt == 0) {
        ADXERR_CallErrFunc1("E02080854 ADXT_GetNumFiles: parameter error");
        return -1;
    }
    return LSC_GetNumStm(adxt->lsc);
}

void ADXT_ResetEntry(AdxtObj *adxt)
{
    if (adxt == 0) {
        ADXERR_CallErrFunc1("E02080849 ADXT_ResetEntry: parameter error");
        return;
    }
    if (adxt->stat != ADXT_STAT_STOP) {
        return;
    }
    LSC_ResetEntry(adxt->lsc);
}
