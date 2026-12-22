/* SFPLY: the SFD handle, its states and its server step. MWSFD creates a handle (SFD_Create), starts and stops it, and calls
 * SFD_ExecOne each frame: that runs every stream module once and moves the handle from one state to the next.
 * SFD_GetFrm hands out the frame that is due. */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/mcp.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"

typedef void (*SfdPicFn)(SfdPly *hn, int ptype, SfdPlyInf *inf); /* SFD_COND_DEC_FN, SFD_COND_SKIP_FN */

void (*SFPLY_ResetPtsm)(SfdPtsm *ptsm) = 0; /* nobody sets it */
int (*sfmps_audio_fn)(void *obj, SfmpsWrInf *inf) = 0; /* nor this one, which sfmps.c calls */
static unsigned int sfply_last_hnctrl_wksiz = 0;
static void (*sfply_vbin_nest)(SfdPly *hn, SfdFrameInfo *frm) = 0;

#define COND_TBL_MARK 0x5A5A5A5A
#define HN_ALIGN 32
#define HN_WORK_MIN (sizeof(SfdPly) + HN_ALIGN) /* the handle begins at a multiple of it */

/* The conditions a new handle starts with; those left out are 0. */
const int SFPLY_cond_dfl[SFD_COND_NUM + 4] = {
    [SFD_COND_DEC_RECOVER] = 1,
    [SFD_COND_DEC_COND2] = 1,
    [SFD_COND_DEC_IPIC] = 1,
    [SFD_COND_DEC_PPIC] = 1,
    [SFD_COND_DEC_BPIC] = 1,
    [SFD_COND_VIDEO] = 1,
    [SFD_COND_AUDIO] = 1,
    [12] = 1,
    [13] = 1,
    [SFD_COND_SYNCMODE] = SFD_SYNCMODE_VSYNC,
    [17] = 1,
    [18] = -3,
    [19] = 1,
    [SFD_COND_ETIME] = SFD_ETIME_NONE,
    [SFD_COND_ETUNIT] = 1,
    [SFD_COND_PREP_NFRM] = 3,
    [24] = 4096,
    [SFD_COND_REPORT_ADXT_ERR] = 1,
    [SFD_COND_ADXT_SVR_FREQ] = 60,
    [SFD_COND_ADJUST_Y16] = 1,
    [SFD_COND_VIDEO_CH] = -1,
    [SFD_COND_AUDIO_CH] = -1,
    [SFD_COND_MAX_SKIP] = 1,
    [SFD_COND_NEVER_SKIP] = 1,
    [40] = -30000,
    [41] = -14000,
    [SFD_COND_DEC_LEAD_TIME] = 8000,
    [SFD_COND_DEC_LEAD_UNIT] = 59940,
    [SFD_COND_GETFRM_LEAD] = 4000,
    [SFD_COND_DRAW_LEAD] = 4000,
    [SFD_COND_SYNC_MARGIN] = 41,
    [SFD_COND_STAGNANT_SEC] = 5,
    [SFD_COND_TC_GAP_SEC] = 5,
    [SFD_COND_LIMIT_TIME] = 35820000, /* 9 h 57 min */
    [58] = 0x7FFFFFFF,
    [SFD_COND_TIMER_CH] = 1,
    [SFD_COND_TST_MOVAVE_RANGE] = 10,
    [SFD_COND_TST_TOLERANCE] = 16683,
    [SFD_COND_TST_EXCESS_ERR] = 200000,
    [SFD_COND_BPA] = 1,
    [SFD_COND_BPA_ON_USEC] = 66732,
    [SFD_COND_BPA_OFF_USEC] = 133464,
    [SFD_COND_BPA_OFF_SIZE] = 512000,
    [SFD_COND_TIME_BY_VBIN] = 1,
    [SFD_COND_TST] = 1,
    [SFD_COND_VIDEO_AUTO_OFF] = 1,
    [SFD_COND_AUDIO_AUTO_OFF] = 1,
    [81] = -1,
    [82] = -1,
    [97] = COND_TBL_MARK
};

int SFPL2_Pause(SfdPly *hn, unsigned int mode);
int sfpl2_PauseExec(SfdPly *hn, int mode);
int sfpl2_TrPause(SfdPly *hn, int mode);
void sfply_ChkCondDfl(void);
void sfply_ExecOne(SfdPly *hn);
void sfply_ExecOneSub(SfdPly *hn);
int sfply_TrExecServer(SfdPly *hn);
int sfply_StatStop(SfdPly *hn);
int sfply_StatPrep(SfdPly *hn);
int sfply_IsPrepEnd(SfdPly *hn);
void sfply_AdjustPrepEnd(SfdPly *hn);
void sfply_FixAvPlay(SfdPly *hn);
void sfply_AdjustSyncMode(SfdPly *hn);
void sfply_AdjustEtrg(SfdPly *hn);
int sfply_StatStby(SfdPly *hn);
int sfply_StatPlay(SfdPly *hn);
int sfply_StatFin(SfdPly *hn);
int sfply_IsStartSync(SfdPly *hn);
int sfply_ChkBpa(SfdPly *hn);
int sfply_IsBpaOn(SfdPly *hn);
int sfply_IsBpaOff(SfdPly *hn);
int sfply_IsAnyoneTerm(SfdPly *hn);
int sfply_EnoughViData(SfdPly *hn);
int sfply_EnoughAiData(SfdPly *hn);
int sfply_ChkFin(SfdPly *hn);
int sfply_IsEtime(SfdPly *hn);
int sfply_IsEtrg(SfdPly *hn);
int sfply_IsStagnant(SfdPly *hn);
int sfply_IsPlayTimeAutoStop(SfdPly *hn);
int sfply_Fin(SfdPly *hn);
int sfply_ChkCrePara(SfdCrePrm *prm);
int sfply_SearchFreeHn(void);
SfdPly *sfply_InitHn(SfdCrePrm *prm, int arg);
void sfply_InitMvInf(SfdMvInf *inf);
void sfply_InitPlyInf(SfdPlyInf *inf);
void sfply_InitFlowCnt(long long *cnt);
void sfply_InitTmrInf(SfdTmrInf *tmr);
int sfply_TrCreate(SfdPly *hn);
int sfply_TrDestroy(SfdPly *hn);
int sfply_Start(SfdPly *hn);
int sfply_TrStart(SfdPly *hn);
void SFPLY_SetResetFlg(int on);
int sfply_TrStop(SfdPly *hn);
int sfply_ResetHn(SfdPly *hn);

int SFD_GetPaStat(void *sfd) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_GET_PA_STAT));
        return 0;
    }
    return hn->pause;
}

int SFD_Pause(void *sfd, int sw) {
    SfdPly *hn = sfd;
    int mode;
    int pause;
    int result;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_PAUSE));
    }
    pause = hn->pause;
    if (sw == 0) {
        if (pause == 0) {
            return 0;
        }
        mode = SFD_PAUSE_OFF;
    } else if (pause == 0) {
        mode = SFD_PAUSE_ON;
    } else {
        mode = SFD_PAUSE_STEP;
    }
    hn->pause = sw;
    result = SFPL2_Pause(hn, mode);
    hn->pending = 1;
    return result;
}

int SFPL2_Pause(SfdPly *hn, unsigned int mode) {
    int r = 0;
    switch (mode) {
    case SFD_PAUSE_STEP:
        if (hn->stat == SFD_STAT_PLAY) r = sfpl2_PauseExec(hn, mode);
        break;
    case SFD_PAUSE_ON:
        if (++hn->pauseCnt == 1) r = sfpl2_PauseExec(hn, mode);
        break;
    case SFD_PAUSE_OFF:
        if (--hn->pauseCnt == 0) r = sfpl2_PauseExec(hn, SFD_PAUSE_OFF);
        break;
    }
    return r;
}

int sfpl2_PauseExec(SfdPly *hn, int mode) {
    if (hn->reqStat != SFD_STAT_STBY && hn->reqStat != SFD_STAT_PLAY) {
        return 0;
    }
    SFTIM_Pause(hn, mode);
    return sfpl2_TrPause(hn, mode);
}

int sfpl2_TrPause(SfdPly *hn, int mode) {
    int result = SFTRN_CallTrtTrif(hn, SFD_TR_AUDIO_OUT, SFD_TRF_PAUSE, mode, 0);
    if (result != 0) {
        return result;
    }
    return 0;
}

int SFD_Standby(void *sfd) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_STANDBY));
    }
    return SFPL2_Standby(hn);
}

int SFPL2_Standby(void *sfd) {
    SfdPly *hn = sfd;
    hn->reqStat = SFD_STAT_STBY;
    return 0;
}

int SFD_SetSpeed(void *sfd, int value) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_SPEED));
    }
    SFTIM_SetSpeed(hn, value);
    SFAOAP_SetSpeed(hn, value);
    return 0;
}

int SFD_SetAudioCh(void *sfd, int value) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_AUDIO_CH));
    }
    SFD_SetCond(hn, SFD_COND_AUDIO_CH, value);
    return 0;
}

int SFD_SetVideoCh(void *sfd, int value) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_VIDEO_CH));
    }
    SFD_SetCond(hn, SFD_COND_VIDEO_CH, value);
    return 0;
}

void SFPLY_Init(void) {
    sfply_ChkCondDfl();
    sfply_vbin_nest = 0;
}

/* Checks at the start of the library that the table of default conditions is complete, by the mark at its end. */
void sfply_ChkCondDfl(void) {
    /* A bug of the original: the mark is one entry further, so every SFD_Init records this error */
    if (SFPLY_cond_dfl[96] != COND_TBL_MARK) {
        SFLIB_SetErr(0, SFD_ERR_COND_TBL);
    }
}

void SFD_VbIn(void) {
    SFTIM_VbIn();
}

void SFD_VbOut(void) {
}

int SFD_IsHnSvrWait(void *sfd) {
    SfdPly *hn = sfd;
    if (hn->stat < SFD_STAT_STOP || hn->stat > SFD_STAT_PLAY) return 1;
    return hn->pending == 0;
}

int SFD_IsSvrWait(void) {
    SfdPly **slot = SFLIB_libwork.hn;
    int i;
    for (i = 0; i < SFD_NHN; i++) {
        SfdPly *hn = *slot++;
        if (hn != 0 && SFD_IsHnSvrWait(hn) == 0) {
            return 0;
        }
    }
    return 1;
}

int SFD_ExecOne(void *sfd) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_EXEC_ONE));
    }
    sfply_ExecOne(hn);
    return 0;
}

void SFD_ExecServer(void) {
    SfdPly **slot = SFLIB_libwork.hn;
    int i;
    for (i = 0; i < SFD_NHN; i++) {
        SfdPly *hn = *slot++;
        if (hn != 0) {
            sfply_ExecOne(hn);
        }
    }
    SFPLY_DecideSvrStat();
}

/* One server step of a handle, if anything has changed since the last (pending): from the preparation on the stream modules run,
 * then the state moves on. The step's run time is noted. */
void sfply_ExecOne(SfdPly *hn) {
    int st = hn->stat;
    long start;
    if (st < SFD_STAT_STOP || st > SFD_STAT_PLAY) return;
    if (hn->pending == 0) return;
    hn->pending = 0;
    start = UTY_GetTmr();
    if (st >= SFD_STAT_PREP && st <= SFD_STAT_PLAY) {
        sfply_ExecOneSub(hn);
    }
    st = hn->stat;
    switch (st) {
    case SFD_STAT_FREE:
        break;
    case SFD_STAT_STOP:
        st = sfply_StatStop(hn);
        break;
    case SFD_STAT_PREP:
        st = sfply_StatPrep(hn);
        break;
    case SFD_STAT_STBY:
        st = sfply_StatStby(hn);
        break;
    case SFD_STAT_PLAY:
        st = sfply_StatPlay(hn);
        break;
    case SFD_STAT_FIN:
        st = sfply_StatFin(hn);
        break;
    }
    hn->stat = st;
    SFTMR_AddTsum(&hn->tmr.tsum[SFD_TMR_SERVER], UTY_GetTmr() - start);
}

void sfply_ExecOneSub(SfdPly *hn) {
    sfply_TrExecServer(hn);
    SFSEE_ExecServer(hn);
}

int sfply_TrExecServer(SfdPly *hn) {
    return SFTRN_CallTrSetup(hn, SFD_TRF_EXEC_SERVER);
}

/* The next state of a handle that is stopped: it prepares as soon as a later state is asked for, and goes on to that from
 * there. */
int sfply_StatStop(SfdPly *hn) {
    int req = hn->reqStat;
    int st = hn->stat;
    if (req >= SFD_STAT_PREP && (req <= SFD_STAT_PLAY || req == SFD_STAT_FIN)) {
        st = SFD_STAT_PREP;
    }
    return st;
}

int sfply_StatPrep(SfdPly *hn) {
    int st = hn->stat;
    int req = hn->reqStat;
    if (sfply_IsPrepEnd(hn) == 0) {
        return st;
    }
    sfply_AdjustPrepEnd(hn);
    switch (req) {
    case SFD_STAT_PREP:
        st = SFD_STAT_PREP;
        break;
    case SFD_STAT_STBY:
        st = SFD_STAT_STBY;
        break;
    case SFD_STAT_PLAY:
    case SFD_STAT_FIN:
        if (sfply_IsStartSync(hn) != 0) {
            st = SFD_STAT_PLAY;
            sfply_TrStart(hn);
        } else {
            st = SFD_STAT_STBY;
        }
        break;
    }
    return st;
}

int sfply_IsPrepEnd(SfdPly *hn) {
    int video, audio;
    if (SFSET_GetCond(hn, SFD_COND_VIDEO) == 0) {
        video = 1;
    } else {
        video = SFTRN_GetPrepFlg(hn, SFD_TR_VIDEO_OUT);
        video |= SFTRN_GetTermFlg(hn, SFD_TR_VIDEO_OUT);
    }
    if (SFSET_GetCond(hn, SFD_COND_AUDIO) == 0) {
        audio = 1;
    } else {
        audio = SFTRN_GetPrepFlg(hn, SFD_TR_AUDIO_OUT);
        audio |= SFTRN_GetTermFlg(hn, SFD_TR_AUDIO_OUT);
    }
    if (video != 0 && audio != 0) return 1;
    return 0;
}

void sfply_AdjustPrepEnd(SfdPly *hn) {
    sfply_FixAvPlay(hn);
    sfply_AdjustSyncMode(hn);
    sfply_AdjustEtrg(hn);
}

/* Before the start: a stream of which nothing has come by now is not played. The seek record is told which are. */
void sfply_FixAvPlay(SfdPly *hn) {
    int *cond = hn->cond;
    if (cond[SFD_COND_VIDEO] == 1 && SFBUF_GetWTot(hn, SFD_BUF_VIDEO) == 0 && SFBUF_GetRTot(hn, SFD_BUF_VIDEO) == 0) {
        cond[SFD_COND_VIDEO] = 0;
    }
    if (cond[SFD_COND_AUDIO] == 1 && SFBUF_GetWTot(hn, SFD_BUF_AUDIO) == 0 && SFBUF_GetRTot(hn, SFD_BUF_AUDIO) == 0) {
        cond[SFD_COND_AUDIO] = 0;
    }
    SFSEE_FixAvPlay(hn, cond[SFD_COND_VIDEO], cond[SFD_COND_AUDIO]);
}

/* The clock cannot be a stream that is not played: without audio it is the V-sync, without video the audio. */
void sfply_AdjustSyncMode(SfdPly *hn) {
    int *cond = hn->cond;
    if (cond[SFD_COND_AUDIO] == 0 && cond[SFD_COND_SYNCMODE] == SFD_SYNCMODE_AUDIO) {
        SFSET_SetCond(hn, SFD_COND_SYNCMODE, SFD_SYNCMODE_VSYNC);
    }
    if (cond[SFD_COND_VIDEO] == 0 && cond[SFD_COND_SYNCMODE] == SFD_SYNCMODE_VSYNC) {
        SFSET_SetCond(hn, SFD_COND_SYNCMODE, SFD_SYNCMODE_AUDIO);
    }
}

/* A movie of one kind ends with that kind's output, whatever SFD_COND_ETRG says. */
void sfply_AdjustEtrg(SfdPly *hn) {
    int *cond = hn->cond;
    unsigned int streams; /* 1 audio, 2 video */
    int etrg;
    streams = 0;
    if (cond[SFD_COND_AUDIO] == 1)
        streams = 1;
    if (cond[SFD_COND_VIDEO] == 1)
        streams |= 2;
    switch (streams) {
    case 1:
        etrg = SFD_ETRG_AUDIO;
        break;
    case 2:
        etrg = SFD_ETRG_VIDEO;
        break;
    case 3:
        etrg = SFSET_GetCond(hn, SFD_COND_ETRG);
        if (etrg == SFD_ETRG_BOTH && (UTY_IsTmrVoid() != 0 || SFSET_GetCond(hn, SFD_COND_TST) == 0))
            etrg = SFD_ETRG_EITHER;
        break;
    default:
        etrg = SFD_ETRG_EITHER;
        break;
    }
    SFSET_SetCond(hn, SFD_COND_ETRG, etrg);
}

int sfply_StatStby(SfdPly *hn) {
    int st = hn->stat;
    switch (hn->reqStat) {
    case SFD_STAT_PREP:
        st = SFD_STAT_PREP;
        break;
    case SFD_STAT_STBY:
        st = SFD_STAT_STBY;
        break;
    case SFD_STAT_PLAY:
    case SFD_STAT_FIN:
        if (sfply_IsStartSync(hn) != 0) {
            st = SFD_STAT_PLAY;
            sfply_TrStart(hn);
        }
        break;
    }
    return st;
}

/* The next state of a handle that plays: it stays there until the end is asked for, by the application or by sfply_ChkFin,
 * which finds the movie's. sfply_ChkBpa pauses it while data is missing. After an error in one of the two the state is left
 * as it is. */
int sfply_StatPlay(SfdPly *hn) {
    int req;
    int st;
    if (sfply_ChkFin(hn) != 0 || sfply_ChkBpa(hn) != 0) {
        return hn->stat;
    }
    req = hn->reqStat;
    st = hn->stat;
    if (req >= SFD_STAT_PREP) {
        if (req <= SFD_STAT_PLAY) {
            return st;
        }
        if (req == SFD_STAT_FIN) {
            st = SFD_STAT_FIN;
        }
    }
    return st;
}

int sfply_StatFin(SfdPly *hn) {
    return hn->stat;
}

/* Whether the clock may start. When the application decides about drawing it waits for the first frame shown (SFD_OutDispSync),
 * but not longer than the drawing lead, and not when the movie is over already. */
int sfply_IsStartSync(SfdPly *hn) {
    int *cond = hn->cond;
    SfdTim *tim = &hn->tim;
    if (cond[SFD_COND_USR_DRAW_TIME] == 0) return 1;
    if (cond[SFD_COND_VIDEO] == 0) return 1;
    if (tim->disp_sync_cnt != 0) return 1;
    if (tim->wait_time >= cond[SFD_COND_DRAW_LEAD]) return 1;
    return sfply_IsEtrg(hn) != 0;
}

/* BPA: playback pauses by itself while data is missing. */
int sfply_ChkBpa(SfdPly *hn) {
    int cs;
    SfdPlyInf *inf = &hn->plyInf;
    int result;
    SFLIB_LockCs(&cs);
    result = 0;
    if (inf->bpaActive == 0) {
        if (sfply_IsBpaOn(hn) != 0) {
            inf->bpaActive = 1;
            inf->noSupply++;
            result = SFPL2_Pause(hn, SFD_PAUSE_ON);
        }
    } else if (sfply_IsBpaOff(hn) != 0) {
        inf->bpaActive = 0;
        result = SFPL2_Pause(hn, SFD_PAUSE_OFF);
    }
    SFLIB_UnlockCs(&cs);
    return result;
}

/* Whether playback has to pause for want of data: it is playing, no stream has ended, the video ring holds no whole picture and
 * the others nothing, and the clock has come closer to the last decoded frame than SFD_COND_BPA_ON_USEC. */
int sfply_IsBpaOn(SfdPly *hn) {
    SfdPlyInf *inf = &hn->plyInf;
    int time, unit;
    SfdTim *tim;
    int decunit, dectime;
    if (SFSET_GetCond(hn, SFD_COND_BPA) == 0) return 0;
    if (SFSET_GetCond(hn, SFD_COND_SYNCMODE) == SFD_SYNCMODE_NONE) return 0;
    if (hn->pause != 0) return 0;
    if (hn->stat != SFD_STAT_PLAY) return 0;
    if (sfply_IsAnyoneTerm(hn) != 0) return 0;
    if (SFSET_GetCond(hn, SFD_COND_VIDEO) == 1 && inf->vidShort == 0) return 0;
    if (SFSET_GetCond(hn, SFD_COND_AUDIO) == 1 && SFBUF_RingGetDataSiz(hn, SFD_BUF_AUDIO) > 0) return 0;
    if (SFTRN_IsSetup(hn, SFD_TR_SYSTEM) != 0 && SFBUF_RingGetDataSiz(hn, SFD_BUF_SYSTEM) > 0) return 0;
    if (SFSET_GetCond(hn, SFD_COND_VIDEO) == 1 && sfply_EnoughViData(hn) != 0) return 0;
    SFTIM_GetTime(hn, &time, &unit);
    tim = &hn->tim;
    decunit = tim->dec_unit;
    dectime = tim->dec_time;
    dectime -= UTY_MulDiv(SFSET_GetCond(hn, SFD_COND_BPA_ON_USEC), decunit, 1000000);
    if (time <= 0 || dectime <= 0) return 0;
    return SFD_CmpTime(time, unit, dectime, decunit) == 0;
}

/* Whether the pause for want of data ends: the end of a stream is known, one of the rings is well filled again, or enough video
 * is decoded ahead of the clock (SFD_COND_BPA_OFF_USEC). */
int sfply_IsBpaOff(SfdPly *hn) {
    int time, unit;
    SfdTim *tim;
    int decunit, dectime;
    if (sfply_IsAnyoneTerm(hn) != 0) return 1;
    if (SFSET_GetCond(hn, SFD_COND_VIDEO) == 1 && sfply_EnoughViData(hn) != 0) return 1;
    if (SFSET_GetCond(hn, SFD_COND_AUDIO) == 1 && sfply_EnoughAiData(hn) != 0) return 1;
    SFTIM_GetTime(hn, &time, &unit);
    tim = &hn->tim;
    decunit = tim->dec_unit;
    dectime = tim->dec_time;
    return SFD_CmpTime(time, unit, dectime - UTY_MulDiv(SFSET_GetCond(hn, SFD_COND_BPA_OFF_USEC), decunit, 1000000), decunit) != 0;
}

int sfply_IsAnyoneTerm(SfdPly *hn) {
    int result;
    unsigned int index;
    if (SFSET_GetCond(hn, SFD_COND_VIDEO) != 0 && SFTRN_GetTermFlg(hn, SFD_TR_VIDEO_OUT) != 0) {
        return 1;
    }
    if (SFSET_GetCond(hn, SFD_COND_AUDIO) != 0 && SFTRN_GetTermFlg(hn, SFD_TR_AUDIO_OUT) != 0) {
        return 1;
    }
    for (index = 0; index < SFD_BUF_NUM; index++) {
        result = SFBUF_GetTermFlg(hn, index);
        if (result != 0) {
            return 1;
        }
    }
    return result;
}

int sfply_EnoughViData(SfdPly *hn) {
    SfdSupplyPrm *sup = &hn->buf[hn->trn[SFD_TR_VIDEO].bufIn].u.ring.sup;
    SjObj *sj = sup->sj;
    int size = SJ_GetNumData(sj, SJ_LIN_DATA);
    if (size < sup->size * 80 / 100 && size < SFSET_GetCond(hn, SFD_COND_BPA_OFF_SIZE)) {
        return 0;
    }
    return 1;
}

int sfply_EnoughAiData(SfdPly *hn) {
    SfdSupplyPrm *sup = &hn->buf[hn->trn[SFD_TR_AUDIO].bufIn].u.ring.sup;
    SjObj *sj = sup->sj;
    if (SJ_GetNumData(sj, SJ_LIN_DATA) < sup->size * 80 / 100) {
        return 0;
    }
    return 1;
}

int sfply_ChkFin(SfdPly *hn) {
    if (sfply_IsEtime(hn) != 0 || sfply_IsEtrg(hn) != 0 || sfply_IsStagnant(hn) != 0 || sfply_IsPlayTimeAutoStop(hn) != 0) {
        return sfply_Fin(hn);
    }
    return 0;
}

/* Whether the application's end time (SFD_COND_ETIME) is reached. */
int sfply_IsEtime(SfdPly *hn) {
    int *cond = hn->cond;
    int time;
    int unit;
    int etime;
    int etunit;
    etime = cond[SFD_COND_ETIME];
    etunit = cond[SFD_COND_ETUNIT];
    if (etime == SFD_ETIME_NONE) {
        return 0;
    }
    SFTIM_GetTime(hn, &time, &unit);
    if (time < 0) {
        return 0;
    }
    return UTY_CmpTime(time, unit, etime, etunit) == 0;
}

/* Whether the outputs have ended that end the movie, by SFD_COND_ETRG: one kind, either or both. */
int sfply_IsEtrg(SfdPly *hn) {
    int *cond = hn->cond;
    int vidEnd;
    int audEnd;
    unsigned int etrg;
    int result;
    if (cond[SFD_COND_AUDIO] == 0 && cond[SFD_COND_VIDEO] == 0) {
        return 1;
    }
    vidEnd = SFTRN_GetTermFlg(hn, SFD_TR_VIDEO_OUT);
    audEnd = SFTRN_GetTermFlg(hn, SFD_TR_AUDIO_OUT);
    etrg = SFSET_GetCond(hn, SFD_COND_ETRG);
    result = 0;
    switch (etrg) {
    case SFD_ETRG_BOTH:
        result = audEnd & vidEnd;
        break;
    case SFD_ETRG_AUDIO:
        result = audEnd;
        break;
    case SFD_ETRG_VIDEO:
        result = vidEnd;
        break;
    case SFD_ETRG_EITHER:
        result = audEnd | vidEnd;
        break;
    }
    return result;
}

int sfply_IsStagnant(SfdPly *hn) {
    SfdPlyInf *inf = &hn->plyInf;
    if (hn->stat != SFD_STAT_PLAY || hn->pause == 1 || inf->bpaActive == 1) return 0;
    return SFTIM_IsStagnant(hn) != 0;
}

/* Whether the time limit SFD_COND_LIMIT_TIME, in milliseconds, is reached. It is not looked at during a pause. */
int sfply_IsPlayTimeAutoStop(SfdPly *hn) {
    SfdPlyInf *inf = &hn->plyInf;
    int time, unit;
    if (hn->stat != SFD_STAT_PLAY || hn->pause == 1 || inf->bpaActive == 1) return 0;
    if (SFTIM_GetTimeSub(hn, &time, &unit) != 0) return 0;
    if (time < 0) return 0;
    return SFD_CmpTime(SFSET_GetCond(hn, SFD_COND_LIMIT_TIME), 1000 /* ms */, time, unit) != 0;
}

int sfply_Fin(SfdPly *hn) {
    int ok = sfply_TrStop(hn);
    if (ok == 0) {
        hn->reqStat = SFD_STAT_FIN;
    }
    return ok;
}

int SFPLY_DecideSvrStat(void) {
    int count[3];
    int cs;
    SfdPly **slot;
    int i;
    int stat;
    SFLIB_LockCs(&cs);
    count[SFD_SVRSTAT_IDLE] = 0;
    count[SFD_SVRSTAT_BUSY] = 0;
    count[SFD_SVRSTAT_END] = 0;
    slot = SFLIB_libwork.hn;
    for (i = 0; i < SFD_NHN; i++) {
        SfdPly *hn = *slot++;
        if (hn != 0) {
            int st = hn->stat;
            if (st == SFD_STAT_FREE) {
                stat = SFD_SVRSTAT_IDLE;
            } else if (st == SFD_STAT_FIN || st < 0) {
                stat = SFD_SVRSTAT_END;
            } else {
                stat = SFD_SVRSTAT_BUSY;
            }
            count[stat]++;
        }
    }
    if (count[SFD_SVRSTAT_BUSY] != 0) {
        stat = SFD_SVRSTAT_BUSY;
    } else if (count[SFD_SVRSTAT_END] != 0) {
        stat = SFD_SVRSTAT_END;
    } else {
        stat = SFD_SVRSTAT_IDLE;
    }
    SFLIB_libwork.sysStat = stat;
    SFLIB_UnlockCs(&cs);
    return stat;
}

/* Creates a handle in the work area of prm and enters it in the library's table; 0 when a parameter is wrong or no place is
 * free. `arg` is passed on, but nothing uses it. */
void *SFD_Create(SfdCrePrm *prm, int arg) {
    SfdPly **handles = SFLIB_libwork.hn;
    int slot;
    SfdPly *hn;
    if (sfply_ChkCrePara(prm) != 0) {
        return 0;
    }
    slot = sfply_SearchFreeHn();
    if (slot == -1) {
        SFLIB_SetErr(0, SFD_ERR_NO_FREE_HN);
        return 0;
    }
    hn = sfply_InitHn(prm, arg);
    handles[slot] = hn;
    return hn;
}

int sfply_ChkCrePara(SfdCrePrm *prm) {
    if (prm->bufWork == 0) {
        return SFLIB_SetErr(0, SFD_ERR_NO_BUFWORK);
    }
    if (prm->workSize < HN_WORK_MIN) {
        return SFLIB_SetErr(0, SFD_ERR_WORK_SIZE);
    }
    return 0;
}

int sfply_SearchFreeHn(void) {
    SfdPly **slot = SFLIB_libwork.hn;
    int i;
    for (i = 0; i < SFD_NHN; i++) {
        if (*slot++ == 0) {
            return i;
        }
    }
    return -1;
}

/* Builds a handle in the caller's work area, which has the same size for every handle. */
SfdPly *sfply_InitHn(SfdCrePrm *prm, int arg) {
    SfdPly *hn;
    char *work = prm->work;
    unsigned int wksiz = prm->workSize;
    unsigned int nword = wksiz >> 2;

    if (work == 0)
        return 0;
    if (wksiz == 0 || wksiz > 2 * HN_WORK_MIN)
        return 0;
    if (sfply_last_hnctrl_wksiz != 0 && sfply_last_hnctrl_wksiz != wksiz)
        return 0;
    sfply_last_hnctrl_wksiz = wksiz;
    UTY_MemsetDword(work, 0, nword);
    hn = (SfdPly *)(((unsigned int)work + HN_ALIGN - 1) & ~(HN_ALIGN - 1));
    hn->stat = hn->reqStat = SFD_STAT_FREE;
    prm->bufWork = (char *)(((unsigned int)prm->bufWork + HN_ALIGN - 1) & ~(HN_ALIGN - 1));
    hn->cre = *prm;
    hn->pause = 0;
    hn->pending = 1;
    hn->pauseCnt = 0;
    SFHDS_InitFhd(&hn->hdr);
    sfply_InitMvInf(&hn->mvInf);
    sfply_InitPlyInf(&hn->plyInf);
    sfply_InitTmrInf(&hn->tmr);
    SFLIB_InitErrInf(&hn->err);
    MEM_Copy(hn->cond, SFLIB_libwork.cond, sizeof(hn->cond));
    MEM_Copy(hn->cond2, SFLIB_libwork.cond, sizeof(hn->cond2));
    SFTIM_InitHn(hn, &hn->tim);
    if (SFBUF_InitHn(hn, hn->buf, prm) != 0)
        return 0;
    SFTRN_InitHn(hn, hn->trn, prm, arg);
    SFSEE_InitHn(&hn->see);
    if (sfply_TrCreate(hn) != 0)
        return 0;
    hn->reqStat = SFD_STAT_STOP;
    hn->stat = SFD_STAT_STOP;
    return hn;
}

void sfply_InitMvInf(SfdMvInf *inf) {
    UTY_MemsetDword(inf, 0, sizeof(SfdMvInf) / 4);
    inf->width = 0;
    inf->height = 0;
    inf->mbWidth = 0;
    inf->mbHeight = 0;
    inf->bitRate = 0;
    inf->frameRate = 0;
    inf->muxRate = 0;
    inf->vbvSize = 0;
    inf->fixedFlag = 1;
    inf->audioBound = -1;
    inf->videoBound = -1;
    inf->privateBound = -1;
}

void sfply_InitPlyInf(SfdPlyInf *inf) {
    UTY_MemsetDword(inf, 0, sizeof(SfdPlyInf) / 4);
    inf->numTotalDec = 0;
    inf->numSkip = 0;
    inf->dctCnt[0] = 0;
    inf->dctCnt[1] = 0;
    inf->numSkipEmptyB = 0;
    inf->frmOut = 0;
    inf->bpaActive = 0;
    inf->noSupply = 0;
    inf->vidShort = 0;
    inf->noFreeFrm = 0;
    inf->lockCnt = 0;
    sfply_InitFlowCnt(&inf->sysFlow);
    sfply_InitFlowCnt(&inf->vidFlow);
    sfply_InitFlowCnt(&inf->audInWr);
    sfply_InitFlowCnt(&inf->audSjWr);
}

/* One of the three-counter groups at the end of SfdPlyInf. */
void sfply_InitFlowCnt(long long *cnt) {
    cnt[0] = 0;
    cnt[1] = 0;
    cnt[2] = 0;
}

/* The run times: 0 for all pictures, 1 to 4 by picture type (I, P, B, D), 5 for the whole server step. */
void sfply_InitTmrInf(SfdTmrInf *tmr) {
    int i;
    UTY_MemsetDword(tmr, 0, sizeof(SfdTmrInf) / 4); /* words */
    for (i = 0; i < SFD_TMR_SERVER; i++) {
        SFTMR_InitTsum(&tmr->tsum[i]);
    }
    SFTMR_InitTsum(&tmr->tsum[SFD_TMR_SERVER]);
}

void SFPLY_AddDecPic(SfdPly *hn, int delta, int ptype) {
    SfdPlyInf *inf = &hn->plyInf;
    SfdPicFn fn;
    inf->numTotalDec += delta;
    fn = (SfdPicFn)SFSET_GetCond(hn, SFD_COND_DEC_FN);
    if (fn != 0) {
        fn(hn, ptype, inf);
    }
}

void SFPLY_AddSkipPic(void *sfd, int delta, int ptype) {
    SfdPly *hn = sfd;
    SfdPlyInf *inf = &hn->plyInf;
    SfdPicFn fn;
    inf->numSkip += delta;
    fn = (SfdPicFn)SFSET_GetCond(hn, SFD_COND_SKIP_FN);
    if (fn != 0) {
        fn(hn, ptype, inf);
    }
}

int sfply_TrCreate(SfdPly *hn) {
    return SFTRN_CallTrSetup(hn, SFD_TRF_CREATE);
}

int SFD_Destroy(void *sfd) {
    SfdPly *hn = sfd;
    int result;
    SfdPly **handles;
    int i;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_DESTROY));
    }
    SFPLY_Stop(hn);
    SFHDS_FinishFhd(&hn->hdr);
    SFBUF_DestroySj(hn);
    result = sfply_TrDestroy(hn);
    handles = SFLIB_libwork.hn;
    for (i = 0; i < SFD_NHN; i++) {
        if (handles[i] == hn) {
            handles[i] = 0;
        }
    }
    return result;
}

int sfply_TrDestroy(SfdPly *hn) {
    hn->stat = SFD_STAT_FREE;
    hn->reqStat = SFD_STAT_FREE;
    return SFTRN_CallTrSetup(hn, SFD_TRF_DESTROY);
}

int SFD_Start(void *sfd) {
    SfdPly *hn = sfd;
    int result;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_START));
    }
    if (SFSET_GetCond(hn, SFD_COND_HEAD_ANALY) == 1) {
        result = SFPL2_Standby(hn);
    } else {
        result = sfply_Start(hn);
    }
    hn->pending = 1;
    return result;
}

int sfply_Start(SfdPly *hn) {
    hn->reqStat = SFD_STAT_PLAY;
    return 0;
}

int sfply_TrStart(SfdPly *hn) {
    int result = SFTRN_CallTrtTrif(hn, SFD_TR_AUDIO_OUT, SFD_TRF_START, 0, 0);
    if (result != 0) {
        return result;
    }
    return 0;
}

int SFD_Stop(void *sfd) {
    SfdPly *hn = sfd;
    int result;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_STOP));
    }
    result = SFPLY_Stop(hn);
    hn->pending = 1;
    return result;
}

int SFPLY_Stop(void *sfd) {
    SfdPly *hn = sfd;
    int result;
    if (hn->stat == SFD_STAT_STOP) {
        return 0;
    }
    result = sfply_TrStop(hn);
    if (result != 0) {
        return result;
    }
    hn->reqStat = SFD_STAT_FREE;
    hn->stat = SFD_STAT_FREE;
    SFPLY_SetResetFlg(1);
    result = sfply_ResetHn(hn);
    SFPLY_SetResetFlg(0);
    return result;
}

void SFPLY_SetResetFlg(int on) {
    SFLIB_libwork.reset.active = on;
}

int SFPLY_GetResetFlg(void) {
    return SFLIB_libwork.reset.active;
}

int sfply_TrStop(SfdPly *hn) {
    int result;
    if (hn->stat == SFD_STAT_PLAY) {
        result = SFTRN_CallTrtTrif(hn, SFD_TR_AUDIO_OUT, SFD_TRF_STOP, 0, 0);
        if (result != 0) {
            return result;
        }
    }
    hn->stat = SFD_STAT_STOP;
    hn->reqStat = SFD_STAT_STOP;
    return 0;
}

/* Builds the handle anew in the same work area. What the application has set on it is read before and set again after. */
int sfply_ResetHn(SfdPly *hn) {
    int nmpv;
    SfdCrePrm prm;
    SfdBufStat inf;
    int cond[SFD_COND_NUM];
    int mpvcond[16];
    SfdPtsm ptsm;
    int keepsup;
    int supply = 0;
    SfdErrFn errfn;
    void *errobj;
    SfdTimeFn usrtimefn;
    SfdExtClockFn extfn;
    int extwrap;
    int extobj;
    SfdIsSkipFn isskipfn;
    int speed;
    SfdRec *see;
    int byterate;
    int fsize;
    int tottime;
    int tunit;
    int seekpos;
    SfdRing *ptsque;
    SfdItem *ptsent;
    int ptssiz;
    int ret;

    prm = hn->cre;
    keepsup = hn->cond[SFD_COND_KEEPSUP];
    if (keepsup) {
        SFD_GetWritePtr(hn, &inf);
        supply = inf.tailLen;
    }
    SFHDS_FinishFhd(&hn->hdr);
    SFBUF_DestroySj(hn);
    errfn = hn->err.func;
    errobj = hn->err.obj;
    ptsm = hn->tim.ptsm;
    usrtimefn = hn->tim.timefn[SFD_SYNCMODE_USR_FN];
    extfn = hn->tim.ext_fn;
    extwrap = hn->tim.ext_wrap;
    extobj = hn->tim.ext_obj;
    isskipfn = hn->tim.isSkipFn;
    speed = hn->tim.speed;
    see = hn->see.rec;
    if (see != 0) {
        byterate = see->byterate;
        fsize = see->fsize;
        tottime = see->tottime;
        tunit = see->tunit;
        seekpos = see->seekpos;
    } else {
        seekpos = 0;
        tunit = 0;
        tottime = 0;
        fsize = 0;
        byterate = 0;
    }
    ptsque = &hn->buf[SFD_BUF_VIDEO].u.ring.ptsque;
    ptssiz = ptsque->size * sizeof(SfdItem);
    ptsent = ptsque->items;
    nmpv = SFMPV_SaveCond(hn, mpvcond, sizeof(mpvcond));
    ret = sfply_TrDestroy(hn);
    if (ret != 0) {
        return ret;
    }
    MEM_Copy(cond, hn->cond2, sizeof(cond));
    hn = sfply_InitHn(&prm, 0);
    if (hn == 0) {
        return SFLIB_SetErr(0, SFD_ERR_RESET);
    }
    MEM_Copy(hn->cond, cond, sizeof(cond));
    MEM_Copy(hn->cond2, cond, sizeof(cond));
    SFMPV_RestoreCond(hn, mpvcond, nmpv);
    if (keepsup) {
        ret = SFD_GetWritePtr(hn, &inf);
        if (ret != 0) {
            return ret;
        }
        ret = SFD_AddWritePtr(hn, supply, inf.tailLen);
        if (ret != 0) {
            return ret;
        }
        SFD_TermSupply(hn);
    }
    if (errfn != 0) {
        SFD_SetErrFn(hn, errfn, errobj);
    }
    if (usrtimefn != 0) {
        SFD_SetUsrTimeFn(hn, usrtimefn);
    }
    if (extfn != 0) {
        SFD_SetExtClockFn(hn, extfn, extwrap, extobj);
    }
    if (isskipfn != 0) {
        SFD_SetUsrIsSkipFn(hn, isskipfn);
    }
    if (speed != SFTIM_SPEED_NORMAL) {
        SFD_SetSpeed(hn, speed);
    }
    if (ptsm.mgr != 0) {
        hn->tim.ptsm = ptsm;
        if (SFPLY_ResetPtsm != 0) {
            SFPLY_ResetPtsm(&ptsm);
        }
    }
    if (see != 0) {
        SFD_EntrySeek(hn, see);
        SFD_SetByteRate(hn, byterate);
        SFD_SetFileSize(hn, fsize);
        SFD_SetTotTime(hn, tottime, tunit);
        SFD_SetSeekPos(hn, seekpos);
    }
    if (ptsent != 0) {
        SFD_SetVideoPts(hn, ptsent, ptssiz);
    }
    return 0;
}

int SFD_GetWritePtr(void *sfd, SfdBufStat *inf) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_GET_WRITE_PTR));
    }
    return SFTRN_CallTrtTrif(hn, SFD_TR_INPUT, SFD_TRF_GET_WRITE, (int)inf, 0);
}

int SFD_AddWritePtr(void *sfd, int len, int tail) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_ADD_WRITE_PTR));
    }
    return SFTRN_CallTrtTrif(hn, SFD_TR_INPUT, SFD_TRF_ADD_WRITE, len, tail);
}

int SFD_TermSupply(void *sfd) {
    SfdPly *hn = sfd;
    int id;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_ADD_WRITE_PTR));
    }
    id = hn->trn[SFD_TR_INPUT].bufOut[0];
    if (SFBUF_GetTermFlg(hn, id) == 1) {
        return 0;
    }
    SFBUF_SetTermFlg(hn, id, 1);
    hn->pending = 1;
    return 0;
}

int SFPLY_IsTermSupply(SfdPly *hn) {
    return SFBUF_GetTermFlg(hn, hn->trn[SFD_TR_INPUT].bufOut[0]) != 0;
}

/* Hands out the frame that is due, or 0 in *out. It stays the application's until SFD_RelFrm. (sfply_vbin_nest is a hook that is
 * told of each frame.) */
int SFD_GetFrm(void *sfd, SfdFrameInfo **out) {
    SfdPly *hn = sfd;
    int result;
    SfdFrameInfo *frm;
    *out = 0;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_GET_FRM));
    }
    result = SFTRN_CallTrtTrif(hn, SFD_TR_VIDEO_OUT, SFD_TRF_GET_READ, (int)out, 0);
    frm = *out;
    if (frm != 0) {
        hn->plyInf.frmOut = 1;
    }
    if (sfply_vbin_nest != 0) {
        sfply_vbin_nest(hn, frm);
    }
    return result;
}

int SFD_RelFrm(void *sfd, SfdFrameInfo *frm) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_REL_FRM));
    }
    hn->plyInf.frmOut = 0;
    return SFTRN_CallTrtTrif(hn, SFD_TR_VIDEO_OUT, SFD_TRF_ADD_READ, (int)frm, 0);
}

int SFD_SetSupplySj(void *sfd, SfdSupplyPrm *prm) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_SUPPLY_SJ));
    }
    return SFBUF_SetSupplySj(hn, prm);
}
