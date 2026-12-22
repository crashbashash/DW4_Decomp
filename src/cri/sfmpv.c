/* SFMPV: the video module of an SFD handle. Its server step reads the video ring start code by start code: headers go to MPV
 * and give each picture its time, and a picture is either skipped or decoded into one of the handle's frames by Sony's libmpeg
 * (sfmpvps2.c). The video output module hands the frames to the application in the order of their display times. SFMPVF_
 * functions keep the frames, sfmpv_ ones the rest. */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mpv.h"
#include "dw4/cri/mcp.h"
#include <string.h>
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include <stddef.h>
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdmods.h"

#define TMPREF_MOD 1024         /* the temporal reference has 10 bits */
#define PTS_TIMES_1000 (SFD_PTS_FREQ * 1000) /* for frame rates given in 1/1000 */

static int sfmpv_discard_wsiz = 0;
static int sfmpv_picusr_errcnt = 0;
static char sfmpv_work[MPV_WORK_SIZE(SFD_NHN)];
static SfdMpvPara sfmpv_para;
static SfdMpvRfbTbl sfmpv_rfb_adr_tbl;
static SfdMpvTaTbl sfmpv_ta_adr_tbl;
static char *sfmpv_picusr_pbuf;
static int sfmpv_picusr_bufnum;
static int sfmpv_picusr_buf1siz;

int SFMPV_Init(void);
int SFMPV_Finish(void);
void SFMPV_ExecServer(SfdPly *hn);
int SFMPV_Create(SfdPly *hn);
int SFMPV_Destroy(SfdPly *hn);
int SFMPV_Standby(void);
int SFMPV_Start(void);
int SFMPV_Stop(void);
int SFMPV_Pause(void);
void SFMPV_GetWrite(SfdPly *hn);
void SFMPV_AddWrite(SfdPly *hn);
int SFMPV_GetRead(SfdPly *hn, SfdFrameInfo **out);
int SFMPV_AddRead(SfdPly *hn, char *inf);
int SFMPV_Seek(SfdPly *hn);

const SfdTrnFn SFD_tr_vd_mpv[14] = {
    SFMPV_Init,
    SFMPV_Finish,
    (SfdTrnFn)SFMPV_ExecServer,
    SFMPV_Create,
    SFMPV_Destroy,
    SFMPV_Standby,
    SFMPV_Start,
    SFMPV_Stop,
    SFMPV_Pause,
    (SfdTrnFn)SFMPV_GetWrite,
    (SfdTrnFn)SFMPV_AddWrite,
    SFMPV_GetRead,
    SFMPV_AddRead,
    SFMPV_Seek
};

/* By frame-rate code: the frames of one second, rounded up. */
static const int sfmpv_fps_round[9] = {0, 24, 24, 25, 30, 30, 50, 60, 60};

/* The parts of a drop-frame time code, in frames. 29.97 frames per second are counted as 30 by leaving out the numbers of
 * the first two frames of each minute, except every tenth. A bug of the original: an hour has 107892 frames, ten minutes 17982. */
enum {
    DROP_HOUR = 0,
    DROP_10MIN = 1,
    DROP_FULL_MIN = 2,       /* a minute with all its numbers */
    DROP_MIN = 3,
    DROP_FIRST_SEC = 4,      /* the first second of such a minute, and any other second */
    DROP_SEC = 5,
    DROP_10 = 6,
    DROP_NUM = 7             /* the numbers left out */
};
static const int sfmpv_conv_29_97[8] = {107891, 17981, 1800, 1798, 28, 30, 10, 2};
static const int sfmpv_conv_59_94[8] = {215783, 35963, 3600, 3596, 56, 60, 10, 4};

/* The picture type of each picture_coding_type; the reserved types 5 to 7 read past the end. */
static const int sfmpv_ptype_tbl[5] = {0, 1, 2, 3, 4};

SfdVfrm *SFMPVF_SearchVfrmData(SfdPly *hn, SfdMpvFrm *target);
char *sfmpv_SearchDelim(SfdBufStat *ring, int mask, MpvDelim *code);
char *sfmpv_BsearchDelim(SfdBufStat *ring, int mask, MpvDelim *code);
void sfmpv_PeekPicUsr(SjObj *sj, int *ptype, char **data, int *size);
void sfmpv_InitPicUsr(SfdPicUsrPool *pool);
void sfmpv_SetFrmInf(SfdPly *hn, SfdMpvFrm *frm, SfdFrameInfo **out);

int sfmpv_SetPicUsrBuf(SfdPly *hn, char *buf, int num, int size);
int sfmpv_ChkFatal(void);
int sfmpv_ExecServerSub(SfdPly *hn);
void sfmpv_SetCondY16(SfdPly *hn);
void sfmpv_DecUsrHdr(SfdPly *hn);
int sfmpv_GetTermDst(SfdPly *hn);
void sfmpv_ChkPrepFlg(SfdPly *hn);
int sfmpv_IsPrepEnd(SfdPly *hn);
int sfmpv_IsPrepFrmEnough(SfdPly *hn);
int sfmpv_IsVbvEnough(SfdPly *hn);
void sfmpv_FixedStartTtu(SfdPly *hn);
void sfmpv_ChkTermFlg(SfdPly *hn);
void sfmpv_SetTermDst(SfdPly *hn, int value);
int sfmpv_DecodeSomePic(SfdPly *hn);
int sfmpv_GetActiveSize(SfdPly *hn, int *size, int *code, int *noCode);
int sfmpv_DecodeOneUnit(SfdPly *hn, int size, int code, int noCode, int *more);
int sfmpv_ConcatSub(SfdPly *hn);
int sfmpv_CalcVideoTotTime(SfdPly *hn);
int sfmpv_CalcAudioTotTime(SfdPly *hn);
void sfmpv_DiscardSec(SfdPly *hn, SjObj *sj);
void sfmpv_AddRtotSj(SfdPly *hn, int amount);
int sfmpv_GetTermSrc(SfdPly *hn);
void sfmpv_ReadPtsQue(SfdPly *hn, M2vPicAtr *pic, char *pos, long long *time, long long *pts, int newGop);
long long sfmpv_ComplementPts(SfdTim *tim, SfdPtsComp *comp, M2vPicAtr *pic, SfdItem *entry, int newGop, long long *pts);
long long sfmpv_Nfrm2Pts(int count, int rate);
void sfmpv_SetTcTtu(SfdPly *hn, SfdMpvFrm *frm);
void sfmpv_ReadTcode(M2vPicAtr *pic, SfdTimeCode *out);
int sfmpv_DetectTcErr(SfdPly *hn, M2vPicAtr *pic);
void sfmpv_DoReformTc(SfdPly *hn, M2vPicAtr *pic, long long time, int newGop);
void sfmpv_Pts2Tc(long long pts, int prate, int drop, int tmpref, SfdTimeCode *tc);
void sfmpv_NextTc(SfdTimeCode *src, SfdTimeCode *dst);
void sfmpv_SetMpvHd(SfdPly *hn, int bitRate, SjChunk *chunk);
void sfmpv_SetMvInf(SfdMvInf *mvInf, int bitRate, M2vPicAtr *pic, int vbvSize);
int sfmpv_ChkBufSiz(SfdPly *hn, SfdMvInf *mvInf);
int sfmpv_FirstPicAtr(SfdPly *hn, MpvHn *dec, M2vPicAtr *pic, SjChunk *chunk);
int sfmpv_IsDefect(SfdPly *hn, int ptype);
int sfmpv_IsPtypeSkip(SfdPly *hn, unsigned int ptype);
void sfmpv_SetSkipTtu(SfdPly *hn);
int sfmpv_IsSeekSkip(SfdPly *hn);
int sfmpv_IsEmptySkip(SfdPly *hn, unsigned int ptype, SjChunk *chunk);
int sfmpv_IsLate(SfdPly *hn, unsigned int ptype);
void sfmpv_GetDtime(SfdPly *hn, int ptype, int *time, int *unit);
void sfmpv_UpdateDefect(SfdPly *hn, M2vPicAtr *pic, int skipped);
void sfmpv_SetFrmTime(SfdPly *hn, SfdMpvFrm *frm);
void sfmpv_CopyPicUsr(SjChunk *dst, SjChunk *src);
void sfmpv_RingAddRead(SfdPly *hn, int n);
int sfmpv_InitInf(SfdPly *hn, SfdMpv *mpv);
int sfmpv_CheckMpvPara(void);
void sfmpv_InitFrmObj(SfdMpvFrm *frm, int *adr, int nfrm);
void sfmpv_InitPicAtr(M2vPicAtr *info);
void sfmpv_ErrFn(void *obj, int code);
int sfmpv_DestroySub(MpvHn *dec);
int sfmpv_AddReadSub(SfdPly *hn, char *inf);
SfdVfrm *sfmpv_Inf2Vfrm(SfdPly *hn, char *inf);
int sfmpv_ReprocessShc(SfdPly *hn, SfdMpv *mpv, int *ok);
SfdRecVideo *sfmpv_GetHd(SfdPly *hn);
SfdMpvFrm *SFMPVF_SearchFrmObj(SfdPly *hn, char *inf);
int SFMPVF_IsTermDec(SfdPly *hn);
int SFMPVF_GetNumFrm(SfdPly *hn);
void SFMPVF_EndDrawFrm(SfdMpvFrm *frm);
SfdMpvFrm *SFMPVF_HoldFrm(SfdPly *hn, int *last);
SfdMpvFrm *SFMPVF_AllocFrm(SfdPly *hn);
void SFMPVF_EndRefFrm(SfdMpvFrm *frm);
int sfmpvf_GetNumReadyFrm(SfdPly *hn);
SfdMpvFrm *sfmpvf_ReferNextFrmReady(SfdPly *hn);
void sfmpvf_SearchStbyFrm(SfdPly *hn, SfdMpvFrm **first, SfdMpvFrm **second);
int sfmpvf_IsChkFirst(SfdMpvFrm *best, SfdMpvFrm *frm);
void sfmpv_UpdateFlowCnt(SfdPly *hn);
int sfmpv_NeedSafeDlmRefresh(SfdBufStat *ring, MpvDelim code, char *dlm);
int sfmpv_CalcDistance(SfdBufStat *ring, char *addr);
int sfmpv_CheckViBufSiz(SfdPly *hn);
void SFMPVF_TermDec(SfdPly *hn);
SfdMpv *SFMPVF_SetGopStat(SfdPly *hn, int value);
void sfmpv_PeekChnk(SfdPly *hn, SjChunk *out);
void sfmpv_FixedForSeek(SfdPly *hn);
int sfmpv_Concat(SfdPly *hn, SjObj *sj);
int sfmpv_IsTerm(SfdPly *hn, int size, int code);
int sfmpv_IsSkip(SfdPly *hn, SjChunk *chunk);
int sfmpv_SkipFrm(SfdPly *hn, SjObj *sj);
int sfmpv_DecodePicAtr(SfdPly *hn, SjChunk *chunk, SjObj *sj, int code, int *result);
int sfmpv_DecodeFrm(SfdPly *hn, SjObj *sj);
int sfmpv_GoDdelim(SfdPly *hn, SjObj *sj, int mask);
void sfmpv_CalcRepeatField(SfdPly *hn, M2vPicAtr *pic, int newGop);
void sfmpv_ReformTc(SfdPly *hn, M2vPicAtr *pic, long long time, int newGop);
void sfmpv_SetHeadTtu(SfdPly *hn, M2vPicAtr *pic);
void sfmpv_SetDecTtu(SfdPly *hn, M2vPicAtr *pic);
int sfmpv_SetFrmPara(SfdPly *hn, M2vPicAtr *pic, SfdFrmPara *para, SfdMpvFrm **out);
void sfmpv_GetRefErrCnt(SfdPly *hn, SfdMpv *mpv, int *errcnt, int *rcvcnt);
void sfmpv_SetStartTtu(SfdPly *hn);
void sfmpv_SetFrmTtu(SfdPly *hn, SfdMpvFrm *frm);
void sfmpv_SetFrmPicUsr(SfdPly *hn, SfdMpvFrm *frm, void *sj);
void SFMPVF_FreeFrm(SfdMpvFrm *frm);
void SFMPVF_StbyFrm(SfdMpvFrm *frm);
void SFMPVF_RefStbyFrm(SfdMpvFrm *frm);

void SFD_SetMpvPara(SfdMpvPara *para) {
    sfmpv_para = *para;
    sfmpv_para.rfb_adr = (char *)(((unsigned int)sfmpv_para.rfb_adr + 63) & ~63);
    sfmpv_para.ta_adr = (char *)(((unsigned int)sfmpv_para.ta_adr + 63) & ~63);
    memset(&sfmpv_rfb_adr_tbl, 0, sizeof(sfmpv_rfb_adr_tbl));
    memset(&sfmpv_ta_adr_tbl, 0, sizeof(sfmpv_ta_adr_tbl));
}

/* The same with the address of every buffer given: rfb the two work areas of the PS2 decoder, ta the nfrm frame buffers. */
void SFD_SetMpvParaTbl(SfdMpvPara *para, int *rfb, int *ta)
{
    int i;
    int nfrm;
    sfmpv_para = *para;
    sfmpv_para.rfb_adr = 0;
    sfmpv_para.ta_adr = 0;
    for (i = 0; i < 2; i++)
        sfmpv_rfb_adr_tbl.adr[i] = (rfb[i] + 63) & ~63;
    nfrm = para->nfrm;
    for (i = 0; i < SFMPV_NFRM; i++) {
        if (i < nfrm)
            sfmpv_ta_adr_tbl.adr[i] = (ta[i] + 63) & ~63;
        else
            sfmpv_ta_adr_tbl.adr[i] = 0;
    }
}

/* The planes of a reference frame: lines of whole 64-byte cache lines, whole macroblocks high. */
void SFD_MakeRfbInfo(SfdMpvPara *para, SfdPlanes *planes) {
    int mbWidth = (para->rfb_width + 15) / 16;
    int mbHeight;
    int ylines = (mbWidth * 16 + 63) / 64; /* cache lines a line of luma, and of chroma, takes */
    int clines;
    char *y;
    mbHeight = (para->rfb_height + 15) / 16;
    clines = (mbWidth * 8 + 63) / 64;
    y = para->ta_adr;
    planes->ywidth = ylines * 64;
    planes->cwidth = clines * 64;
    planes->y = y;
    planes->cb = y + ylines * mbHeight * (64 * 16);
    planes->cr = planes->cb + clines * mbHeight * (64 * 8);
}

/* The planes of a frame of SFD_BUFFMT_PLN_YCC420 at buf. */
void SFD_CalcYccPlane(char *buf, int width, int height, SfdPlanes *planes) {
    int mbWidth = (width + 15) / 16;
    int mbHeight;
    int ylines = (mbWidth * 16 + 63) / 64;
    int clines;
    mbHeight = (height + 15) / 16;
    clines = (mbWidth * 8 + 63) / 64;
    planes->ywidth = ylines * 64;
    planes->cwidth = clines * 64;
    planes->y = buf;
    planes->cb = buf + ylines * mbHeight * (64 * 16);
    planes->cr = planes->cb + clines * mbHeight * (64 * 8);
}

/* Sets a condition of the handle's MPV decoder, or the default for new ones without a handle. The one for pictures whose black
 * is 16 (MPV_COND_ADJUST_Y16) cannot be switched on here: it is always set to 0. */
void SFD_SetMpvCond(void *sfd, int no, int value) {
    SfdPly *hn = sfd;
    MpvHn *dec = 0;
    if (hn != 0) {
        SfdMpv *mpv;
        if (SFLIB_CheckHn(hn) != 0) {
            SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_MPV_COND));
            return;
        }
        mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
        dec = mpv->dec;
    }
    if (MPV_SetCond(dec, no, no != MPV_COND_ADJUST_Y16 ? value : 0) != 0) {
        SFLIB_SetErr(hn, SFD_ERR_MPV_SETCOND);
        return;
    }
}

int SFMPV_SaveCond(void *sfd, int *values, unsigned int size) {
    SfdPly *hn = sfd;
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    MpvHn *dec = mpv->dec;
    int count;
    int i;
    if (dec == 0) {
        return 0;
    }
    count = size / 4 > MPV_COND_MAX ? MPV_COND_MAX : size / 4;
    for (i = 0; i < count; i++) {
        MPV_GetCond(dec, i, &values[i]);
    }
    return count;
}

void SFMPV_RestoreCond(void *sfd, int *values, int count) {
    SfdPly *hn = sfd;
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    MpvHn *dec = mpv->dec;
    int i;
    if (dec != 0) {
        for (i = 0; i < count; i++) {
            MPV_SetCond(dec, i, values[i]);
        }
    }
}

int SFD_GetNumFrm(void *sfd, int *out) {
    SfdPly *hn = sfd;
    *out = 0;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_GET_NUM_FRM));
    }
    *out = SFMPVF_GetNumFrm(hn);
    return 0;
}

int SFD_SetVideoUsrSj(SfdPly *hn, int index, SjObj *sj, M2vUsrDatFn fn, void *obj) {
    SfdMpv *mpv;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_VIDEO_USR_SJ));
    }
    mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    MPV_SetUsrSj(mpv->dec, index, sj, fn, obj);
    return 0;
}

void SFD_SetPicUsrBuf(void *sfd, char *buf, int num, int size) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_PIC_USR_BUF));
        return;
    }
    sfmpv_SetPicUsrBuf(hn, buf, num, size);
}

/* Cuts buf into num pieces of size bytes for the user data of the pictures: one for the picture being decoded, one for the last
 * reference picture and one for each frame. SFD wants two more than that, and does not use them. */
int sfmpv_SetPicUsrBuf(SfdPly *hn, char *buf, int num, int size)
{
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    SfdPicUsrPool *pool = &mpv->picusr;
    int i;
    if (buf == 0 || num == 0 || size == 0) {
        sfmpv_InitPicUsr(pool);
        return 0;
    }
    if (num < hn->cre.nfrm + SFD_PICUSR_EXTRA)
        return SFLIB_SetErr(hn, SFD_ERR_PICUSR_NUM);
    pool->buf = buf;
    i = 0;
    pool->ck[SFMPV_PICUSR_CUR].data = buf;
    buf += size;
    pool->num = num;
    num -= SFMPV_PICUSR_FRM;
    pool->ck[SFMPV_PICUSR_REF].data = buf;
    buf += size;
    pool->size = size;
    pool->ck[SFMPV_PICUSR_CUR].len = 0;
    pool->ck[SFMPV_PICUSR_REF].len = 0;
    for (; i < (num < SFMPV_NFRM + 1 ? num : SFMPV_NFRM); i++) {
        pool->ck[SFMPV_PICUSR_FRM + i].len = 0;
        pool->ck[SFMPV_PICUSR_FRM + i].data = buf;
        buf += size;
    }
    return 0;
}

int SFMPV_Init(void) {
    int result;
    SFMPVP_Init();
    if (sfmpv_ChkFatal() != 0) {
        for (;;) {
        }
    }
    result = MPV_Init(SFD_NHN, sfmpv_work);
    if (result != 0) {
        return SFLIB_SetErr(0, (result == (int)MPV_ERR_CACHE_MODE) ? SFD_ERR_MPV_CACHE_MODE : SFD_ERR_MPV_INIT);
    }
    memset(&sfmpv_para, 0, sizeof(sfmpv_para));
    memset(&sfmpv_rfb_adr_tbl, 0, sizeof(sfmpv_rfb_adr_tbl));
    memset(&sfmpv_ta_adr_tbl, 0, sizeof(sfmpv_ta_adr_tbl));
    sfmpv_discard_wsiz = 0;
    return 0;
}

int sfmpv_ChkFatal(void) {
    return 0;
}

int SFMPV_Finish(void) {
    MPV_Finish();
    return 0;
}

void SFMPV_ExecServer(SfdPly *hn) {
    sfmpv_ExecServerSub(hn);
}

int sfmpv_ExecServerSub(SfdPly *hn) {
    int status;
    int result;
    result = SFSET_GetCond(hn, SFD_COND_VIDEO);
    if (result != 0) {
        if (sfmpv_GetTermDst(hn) == 1) {
            return 0;
        }
        sfmpv_SetCondY16(hn);
        if (hn->stat == SFD_STAT_PREP) {
            sfmpv_DecUsrHdr(hn);
        }
        status = sfmpv_DecodeSomePic(hn);
        sfmpv_ChkPrepFlg(hn);
        sfmpv_ChkTermFlg(hn);
        result = status;
        return result;
    }
    return result;
}

/* Would have the decoder raise luma below 16 when the CRI header gives colour type 0; but SFD_SetMpvCond always switches that
 * condition off. Without a header nothing changes. */
void sfmpv_SetCondY16(SfdPly *hn) {
    int colType;
    int adjust;
    if (SFSET_GetCond(hn, SFD_COND_ADJUST_Y16) == 0) {
        return;
    }
    colType = SFHDS_GetColType(hn);
    if (colType == 0) {
        adjust = 1;
    } else if (colType > 0) {
        adjust = 0;
    } else if (colType == -1) {
        return;
    } else {
        adjust = 0;
    }
    SFD_SetMpvCond(hn, MPV_COND_ADJUST_Y16, adjust);
}

/* Starts the decoder with the application's sequence header while the stream has not brought one. */
void sfmpv_DecUsrHdr(SfdPly *hn) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    MpvHn *dec = mpv->dec;
    SjChunk shc;
    int used[4];
    shc.data = (char *)SFSET_GetCond(hn, SFD_COND_SHC_DATA);
    shc.len = SFSET_GetCond(hn, SFD_COND_SHC_SIZE);
    if (shc.data != 0 && shc.len != 0 && mpv->dlmmask == MPV_DLM_M_SEQ) {
        if (MPV_DecodePicAtr(dec, &shc, used) == 0) {
            mpv->picstat = SFMPV_PICSTAT_WAIT_I;
            mpv->dlmmask = MPV_DLM_M_GOP;
        }
    }
}

int sfmpv_GetTermDst(SfdPly *hn) {
    return SFBUF_GetTermFlg(hn, hn->trn[SFD_TR_VIDEO].bufOut[0]);
}

void sfmpv_ChkPrepFlg(SfdPly *hn) {
    SfdTrnSlot *trn = &hn->trn[SFD_TR_VIDEO];
    int target = trn->bufOut[0];
    int source = trn->bufIn;
    if (SFBUF_GetPrepFlg(hn, target) != 1 && SFBUF_GetPrepFlg(hn, source) == 1 && sfmpv_IsPrepEnd(hn) != 0) {
        SFBUF_SetPrepFlg(hn, target, 1);
        sfmpv_FixedStartTtu(hn);
    }
}

int sfmpv_IsPrepEnd(SfdPly *hn) {
    if (SFMPVF_IsTermDec(hn) != 0 || (sfmpv_IsPrepFrmEnough(hn) != 0 && sfmpv_IsVbvEnough(hn) != 0)) {
        return 1;
    }
    return 0;
}

int sfmpv_IsPrepFrmEnough(SfdPly *hn) {
    int need = hn->cond[SFD_COND_PREP_NFRM];
    int nfrm = hn->cre.nfrm;
    if (need == -1) {
        need = nfrm;
    }
    if (nfrm < need) {
        need = nfrm;
    }
    if (SFMPVF_GetNumFrm(hn) < need) {
        return 0;
    }
    return 1;
}

/* Whether the video ring has held as much as the stream's VBV asks for. Streams of variable bit rate do not ask, and a full
 * input ring is enough in any case. */
int sfmpv_IsVbvEnough(SfdPly *hn)
{
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    MpvHn *dec = mpv->dec;
    SfdHdrInf *hdr = &hn->hdr;
    int bitRate;
    int input;
    if (sfmpv_GetTermSrc(hn) == 1)
        return 1;
    if (hdr->valid != 0 && hdr->video.fixFlg == 0)
        return 1;
    MPV_GetBitRate(dec, &bitRate);
    if (bitRate == MPV_BITRATE_VARIABLE)
        return 1;
    if (SFBUF_GetWTot(hn, SFD_BUF_VIDEO) >= mpv->vbvsiz)
        return 1;
    input = SFTRN_IsSetup(hn, SFD_TR_SYSTEM) == 0; /* SFD_BUF_SYSTEM or SFD_BUF_VIDEO */
    if (SFBUF_GetWTot(hn, input) < SFBUF_GetRingBufSiz(hn, input))
        return 0;
    return 1;
}

/* The video is prepared: the time of its first picture is final, when there is one. */
void sfmpv_FixedStartTtu(SfdPly *hn) {
    SfdTimeRec *vofst = &hn->tim.vofst;
    if (vofst->time != SFTIM_NEVER) {
        vofst->valid = 1;
    }
}

/* The video has ended when the decoder has and at most the frame just handed out is left. */
void sfmpv_ChkTermFlg(SfdPly *hn) {
    SfdPlyInf *inf = &hn->plyInf;
    int nfrm = SFMPVF_GetNumFrm(hn);
    if (nfrm == -1 || (SFMPVF_IsTermDec(hn) != 0 && nfrm == 1 && inf->frmOut != 0)) {
        sfmpv_SetTermDst(hn, 1);
        if (inf->numTotalDec == 0) {
            SFSET_SetCond(hn, SFD_COND_VIDEO, 0);
        }
    }
}

void sfmpv_SetTermDst(SfdPly *hn, int value) {
    SFBUF_SetTermFlg(hn, hn->trn[SFD_TR_VIDEO].bufOut[0], value);
}

int sfmpv_DecodeSomePic(SfdPly *hn) {
    int size;
    int code;
    int noCode;
    int more;
    int status;
    do {
        status = sfmpv_GetActiveSize(hn, &size, &code, &noCode);
        if (status != 0) {
            break;
        }
        status = sfmpv_DecodeOneUnit(hn, size, code, noCode, &more);
        if (status != 0) {
            break;
        }
    } while (more != 0);
    sfmpv_UpdateFlowCnt(hn);
    return status;
}

/* Measures what can be handled from the video ring's read position on: *size bytes up to the last start code in the ring of a
 * sequence, group or picture, or a sequence's end; what lies before it is complete. *code is the kind of the start code at the
 * read position. When there is none there, *size is the way to the first and *noCode is set. A size of 4 says that the unit at
 * the read position is not complete yet. */
int sfmpv_GetActiveSize(SfdPly *hn, int *size, int *code, int *noCode) {
    SfdBufStat ring;
    int bufin = hn->trn[SFD_TR_VIDEO].bufIn;
    char *p;
    MpvDelim kind;
    char *last;
    char *searchedTo;
    char *ringEnd;
    MpvDelim lastKind;
    int ret;
    int way;

    *size = 0;
    *code = 0;
    *noCode = 0;
    ret = SFBUF_RingGetRead(hn, bufin, &ring);
    if (ret != 0)
        return ret;
    if (ring.ck0.len == 0)
        return 0;
    p = sfmpv_SearchDelim(&ring, MPV_DLM_M_PIC | MPV_DLM_FIRST_SLICE, &kind);
    if (p != ring.ck0.data) {
        if (p != 0) {
            *size = sfmpv_CalcDistance(&ring, p);
        } else {
            /* the last three bytes can be the start of one */
            way = ring.ck0.len + ring.ck1.len - (MPV_DLM_LEN - 1);
            *size = (way < 0) ? 0 : way;
        }
        if (*size > 0)
            *noCode = 1;
        return 0;
    }
    *size = MPV_DLM_LEN;
    *code = kind;
    if (kind & MPV_DLM_END)
        return 0;
    /* the ring remembers the last start code in it, so that not every call searches all of it */
    SFBUF_RingGetDlm(hn, bufin, &last, &searchedTo);
    if (sfmpv_NeedSafeDlmRefresh(&ring, kind, last)) {
        last = 0;
        if (ring.ck1.len == 0)
            ringEnd = ring.ck0.data + ring.ck0.len;
        else
            ringEnd = ring.ck1.data + ring.ck1.len;
        if (searchedTo != ringEnd) {
            searchedTo = ringEnd;
            p = sfmpv_BsearchDelim(&ring, MPV_DLM_M_PIC, &lastKind);
            last = p;
            SFBUF_RingSetDlm(hn, bufin, p, searchedTo);
        }
    }
    if (last == 0)
        return sfmpv_CheckViBufSiz(hn);
    lastKind = MPV_CheckDelim((unsigned char *)last);
    /* a group header behind a sequence header, or a picture header behind either, does not end the unit: the last start code must
     * not be the first of its kind */
    switch ((int)lastKind) {
    case MPV_DLM_GOP:
        if (kind & MPV_DLM_SEQ) {
            p = sfmpv_SearchDelim(&ring, MPV_DLM_GOP, &kind);
            if (p == 0 || p == last)
                return sfmpv_CheckViBufSiz(hn);
        }
        break;
    case MPV_DLM_PIC:
        if (kind & (MPV_DLM_SEQ | MPV_DLM_GOP)) {
            p = sfmpv_SearchDelim(&ring, MPV_DLM_PIC, &kind);
            if (p == 0 || p == last)
                return sfmpv_CheckViBufSiz(hn);
        }
        break;
    case MPV_DLM_SEQ:
    case MPV_DLM_END:
    default:
        break;
    }
    *size = sfmpv_CalcDistance(&ring, last);
    return 0;
}

/* `dlm` is the last start code in the ring as the last search found it, `code` the kind of the one at the read position. 1 when
 * it has to be searched for again, 0 when it still shows that the unit at the read position is complete. It does not when it
 * lies outside the data in the ring or right at the read position, when no start code is there any more, or when it is the first
 * group or picture header behind the read position and belongs to this unit still (behind a sequence header, for example). */
int sfmpv_NeedSafeDlmRefresh(SfdBufStat *ring, MpvDelim code, char *dlm) {
    char bytes[4];
    int past;
    char *first;

    if (dlm == 0)
        return 1;
    if (dlm == ring->ck0.data)
        return 1;
    if (dlm > ring->ck0.data) {
        if (dlm - ring->ck0.data < 4)
            return 1;
    }
    /* fetches the four bytes at dlm; `past` of them can lie in the ring's second part */
    if (dlm >= ring->ck0.data && dlm < ring->ck0.data + ring->ck0.len) {
        past = dlm + 4 - (ring->ck0.data + ring->ck0.len);
        if (past > 0) {
            if (past > ring->ck1.len)
                return 1;
            memcpy(bytes, dlm, 4 - past);
            memcpy(bytes + 4 - past, ring->ck1.data, past);
        } else {
            memcpy(bytes, dlm, 4);
        }
    } else if (dlm >= ring->ck1.data && dlm < ring->ck1.data + ring->ck1.len) {
        past = dlm + 4 - (ring->ck1.data + ring->ck1.len);
        if (past > 0)
            return 1;
        memcpy(bytes, dlm, 4);
    } else {
        return 1;
    }
    switch (MPV_CheckDelim((unsigned char *)bytes)) {
    case MPV_DLM_SEQ:
    case MPV_DLM_END:
        break;
    case MPV_DLM_GOP:
        if ((code & MPV_DLM_SEQ) == 0)
            break;
        first = sfmpv_SearchDelim(ring, MPV_DLM_GOP, &code);
        if (first == 0 || first == dlm)
            return 1;
        break;
    case MPV_DLM_PIC:
        if ((code & (MPV_DLM_SEQ | MPV_DLM_GOP)) == 0)
            break;
        first = sfmpv_SearchDelim(ring, MPV_DLM_PIC, &code);
        if (first == 0 || first == dlm)
            return 1;
        break;
    default:
        return 1;
    }
    return 0;
}

int sfmpv_CalcDistance(SfdBufStat *ring, char *addr) {
    int offset;
    if (addr >= ring->ck0.data && addr < ring->ck0.data + ring->ck0.len) {
        offset = addr - ring->ck0.data;
    } else if (addr >= ring->ck1.data && addr < ring->ck1.data + ring->ck1.len) {
        offset = addr - ring->ck1.data + ring->ck0.len;
    } else {
        offset = 0;
    }
    return offset;
}

/* The unit is not complete: that is an error when the ring has no room for more. */
int sfmpv_CheckViBufSiz(SfdPly *hn) {
    int index = hn->trn[SFD_TR_VIDEO].bufIn;
    int total = SFBUF_GetRingBufSiz(hn, index);
    if (total - SFBUF_RingGetDataSiz(hn, index) < hn->cre.unit) {
        return SFLIB_SetErr(hn, SFD_ERR_VIDEO_BUF_SMALL);
    }
    return 0;
}

/* Searches the readable data of the ring (two chunks) for a start code in `mask`, including one that
 * straddles the wrap; returns its address and its kind in *code, or 0. */
char *sfmpv_SearchDelim(SfdBufStat *ring, int mask, MpvDelim *code) {
    char joint[8];
    char *p;
    int tailLen;
    int headLen;
    int i;
    int kind;

    *code = 0;
    p = MPV_SearchDelim(ring->ck0.data, ring->ck0.len, mask);
    if (p != 0) {
        *code = MPV_CheckDelim(p);
        return p;
    }
    if (ring->ck1.len == 0) {
        return 0;
    }
    /* one across the wrap: the last three bytes and the first three */
    tailLen = (ring->ck0.len < MPV_DLM_LEN - 1) ? ring->ck0.len : MPV_DLM_LEN - 1;
    headLen = (ring->ck1.len < MPV_DLM_LEN - 1) ? ring->ck1.len : MPV_DLM_LEN - 1;
    memcpy(joint, ring->ck0.data + ring->ck0.len - tailLen, tailLen);
    memcpy(joint + tailLen, ring->ck1.data, headLen);
    for (i = 0; i < tailLen + headLen - (MPV_DLM_LEN - 1); i++) {
        kind = MPV_CheckDelim(&joint[i]);
        if (kind & mask) {
            *code = kind;
            return ring->ck0.data + ring->ck0.len - tailLen + i;
        }
    }
    p = MPV_SearchDelim(ring->ck1.data, ring->ck1.len, mask);
    if (p != 0) {
        *code = MPV_CheckDelim(p);
        return p;
    }
    return 0;
}

/* The same search backwards from the end of the readable data. */
char *sfmpv_BsearchDelim(SfdBufStat *ring, int mask, MpvDelim *code) {
    char joint[8];
    char *p;
    int tailLen;
    int headLen;
    int i;
    int kind;

    *code = 0;
    if (ring->ck1.len != 0) {
        p = MPV_BsearchDelim(ring->ck1.data + ring->ck1.len, ring->ck1.len, mask);
        if (p != 0) {
            *code = MPV_CheckDelim(p);
            return p;
        }
        /* one across the wrap: the last three bytes and the first three */
        tailLen = (ring->ck0.len < MPV_DLM_LEN - 1) ? ring->ck0.len : MPV_DLM_LEN - 1;
        headLen = (ring->ck1.len < MPV_DLM_LEN - 1) ? ring->ck1.len : MPV_DLM_LEN - 1;
        memcpy(joint, ring->ck0.data + ring->ck0.len - tailLen, tailLen);
        memcpy(joint + tailLen, ring->ck1.data, headLen);
        for (i = 0; i < tailLen + headLen - (MPV_DLM_LEN - 1); i++) {
            kind = MPV_CheckDelim(&joint[i]);
            if (kind & mask) {
                *code = kind;
                return ring->ck0.data + ring->ck0.len - tailLen + i;
            }
        }
    }
    p = MPV_BsearchDelim(ring->ck0.data + ring->ck0.len, ring->ck0.len, mask);
    if (p != 0) {
        *code = MPV_CheckDelim(p);
        return p;
    }
    return 0;
}

/* Handles the unit at the read position, which begins with start code `code`; `size` and `noCode` are what sfmpv_GetActiveSize
 * found: more than 4 bytes when the unit is complete, noCode when no start code is there. It does the first of these that applies:
 * - fewer pictures than needed are in the IPU's ring: waits, or ends the video when no more input comes;
 * - an end code: goes on to the file that follows, or passes over it, or ends the video;
 * - the unit is not complete: waits (vidShort);
 * - a header: reads it;
 * - the first slice: decodes the picture or skips it;
 * - anything else: goes on to the next start code of a sequence, group or picture, or a sequence's end.
 * *more is set when the caller can go on with the next unit at once. */
int sfmpv_DecodeOneUnit(SfdPly *hn, int size, int code, int noCode, int *more) {
    SfdPlyInf *plyInf = &hn->plyInf;
    SfdTrnSlot *trn;
    SfdMpv *mpv;
    int bufin;
    int ret;
    SjObj *sj;
    int hdrResult;
    int picResult;
    SjChunk chunk;

    *more = 0;
    trn = &hn->trn[SFD_TR_VIDEO];
    bufin = trn->bufIn;
    mpv = trn->hn.mpv;
    plyInf->vidShort = 0;
    if (SFMPVP_IsPscEnough(hn) == 0) {
        if (sfmpv_GetTermSrc(hn) == 1) {
            SFMPVF_TermDec(hn);
            return 0;
        }
        plyInf->vidShort = 1;
        return sfmpv_CheckViBufSiz(hn);
    }
    /* a first slice counts only when its headers were read */
    if (mpv->dlmmask != MPV_DLM_M_PIC || mpv->dlmwait == 0) {
        code &= MPV_DLM_M_PIC;
    }
    ret = SFBUF_RingGetSj(hn, bufin, &sj);
    if (ret != 0) {
        return 0;
    }
    if (sj == 0) {
        return ret;
    }
    if (code & MPV_DLM_M_GOP) {
        SFMPVF_SetGopStat(hn, 1);
    }
    if (code == MPV_DLM_END) {
        sfmpv_FixedForSeek(hn);
    }
    if (code == MPV_DLM_END && SFCON_IsEndcodeSkip(hn) != 0) {
        if (sfmpv_Concat(hn, sj) == 0) {
            *more = 1;
        }
    } else if (code == MPV_DLM_END && SFCON_IsVideoEndcodeSkip(hn) != 0) {
        sfmpv_DiscardSec(hn, sj);
        *more = 1;
    } else if (noCode == 0 && sfmpv_IsTerm(hn, size, code)) {
        SFMPVF_TermDec(hn);
    } else if (noCode == 0 && size <= MPV_DLM_LEN) {
        plyInf->vidShort = 1;
    } else if (code & (MPV_DLM_SEQ | MPV_DLM_GOP | MPV_DLM_PIC)) {
        sfmpv_PeekChnk(hn, &chunk);
        ret = sfmpv_DecodePicAtr(hn, &chunk, sj, code, &hdrResult);
        if (ret != 0) {
            return ret;
        }
        /* after good headers the picture's first slice may follow; after a damaged sequence header only the next one counts */
        picResult = hdrResult;
        if (picResult == 0) {
            if (code & mpv->dlmmask) {
                mpv->dlmmask = MPV_DLM_M_PIC;
            }
            mpv->dlmwait = 1;
        }
        if (code == MPV_DLM_SEQ && picResult == MPV_ERR_DATA) {
            mpv->dlmmask = MPV_DLM_M_SEQ;
        }
        *more = 1;
    } else if (code & MPV_DLM_FIRST_SLICE) {
        sfmpv_PeekChnk(hn, &chunk);
        if (sfmpv_IsSkip(hn, &chunk)) {
            ret = sfmpv_SkipFrm(hn, sj);
            if (ret == 0) {
                *more = 1;
            }
        } else {
            ret = sfmpv_DecodeFrm(hn, sj);
        }
    } else if (code != MPV_DLM_END) {
        if (sfmpv_GoDdelim(hn, sj, MPV_DLM_M_PIC) > 0) {
            *more = 1;
        }
    }
    return ret;
}

void sfmpv_PeekChnk(SfdPly *hn, SjChunk *out) {
    SfdBufStat info;
    if (SFBUF_RingGetRead(hn, hn->trn[SFD_TR_VIDEO].bufIn, &info) != 0) {
        out->data = 0;
        out->len = 0;
    } else {
        out->data = info.ck0.data;
        out->len = info.ck0.len;
    }
}

/* A sequence end code: notes the size of the movie, the bytes read so far and the code itself, and its length for the seek
 * record. */
void sfmpv_FixedForSeek(SfdPly *hn) {
    SfdTimeRec *tot = &hn->tim.tot;
    SfdTrnSlot *trn = &hn->trn[SFD_TR_VIDEO];
    int bufin = trn->bufIn;
    if (trn->readTot < 0) trn->readTot = SFBUF_GetRTot(hn, bufin) + MPV_DLM_LEN;
    if (tot->time < 0) *tot = hn->tim.furthest;
}

/* The end code of a file that is followed by another: counts its length and starts over for the next. */
int sfmpv_Concat(SfdPly *hn, SjObj *sj) {
    if (sfmpv_ConcatSub(hn) == -1) {
        return -1;
    }
    sfmpv_DiscardSec(hn, sj);
    return 0;
}

/* The end of a file that another one follows: adds its length to the time of the joined files and waits for the next one's
 * sequence header. -1 while the audio's length is not known yet. */
int sfmpv_ConcatSub(SfdPly *hn) {
    SfdTim *tim = &hn->tim;
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    int length;
    if (SFSET_GetCond(hn, SFD_COND_AUDIO) == 0) {
        length = sfmpv_CalcVideoTotTime(hn);
    } else {
        length = sfmpv_CalcAudioTotTime(hn);
        if (length < 0) {
            return -1;
        }
    }
    if (length > 0) {
        SFCON_UpdateConcatTime(hn, length);
        mpv->nconcat++;
        if (SFMPVP_IsSceMpegUsed(hn) != 0) {
            tim->concat_frmcnt = SFMPVP_GetFrameCount(hn) + 1;
        }
    }
    SFTIM_InitTtu(&tim->head, SFTIM_NEVER);
    SFTIM_InitTtu(&tim->furthest, -1);
    mpv->dlmmask = MPV_DLM_M_SEQ;
    return 0;
}

/* The length of the file just ended, from its first picture to the one after its last. */
int sfmpv_CalcVideoTotTime(SfdPly *hn) {
    SfdTimeRec *head = &hn->tim.head;
    SfdTimeCode tc;
    int end;
    int unit;
    if (hn->tim.furthest.valid == 0) {
        return 0;
    }
    sfmpv_NextTc(&hn->tim.furthest.tc, &tc);
    tc.add = 0;
    SFTIM_Tc2Time(&tc, &end, &unit);
    return end - head->time;
}

/* The same from the samples of its audio, which must not drift over many files: the total of all files less what was counted. */
int sfmpv_CalcAudioTotTime(SfdPly *hn) {
    SfdTim *tim = &hn->tim;
    int samples;
    int sfreq;
    int unit;
    int time;

    if (hn->cre.trnConfig->fns[SFD_TR_AUDIO] != SFD_tr_ad_adxt) {
        samples = 0;
        sfreq = 44100;
    } else if (SFCON_ReadTotSmplQue(hn, &samples, &sfreq) == 0) {
        return -1;
    }
    unit = hn->tim.head.unit;
    /* with other declarations in the headers the compiler can read these two in the other order (4 words differ); no form is
     * known that always matches */
    tim->queue.samples += samples;
    time = UTY_MulDiv(tim->queue.samples, unit, sfreq) - tim->tally.total;
    if (time < 0) {
        time = 0;
    }
    return time;
}

/* Takes the sequence end codes at the read position out of the ring. */
void sfmpv_DiscardSec(SfdPly *hn, SjObj *sj) {
    SjChunk ck;
    for (;;) {
        SJ_GetChunk(sj, SJ_LIN_DATA, 4, &ck);
        if (ck.len != 4 || MPV_CheckDelim((const unsigned char *)ck.data) != MPV_DLM_END) {
            break;
        }
        SJ_PutChunk(sj, SJ_LIN_FREE, &ck);
        sfmpv_AddRtotSj(hn, 4);
    }
    SJ_UngetChunk(sj, SJ_LIN_DATA, &ck);
}

void sfmpv_AddRtotSj(SfdPly *hn, int amount) {
    SFBUF_AddRtotSj(hn, hn->trn[SFD_TR_VIDEO].bufIn, amount);
    hn->plyInf.vidByte += amount;
}

int sfmpv_IsTerm(SfdPly *hn, int size, int code) {
    if (code == MPV_DLM_END) {
        return 1;
    }
    if (size <= 4 && sfmpv_GetTermSrc(hn) == 1) {
        return 1;
    }
    return 0;
}

int sfmpv_GetTermSrc(SfdPly *hn) {
    return SFBUF_GetTermFlg(hn, hn->trn[SFD_TR_VIDEO].bufIn);
}

/* Passes a decoder error on. Damaged data (MPV_ERR_DATA, MPV_ERR_DATA_RECOVERED) is no error as long as the decoder got past
 * it, which the bytes it took say. */
int sfmpv_ChkMpvErr(SfdPly *hn, int status, int moved, int code)
{
    switch (status) {
    case 0:
        return 0;
    case MPV_ERR_DATA:
        if (moved > 0)
            return 0;
        return SFLIB_SetErr(hn, status);
    case MPV_ERR_DATA_RECOVERED:
        if (moved > 0)
            return 0;
        return SFLIB_SetErr(hn, status);
    default:
        return SFLIB_SetErr(hn, code);
    }
}

/* Decodes the headers at the read position up to the picture's first slice (chunk is the ring's data from there), and works
 * out the picture's time. *result is not 0 when they are damaged or the picture size has changed. */
int sfmpv_DecodePicAtr(SfdPly *hn, SjChunk *chunk, SjObj *sj, int code, int *result) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    MpvHn *dec = mpv->dec;
    M2vPicAtr *pic = &mpv->picatr;
    SfdPicUsrPool *pool = &mpv->picusr;
    long long time;
    long long pts;
    int before;
    int moved;
    int err;
    int seq;
    int last;
    char *pos;
    int (*sizeFn)(void *obj, int width, int height);
    void *sizeObj;
    void (*shcFn)(void *obj, char *data, int size);
    void *shcObj;

    pool->ck[SFMPV_PICUSR_CUR].len = 0;
    MPV_SetPicUsrBuf(dec, pool->ck[SFMPV_PICUSR_CUR].data, pool->size);
    before = SJRBF_GetFlowCnt(sj, SJ_LIN_FREE, SJ_FLOW_PUT);
    *result = MPV_DecodePicAtrSj(dec, sj);
    moved = SJRBF_GetFlowCnt(sj, SJ_LIN_FREE, SJ_FLOW_PUT) - before;
    err = sfmpv_ChkMpvErr(hn, *result, moved, SFD_ERR_MPV_DECPICATR);
    sfmpv_AddRtotSj(hn, moved);
    if (err != 0) {
        return err;
    }
    if (*result == MPV_ERR_DATA) {
        return 0;
    }
    *result = MPV_GetPicAtr(dec, pic);
    if (*result != 0) {
        return SFLIB_SetErr(hn, SFD_ERR_MPV_GETPICATR);
    }
    seq = code & MPV_DLM_SEQ;
    if (seq) {
        if (hn->mvInf.width > 0
            && (hn->mvInf.width != pic->horizontal_size || hn->mvInf.height != pic->vertical_size)) {
            *result = MPV_ERR_DATA;
            return 0;
        }
        sizeFn = (int (*)(void *, int, int))SFSET_GetCond(hn, SFD_COND_SEQSIZE_FN);
        /* A bug of the original: the callback's object is read from the condition of the callback itself, and mwply_SetSeqSizeCbFn
         * stores it there and then overwrites it */
        sizeObj = (void *)SFSET_GetCond(hn, SFD_COND_SEQSIZE_FN);
        if (sizeFn != 0 && sizeFn(sizeObj, pic->horizontal_size, pic->vertical_size) != 0) {
            *result = MPV_ERR_DATA;
            return 0;
        }
    }
    /* reference pictures and the B pictures between them must come in the order of their temporal references */
    if (pic->picture_coding_type == M2V_PICTYPE_I) {
        mpv->tmpref_adj = 0;
    } else if (hn->cre.bufFmt == SFD_BUFFMT_PLN_YCC420 && mpv->ref_bwd != 0) {
        last = mpv->ref_bwd->picatr.temporal_reference;
        if (pic->picture_coding_type == M2V_PICTYPE_P) {
            if (pic->temporal_reference < last && last < 512) { /* past 512 the count may have wrapped at 1024 */
                mpv->tmpref_adj = 1;
            }
        } else if (pic->picture_coding_type == M2V_PICTYPE_B) {
            if (pic->temporal_reference >= last) {
                mpv->tmpref_adj = 1;
            }
        }
    }
    MPV_GetPicUsr(dec, 0, &pool->ck[SFMPV_PICUSR_CUR].len);
    if (mpv->last_ngop != pic->gsc_count) {
        mpv->last_ngop = pic->gsc_count;
        mpv->newgop = 1;
    } else {
        mpv->newgop = 0;
    }
    if (seq) {
        shcFn = (void (*)(void *, char *, int))SFSET_GetCond(hn, SFD_COND_SHC_FN);
        shcObj = (void *)SFSET_GetCond(hn, SFD_COND_SHC_OBJ);
        if (shcFn != 0) {
            pos = MPV_SearchDelim(chunk->data, chunk->len, MPV_DLM_SLICE);
            if (pos != 0) {
                shcFn(shcObj, chunk->data, pos + 4 - chunk->data);
            }
        }
    }
    pos = MPV_SearchDelim(chunk->data, chunk->len, MPV_DLM_PIC);
    sfmpv_ReadPtsQue(hn, pic, pos, &time, &pts, mpv->newgop);
    mpv->pts = pts;
    if ((code & mpv->dlmmask) == 0) {
        return 0;
    }
    sfmpv_CalcRepeatField(hn, pic, mpv->newgop);
    sfmpv_ReformTc(hn, pic, time, mpv->newgop);
    sfmpv_SetHeadTtu(hn, pic);
    sfmpv_SetDecTtu(hn, pic);
    return sfmpv_FirstPicAtr(hn, dec, pic, chunk);
}

/* The picture's time by the PTS queued for the data at pos, *time from the stream's first picture and *pts as it is in the
 * stream; -1 for none. */
void sfmpv_ReadPtsQue(SfdPly *hn, M2vPicAtr *pic, char *pos, long long *time, long long *pts, int newGop) {
    SfdTrnSlot *trn = &hn->trn[SFD_TR_VIDEO];
    SfdMpv *mpv;
    int index;
    SfdItem ent;

    mpv = trn->hn.mpv;
    index = trn->bufIn;
    *time = -1;
    *pts = -1;
    if (pos == 0) {
        return;
    }
    SFPTS_ReadPtsQue(hn, index, (unsigned int)pos, &ent);
    if (ent.pos < 0) {
        return;
    }
    *time = sfmpv_ComplementPts(&hn->tim, &mpv->ptscomp, pic, &ent, newGop, pts);
}

/* Forgets the packet sfmpv_ComplementPts counts from: no entry equals this one. */
void sfmpv_InitComplementPts(SfdPtsComp *comp) {
    SfdItem *ent = &comp->ptsent;
    comp->tmpref = 0;
    comp->ofst = 0;
    comp->max = 0;
    ent->pos = -1;
    ent->size = -1;
    ent->addr = 0;
}

/* The picture's time, 90,000 a second, from the entry of the PTS queue. The queue gives the same entry for every picture that
 * begins in one packet, but its PTS belongs to the first of them: the others are counted on from there by their temporal
 * reference, which starts at 0 again with each group. comp holds the entry, the first picture's reference (tmpref), the frames
 * of the groups finished since (ofst) and the furthest reference of this group (max). */
long long sfmpv_ComplementPts(SfdTim *tim, SfdPtsComp *comp, M2vPicAtr *pic, SfdItem *entry, int newGop, long long *pts) {
    int rate = SFTIM_prate[pic->frame_rate_code];
    int tmpref = pic->temporal_reference;
    long long base;
    long long time;
    int distance;

    /* the time of the stream's first frame, which the times count from */
    if (tim->baseTime < 0) {
        base = entry->pos - sfmpv_Nfrm2Pts(tmpref, rate);
        if (base < 0) {
            base = 0;
        }
        tim->baseTime = base;
    }
    time = entry->pos - tim->baseTime;
    if (time < 0) {
        time = 0;
    }
    if (memcmp(&comp->ptsent, entry, 4) != 0) { /* the first picture of a packet */
        int type = pic->picture_coding_type;

        comp->ptsent = *entry;
        comp->tmpref = tmpref;
        comp->ofst = 0;
        if (type == M2V_PICTYPE_B) {
            comp->max = 1;
        } else {
            comp->max = 0;
        }
        *pts = entry->pos;
    } else {
        if (newGop) {
            comp->ofst += comp->max + 1;
            comp->max = 0;
            comp->tmpref = 0;
        }
        distance = tmpref - comp->tmpref;
        comp->max = (comp->max > distance) ? comp->max : distance;
        time += sfmpv_Nfrm2Pts(comp->ofst + distance, rate);
        if (time < 0) {
            time = 0;
        }
    }
    return time;
}

long long sfmpv_Nfrm2Pts(int count, int rate) {
    return (long long)count * PTS_TIMES_1000 / rate;
}

/* Pictures of film repeat fields (repeat_first_field), so those after them are shown later than their number says. Keeps for
 * each temporal reference of the group the fields it repeats and those repeated before it. A B picture that repeats a
 * field moves the reference picture shown after it, whose time was set before. */
void sfmpv_CalcRepeatField(SfdPly *hn, M2vPicAtr *pic, int newGop) {
    SfdTim *tim = &hn->tim;
    SfdFieldEntry *fields = tim->fields;
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    SfdMpvFrm *ref;
    int i;
    int idx;
    int skipped;
    int last;
    int cur;
    int other;

    sfmpv_ReadTcode(pic, &tim->tc);
    if (newGop != 0) {
        for (i = 0; i < SFD_NFIELD; i++) {
            fields[i].repeat = -1;
        }
        fields[0].total = -1;
    } else if (pic->picture_coding_type == M2V_PICTYPE_I || pic->picture_coding_type == M2V_PICTYPE_P) {
        ref = mpv->ref_bwd;
        cur = pic->temporal_reference;
        last = ref->picatr.temporal_reference;
        if (cur < last) {
            cur += TMPREF_MOD;
        }
        for (skipped = last + 1; skipped < cur; skipped++) {
            fields[skipped % SFD_NFIELD].repeat = -1;
        }
    }
    idx = pic->temporal_reference % SFD_NFIELD;
    fields[idx].repeat = tim->tc.repeat;
    if (newGop != 0) {
        fields[idx].total = 0;
    } else if (pic->temporal_reference == 0 && (short)fields[0].total == -1) {
        fields[0].total = 0;
    } else {
        for (i = 0; i < SFD_NFIELD; i++) {
            other = (idx - i + SFD_NFIELD - 1) % SFD_NFIELD;
            if (fields[other].repeat != -1) {
                fields[idx].total = fields[other].repeat + fields[other].total;
                break;
            }
        }
    }
    tim->tc.field = fields[idx].total;
    if (pic->picture_coding_type == M2V_PICTYPE_B && fields[idx].repeat != 0) {
        other = mpv->ref_bwd->picatr.temporal_reference % SFD_NFIELD;
        fields[other].total = fields[idx].repeat + fields[idx].total;
        mpv->ref_bwd->ttu.tc.field = fields[other].total;
        sfmpv_SetTcTtu(hn, mpv->ref_bwd);
        sfmpv_SetFrmTime(hn, mpv->ref_bwd);
    }
}

/* The frame's time from its time code (ttu holds the code, the time and its unit), counted from the stream's first picture. The
 * furthest picture is remembered: later time codes are counted on from it. */
void sfmpv_SetTcTtu(SfdPly *hn, SfdMpvFrm *frm) {
    int timeUnit[2];
    SfdTim *tim;
    int time;
    tim = &hn->tim;
    SFTIM_Tc2Time(&frm->ttu.tc, &timeUnit[0], &timeUnit[1]);
    time = timeUnit[0] - tim->head.time;
    frm->ttu.valid = 1;
    frm->ttu.time = time;
    frm->ttu.unit = timeUnit[1];
    if (time >= tim->furthest.time) {
        tim->furthest = frm->ttu;
    }
}

/* Decides whether the stream's own time codes can be used, and makes them anew once they cannot: with a PTS at hand, before
 * the first group header, with repeated fields, or after a gap. */
void sfmpv_ReformTc(SfdPly *hn, M2vPicAtr *pic, long long time, int newGop) {
    int reform = SFSET_GetCond(hn, SFD_COND_REFORM_TC);
    if (reform == 0) {
        if (time >= 0 || pic->gsc_count == 0 || pic->repeat_first_field != 0
            || (newGop != 0 && sfmpv_DetectTcErr(hn, pic) != 0)) {
            reform = 1;
            SFSET_SetCond(hn, SFD_COND_REFORM_TC, 1);
        }
    }
    if (reform == 1) {
        sfmpv_DoReformTc(hn, pic, time, newGop);
    }
}

/* Whether the new group's time code goes back or jumps ahead. */
int sfmpv_DetectTcErr(SfdPly *hn, M2vPicAtr *pic) {
    SfdTimeCode tc;
    int now;
    int unit;
    int last;
    int gap;
    if (hn->tim.furthest.valid == 0) {
        return 0;
    }
    tc = hn->tim.tc;
    SFTIM_Tc2Time(&tc, &now, &unit);
    SFTIM_Tc2Time(&hn->tim.furthest.tc, &last, &unit);
    gap = SFSET_GetCond(hn, SFD_COND_TC_GAP_SEC) * unit;
    if (now <= last) {
        return 1;
    }
    if (now < last + gap) {
        return 0;
    }
    return 1;
}

/* Works out the time code of the picture anew, into tim->tc: at the start of a group from the PTS if there is one, else from the
 * frame after the furthest picture. Within a group it is the time code of the group. Before any picture it is 0, unless a seek
 * has set it. */
void sfmpv_DoReformTc(SfdPly *hn, M2vPicAtr *pic, long long time, int newGop)
{
    SfdTim *tim = &hn->tim;
    int drop = pic->drop_frame_flag;
    int prate = pic->frame_rate_code;
    int tmpref = pic->temporal_reference;
    if (newGop != 0 && time >= 0) {
        sfmpv_Pts2Tc(time, prate, drop, tmpref, &hn->tim.tc);
        return;
    }
    if (tim->furthest.valid == 0) {
        if (hn->see.rec == 0) {
            tim->tc.rate = prate;
            tim->tc.drop = 0;
            tim->tc.hour = 0;
            tim->tc.minute = 0;
            tim->tc.second = 0;
            tim->tc.frame = 0;
        }
    } else if (newGop != 0) {
        sfmpv_NextTc(&tim->furthest.tc, &tim->tc);
        tim->fields[0].total = tim->tc.field;
        tim->fields[tmpref].total = tim->tc.field;
    } else {
        tim->tc.rate = tim->furthest.tc.rate;
        tim->tc.drop = tim->furthest.tc.drop;
        tim->tc.hour = tim->furthest.tc.hour;
        tim->tc.minute = tim->furthest.tc.minute;
        tim->tc.second = tim->furthest.tc.second;
        tim->tc.frame = tim->furthest.tc.frame;
    }
}

/* The time code of the first picture of a group from the PTS of the picture with temporal reference tmpref. */
void sfmpv_Pts2Tc(long long pts, int prate, int drop, int tmpref, SfdTimeCode *tc)
{
    int fps = sfmpv_fps_round[prate];
    int rate = SFTIM_prate[prate];
    const int *tbl;
    int fno;
    int hour;
    int ten;
    int min;
    int sec;
    int frm;
    int sec_tot;
    int min_tot;

    fno = UTY_MulDivRound64(pts, rate * 2, PTS_TIMES_1000); /* fields */
    tc->field = fno & 1;
    fno >>= 1;
    fno -= tmpref;
    fno = (fno > 0) ? fno : 0;
    tc->rate = prate;
    tc->drop = drop;
    if (drop != 0 && (rate == 29970 || rate == 59940)) {
        tbl = (rate == 29970) ? sfmpv_conv_29_97 : sfmpv_conv_59_94;
        hour = fno / tbl[DROP_HOUR];
        fno = fno % tbl[DROP_HOUR];
        ten = fno / tbl[DROP_10MIN];
        fno = fno % tbl[DROP_10MIN];
        if (fno < tbl[DROP_FULL_MIN]) {
            min = 0;
            sec = fno / tbl[DROP_SEC];
            frm = fno % tbl[DROP_SEC];
        } else {
            fno -= tbl[DROP_FULL_MIN];
            min = fno / tbl[DROP_MIN] + 1;
            fno = fno % tbl[DROP_MIN];
            if (fno < tbl[DROP_FIRST_SEC]) {
                sec = 0;
                frm = fno + tbl[DROP_NUM];
            } else {
                fno -= tbl[DROP_FIRST_SEC];
                sec = fno / tbl[DROP_SEC] + 1;
                frm = fno % tbl[DROP_SEC];
            }
        }
        min += tbl[DROP_10] * ten;
    } else {
        sec_tot = fno / fps;
        frm = fno % fps;
        min_tot = sec_tot / 60;
        sec = sec_tot % 60;
        hour = min_tot / 60;
        min = min_tot % 60;
    }
    tc->hour = hour;
    tc->minute = min;
    tc->second = sec;
    tc->frame = frm;
}

/* The time code of the frame after src, the start of the group behind the furthest picture. */
void sfmpv_NextTc(SfdTimeCode *src, SfdTimeCode *dst) {
    int prate;
    int fps;
    int fields;
    int frame;
    int hour;
    int minute;
    int second;

    prate = src->rate;
    fps = sfmpv_fps_round[prate];
    fields = src->repeat + src->field;
    frame = src->frame + src->add + 1;
    frame += fields / 2;
    fields %= 2;
    hour = src->hour;
    minute = src->minute;
    second = src->second;
    second += frame / fps;
    frame %= fps;
    minute += second / 60;
    second %= 60;
    hour += minute / 60;
    minute %= 60;
    if (src->drop != 0 && second == 0 && minute % 10 != 0 && (frame == 0 || frame == 1)) {
        frame = 2; /* a number left out in a drop-frame time code */
    }
    dst->rate = prate;
    dst->drop = src->drop;
    dst->hour = hour;
    dst->minute = minute;
    dst->second = second;
    dst->frame = frame;
    dst->field = fields;
}

/* The time of the stream's first picture, without its place in the group. */
void sfmpv_SetHeadTtu(SfdPly *hn, M2vPicAtr *pic)
{
    SfdTimeRec *head = &hn->tim.head;
    SfdTimeCode tc;
    int time, unit;
    if (head->valid != 0)
        return;
    tc = hn->tim.tc;
    tc.add = 0;
    SFTIM_Tc2Time(&tc, &time, &unit);
    head->tc = tc;
    head->time = time;
    head->unit = unit;
    head->valid = 1;
}

/* The time of the picture to be decoded, counted from the first. */
void sfmpv_SetDecTtu(SfdPly *hn, M2vPicAtr *pic)
{
    SfdTimeRec *head = &hn->tim.head;
    SfdTimeCode tc;
    int abs, unit;
    SfdTimeRec *cur;
    SfdTimeRec *furthest;
    int time;
    tc = hn->tim.tc;
    SFTIM_Tc2Time(&tc, &abs, &unit);
    hn->tim.cur.tc = tc;
    cur = &hn->tim.cur;
    furthest = &hn->tim.furthest;
    time = abs - head->time;
    cur->valid = 1;
    cur->time = time;
    cur->unit = unit;
    if (time >= furthest->time)
        *furthest = *cur;
}

void sfmpv_ReadTcode(M2vPicAtr *pic, SfdTimeCode *out) {
    out->rate = pic->frame_rate_code;
    out->drop = pic->drop_frame_flag;
    out->hour = pic->time_code_hours;
    out->minute = pic->time_code_minutes;
    out->second = pic->time_code_seconds;
    out->frame = pic->time_code_pictures;
    out->add = pic->temporal_reference;
    out->repeat = (signed char)pic->field_count;
    out->field = 0;
}

/* After the first picture header: how much to buffer, the movie's information and the seek record. */
int sfmpv_FirstPicAtr(SfdPly *hn, MpvHn *dec, M2vPicAtr *pic, SjChunk *chunk)
{
    SfdMvInf *mvInf = &hn->mvInf;
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    int bitRate;
    int vbvSize, vbvDelay, delayBytes;
    int ringSize;
    if (mvInf->bitRate != 0)
        return 0;
    if (MPV_GetBitRate(dec, &bitRate) != 0)
        return SFLIB_SetErr(hn, SFD_ERR_MPV_BITRATE);
    MPV_GetVbvBufSiz(dec, &vbvSize, &vbvDelay, &delayBytes);
    if (SFSET_GetCond(hn, SFD_COND_PREP_VBV) == 0)
        mpv->vbvsiz = 0;
    else {
        ringSize = SFBUF_GetRingBufSiz(hn, SFD_BUF_VIDEO);
        if (delayBytes == -1)
            delayBytes = vbvSize;
        mpv->vbvsiz = delayBytes < ringSize ? delayBytes : ringSize;
    }
    sfmpv_SetMpvHd(hn, bitRate, chunk);
    sfmpv_SetMvInf(mvInf, bitRate, pic, vbvSize);
    return sfmpv_ChkBufSiz(hn, mvInf);
}

/* Keeps the sequence header, the byte rate and the first picture's time in the seek record. */
void sfmpv_SetMpvHd(SfdPly *hn, int bitRate, SjChunk *chunk)
{
    SfdRecVideo *rec;
    SfdUserData *shc;
    int len;
    SfdTim *tim;
    rec = sfmpv_GetHd(hn);
    if (rec == 0 || rec->valid != 0)
        return;
    len = chunk->len;
    shc = &rec->shc;
    if (len > (int)sizeof(shc->data))
        len = sizeof(shc->data);
    tim = &hn->tim;
    shc->size = len;
    MEM_Copy(shc->data, chunk->data, len);
    if (bitRate == MPV_BITRATE_VARIABLE) {
        rec->byteRate = 0;
        rec->unit = 0;
    } else {
        rec->unit = 1;
        rec->byteRate = bitRate * (MPV_BITRATE_UNIT / 8);
    }
    rec->stamp = tim->head;
    rec->valid = 1;
}

void sfmpv_SetMvInf(SfdMvInf *mvInf, int bitRate, M2vPicAtr *pic, int vbvSize) {
    int prate = pic->frame_rate_code;
    mvInf->width = pic->horizontal_size;
    mvInf->height = pic->vertical_size;
    mvInf->mbWidth = pic->mb_width;
    mvInf->mbHeight = pic->mb_height;
    mvInf->frameRate = prate;
    mvInf->bitRate = bitRate;
    mvInf->vbvSize = vbvSize;
}

/* The pictures of a movie must fit the frame size the decoder was set up for, and its frame buffers must hold a picture. Then
 * the frames are laid out: one after the other in one area (ta_adr), or where the application has put each. */
int sfmpv_ChkBufSiz(SfdPly *hn, SfdMvInf *mvInf) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    SfdMpvPara *para = &mpv->para;
    int fmt = hn->cre.bufFmt;
    int nfrm = para->nfrm;
    unsigned int frmsize;
    char *buf;
    int i;
    int mbw, mbh;
    int bufmbw, bufmbh;

    if (para->max_width * para->max_height < mvInf->width * mvInf->height)
        return SFLIB_SetErr(hn, SFD_ERR_PIC_SIZE);
    mbw = mvInf->width / 16;
    mbh = mvInf->height / 16;
    frmsize = SFD_FRM_SIZE(fmt, mbw, mbh);
    bufmbw = para->frm_width / 16;
    bufmbh = para->frm_height / 16;
    if (SFD_FRM_SIZE(fmt, bufmbw, bufmbh) < frmsize)
        return SFLIB_SetErr(hn, SFD_ERR_FRM_SIZE);
    buf = para->ta_adr;
    if (buf != 0) {
        for (i = 0; i < nfrm; i++) {
            mpv->ta.adr[i] = (int)(buf + i * frmsize);
        }
    } else {
        for (i = 0; i < nfrm; i++) { /* the addresses are there already */
        }
    }
    mpv->nfrm = nfrm;
    sfmpv_InitFrmObj(mpv->frm, mpv->ta.adr, nfrm);
    return 0;
}

/* By its name, whether the length of the files joined before this one is settled: not while it is negative. Nothing calls
 * it. */
int sfmpv_IsConcatTimeFix(SfdPly *hn) {
    return hn->tim.tally.total >= 0;
}

/* Whether the picture at the read position is skipped instead of decoded. */
int sfmpv_IsSkip(SfdPly *hn, SjChunk *chunk) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    M2vPicAtr *pic = &mpv->picatr;
    int skip;
    int seekSkip;
    unsigned int ptype;
    if (SFSET_GetCond(hn, SFD_COND_HEAD_ANALY) == 1)
        return 1;
    if (SFSET_GetCond(hn, SFD_COND_NEVER_SKIP) == 1)
        return 0;
    if (pic->second_field != 0)
        return mpv->skipret;
    ptype = pic->picture_coding_type;
    seekSkip = sfmpv_IsSeekSkip(hn);
    skip = 1;
    if (seekSkip == 0 && sfmpv_IsPtypeSkip(hn, ptype) == 0 && sfmpv_IsEmptySkip(hn, ptype, chunk) == 0
        && sfmpv_IsDefect(hn, ptype) == 0)
        skip = sfmpv_IsLate(hn, ptype) != 0;
    sfmpv_UpdateDefect(hn, pic, skip);
    return skip;
}

/* Whether the picture cannot be decoded because its references are missing. */
int sfmpv_IsDefect(SfdPly *hn, int ptype) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    unsigned int picstat = mpv->picstat;
    int result = 0;
    switch (picstat) {
    case SFMPV_PICSTAT_ALL:
        break;
    case SFMPV_PICSTAT_WAIT_I:
        if ((unsigned int)(ptype - M2V_PICTYPE_P) < 2) { /* P or B */
            result = 1;
        }
        break;
    case SFMPV_PICSTAT_WAIT_REF:
        result = ptype == picstat; /* M2V_PICTYPE_B is 3 too */
        break;
    }
    return result;
}

/* A closed group has all its references; one with a broken link, or a reference picture skipped, has lost them. */
void sfmpv_UpdateDefect(SfdPly *hn, M2vPicAtr *pic, int skipped)
{
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    MpvHn *dec = mpv->dec;
    int picstat = mpv->picstat;
    int closedGop, brokenLink;
    if (mpv->newgop != 0) {
        MPV_GetLinkFlg(dec, &closedGop, &brokenLink);
        if (closedGop == 1)
            picstat = SFMPV_PICSTAT_ALL;
        else {
            if (hn->tim.vofst.valid == 0 && SFSET_GetCond(hn, SFD_COND_HEAD_BROKEN_LINK) == 1)
                brokenLink = 1;
            if (brokenLink == 1)
                picstat = SFMPV_PICSTAT_WAIT_I;
        }
    }
    if (skipped == 1) {
        if (pic->picture_coding_type == M2V_PICTYPE_I || pic->picture_coding_type == M2V_PICTYPE_P)
            picstat = SFMPV_PICSTAT_WAIT_I;
    } else if (picstat == SFMPV_PICSTAT_WAIT_I)
        picstat = SFMPV_PICSTAT_WAIT_REF;
    else if (picstat == SFMPV_PICSTAT_WAIT_REF)
        picstat = SFMPV_PICSTAT_ALL;
    mpv->picstat = picstat;
}

/* Whether the picture lies before the time a seek asked for. */
int sfmpv_IsSeekSkip(SfdPly *hn) {
    SfdRecSub *seek = &hn->see.sub;
    SfdTimeRec *cur = &hn->tim.cur;
    SfdTimeRec *vofst = &hn->tim.vofst;
    if (seek->time < 0) {
        return 0;
    }
    if (vofst->valid != 0) {
        return 0;
    }
    return UTY_CmpTime(seek->time, seek->unit, cur->time, cur->unit) == 0;
}

int sfmpv_IsPtypeSkip(SfdPly *hn, unsigned int ptype) {
    int *cond = hn->cond;
    int decode;
    switch (ptype) {
    case M2V_PICTYPE_I:
        decode = cond[SFD_COND_DEC_IPIC];
        break;
    case M2V_PICTYPE_P:
        decode = cond[SFD_COND_DEC_PPIC];
        break;
    case M2V_PICTYPE_B:
        decode = cond[SFD_COND_DEC_BPIC];
        break;
    default:
        return 1;
    }
    return decode == 0;
}

/* Whether the picture changes nothing and is skipped for that. */
int sfmpv_IsEmptySkip(SfdPly *hn, unsigned int ptype, SjChunk *chunk) {
    SfdPlyInf *inf;
    SfdMvInf *mvInf;
    int empty;

    if (SFSET_GetCond(hn, SFD_COND_DEC_EMPTY_PIC) != 0) {
        return 0;
    }
    mvInf = &hn->mvInf;
    inf = &hn->plyInf;
    if (ptype == M2V_PICTYPE_B) {
        empty = MPV_IsEmptyBpic((unsigned char *)chunk->data, chunk->len, mvInf->mbWidth * mvInf->mbHeight);
        if (empty != 0) {
            inf->numSkipEmptyB++;
        }
    } else if (ptype == M2V_PICTYPE_P) {
        empty = MPV_IsEmptyPpic((unsigned char *)chunk->data, chunk->len, mvInf->mbWidth * mvInf->mbHeight);
        if (empty != 0) {
            inf->numSkipEmptyP++;
        }
    } else {
        empty = 0;
    }
    return empty;
}

/* Whether the picture would be shown late: the application's skip function decides when one is set, otherwise its display time
 * against the current time, within the allowed number of skips. The pictures that depend on an I or P picture are lost with it,
 * so those are measured by the time of the next I picture. */
int sfmpv_IsLate(SfdPly *hn, unsigned int ptype) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    SfdTim *tim = &hn->tim;
    SfdTimeRec *cur = &tim->cur;
    SfdTimeRec *vofst = &tim->vofst;
    int time;
    int unit;
    int now;
    int nowUnit;
    int leadTime;
    int leadUnit;

    if (vofst->valid == 0) {
        time = 0;
    } else {
        time = cur->time - vofst->time + tim->tally.total;
    }
    unit = cur->unit;
    if (tim->isSkipFn != 0) {
        return tim->isSkipFn(hn, ptype, time, unit);
    }
    if (ptype == M2V_PICTYPE_I) {
        SFTIM_UpdateItime(tim, time);
    }
    if (ptype == M2V_PICTYPE_I || ptype == M2V_PICTYPE_P) {
        time = SFTIM_GetNextItime(tim, time);
    }
    if (SFTIM_GetSpeed(hn) <= SFTIM_SPEED_NORMAL && mpv->nskip >= hn->cond[SFD_COND_MAX_SKIP]) {
        return 0;
    }
    SFTIM_GetTime(hn, &now, &nowUnit);
    if (now < 0) {
        return 0;
    }
    sfmpv_GetDtime(hn, ptype, &leadTime, &leadUnit);
    time = time - unit * leadTime / leadUnit;
    if (UTY_CmpTime(now, nowUnit, time, unit) != 0) {
        return 0;
    }
    mpv->nskip++;
    return 1;
}

void sfmpv_GetDtime(SfdPly *hn, int ptype, int *time, int *unit) {
    int *cond = hn->cond;
    *unit = cond[SFD_COND_DEC_LEAD_UNIT];
    *time = cond[SFD_COND_DEC_LEAD_TIME];
}

int sfmpv_SkipFrm(SfdPly *hn, SjObj *sj)
{
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    MpvHn *dec = mpv->dec;
    M2vPicAtr *pic;
    int before;
    int status;
    int moved;
    int ret;
    sfmpv_SetSkipTtu(hn);
    before = SJRBF_GetFlowCnt(sj, SJ_LIN_FREE, SJ_FLOW_PUT);
    pic = &mpv->picatr;
    status = MPV_SkipFrmSj(dec, sj);
    moved = SJRBF_GetFlowCnt(sj, SJ_LIN_FREE, SJ_FLOW_PUT) - before;
    ret = sfmpv_ChkMpvErr(hn, status, moved, SFD_ERR_MPV_SKIPFRM);
    sfmpv_AddRtotSj(hn, moved);
    if (ret != 0)
        return ret;
    if (pic->second_field == 0)
        mpv->skipret = 1;
    SFPLY_AddSkipPic(hn, 1, pic->picture_coding_type);
    return 0;
}

/* Notes the time of the picture now skipped, when it lies before the first one decoded (or none is yet). Until one is, the
 * audio takes it for the start of the video (SFTIM_GetVideoStartSample). */
void sfmpv_SetSkipTtu(SfdPly *hn) {
    SfdTimeRec *cur = &hn->tim.cur;
    SfdTimeRec *vstart = &hn->tim.vstart;
    if (cur->time < hn->tim.vofst.time) {
        *vstart = *cur;
    }
}

/* Decodes the picture at the read position into a frame, or keeps the frame for the second field to come. Without a free
 * frame it is left for the next call. */
int sfmpv_DecodeFrm(SfdPly *hn, SjObj *sj) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    SfdPlyInf *inf = &hn->plyInf;
    MpvHn *dec = mpv->dec;
    M2vPicAtr *pic = &mpv->picatr;
    SfdErrInf *err = &hn->err;
    int refErrcnt;
    int refRcvcnt;
    SfdMpvFrm *frm;
    SfdFrmPara para;
    long long start;
    int before;
    int status;
    int moved;
    int ret;
    SfdMpvFrm *done;
    int rcvcnt;

    if (sfmpv_SetFrmPara(hn, pic, &para, &frm) != 0) {
        return 0;
    }
    sfmpv_GetRefErrCnt(hn, mpv, &refErrcnt, &refRcvcnt);
    sfmpv_CopyPicUsr(frm->picusr, &mpv->picusr.ck[SFMPV_PICUSR_CUR]);
    sfmpv_SetStartTtu(hn);
    start = UTY_GetTmr();
    before = SJRBF_GetFlowCnt(sj, SJ_LIN_FREE, SJ_FLOW_PUT);
    status = SFMPVP_DecodeFrmSj(dec, sj, &para, hn);
    moved = SJRBF_GetFlowCnt(sj, SJ_LIN_FREE, SJ_FLOW_PUT) - before;
    SFTMR_AddTsum(&hn->tmr.tsum[pic->picture_coding_type], UTY_GetTmr() - start);
    err->errcnt += para.errcnt;
    err->rcvcnt += para.rcvcnt;
    ret = sfmpv_ChkMpvErr(hn, status, moved, SFD_ERR_MPV_DECFRM);
    sfmpv_AddRtotSj(hn, moved);
    if (ret != 0) {
        SFMPVF_FreeFrm(frm);
        return ret;
    }
    if (moved > 0) {
        SFMPVF_SetGopStat(hn, 0);
        sfmpv_SetFrmTtu(hn, frm);
        sfmpv_SetFrmPicUsr(hn, frm, sj);
        /* matching construct: used directly, frm and refRcvcnt are read after the first store (natural: 74 words differ) */
        done = frm;
        rcvcnt = refRcvcnt;
        done->concat_cnt = mpv->nconcat;
        done->errcnt = para.errcnt + refErrcnt + mpv->tmpref_adj;
        done->rcvcnt = para.rcvcnt + rcvcnt;
        if (pic->picture_structure != M2V_PICSTRUCT_FRAME && mpv->pendfrm == 0) {
            mpv->pendfrm = done;
        } else {
            mpv->pendfrm = 0;
        }
        mpv->skipret = 0;
        mpv->dlmwait = 0;
        if (mpv->pendfrm == 0) {
            if (hn->cre.bufFmt == SFD_BUFFMT_PLN_YCC420
                && (pic->picture_coding_type == M2V_PICTYPE_I || pic->picture_coding_type == M2V_PICTYPE_P)) {
                SFMPVF_RefStbyFrm(done);
            } else {
                SFMPVF_StbyFrm(done);
            }
            MPV_GetDctCnt(dec, &inf->dctCnt[0], &inf->dctCnt[1]);
            mpv->nskip = 0;
        }
        SFPLY_AddDecPic(hn, 1, pic->picture_coding_type);
    } else if (mpv->pendfrm == 0) {
        SFMPVF_FreeFrm(frm);
    }
    return 0;
}

/* Takes the frame the picture is decoded into, -1 when none is free, and the planes it predicts from: with planar frames the
 * last two reference frames themselves, else the decoder's two planes in turn. */
int sfmpv_SetFrmPara(SfdPly *hn, M2vPicAtr *pic, SfdFrmPara *para, SfdMpvFrm **out) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    SfdPlyInf *inf = &hn->plyInf;
    SfdPlanes *planes;
    int mbWidth;
    int mbHeight;
    int ylines;
    int clines;
    int ysize;
    int csize;

    /* the second field of a picture goes into the frame of the first */
    if (mpv->pendfrm != 0) {
        *out = mpv->pendfrm;
    } else {
        *out = SFMPVF_AllocFrm(hn);
        if (*out == 0) {
            inf->noFreeFrm = 1;
            return -1;
        }
    }
    (*out)->picatr = *pic;
    (*out)->pts = mpv->pts;
    if (hn->cre.bufFmt == SFD_BUFFMT_PLN_YCC420) {
        if ((pic->picture_coding_type == M2V_PICTYPE_I || pic->picture_coding_type == M2V_PICTYPE_P) && mpv->pendfrm == 0) {
            SFMPVF_EndRefFrm(mpv->ref_fwd);
            mpv->ref_fwd = mpv->ref_bwd;
            mpv->ref_bwd = *out;
        }
        /* the planes lie one behind the other, each line filled up to a multiple of 64 bytes */
        mbWidth = (pic->horizontal_size + 15) / 16;
        ylines = (mbWidth * 16 + 63) / 64;
        mbHeight = (pic->vertical_size + 15) / 16;
        clines = (mbWidth * 8 + 63) / 64;
        ysize = ylines * mbHeight * (64 * 16);
        csize = clines * mbHeight * (64 * 8);
        para->ref[0].ywidth = ylines * 64;
        para->ref[0].cwidth = clines * 64;
        para->ref[0].y = mpv->ref_fwd->buf;
        para->ref[0].cb = para->ref[0].y + ysize;
        para->ref[0].cr = para->ref[0].cb + csize;
        para->ref[1].ywidth = ylines * 64;
        para->ref[1].cwidth = clines * 64;
        para->ref[1].y = mpv->ref_bwd->buf;
        para->ref[1].cb = para->ref[1].y + ysize;
        para->ref[1].cr = para->ref[1].cb + csize;
    } else {
        if (pic->picture_coding_type == M2V_PICTYPE_I || pic->picture_coding_type == M2V_PICTYPE_P) {
            mpv->refidx_fwd ^= 1;
            mpv->refidx_bwd ^= 1;
            mpv->ref_bwd = *out;
        }
        planes = mpv->planes;
        para->ref[0] = planes[mpv->refidx_fwd];
        para->ref[1] = planes[mpv->refidx_bwd];
    }
    para->dst = (*out)->buf;
    para->pic = &(*out)->picatr;
    para->errcnt = 0;
    para->rcvcnt = 0;
    inf->noFreeFrm = 0;
    return 0;
}

/* the error and recovery counts the picture inherits from the frames it predicts from */
void sfmpv_GetRefErrCnt(SfdPly *hn, SfdMpv *mpv, int *errcnt, int *rcvcnt) {
    if (hn->cre.bufFmt == SFD_BUFFMT_PLN_YCC420) {
        switch (mpv->picatr.picture_coding_type) {
        case M2V_PICTYPE_I:
            break;
        case M2V_PICTYPE_P:
            *errcnt = mpv->ref_fwd->errcnt;
            *rcvcnt = mpv->ref_fwd->rcvcnt;
            return;
        case M2V_PICTYPE_B:
            *errcnt = mpv->ref_fwd->errcnt + mpv->ref_bwd->errcnt;
            *rcvcnt = mpv->ref_fwd->rcvcnt + mpv->ref_bwd->rcvcnt;
            return;
        }
    }
    *errcnt = 0;
    *rcvcnt = 0;
}

/* The time of the first picture decoded, from which playback counts. When B pictures are decoded too, it is its group's
 * start, since they are shown before the I picture. */
void sfmpv_SetStartTtu(SfdPly *hn)
{
    SfdTimeRec *vofst = &hn->tim.vofst;
    SfdTimeRec *head = &hn->tim.head;
    SfdTimeCode tc;
    /* matching construct: one array; natural (two locals): up to 7 words differ, by what the headers declare */
    int timeUnit[2];
    if (vofst->valid != 0)
        return;
    tc = hn->tim.cur.tc;
    if (sfmpv_IsDefect(hn, M2V_PICTYPE_B) == 0 && sfmpv_IsPtypeSkip(hn, M2V_PICTYPE_B) == 0)
        tc.add = 0;
    SFTIM_Tc2Time(&tc, &timeUnit[0], &timeUnit[1]);
    vofst->tc = tc;
    vofst->time = timeUnit[0] - head->time;
    vofst->unit = timeUnit[1];
    vofst->valid = 1;
}

void sfmpv_SetFrmTtu(SfdPly *hn, SfdMpvFrm *frm) {
    frm->ttu = hn->tim.cur;
    if (SFMPVP_IsSceMpegUsed(hn) != 0) {
        frm->frmcnt = SFMPVP_GetFrameCount(hn);
    }
    sfmpv_SetFrmTime(hn, frm);
}

/* Sets the times of a decoded frame: within its file (time_per_file), with the length of the files joined before it (cat_time),
 * and the one it is shown by (ftime), which also counts from the first picture decoded. When Sony's library decodes, its frames
 * come out in display order, so that their number gives the time. dec_time is the furthest time decoded. */
void sfmpv_SetFrmTime(SfdPly *hn, SfdMpvFrm *frm) {
    SfdTim *tim = &hn->tim;
    SfdTimeRec *ttu = &frm->ttu;
    int time;
    frm->tunit = ttu->unit;
    frm->ftime = ttu->time - hn->tim.vofst.time + tim->tally.total;
    frm->time_per_file = ttu->time;
    frm->cat_time = ttu->time + tim->tally.total;
    if (SFMPVP_IsSceMpegUsed(hn) != 0) { /* frames since this file began, by the frame rate */
        time = UTY_MulDiv(frm->tunit, (frm->frmcnt - tim->concat_frmcnt) * 1000, SFTIM_prate[frm->picatr.frame_rate_code]);
        frm->time_per_file = time;
        frm->ftime = frm->cat_time = time + tim->tally.total;
    }
    if (tim->dec_time < frm->ftime) {
        tim->dec_time = frm->ftime;
        tim->dec_unit = frm->tunit;
    }
}

/* The user data shown with a frame. libmpeg hands the pictures out in display order, not in the order they are read: when a
 * B picture follows, the frame just decoded is that one and takes its user data; else it is the reference picture before. */
void sfmpv_SetFrmPicUsr(SfdPly *hn, SfdMpvFrm *frm, void *sj) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    int ptype;
    char *data;
    int size;
    if ((unsigned int)(frm->picatr.picture_coding_type - M2V_PICTYPE_I) < 2) { /* I or P */
        sfmpv_CopyPicUsr(&mpv->picusr.ck[SFMPV_PICUSR_REF], frm->picusr);
    }
    sfmpv_PeekPicUsr(sj, &ptype, &data, &size);
    if (ptype == M2V_PICTYPE_B) {
        memcpy(frm->picusr->data, data, size);
        frm->picusr->len = size;
    } else {
        sfmpv_CopyPicUsr(frm->picusr, &mpv->picusr.ck[SFMPV_PICUSR_REF]);
    }
}

/* The type of the next picture in the ring, and for a B picture the user data in front of its first slice. Takes nothing
 * from the ring. */
void sfmpv_PeekPicUsr(SjObj *sj, int *ptype, char **data, int *size) {
    SjChunk chunk;
    char *hdr;
    char *usr;
    char *slice;
    int rest;

    *ptype = 0;
    *data = 0;
    *size = 0;
    SJ_GetChunk(sj, SJ_LIN_DATA, SJCK_LEN_MAX, &chunk);
    hdr = MPV_SearchDelim(chunk.data, chunk.len, MPV_DLM_M_PIC);
    if (hdr == 0) {
        sfmpv_picusr_errcnt++;
    } else {
        if ((MPV_CheckDelim(hdr) & MPV_DLM_PIC) != 0) {
            if (chunk.len < hdr - chunk.data + 6) {
                sfmpv_picusr_errcnt++;
            } else {
                *ptype = sfmpv_ptype_tbl[(hdr[5] >> 3) & 7]; /* picture_coding_type, behind the temporal reference */
                if (*ptype == M2V_PICTYPE_B) {
                    rest = chunk.data - hdr + chunk.len;
                    usr = MPV_SearchDelim(hdr, rest, MPV_DLM_USR | MPV_DLM_FIRST_SLICE);
                    if (usr != 0 && (MPV_CheckDelim(usr) & MPV_DLM_USR) != 0) {
                        slice = MPV_SearchDelim(hdr, rest, MPV_DLM_FIRST_SLICE);
                        if (slice == 0) {
                            sfmpv_picusr_errcnt++;
                        } else {
                            *data = usr;
                            *size = slice - usr;
                        }
                    }
                }
            }
        }
    }
    SJ_UngetChunk(sj, SJ_LIN_DATA, &chunk);
}

void sfmpv_CopyPicUsr(SjChunk *dst, SjChunk *src) {
    memcpy(dst->data, src->data, src->len);
    dst->len = src->len;
}

/* Moves the read position to the next start code in mask, or past everything that cannot begin one. Zero bytes in front of a
 * start code are padding; anything else counts as skipped. */
int sfmpv_GoDdelim(SfdPly *hn, SjObj *sj, int mask)
{
    SfdBufStat ring;
    MpvDelim kind;
    char *dlm;
    int way;
    int i;
    int notZero;
    int byte;
    if (SFBUF_RingGetRead(hn, hn->trn[SFD_TR_VIDEO].bufIn, &ring) != 0)
        return 0;
    if (ring.ck0.len == 0)
        return 0;
    dlm = sfmpv_SearchDelim(&ring, mask, &kind);
    if (dlm == 0) {
        way = ring.ck0.len + ring.ck1.len - (MPV_DLM_LEN - 1);
        if (way < 0)
            way = 0;
    } else if (dlm >= ring.ck0.data && dlm < ring.ck0.data + ring.ck0.len)
        way = dlm - ring.ck0.data;
    else if (dlm >= ring.ck1.data && dlm < ring.ck1.data + ring.ck1.len)
        way = dlm - ring.ck1.data + ring.ck0.len;
    else
        way = 0;
    sfmpv_RingAddRead(hn, way);
    /* padding or not: at most three of the bytes passed over are looked at */
    notZero = 0;
    for (i = 0; i < (way < MPV_DLM_LEN ? way : MPV_DLM_LEN - 1); i++) {
        if (i < ring.ck0.len)
            byte = ring.ck0.data[i];
        else
            byte = ring.ck1.data[i - ring.ck0.len];
        if (byte != 0) {
            notZero = 1;
            break;
        }
    }
    if (notZero)
        hn->plyInf.vidSkip += way;
    hn->plyInf.vidByte += way;
    return way;
}

void sfmpv_RingAddRead(SfdPly *hn, int n)
{
    if (SFBUF_RingAddRead(hn, hn->trn[SFD_TR_VIDEO].bufIn, n) != 0) {
        return;
    }
}

void sfmpv_UpdateFlowCnt(SfdPly *hn) {
    SjObj *sj;
    int wtot;
    int rtot;
    SFBUF_RingGetSj(hn, hn->trn[SFD_TR_VIDEO].bufIn, &sj);
    if (sj != 0) {
        sfbuf_GetSjPos(sj, &wtot, &rtot);
        hn->plyInf.vidFlow = sfbuf_MergeTotal(hn->plyInf.vidFlow, wtot);
    }
}

/* The video module of a new handle: its data, the IPU decoder and MPV, with the conditions the handle has for them. After a
 * reset the user data buffer is given again. Nothing for a handle without video. */
int SFMPV_Create(SfdPly *hn)
{
    SfdMpv *mpv = &hn->mpv;
    MpvHn *dec;
    int ret;
    ret = SFSET_GetCond(hn, SFD_COND_VIDEO);
    if (ret == 0)
        return ret;
    hn->trn[SFD_TR_VIDEO].hn.mpv = mpv;
    ret = sfmpv_InitInf(hn, mpv);
    if (ret != 0)
        return ret;
    SFMPVP_Create(hn);
    dec = MPV_Create();
    if (dec == 0)
        return SFLIB_SetErr(0, SFD_ERR_MPV_CREATE);
    if (MPV_SetErrFunc(dec, sfmpv_ErrFn, hn) != 0) {
        sfmpv_DestroySub(dec);
        return SFLIB_SetErr(0, SFD_ERR_MPV_SETERRFN);
    }
    MPV_SetCond(dec, MPV_COND_RECOVER, SFSET_GetCond(hn, SFD_COND_DEC_RECOVER));
    MPV_SetCond(dec, MPV_COND_2, SFSET_GetCond(hn, SFD_COND_DEC_COND2));
    MPV_SetCond(dec, MPV_COND_BUFFMT, hn->cre.bufFmt);
    mpv->dec = dec;
    if (SFPLY_GetResetFlg() != 0)
        sfmpv_SetPicUsrBuf(hn, sfmpv_picusr_pbuf, sfmpv_picusr_bufnum, sfmpv_picusr_buf1siz);
    return 0;
}

int sfmpv_InitInf(SfdPly *hn, SfdMpv *mpv) {
    int i;

    if (sfmpv_CheckMpvPara() != 0) {
        return SFLIB_SetErr(0, SFD_ERR_MPV_PARA);
    }
    mpv->para = sfmpv_para;
    mpv->rfb = sfmpv_rfb_adr_tbl;
    mpv->ta = sfmpv_ta_adr_tbl;
    mpv->picstat = SFMPV_PICSTAT_ALL;
    mpv->dlmmask = MPV_DLM_M_SEQ;
    mpv->refidx_bwd = 1;
    mpv->dec = 0;
    mpv->curfrm = 0;
    mpv->refidx_fwd = 0;
    mpv->termflg = 0;
    mpv->gopstat = 0;
    mpv->ref_fwd = 0;
    mpv->ref_bwd = 0;
    mpv->pendfrm = 0;
    mpv->skipret = 0;
    mpv->dlmwait = 0;
    mpv->tmpref_adj = 0;
    sfmpv_InitFrmObj(mpv->frm, mpv->ta.adr, SFMPV_NFRM);
    mpv->nskip = 0;
    mpv->nconcat = 0;
    sfmpv_InitPicAtr(&mpv->picatr);
    mpv->last_ngop = -1;
    mpv->newgop = 0;
    mpv->vbvsiz = 0x7FFFFFFF;
    sfmpv_InitComplementPts(&mpv->ptscomp);
    sfmpv_InitPicUsr(&mpv->picusr);
    for (i = 0; i < SFMPV_NFRM; i++) {
        mpv->frm[i].picusr = &mpv->picusr.ck[SFMPV_PICUSR_FRM + i];
    }
    return 0;
}

/* Whether SFD_SetMpvPara or SFD_SetMpvParaTbl gave all the buffers: 0, else -1. */
int sfmpv_CheckMpvPara(void) {
    int i;
    if ((unsigned)(sfmpv_para.nfrm - 1) >= SFMPV_NFRM) {
        return -1;
    }
    if (sfmpv_para.rfb_adr == 0 || sfmpv_para.ta_adr == 0) {
        for (i = 0; i < 2; i++) {
            if (sfmpv_rfb_adr_tbl.adr[i] == 0) return -1;
        }
        for (i = 0; i < sfmpv_para.nfrm; i++) {
            if (sfmpv_ta_adr_tbl.adr[i] == 0) return -1;
        }
    }
    return 0;
}

void sfmpv_InitFrmObj(SfdMpvFrm *frm, int *adr, int nfrm) {
    int i;
    for (i = 0; i < nfrm; i++) {
        frm->stat = SFMPV_FRM_FREE;
        frm->lock = 0;
        SFTIM_InitTtu(&frm->ttu, 0);
        frm->buf = (void *)adr[i];
        frm->ftime = 0;
        frm->tunit = 1;
        frm->errcnt = 0;
        frm->rcvcnt = 0;
        frm->concat_cnt = 0;
        frm->time_per_file = 0;
        frm->cat_time = 0;
        sfmpv_InitPicAtr(&frm->picatr);
        frm->frmcnt = 0;
        frm++;
    }
}

void sfmpv_InitPicAtr(M2vPicAtr *info) {
    UTY_MemsetDword(info, -1, sizeof(M2vPicAtr) / 4);
}

void sfmpv_InitPicUsr(SfdPicUsrPool *pool) {
    int i;
    pool->buf = 0;
    pool->num = 0;
    pool->size = 0;
    pool->ck[SFMPV_PICUSR_CUR].data = 0;
    pool->ck[SFMPV_PICUSR_CUR].len = 0;
    pool->ck[SFMPV_PICUSR_REF].data = 0;
    pool->ck[SFMPV_PICUSR_REF].len = 0;
    for (i = 0; i < SFMPV_NFRM; i++) {
        pool->ck[SFMPV_PICUSR_FRM + i].data = 0;
        pool->ck[SFMPV_PICUSR_FRM + i].len = 0;
    }
}

/* Damaged data is counted, not an error of the handle. */
void sfmpv_ErrFn(void *obj, int code) {
    SfdPly *hn = obj;
    if (code < MPV_ERR_DATA_RECOVERED || (code > MPV_ERR_DATA && code != 0)) {
        SFLIB_SetErr(hn, code);
    }
}

/* Destroys the video module of a handle. The buffers the application gave go back into the variables SFD_SetMpvParaTbl and the
 * like fill, so that a handle made next, as in a reset, gets the same. */
int SFMPV_Destroy(SfdPly *hn)
{
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    MpvHn *dec = mpv->dec;
    if (dec == 0)
        return 0;
    sfmpv_para = mpv->para;
    sfmpv_rfb_adr_tbl = mpv->rfb;
    sfmpv_ta_adr_tbl = mpv->ta;
    sfmpv_picusr_pbuf = mpv->picusr.buf;
    sfmpv_picusr_bufnum = mpv->picusr.num;
    sfmpv_picusr_buf1siz = mpv->picusr.size;
    SFMPVP_Destroy(hn);
    if (sfmpv_DestroySub(dec) != 0)
        return SFLIB_SetErr(hn, SFD_ERR_MPV_DESTROY);
    mpv->dec = 0;
    return 0;
}

int sfmpv_DestroySub(MpvHn *dec) {
    return MPV_Destroy(dec);
}

int SFMPV_Standby(void) {
    return 0;
}

int SFMPV_Start(void) {
    return 0;
}

int SFMPV_Stop(void) {
    return 0;
}

int SFMPV_Pause(void) {
    return 0;
}

void SFMPV_GetWrite(SfdPly *hn) {
    SFLIB_SetErr(hn, SFD_ERR_MPV_NO_WRITE);
}

void SFMPV_AddWrite(SfdPly *hn) {
    SFLIB_SetErr(hn, SFD_ERR_MPV_NO_WRITE);
}

int SFMPV_GetRead(SfdPly *hn, SfdFrameInfo **out) {
    int last[4];
    SfdTim *tim = &hn->tim;
    SfdMpvFrm *frm;
    if (SFMPVF_GetNumFrm(hn) == -1) {
        *out = 0;
        return 0;
    }
    frm = SFMPVF_HoldFrm(hn, last);
    if (frm == 0) {
        *out = 0;
        return 0;
    }
    sfmpv_SetFrmInf(hn, frm, out);
    tim->out_time = (*out)->time;
    tim->out_unit = (*out)->unit;
    return 0;
}

/* Fills the information handed out with a frame. */
void sfmpv_SetFrmInf(SfdPly *hn, SfdMpvFrm *frm, SfdFrameInfo **out) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    M2vPicAtr *pic = &frm->picatr;
    SfdVfrm *vfrm;

    vfrm = SFMPVF_SearchVfrmData(hn, frm);
    *out = &vfrm->inf;
    vfrm->used = 1;
    mpv->curfrm = frm;
    (*out)->width = pic->horizontal_size;
    (*out)->height = pic->vertical_size;
    (*out)->x_mb = pic->mb_width;
    (*out)->y_mb = pic->mb_height;
    (*out)->picType = pic->picture_coding_type;
    (*out)->time = frm->ftime;
    (*out)->unit = frm->tunit;
    (*out)->bufFmt = hn->cre.bufFmt;
    (*out)->buf = frm->buf;
    (*out)->errcnt = frm->errcnt;
    (*out)->rcvcnt = frm->rcvcnt;
    (*out)->concat_cnt = frm->concat_cnt;
    (*out)->time_per_file = frm->time_per_file;
    (*out)->cat_time = frm->cat_time;
    (*out)->picUsr = frm->picusr;
    (*out)->chromaPosH = pic->chroma_pos_h;
    (*out)->chromaPosV = pic->chroma_pos_v;
    if (pic->chroma_pos_h == M2V_CHROMAPOS_COSITED) {
        (*out)->tail.detail.strmType = MPV_STRM_MPEG2;
    } else {
        (*out)->tail.detail.strmType = MPV_STRM_MPEG1;
    }
    (*out)->tail.detail.pts = frm->pts;
    (*out)->tail.detail.picture_structure = pic->picture_structure;
    (*out)->tail.detail.chroma_format = pic->chroma_format;
    (*out)->tail.detail.bit_rate = pic->bit_rate;
    (*out)->tail.detail.vbv_buffer_size = pic->vbv_buffer_size;
    (*out)->tail.detail.display_horizontal_size = pic->display_horizontal_size;
    (*out)->tail.detail.display_vertical_size = pic->display_vertical_size;
    (*out)->tail.detail.progressive_frame = pic->progressive_frame;
    (*out)->tail.detail.top_field_first = pic->top_field_first;
    (*out)->tail.detail.repeat_first_field = pic->repeat_first_field;
    (*out)->tail.detail.aspect_ratio_information = pic->aspect_ratio_information;
    (*out)->tail.detail.constrained_parameters_flag = pic->constrained_parameters_flag;
    (*out)->tail.detail.frame_rate_extension_n = pic->frame_rate_extension_n;
    (*out)->tail.detail.frame_rate_extension_d = pic->frame_rate_extension_d;
    (*out)->tail.detail.profile_and_level_indication = pic->profile_and_level_indication;
    (*out)->tail.detail.progressive_sequence = pic->progressive_sequence;
    (*out)->tail.detail.low_delay = pic->low_delay;
    (*out)->tail.detail.video_format = pic->video_format;
    (*out)->tail.detail.colour_description = pic->colour_description;
    (*out)->tail.detail.colour_primaries = pic->colour_primaries;
    (*out)->tail.detail.transfer_characteristics = pic->transfer_characteristics;
    (*out)->tail.detail.matrix_coefficients = pic->matrix_coefficients;
}

/* The application gives back the frame it got from SFMPV_GetRead; the decoder may use it again. The lock keeps the server out. */
int SFMPV_AddRead(SfdPly *hn, char *inf) {
    int cs;
    int result;
    SFLIB_LockCs(&cs);
    result = sfmpv_AddReadSub(hn, inf);
    SFLIB_UnlockCs(&cs);
    return result;
}

int sfmpv_AddReadSub(SfdPly *hn, char *inf) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    SfdVfrm *vfrm = sfmpv_Inf2Vfrm(hn, inf);
    SfdMpvFrm *frm;
    SfdMpvFrm *curfrm;
    if (vfrm->used != 1) {
        return SFLIB_SetErr(hn, SFD_ERR_FRM_NOT_OUT);
    }
    frm = SFMPVF_SearchFrmObj(hn, inf);
    curfrm = mpv->curfrm;
    if (curfrm != frm) {
        return SFLIB_SetErr(hn, SFD_ERR_FRM_NOT_CURRENT);
    }
    vfrm->used = 0;
    SFMPVF_EndDrawFrm(curfrm);
    return 0;
}

SfdVfrm *sfmpv_Inf2Vfrm(SfdPly *hn, char *inf) {
    return (SfdVfrm *)(inf - offsetof(SfdVfrm, inf));
}

/* The sequence header kept in the seek record lets decoding start at a group; the time goes on from the first picture's. */
int SFMPV_Seek(SfdPly *hn) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    int hasShc[4];
    int ok;
    int status;
    status = sfmpv_ReprocessShc(hn, mpv, hasShc);
    if (status != 0) {
        return status;
    }
    ok = hasShc[0];
    mpv->picstat = SFMPV_PICSTAT_WAIT_I;
    if (ok == 0 || SFSET_GetCond(hn, SFD_COND_SEEK_KEEP_SHC) == 0) {
        mpv->dlmmask = MPV_DLM_M_SEQ;
    } else {
        mpv->dlmmask = MPV_DLM_M_GOP;
    }
    return 0;
}

/* After a seek: decodes the sequence header that the first playback kept in the seek record, since the new position has none.
 * *ok says whether there was one. */
int sfmpv_ReprocessShc(SfdPly *hn, SfdMpv *mpv, int *ok)
{
    SfdRecVideo *rec;
    SjChunk chunk;
    SfdUserData *shc;
    int used[4];
    *ok = 0;
    rec = sfmpv_GetHd(hn);
    if (rec == 0)
        return 0;
    if (rec->valid == 0)
        return 0;
    hn->tim.head = rec->stamp;
    shc = &rec->shc;
    chunk.data = shc->data;
    chunk.len = shc->size;
    if (MPV_DecodePicAtr(mpv->dec, &chunk, used) != 0)
        return SFLIB_SetErr(hn, SFD_ERR_SEEK_SHC);
    *ok = 1;
    return 0;
}

/* The video part of the seek record; it describes the first file of a concatenated stream only. */
SfdRecVideo *sfmpv_GetHd(SfdPly *hn) {
    SfdRec *rec = hn->see.rec;
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    if (rec == 0) {
        return 0;
    }
    if (mpv->nconcat > 0) {
        return 0;
    }
    return &rec->video;
}

/* The application keeps a frame it got: the decoder does not use it again until SFD_UnlockFrm was called as often. The count in
 * plyInf goes up also when the frame is not found. */
void SFD_LockFrm(SfdPly *hn, char *inf) {
    SfdMpvFrm *frm;
    if (SFLIB_CheckHn(hn) != 0) {
        SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_LOCK_FRM));
        return;
    }
    frm = SFMPVF_SearchFrmObj(hn, inf);
    if (frm == 0) {
        SFLIB_SetErr(hn, SFD_ERR_LOCK_FRM);
    } else {
        frm->lock++;
    }
    hn->plyInf.lockCnt++;
}

void SFD_UnlockFrm(SfdPly *hn, char *inf) {
    SfdMpvFrm *frm;
    int lock;
    if (SFLIB_CheckHn(hn) != 0) {
        SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_UNLOCK_FRM));
    } else {
        frm = SFMPVF_SearchFrmObj(hn, inf);
        if (frm == 0) {
            SFLIB_SetErr(hn, SFD_ERR_UNLOCK_FRM);
        } else {
            lock = frm->lock - 1;
            frm->lock = lock < 0 ? 0 : lock;
        }
        hn->plyInf.lockCnt--;
    }
}

SfdMpvFrm *SFMPVF_SearchFrmObj(SfdPly *hn, char *inf) {
    SfdVfrm *vfrm = hn->vfrm;
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    SfdMpvFrm *frm = mpv->frm;
    int i;
    for (i = 0; i < SFMPV_NFRM; i++) {
        if ((char *)&vfrm->inf == inf) {
            return frm;
        }
        vfrm++;
        frm++;
    }
    return 0;
}

SfdVfrm *SFMPVF_SearchVfrmData(SfdPly *hn, SfdMpvFrm *target) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    int i;
    int nfrm = mpv->nfrm;
    SfdMpvFrm *frm = mpv->frm;
    for (i = 0; i < nfrm; i++) {
        if (frm == target) {
            return &hn->vfrm[i];
        }
        frm++;
    }
    return 0;
}

void SFMPVF_TermDec(SfdPly *hn) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    mpv->termflg = 1;
}

int SFMPVF_IsTermDec(SfdPly *hn) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    return mpv->termflg;
}

SfdMpv *SFMPVF_SetGopStat(SfdPly *hn, int value) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    mpv->gopstat = value;
    return mpv;
}

int SFMPVF_GetNumFrm(SfdPly *hn) {
    int cs;
    SfdMpv *mpv;
    SfdMpvFrm *frm;
    int count;
    int i;
    int n;
    SFLIB_LockCs(&cs);
    mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    count = 0;
    frm = mpv->frm;
    n = mpv->nfrm;
    for (i = 0; i < n; i++) {
        if (frm->stat == SFMPV_FRM_STBY || frm->stat == SFMPV_FRM_REF) {
            count++;
        }
        frm++;
    }
    if (mpv->termflg == 1 && count == 0) {
        count = -1;
    }
    SFLIB_UnlockCs(&cs);
    return count;
}

SfdMpvFrm *SFMPVF_AllocFrm(SfdPly *hn) {
    int cs;
    SfdMpv *mpv;
    SfdMpvFrm *frm;
    int i;
    int n;
    SFLIB_LockCs(&cs);
    mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    n = mpv->nfrm;
    frm = mpv->frm;
    for (i = 0; i < n; i++, frm++) {
        if (*(long long *)frm == 0) { /* stat and lock both */
            frm->stat = SFMPV_FRM_ALLOC;
            break;
        }
    }
    if (i == n) {
        frm = 0;
    }
    SFLIB_UnlockCs(&cs);
    return frm;
}

void SFMPVF_FreeFrm(SfdMpvFrm *frm) {
    if (frm != 0) {
        frm->stat = SFMPV_FRM_FREE;
    }
}

void SFMPVF_StbyFrm(SfdMpvFrm *frm) {
    if (frm != 0) {
        frm->stat = SFMPV_FRM_STBY;
    }
}

void SFMPVF_RefStbyFrm(SfdMpvFrm *frm) {
    if (frm != 0) {
        frm->stat = SFMPV_FRM_REF;
    }
}

void SFMPVF_EndDrawFrm(SfdMpvFrm *frm) {
    if (frm != 0) {
        if (frm->stat == SFMPV_FRM_REF) {
            frm->stat = SFMPV_FRM_DRAWN;
        } else {
            frm->stat = SFMPV_FRM_FREE;
        }
    }
}

void SFMPVF_EndRefFrm(SfdMpvFrm *frm) {
    if (frm != 0) {
        if (frm->stat == SFMPV_FRM_REF) {
            frm->stat = SFMPV_FRM_STBY;
        } else {
            frm->stat = SFMPV_FRM_FREE;
        }
    }
}

/* The waiting frame with the earliest display time; *last is 1 when no other will follow. */
SfdMpvFrm *SFMPVF_HoldFrm(SfdPly *hn, int *last) {
    int cs;
    SfdMpvFrm *best = 0;
    int waiting = 0;
    SfdMpv *mpv;
    SfdMpvFrm *frm;
    int i, nfrm;
    SFLIB_LockCs(&cs);
    mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    nfrm = mpv->nfrm;
    frm = mpv->frm;
    *last = 0;
    for (i = 0; i < nfrm; i++, frm++) {
        if (frm->stat == SFMPV_FRM_STBY || frm->stat == SFMPV_FRM_REF) {
            if (sfmpvf_IsChkFirst(best, frm) != 0) best = frm;
            waiting++;
        }
    }
    if (waiting == 1 && mpv->termflg != 0) *last = waiting;
    SFLIB_UnlockCs(&cs);
    return best;
}

void SFD_GetNextPicUsr(void *sfd, char **data, int *size) {
    SfdPly *hn = sfd;
    SfdMpvFrm *frm = sfmpvf_ReferNextFrmReady(hn);
    SjChunk *chunk;
    if (frm == 0) {
        *data = 0;
        *size = 0;
        return;
    }
    chunk = frm->picusr;
    if (chunk == 0) {
        *data = 0;
        *size = 0;
        return;
    }
    *data = chunk->data;
    *size = chunk->len;
}

int SFD_GetNumRemainFrm(void *sfd) {
    SfdPly *hn = sfd;
    int refused;
    int count;
    refused = SFLIB_CheckHn(hn);
    if (refused != 0) {
        SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_GET_NUM_REMAIN_FRM));
        return 0;
    }
    count = sfmpvf_GetNumReadyFrm(hn);
    if (hn->plyInf.frmOut == 1 && count > 0) {
        count--;
    }
    return count;
}

/* How many of the next two frames can be taken now: 0, 1 or 2. */
int sfmpvf_GetNumReadyFrm(SfdPly *hn) {
    int cs;
    SfdMpvFrm *first, *second;
    int syncMode, num;
    SFLIB_LockCs(&cs);
    sfmpvf_SearchStbyFrm(hn, &first, &second);
    if (hn->stat != SFD_STAT_PLAY) second = 0;
    syncMode = SFSET_GetCond(hn, SFD_COND_SYNCMODE);
    if (first != 0 && (syncMode == SFD_SYNCMODE_NONE || SFTIM_IsGetFrmTimeTunit(hn, first->ftime, first->tunit) != 0)) {
        if (second != 0
            && (syncMode == SFD_SYNCMODE_NONE || SFTIM_IsGetFrmTimeTunit(hn, second->ftime, second->tunit) != 0)) {
            num = 2;
        } else {
            num = 1;
        }
    } else {
        num = 0;
    }
    SFLIB_UnlockCs(&cs);
    return num;
}

int SFD_IsNextFrmReady(void *sfd) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_IS_NEXT_FRM_READY));
        return 0;
    }
    return sfmpvf_ReferNextFrmReady(hn) != 0;
}

/* The frame after the one displayed, when its time has come. */
SfdMpvFrm *sfmpvf_ReferNextFrmReady(SfdPly *hn) {
    int cs;
    SfdMpvFrm *first;
    SfdMpvFrm *second;
    SFLIB_LockCs(&cs);
    if (hn->stat != SFD_STAT_PLAY) {
        second = 0;
    } else {
        sfmpvf_SearchStbyFrm(hn, &first, &second);
        if (second != 0 && SFSET_GetCond(hn, SFD_COND_SYNCMODE) != SFD_SYNCMODE_NONE) {
            if (SFTIM_IsGetFrmTimeTunit(hn, second->ftime, second->tunit) == 0) {
                second = 0;
            }
        }
    }
    SFLIB_UnlockCs(&cs);
    return second;
}

/* The two waiting frames with the earliest display times. */
void sfmpvf_SearchStbyFrm(SfdPly *hn, SfdMpvFrm **first, SfdMpvFrm **second) {
    SfdMpv *mpv;
    SfdMpvFrm *frm;
    int waiting = 0;
    int i;
    int nfrm;
    mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    *first = 0;
    *second = 0;
    nfrm = mpv->nfrm;
    frm = mpv->frm;
    for (i = 0; i < nfrm; i++) {
        if (frm->stat == SFMPV_FRM_STBY || frm->stat == SFMPV_FRM_REF) {
            waiting++;
            if (sfmpvf_IsChkFirst(*first, frm) != 0) {
                *second = *first;
                *first = frm;
            } else if (sfmpvf_IsChkFirst(*second, frm) != 0) {
                *second = frm;
            }
        }
        frm++;
    }
    if (waiting <= 0) {
        *first = 0;
        *second = 0;
    } else if (waiting == 1) {
        *second = 0;
    }
}

/* Whether frm is displayed before best (0 for none yet). */
int sfmpvf_IsChkFirst(SfdMpvFrm *best, SfdMpvFrm *frm) {
    int result;
    result = 1;
    if (best != 0) {
        result = best->ftime > frm->ftime;
    }
    return result;
}
