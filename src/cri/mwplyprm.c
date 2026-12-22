/* MWPLY: the settings of a player and what it tells about itself. The functions of CRI's public header check the handle, then pass
 * the call to SFD, ADXT or the file stream. */
#include "dw4/cri/mwply.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/mpv.h"

void *MWSFD_GetAdxtHn(MwsfdPly *ply);
int mwPlyGetNumSkipDec(MwsfdPly *ply);
void mwply_SetPicSkip(MwsfdPly *ply, int mode, int param);
void MWSFD_GetPlyInf(MwsfdPly *ply, SfdPlyInf *inf);
void MWSFD_GetMvInf(MwsfdPly *ply, SfdMvInf *inf);
int mwPlyGetNumSkipEmptyB(MwsfdPly *ply);

void mwPlySetAudioSw(MwsfdPly *ply, int sw) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122617 mwPlySetAudioSw: handle is invalid.");
        return;
    }
    SFD_SetCond(ply->sfd, SFD_COND_AUDIO, sw);
}

void mwPlySetVideoSw(MwsfdPly *ply, int sw) {
    SFD_SetCond(ply->sfd, SFD_COND_VIDEO, sw);
}

void *mwPlyGetSfdHn(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122640: mwPlyGetSfdHn: handle is invalid.");
        return 0;
    }
    return ply->sfd;
}

void *mwPlyGetAdxtHn(MwsfdPly *ply) {
    if (!MWSFD_IsEnableHndl(ply)) {
        MWSFSVM_Error("E1122639: mwPlyGetAdxtHn: handle is invalid.");
        return 0;
    }
    return MWSFD_GetAdxtHn(ply);
}

int mwPlyGetNumDropFrm(MwsfdPly *ply) {
    int numSkipDec;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E202232: mwPlyGetNumDropFrm: handle is invalid.");
        return 0;
    }
    numSkipDec = mwPlyGetNumSkipDec(ply);
    return numSkipDec + mwPlyGetNumSkipDisp(ply);
}

int mwPlyGetNumSkipDec(MwsfdPly *ply) {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122619: mwPlyGetNumSkipDec: handle is invalid.");
        return 0;
    }
    SFD_GetPlyInf(mwPlyGetSfdHn(ply), &inf);
    return inf.numSkip - inf.numSkipEmptyB;
}

/* mode 1: such pictures are not decoded. */
void mwPlySetPpicSkip(MwsfdPly *ply, int mode) {
    mwply_SetPicSkip(ply, mode, SFD_COND_DEC_PPIC);
}

void mwPlySetBpicSkip(MwsfdPly *ply, int mode) {
    mwply_SetPicSkip(ply, mode, SFD_COND_DEC_BPIC);
}

void mwply_SetPicSkip(MwsfdPly *ply, int mode, int param) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122628: mwPlySetBpicSkip mwPlySetPpicSkip: handle is invalid.");
        return;
    }
    SFD_SetCond(ply->sfd, param, mode != 1);
}

void mwPlySetAudioCh(MwsfdPly *ply, int ch) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122616 mwPlySetAudioCh: handle is invalid.");
        return;
    }
    if (SFD_SetAudioCh(ply->sfd, ch) != 0) {
        MWSFSVM_Error("E10911A mwPlySetAudioCh: Invalid ch no.");
        return;
    }
}

int mwPlyGetAudioCh(MwsfdPly *ply) {
    return SFD_GetAudioCh(ply->sfd);
}

int mwPlyGetNumAudioCh(MwsfdPly *ply) {
    SfdMvInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E2080801 mwPlyGetNumAudioCh: handle is invalid.");
        return -1;
    }
    MWSFD_GetMvInf(ply, &inf);
    return inf.audioBound;
}

void mwPlySetVideoCh(MwsfdPly *ply, int ch) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E2080601 mwPlySetVideoCh: handle is invalid.");
        return;
    }
    if (SFD_SetVideoCh(ply->sfd, ch) != 0) {
        MWSFSVM_Error("E2080602 mwPlySetVideoCh: Invalid ch no.");
        return;
    }
}

int mwPlyGetVideoCh(MwsfdPly *ply) {
    return SFD_GetVideoCh(ply->sfd);
}

int mwPlyGetNumVideoCh(MwsfdPly *ply) {
    SfdMvInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E2080802 mwPlyGetNumVideoCh: handle is invalid.");
        return -1;
    }
    MWSFD_GetMvInf(ply, &inf);
    return inf.videoBound;
}

void MWSFD_GetPlyInf(MwsfdPly *ply, SfdPlyInf *inf) {
    SFD_GetPlyInf(ply->sfd, inf);
}

void MWSFD_GetMvInf(MwsfdPly *ply, SfdMvInf *inf) {
    SFD_GetMvInf(ply->sfd, inf);
}

void MWSFD_SetCond(MwsfdPly *ply, int param, int value) {
    void *sfd = 0;

    if (ply != 0) {
        sfd = ply->sfd;
    }
    SFD_SetCond(sfd, param, value);
}

void MWSFD_GetCond(MwsfdPly *ply, int param, int *value) {
    void *sfd = 0;

    if (ply != 0) {
        sfd = ply->sfd;
    }
    SFD_GetCond(sfd, param, value);
}

void *MWSFD_GetStmHn(MwsfdPly *ply) {
    return ply->stm;
}

int MWSFD_GetInputSjBufSize(MwsfdPly *ply) {
    return ply->inputBufSize;
}

void MWSFD_SetFlowLimit(MwsfdPly *ply, int limit, int cap) {
    MWSTM_SetFlowLimit(ply->stm, limit, cap);
    MWSFLSC_SetFlowLimit(ply, limit);
}

void MWSFD_GetFlowLimit(MwsfdPly *ply, int *limit, int *cap) {
    MWSTM_GetFlowLimit(ply->stm, limit, cap);
}

/* How many sectors of the movie file are read at a time. Nothing in the game calls it. */
int MWSFD_SetRdSct(MwsfdPly *ply, int value) {
    return MWSTM_SetRdSct(ply->stm, value);
}

/* Its neighbour by name for the sectors of a transfer; the stream's side is empty and returns 0. Nothing calls it. */
int MWSFD_SetTrSct(MwsfdPly *ply) {
    return MWSTM_SetTrSct(ply->stm);
}

void MWSFD_AdjustGetFrmTiming(MwsfdPly *ply, int value) {
    SFD_SetCond(ply->sfd, SFD_COND_GETFRM_LEAD, value);
}

int MWSFD_IsEnableHndl(MwsfdPly *ply) {
    int used = 0;

    if (ply != 0) {
        used = ply->used;
    }
    return used;
}

struct LscObj *MWSFD_GetLscHn(MwsfdPly *ply) {
    return ply->lsc;
}

void *MWSFD_GetAdxtHn(MwsfdPly *ply) {
    return ply->adxt;
}

void *MWSFD_GetSfxHn(MwsfdPly *ply) {
    return ply->sfx;
}

/* the limit is given in seconds and kept in milliseconds */
void mwPlySetLimitTime(MwsfdPly *ply, int sec) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122625: mwPlySetLimitTime: handle is invalid.");
        return;
    }
    MWSFD_SetCond(ply, SFD_COND_LIMIT_TIME, sec * 1000);
}

/* The state while playing is taken from the SFD handle, which still plays or has finished: MWSFD_STAT_PLAYING both times. */
int mwSfdGetStat(MwsfdPly *ply) {
    int stat;
    int sfdStat;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFLIB_SetErrCode(MWSFD_ERR_HN);
        MWSFSVM_Error("W2004 mwSfdGetStat: handle is invalid");
        return 0;
    }
    stat = ply->stat;
    if (stat == MWSFD_STAT_PLAYING) {
        sfdStat = SFD_GetHnStat(ply->sfd);
        if (sfdStat == SFD_STAT_PLAY || sfdStat == SFD_STAT_FIN) {
            return MWSFD_STAT_PLAYING;
        }
        return (sfdStat < 0) ? MWSFD_STAT_ERROR : MWSFD_STAT_PREP;
    }
    return stat;
}

void mwPlySetAsync(MwsfdPly *ply, int on) {
    void *sfd = ply->sfd;

    if (on == 0) {
        SFD_SetCond(sfd, SFD_COND_SYNCMODE, SFD_SYNCMODE_NONE);
        return;
    }
    if (ply->cre.type == MWSFD_FTYPE_SFD) {
        SFD_SetCond(sfd, SFD_COND_SYNCMODE, SFD_SYNCMODE_AUDIO);
        return;
    }
    SFD_SetCond(sfd, SFD_COND_SYNCMODE, SFD_SYNCMODE_VSYNC);
}

void mwPlySetSyncMode(MwsfdPly *ply, int mode) {
    void *sfd;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122626: mwPlySetSyncMode: handle is invalid.");
        return;
    }
    sfd = ply->sfd;
    if (mode == MWSFD_SYNCMODE_NONE) {
        SFD_SetCond(sfd, SFD_COND_SYNCMODE, SFD_SYNCMODE_NONE);
        return;
    }
    if (mode == MWSFD_SYNCMODE_VSYNC) {
        SFD_SetCond(sfd, SFD_COND_SYNCMODE, SFD_SYNCMODE_VSYNC);
        return;
    }
    if (mode == MWSFD_SYNCMODE_AUDIO) {
        if (ply->cre.type == MWSFD_FTYPE_SFD) {
            SFD_SetCond(sfd, SFD_COND_SYNCMODE, SFD_SYNCMODE_AUDIO);
            return;
        }
        SFD_SetCond(sfd, SFD_COND_SYNCMODE, SFD_SYNCMODE_VSYNC);
        return;
    }
    if (mode != MWSFD_SYNCMODE_EXT_CLOCK)
        return;
    SFD_SetCond(sfd, SFD_COND_SYNCMODE, SFD_SYNCMODE_EXT_CLOCK);
    SFD_SetCond(sfd, SFD_COND_TIME_BY_VBIN, 1);
}

int mwPlyGetSyncMode(MwsfdPly *ply) {
    int value;
    int mode;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E2010802: mwPlyGetSyncMode: handle is invalid.");
        return -1;
    }
    SFD_GetCond(ply->sfd, SFD_COND_SYNCMODE, &value);
    switch (value) {
    case SFD_SYNCMODE_NONE:
        mode = MWSFD_SYNCMODE_NONE;
        break;
    case SFD_SYNCMODE_VSYNC:
        mode = MWSFD_SYNCMODE_VSYNC;
        break;
    case SFD_SYNCMODE_AUDIO:
        mode = MWSFD_SYNCMODE_AUDIO;
        break;
    default:
        MWSFSVM_Error("E2010803: mwPlyGetSyncMode: mode is invalid.");
        mode = -1;
        break;
    }
    return mode;
}

int mwPlyGetNumDecPool(MwsfdPly *ply) {
    int num;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122621: mwPlyGetNumDecPool: handle is invalid.");
        return 0;
    }
    if (SFD_GetNumFrm(ply->sfd, &num) != 0) {
        MWSFSVM_Error("E1121601 mwPlyGetNumDecPool");
    }
    return num;
}

int mwPlyGetNumTotalDec(MwsfdPly *ply) {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122620: mwPlyGetNumTotalDec: handle is invalid.");
        return 0;
    }
    MWSFD_GetPlyInf(ply, &inf);
    return inf.numTotalDec;
}

int mwPlyGetNumIbufRoom(MwsfdPly *ply) {
    SfdBufStat stat;

    SFD_GetWritePtr(ply->sfd, &stat);
    return stat.ck0.len + stat.ck1.len;
}

/* The time is count/unit seconds; an invalid handle, a failed read or a negative count read 0/1. */
void mwSfdGetTime(MwsfdPly *ply, int *count, int *unit) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122603 mwSfdGetTime; handle is invalid.");
        *count = 0;
        *unit = 1;
        return;
    }
    if (SFD_GetTime(ply->sfd, count, unit) != 0) {
        MWSFLIB_SetErrCode(MWSFD_ERR_SFD_GETTIME);
        MWSFSVM_Error("E2006 mwSfdGetTime; can't get time");
        *count = 0;
        *unit = 1;
    }
    if (*count < 0) {
        *count = 0;
        *unit = 1;
    }
}

void mwPlySetFastHalfpel(MwsfdPly *ply, int value) {
    void *sfd = 0;

    if (ply != 0) {
        sfd = ply->sfd;
    }
    SFD_SetMpvCond(sfd, MPV_COND_FAST_HALFPEL, value);
}

void mwPlySetAdjustY16(MwsfdPly *ply, int value) {
    void *sfd = 0;

    if (ply != 0) {
        sfd = ply->sfd;
    }
    SFD_SetMpvCond(sfd, MPV_COND_ADJUST_Y16, value);
}

void mwSfdSetOutVol(MwsfdPly *ply, int vol) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122605 mwSfdSetOutVol: handle is invalid.");
        return;
    }
    MWSFRNA_SetOutVol(ply, vol);
    MWSST_SetOutVol(&ply->sst, vol);
}

/* The ADXT volume wins unless it is 0, then the SST's. */
int mwSfdGetOutVol(MwsfdPly *ply) {
    int adxtVol, inputVol, vol;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122606 mwSfdGetOutVol: handle is invalid.");
        return 0;
    }
    adxtVol = MWSFRNA_GetOutVol(ply);
    inputVol = MWSST_GetOutVol(&ply->sst);
    if (adxtVol == inputVol) {
        vol = adxtVol;
    } else if (adxtVol != 0) {
        vol = adxtVol;
    } else {
        vol = inputVol;
    }
    return vol;
}

void mwSfdSetOutPan(MwsfdPly *ply, int channel, int pan) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122607 mwSfdSetOutPan: handle is invalid.");
        return;
    }
    MWSFRNA_SetOutPan(ply, channel, pan);
}

int mwSfdGetOutPan(MwsfdPly *ply, int channel) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122608 mwSfdGetOutPan: handle is invalid.");
        return 0;
    }
    return MWSFRNA_GetOutPan(ply, channel);
}

void mwPlySetIpicOnly(MwsfdPly *ply, int on) {
    void *sfd = 0;

    if (ply != 0) {
        sfd = ply->sfd;
    }
    if (on == 1) {
        SFD_SetMpvCond(sfd, MPV_COND_IPIC_ONLY, 1);
        return;
    }
    SFD_SetMpvCond(sfd, MPV_COND_IPIC_ONLY, 0);
}

void mwPlySetNeverSkip(MwsfdPly *ply, int on) {
    void *sfd = ply->sfd;

    if (on == 1) {
        SFD_SetCond(sfd, SFD_COND_NEVER_SKIP, 1);
        return;
    }
    SFD_SetCond(sfd, SFD_COND_NEVER_SKIP, 0);
}

/* A bug of the original: these two test the handle after they have used it */
void mwPlyEntryDecExecCb(MwsfdPly *ply, int value) {
    void *sfd = ply->sfd;

    if (ply != 0) {
        SFD_SetCond(sfd, SFD_COND_DEC_FN, value);
    }
}

void mwPlyEntryDecSkipCb(MwsfdPly *ply, int value) {
    void *sfd = ply->sfd;

    if (ply != 0) {
        SFD_SetCond(sfd, SFD_COND_SKIP_FN, value);
    }
}

int mwPlyGetNumSkipEmptyB(MwsfdPly *ply) {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122623: mwPlyGetNumSkipEmptyB: handle is invalid.");
        return 0;
    }
    MWSFD_GetPlyInf(ply, &inf);
    return inf.numSkipEmptyB;
}

void mwPlySetEmptyBpicSkip(MwsfdPly *ply, int mode) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122627: mwPlySetEmptyBpicSkip: handle is invalid.");
        return;
    }
    SFD_SetCond(mwPlyGetSfdHn(ply), SFD_COND_DEC_EMPTY_PIC, mode != 1);
}

SjObj *mwPlyGetInputSj(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122624: mwPlyGetInputSj: handle is invalid.");
        return 0;
    }
    return ply->defSj;
}

void mwPlyGetPlyInf(MwsfdPly *ply, MwsfdPlyInf *out) {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E202191: mwPlyGetPlyInf: handle is invalid.");
        return;
    }
    SFD_GetPlyInf(mwPlyGetSfdHn(ply), &inf);
    out->drop_frm_cnt = mwPlyGetNumDropFrm(ply);
    out->skip_dec_cnt = mwPlyGetNumSkipDec(ply);
    out->skip_disp_cnt = mwPlyGetNumSkipDisp(ply);
    out->skip_emptyb_cnt = mwPlyGetNumSkipEmptyB(ply);
    out->no_supply_cnt = inf.noSupply;
}

void mwPlyGetFlowInf(MwsfdPly *ply, MwsfdFlowInf *out) {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122643: mwPlyGetFlowInf: handle is invalid.");
        return;
    }
    SFD_GetPlyInf(mwPlyGetSfdHn(ply), &inf);
    out->flow[0] = inf.sysFlow;
    out->flow[1] = inf.sysByte;
    out->flow[2] = inf.sysSkip;
    out->flow[3] = inf.vidFlow;
    out->flow[4] = inf.vidByte;
    out->flow[5] = inf.vidSkip;
    out->flow[6] = inf.audInWr;
    out->flow[7] = inf.audInRd;
    out->flow[8] = inf.audByte;
    out->flow[9] = inf.audSjWr;
    out->flow[10] = inf.audSjRd;
    out->flow[11] = inf.audSjRsv;
}

/* The stream's byte rate (maxBps / 8, rounded down to whole 2 KiB sectors) times `ratio`, capped
 * at the input buffer size. */
void mwPlySetReloadTime(MwsfdPly *ply, float ratio) {
    int cap = ply->inputBufSize;
    int limit = (float)((ply->cre.maxBps / 16384) * 2048) * ratio;

    if (cap < limit) {
        limit = cap;
    }
    MWSFD_SetFlowLimit(ply, limit, cap);
}

int mwPlyGetFsizeByte(MwsfdPly *ply) {
    int len;
    void *stm = ply->stm;

    if (stm == 0) {
        return 0;
    }
    MWSTM_GetFsizeByte(stm, &len);
    return len;
}

/* The read status of the player's file stream, or else of the stream of its link stream controller;
 * 0 without a handle or a stream. */
int mwply_GetStmStatRead(MwsfdPly *ply) {
    void *stm;
    struct LscObj *lsc;

    if (ply == 0) {
        return 0;
    }
    stm = ply->stm;
    lsc = ply->lsc;
    if (stm == 0) {
        if (lsc == 0) {
            return 0;
        }
        return lsc->fp ? MWSTM_GetStatRead(lsc->fp) : 0;
    }
    return MWSTM_GetStatRead(stm);
}

void mwPlySetSpeed(MwsfdPly *ply, int speed) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E302251: mwPlySetSpeed: handle is invalid.");
        return;
    }
    SFD_SetSpeed(mwPlyGetSfdHn(ply), speed);
}

/* The speed is kept in thousandths, rounded half up. */
void mwPlySetFloatSpeed(MwsfdPly *ply, float speed) {
    void *sfd;
    float rounded;
    int milli;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E211051: mwPlySetFloatSpeed: handle is invalid.");
        return;
    }
    sfd = mwPlyGetSfdHn(ply);
    rounded = speed * 1000.0f + 0.5f;
    milli = (int)rounded;
    SFD_SetSpeed(sfd, milli - (rounded < (float)milli));
}

void mwply_SetVideoAutoOff(MwsfdPly *ply, int value) {
    SFD_SetCond(ply->sfd, SFD_COND_VIDEO_AUTO_OFF, value);
}

void mwply_SetAudioAutoOff(MwsfdPly *ply, int value) {
    SFD_SetCond(ply->sfd, SFD_COND_AUDIO_AUTO_OFF, value);
}

void mwply_SetHeadBrokenLink(MwsfdPly *ply, int value) {
    SFD_SetCond(ply->sfd, SFD_COND_HEAD_BROKEN_LINK, value);
}

void mwply_SetSystemEndcodeSkip(MwsfdPly *ply, int value) {
    SFD_SetCond(ply->sfd, SFD_COND_SYSTEM_ENDCODE_SKIP, value);
}

void mwply_SetVideoEndcodeSkip(MwsfdPly *ply, int value) {
    SFD_SetCond(ply->sfd, SFD_COND_VIDEO_ENDCODE_SKIP, value);
}

void mwply_SetSeqHdrData(MwsfdPly *ply, int data, int size) {
    SFD_SetCond(ply->sfd, SFD_COND_SHC_DATA, data);
    SFD_SetCond(ply->sfd, SFD_COND_SHC_SIZE, size);
}

void mwply_SetSeqHdrCbFn(MwsfdPly *ply, int fn, int obj) {
    SFD_SetCond(ply->sfd, SFD_COND_SHC_OBJ, obj);
    SFD_SetCond(ply->sfd, SFD_COND_SHC_FN, fn);
}

void mwply_SetPesCbFn(MwsfdPly *ply, int fn, int obj) {
    SFD_SetCond(ply->sfd, SFD_COND_PES_OBJ, obj);
    SFD_SetCond(ply->sfd, SFD_COND_PES_FN, fn);
}

void mwply_SetSeqSizeCbFn(MwsfdPly *ply, int fn, int obj) {
    /* A bug of the original: the object goes into the function's condition too and is overwritten (sfmpv_DecodePicAtr) */
    SFD_SetCond(ply->sfd, SFD_COND_SEQSIZE_FN, obj);
    SFD_SetCond(ply->sfd, SFD_COND_SEQSIZE_FN, fn);
}

int mwply_SetStmObject(MwsfdPly *ply, int id, SjObj *sj, int (*cb)(void *obj, int id), void *cbObj) {
    return SFD_SetElementOutSj(ply->sfd, id, sj, cb, cbObj);
}

void mwPlySetTimerCh(int ch) {
    if (ch < -1 || ch > 1) {
        MWSFSVM_Error("E309101 : Timer channel is only -1, 0, 1.");
        return;
    }
    SFD_SetCond(0, SFD_COND_TIMER_CH, ch);
}

int mwPlyGetTimerCh(void) {
    int ch;

    SFD_GetCond(0, SFD_COND_TIMER_CH, &ch);
    return ch;
}
