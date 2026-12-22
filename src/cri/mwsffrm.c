/* MWSFFRM: the frames of an MWSFD player. mwPlyGetCurFrm hands out the frame that is due, converted from SFD's form, and
 * mwPlyRelCurFrm gives it back. The CRI headers of the files played are kept too (mwsffrm_AnalySofdecHeader): they say how the
 * frames are to be shown. */
#include "dw4/cri/mwply.h"
#include "dw4/cri/sfh.h"
#include "dw4/cri/sfmpv.h"
#include <string.h>
#include "dw4/cri/uty.h"
#include "dw4/cri/sud.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/m2v.h"

#define SECTOR_SIZE 2048        /* the CRI header takes one */
#define START_CODE_LEN 4        /* in front of user data */

void mwsffrm_CheckConcat(MwsfdPly *ply, MwsfdFrm *frm);
void mwl_convFrmInfFromSFD(MwsfdPly *ply, SfdFrameInfo *frm, MwsfdFrm *out);
void mwply_GetFrmUsrData(MwsfdPly *ply, SfdFrameInfo *frm, MwsfdFrm *out);
int mwsffrm_CalcFrmCnt(int time, int fps, int tunit);

int MWSFD_GetFrmSync(MwsfdPly *ply);
int MWSFD_IsEnablePicUsr(MwsfdPly *ply);
void mwl_convYccPlaneFromSFD(SfdPlanes *src, MwsfdPlanes *dst);
int mwl_convBufFmtToSFD(unsigned int buffmt);
int mwl_convPtypeToSFD(unsigned int ptype);
int mwsffrm_GetCurMaxFrm(MwsfdPly *ply);
int mwsffrm_AnalyTotalFrm(SfhHn *hdr);
int mwsffrm_AnalyNumAud(SfhHn *hdr);
int mwsffrm_AnalyNumVid(SfhHn *hdr);
int mwsffrm_AnalyFxType(SfhHn *hdr);
int mwsffrm_AnalyCcs(SfhHn *hdr);
void mwsffrm_AnalySofdecHeader(MwsfdPly *ply, char *buf, unsigned int size);
int mwsffrm_GetSfhInfCcs(MwsfdPly *ply, int slot);
int mwsffrm_GetSfhInfMaxFrm(MwsfdPly *ply, int slot);
int mwsffrm_GetSfhInfFxType(MwsfdPly *ply, int slot);
int mwsffrm_GetCurFxType(MwsfdPly *ply);
void mwply_SetPicInf(MwsfdPly *ply, SfdFrameInfo *frm);
void mwsffrm_SavePicUsrDat(MwsfdPly *ply, SfdFrameInfo *frm);
void mwsffrm_CheckColAdjByFrm(MwsfdPly *ply);
int mwsffrm_IsCurFrmCcs(MwsfdPly *ply);
int mwPlyIsNextFrmReady(MwsfdPly *ply);
int mwl_convBufFmtFromSFD(unsigned int buffmt);
int mwl_convPtypeFromSFD(unsigned int ptype);
int mwsffrm_DecideFrmType(MwsfdPly *ply, SfdFrameInfo *frm);

void mwPlySetFrmSync(MwsfdPly *ply, int frmSync)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122629: mwPlySetFrmSync: handle is invalid.");
        return;
    }
    ply->frmSync = frmSync;
}

int mwPlyGetFrmSync(MwsfdPly *ply)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E2010801: mwPlyGetFrmSync: handle is invalid.");
        return 0;
    }
    return MWSFD_GetFrmSync(ply);
}

int MWSFD_GetFrmSync(MwsfdPly *ply)
{
    return ply->frmSync;
}

/* Hands out the frame that is due, or bufadr 0. With MWSFD_FRMSYNC_TIME, frames behind which the next one is due already are
 * given back at once. */
void mwPlyGetCurFrm(MwsfdPly *ply, MwsfdFrm *out)
{
    void *sfd;
    SfdFrameInfo *frm;
    int i;
    int nfrm;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122614: mwPlyGetCurFrm: handle is invalid.");
        out->bufadr = 0;
        return;
    }
    sfd = mwPlyGetSfdHn(ply);
    SFD_GetFrm(sfd, &frm);
    if (frm != 0) {
        if (ply->frmSync == MWSFD_FRMSYNC_TIME) {
            nfrm = ply->cre.nfrmPoolWk;
            i = 0;
            /* matching construct: a plain for loop tests in another place (natural: 54 words differ) */
            do {
                if (i >= nfrm)
                    break;
                i++;
                if (mwPlyIsNextFrmReady(ply) != 1)
                    break;
                SFD_RelFrm(sfd, frm);
                ply->numSkipDisp++;
                SFD_GetFrm(sfd, &frm);
            } while (1);
        }
        if (frm != 0) {
            ply->frmGot++;
            ply->curFrm = frm;
            mwply_SetPicInf(ply, frm);
            mwl_convFrmInfFromSFD(ply, frm, out);
            mwsffrm_SavePicUsrDat(ply, frm);
            mwsffrm_CheckConcat(ply, out);
            mwsffrm_CheckColAdjByFrm(ply);
            out->frmType = mwsffrm_DecideFrmType(ply, frm);
            ply->sfhNo = out->concat_cnt;
            MWSFSFX_SetFxType(ply, mwsffrm_GetCurFxType(ply));
            return;
        }
    }
    out->bufadr = 0;
}

/* Each joined file has its own additional information. */
void mwsffrm_CheckConcat(MwsfdPly *ply, MwsfdFrm *frm)
{
    if (ply->usrBuf.concatCnt < frm->concat_cnt) {
        MWSFTAG_UpdateTagInf(ply);
    }
    ply->usrBuf.concatCnt = frm->concat_cnt;
}

/* CCS: the colours are adjusted when the header or the picture user data asks for it; the latter counts. */
void mwsffrm_CheckColAdjByFrm(MwsfdPly *ply)
{
    int ccs;

    if (mwsffrm_IsCurFrmCcs(ply) == 1) {
        ccs = 1;
    } else {
        ccs = 0;
    }
    if (MWSFD_IsEnablePicUsr(ply) == 1) {
        if (MWSFSFX_IsFrmCcs(ply) == 1) {
            ccs = 1;
        } else {
            ccs = 0;
        }
    }
    MWSFD_SetColAdj(ply, ccs);
}

/* An SFD frame as MWSFD hands it out; the frame numbers come from the times. */
void mwl_convFrmInfFromSFD(MwsfdPly *ply, SfdFrameInfo *frm, MwsfdFrm *out)
{
    void *sfd = ply->sfd;
    unsigned char *bufadr = frm->buf;
    int buffmt = mwl_convBufFmtFromSFD(frm->bufFmt);
    int width = frm->width;
    int height = frm->height;
    int x_mb = frm->x_mb;
    int y_mb = frm->y_mb;
    int ptype = mwl_convPtypeFromSFD(frm->picType);
    int tunit = frm->unit;
    int time = frm->cat_time;
    int time_per_file = frm->time_per_file;
    int concat_cnt = frm->concat_cnt;
    int errcnt = frm->errcnt;
    int rcvcnt = frm->rcvcnt;
    int fps;
    int fno;
    int fno_per_file;

    if (SFD_GetFps(sfd, &fps) != 0) {
        MWSFSVM_Error("E201301: MWSFD: GetFps failed.");
    }
    fno = mwsffrm_CalcFrmCnt(time, fps, tunit);
    fno_per_file = mwsffrm_CalcFrmCnt(time_per_file, fps, tunit);
    out->bufadr = bufadr;
    out->buffmt = buffmt;
    out->width = width;
    out->height = height;
    out->x_mb = x_mb;
    out->y_mb = y_mb;
    out->ptype = ptype;
    out->fps = fps;
    out->fno = fno;
    out->time = time;
    out->tunit = tunit;
    out->concat_cnt = concat_cnt;
    out->time_per_file = time_per_file;
    out->fno_per_file = fno_per_file;
    out->errcnt = errcnt;
    out->rcvcnt = rcvcnt;
    mwply_GetFrmUsrData(ply, frm, out);
    out->tail = *(MwsfdFrmTail *)frm->tail.words;
}

/* The picture user data without its start code; only with a buffer from the application (mwPlyAttachPicUsrBuf). */
void mwply_GetFrmUsrData(MwsfdPly *ply, SfdFrameInfo *frm, MwsfdFrm *out)
{
    MwsfdPicUsrBuf *sys = &ply->sysPicUsrBuf;
    MwsfdPicUsrBuf *cur = ply->picUsrBuf;
    char *data = frm->picUsr->data;
    int size = frm->picUsr->len;

    if (MWSFD_GetUsePicUsr() != 1 || cur == sys) {
        out->usrdat = 0;
        out->usrdatlen = 0;
        return;
    }
    if (data != 0 && size >= 5) {
        data += 4;
        size -= 4;
    }
    out->usrdat = data;
    out->usrdatlen = size;
}

/* the frame number at `time` (in `tunit` per second) for `fps`, the frame rate times 1000 */
int mwsffrm_CalcFrmCnt(int time, int fps, int tunit)
{
    return UTY_MulDiv(time, fps, tunit * 1000);
}

int mwl_convBufFmtFromSFD(unsigned int buffmt)
{
    int result;

    switch (buffmt) {
    case SFD_BUFFMT_MB_YCC420:
        result = MWSFD_BUFFMT_MB_YCC420;
        break;
    case SFD_BUFFMT_MB_ARGB8888:
        result = MWSFD_BUFFMT_MB_ARGB8888;
        break;
    case SFD_BUFFMT_PLN_YCC420:
        result = MWSFD_BUFFMT_PLN_YCC420;
        break;
    default:
        result = MWSFD_BUFFMT_PLN_YCC420;
        break;
    }
    return result;
}

int mwl_convPtypeFromSFD(unsigned int ptype)
{
    int result;

    switch (ptype) {
    case M2V_PICTYPE_I:
        result = MWSFD_PTYPE_I;
        break;
    case M2V_PICTYPE_P:
        result = MWSFD_PTYPE_P;
        break;
    case M2V_PICTYPE_B:
        result = MWSFD_PTYPE_B;
        break;
    case M2V_PICTYPE_D:
        result = MWSFD_PTYPE_D;
        break;
    default:
        MWSFSVM_Error("mwl_convPtypeFromSFD : Invalid Ptype");
        result = MWSFD_PTYPE_I;
        break;
    }
    return result;
}

int mwsffrm_DecideFrmType(MwsfdPly *ply, SfdFrameInfo *frm)
{
    int type = MWSFD_FRMTYPE_PROG;

    switch ((unsigned int)frm->tail.detail.picture_structure) {
    case M2V_PICSTRUCT_TOP_FIELD:
    case M2V_PICSTRUCT_BOTTOM_FIELD:
        type = MWSFD_FRMTYPE_FIELD;
        break;
    case M2V_PICSTRUCT_FRAME:
        if (frm->tail.detail.progressive_frame == 0)
            type = MWSFD_FRMTYPE_FIELD;
        break;
    case 0:
    default:
        MWSFSVM_Error("E301271: mwsffrm_DecideFrmType() : Invalid Pstruct");
        break;
    }
    if (MWSFD_GetUsePicUsr() == 1 && MWSFD_IsFrmDivField(ply) == 1)
        type = MWSFD_FRMTYPE_FIELD;
    return type;
}

void mwply_SetPicInf(MwsfdPly *ply, SfdFrameInfo *frm)
{
    MwsfdPicInf *pic = &ply->pic;
    int chromaPosH = frm->chromaPosH;

    pic->pictureStructure = frm->tail.detail.picture_structure;
    pic->chromaFormat = frm->tail.detail.chroma_format;
    pic->progressiveFrame = frm->tail.detail.progressive_frame;
    pic->topFieldFirst = frm->tail.detail.top_field_first;
    pic->repeatFirstField = frm->tail.detail.repeat_first_field;
    pic->chromaPosH = chromaPosH;
    pic->chromaPosV = frm->chromaPosV;
    pic->rsv = 0;
}

/* Keeps the SUD block of the picture user data, which says how the frame is to be shown, and gives it to SFX. */
void mwsffrm_SavePicUsrDat(MwsfdPly *ply, SfdFrameInfo *frm)
{
    SjChunk *usr = frm->picUsr;
    char *addr = usr->data;
    int size = usr->len;
    char *sud;
    int sudLen;

    if (MWSFD_GetUsePicUsr() != 1)
        return;
    if (ply->udbuf == 0)
        return;
    if (addr != 0 && size > START_CODE_LEN)
        SUD_SearchSudDat(addr + START_CODE_LEN, size - START_CODE_LEN, &sud, &sudLen);
    else {
        sud = 0;
        sudLen = 0;
    }
    if (sud != 0 && sudLen > 0) {
        if (ply->udbufsize < sudLen)
            sudLen = ply->udbufsize;
        memset(ply->udbuf, 0, ply->udbufsize);
        memcpy(ply->udbuf, sud, sudLen);
        ply->ud = ply->udbuf;
        ply->udsize = sudLen;
    } else {
        ply->ud = 0;
        ply->udsize = 0;
    }
    MWSFSFX_SetPicUsrDat(ply, ply->ud, ply->udsize);
}

void MWSFD_GetPicUsrDat(MwsfdPly *ply, char **ud, int *udsize)
{
    char *data = ply->ud;
    int size = ply->udsize;

    *udsize = size;
    *ud = data;
}

int MWSFD_IsEnablePicUsr(MwsfdPly *ply)
{
    return ply->ud != 0;
}

void mwPlyCalcYccPlane(char *bufadr, int width, int height, MwsfdPlanes *out)
{
    SfdPlanes planes;

    SFD_CalcYccPlane(bufadr, width, height, &planes);
    mwl_convYccPlaneFromSFD(&planes, out);
}

/* SFD's frame information as this conversion writes it: every word stored as a pointer (in the
 * order of SfdFrameInfo) */
typedef struct SfdFrmInfWords {
    void *width, *height, *x_mb, *y_mb, *picType, *time, *unit, *bufFmt, *buf, *errcnt, *rcvcnt, *concat_cnt;
} SfdFrmInfWords;

/* the reverse of mwl_convFrmInfFromSFD: an MWSFD frame as SFD's frame information */
void mwl_convFrmInfToSFD(MwsfdFrm *src, SfdFrmInfWords *dst)
{
    int bufadr, buffmt, width, height, x_mb, y_mb, ptype;

    bufadr = (int)src->bufadr;
    buffmt = mwl_convBufFmtToSFD(src->buffmt);
    width = src->width;
    height = src->height;
    x_mb = src->x_mb;
    y_mb = src->y_mb;
    ptype = mwl_convPtypeToSFD(src->ptype);
    dst->buf = (void *)bufadr;
    dst->bufFmt = (void *)buffmt;
    dst->width = (void *)width;
    dst->height = (void *)height;
    dst->x_mb = (void *)x_mb;
    dst->y_mb = (void *)y_mb;
    dst->picType = (void *)ptype;
    dst->time = (void *)src->time;
    dst->unit = (void *)src->tunit;
    dst->errcnt = (void *)src->errcnt;
    dst->rcvcnt = (void *)src->rcvcnt;
    dst->concat_cnt = (void *)src->concat_cnt;
}

int mwl_convBufFmtToSFD(unsigned int buffmt)
{
    int result;

    switch (buffmt) {
    case MWSFD_BUFFMT_MB_YCC420:
        result = SFD_BUFFMT_MB_YCC420;
        break;
    case MWSFD_BUFFMT_MB_ARGB8888:
        result = SFD_BUFFMT_MB_ARGB8888;
        break;
    case MWSFD_BUFFMT_PLN_YCC420:
        result = SFD_BUFFMT_PLN_YCC420;
        break;
    default:
        result = SFD_BUFFMT_PLN_YCC420;
        break;
    }
    return result;
}

int mwl_convPtypeToSFD(unsigned int ptype)
{
    int result;

    switch (ptype) {
    case MWSFD_PTYPE_I:
        result = M2V_PICTYPE_I;
        break;
    case MWSFD_PTYPE_P:
        result = M2V_PICTYPE_P;
        break;
    case MWSFD_PTYPE_B:
        result = M2V_PICTYPE_B;
        break;
    case MWSFD_PTYPE_D:
        result = M2V_PICTYPE_D;
        break;
    default:
        MWSFSVM_Error("mwl_convPtypeToSFD : Invalid Ptype");
        result = M2V_PICTYPE_I;
        break;
    }
    return result;
}

void mwl_convYccPlaneFromSFD(SfdPlanes *src, MwsfdPlanes *dst)
{
    dst->y = src->y;
    dst->cb = src->cb;
    dst->cbwidth = src->cwidth;
    dst->ywidth = src->ywidth;
    dst->cr = src->cr;
    dst->crwidth = src->cwidth;
}

void mwPlyRelCurFrm(MwsfdPly *ply)
{
    int got;
    int rel;
    SfdFrameInfo *frm;
    void *sfd;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122615: mwPlyRelCurFrm: handle is invalid.");
        return;
    }
    got = ply->frmGot;
    rel = ply->frmRel;
    frm = ply->curFrm;
    sfd = mwPlyGetSfdHn(ply);
    if (rel < got) {
        SFD_RelFrm(sfd, frm);
        ply->frmGot = ply->frmRel = ply->frmRel + 1;
    }
}

int mwPlyIsNextFrmReady(MwsfdPly *ply)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122618: mwPlyIsNextFrmReady: handle is invalid.");
        return 0;
    }
    return SFD_IsNextFrmReady(mwPlyGetSfdHn(ply));
}

/* The user data of the frame SFD_GetFrm would give next, without its start code. */
void mwPlyGetNextPicUsr(MwsfdPly *ply, char **addr, int *size)
{
    int len;
    char *start;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E3122201: mwPlyGetNextPicUsr: handle is invalid.");
        *addr = 0;
        *size = 0;
    } else {
        SFD_GetNextPicUsr(mwPlyGetSfdHn(ply), addr, size);
        len = *size;
        if (len >= START_CODE_LEN) {
            start = *addr;
            *size = len - START_CODE_LEN;
            *addr = start + START_CODE_LEN;
        }
    }
}

/* The number of the last frame handed out: one more than were given back while the application holds one, else the same. 0 when
 * the counts make no sense. */
int MWSFD_GetLastFrmCnt(MwsfdPly *ply)
{
    int got = ply->frmGot;
    int rel = ply->frmRel;
    int no;

    if (rel < got)
        no = rel + 1;
    else if (got == rel)
        no = rel;
    else
        no = 0;
    return no;
}

int mwPlyGetNumSkipDisp(MwsfdPly *ply)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E202231: mwPlyGetNumSkipDisp: handle is invalid.");
        return 0;
    }
    return ply->numSkipDisp;
}

void mwPlyGetTotalFrmNum(MwsfdPly *ply)
{
    mwsffrm_GetCurMaxFrm(ply);
}

/* The number of frames the movie's header gives, -1 when it gives none. */
int mwsffrm_AnalyTotalFrm(SfhHn *hdr)
{
    int nfrm;

    if (SFH_AnlyMaxFrmNum(hdr, &nfrm) != 0) {
        return nfrm;
    }
    return -1;
}

/* What the CRI header says of a movie, from the start of its file in buf. The header is in the second or third sector (counted
 * from 1). */
void MWSFFRM_AnalyTotalFrmNum(char *buf, unsigned int size, MwsfdHdrInf *hdr)
{
    SfhHn *sfh;
    int ok[2];
    int off;
    int sector;

    hdr->frmnum = -1;
    if (size < SECTOR_SIZE || buf == 0)
        return;
    for (sector = 2; sector < 4; sector++) {
        off = (sector - 1) * SECTOR_SIZE;
        sfh = SFH_Create(buf + off, size - off);
        if (sfh != 0) {
            if (SFH_IsSfdHeader(sfh, ok) == 0 || ok[0] == 0) {
                hdr->frmnum = -1;
                hdr->compoMode = -1;
                SFH_Destroy(sfh);
            } else {
                hdr->frmnum = mwsffrm_AnalyTotalFrm(sfh);
                hdr->compoMode = mwsffrm_AnalyFxType(sfh);
                hdr->numVid = mwsffrm_AnalyNumVid(sfh);
                hdr->numAud = mwsffrm_AnalyNumAud(sfh);
                SFH_Destroy(sfh);
                return;
            }
        }
    }
}

/* The composition mode the header of the file being played asks for. */
int mwPlyGetFxType(MwsfdPly *ply)
{
    int mode;

    mode = mwsffrm_GetCurFxType(ply);
    if (mode == MWSFD_COMPO_ALPH3_110 || mode == MWSFD_COMPO_ALPH3_211) {
        mode = MWSFD_COMPO_ALPH3;
    }
    return mode;
}

/* The composition mode from the header's effect type of the first video stream. */
int mwsffrm_AnalyFxType(SfhHn *hdr)
{
    int fxtype;
    int mode;

    if (!SFH_AnlyFtrFxType(hdr, MPS_STMID_VIDEO, &fxtype))
        return MWSFD_COMPO_OPAQ;
    switch (fxtype) {
    case SFH_FXTYPE_ALPHFULL: mode = MWSFD_COMPO_ALPHFULL; break;
    case SFH_FXTYPE_ALPH3_110: mode = MWSFD_COMPO_ALPH3_110; break;
    case SFH_FXTYPE_ALPH3_211: mode = MWSFD_COMPO_ALPH3_211; break;
    /* matching construct: the types without a mode here (natural: no jump table, 5 words less) */
    case 0: case 2: case 4: case 5: case 7: case 8:
    default: mode = MWSFD_COMPO_OPAQ; break;
    }
    return mode;
}

int mwsffrm_AnalyNumAud(SfhHn *hdr)
{
    int value;

    if (SFH_AnlyNumElemAud(hdr, &value) != 0) {
        return value;
    }
    return -1;
}

/* The number of video streams, -1 when the header does not give it. */
int mwsffrm_AnalyNumVid(SfhHn *hdr)
{
    int nvid;

    if (SFH_AnlyNumElemVid(hdr, &nvid) != 0) {
        return nvid;
    }
    return -1;
}

void MWSFFRM_InitSfhInfTable(MwsfdPly *ply)
{
    int i;

    ply->sfhCnt = 0;
    ply->sfhNo = 0;
    ply->sfhWr = 0;
    for (i = 0; i < MWSFD_NSFH; i++) {
        ply->sfhInf[i].valid = 0;
        ply->sfhInf[i].no = 0;
        ply->sfhInf[i].ccs = 0;
        ply->sfhInf[i].maxfrm = 0;
        ply->sfhInf[i].compoMode = MWSFD_COMPO_OPAQ;
    }
    MWSFSFX_SetColAdj(ply, 0);
}

void MWSFFRM_SetShfCbFn(MwsfdPly *ply)
{
    void *sfd = ply->sfd;

    SFD_SetCond(sfd, SFD_COND_SFH_FN, (int)mwsffrm_AnalySofdecHeader);
    SFD_SetCond(sfd, SFD_COND_SFH_OBJ, (int)ply);
}

/* SFD calls this with each CRI header: once for each file joined to the stream. */
void mwsffrm_AnalySofdecHeader(MwsfdPly *ply, char *buf, unsigned int size)
{
    SfhHn *hdr;
    int ok[2];
    int ccs, maxfrm, compoMode;
    int slot;

    ply->sfhCnt++;
    if (size < SECTOR_SIZE || buf == 0)
        return;
    hdr = SFH_Create(buf, size);
    if (hdr == 0)
        return;
    if (SFH_IsSfdHeader(hdr, ok) == 0 || ok[0] == 0) {
        SFH_Destroy(hdr);
        return;
    }
    ccs = mwsffrm_AnalyCcs(hdr);
    maxfrm = mwsffrm_AnalyTotalFrm(hdr);
    compoMode = mwsffrm_AnalyFxType(hdr);
    slot = ply->sfhWr;
    ply->sfhInf[slot].no = ply->sfhCnt - 1;
    ply->sfhInf[slot].ccs = ccs;
    ply->sfhInf[slot].maxfrm = maxfrm;
    ply->sfhInf[slot].compoMode = compoMode;
    ply->sfhInf[slot].valid = 1;
    ply->sfhWr = (ply->sfhWr + 1) % MWSFD_NSFH;
    SFH_Destroy(hdr);
}

/* Whether the first video stream has the colour type of a CCS movie. */
int mwsffrm_AnalyCcs(SfhHn *hdr)
{
    int exist;
    int colType;

    if (SFH_IsExistStmId(hdr, MPS_STMID_VIDEO, &exist) == 0 || exist == 0) {
        return 0;
    }
    if (SFH_AnlyFtrColType(hdr, MPS_STMID_VIDEO, &colType) == 0) {
        return 0;
    }
    return colType == SFH_COLTYPE_CCS;
}

/* Whether the colours of the current frame need adjusting. As the next two, it is told by the CRI header of the file the frame
 * is from: the last MWSFD_NSFH headers are kept, by the file's number. 0 without a header. */
int mwsffrm_IsCurFrmCcs(MwsfdPly *ply)
{
    int slot = ply->sfhNo % MWSFD_NSFH;

    if (ply->sfhInf[slot].valid == 0)
        return 0;
    return mwsffrm_GetSfhInfCcs(ply, slot);
}

int mwsffrm_GetSfhInfCcs(MwsfdPly *ply, int slot)
{
    return ply->sfhInf[slot].ccs;
}

/* The number of frames of the current frame's file, by its header; 0 without one. */
int mwsffrm_GetCurMaxFrm(MwsfdPly *ply)
{
    int slot = ply->sfhNo % MWSFD_NSFH;

    if (ply->sfhInf[slot].valid == 0)
        return 0;
    return mwsffrm_GetSfhInfMaxFrm(ply, slot);
}

int mwsffrm_GetSfhInfMaxFrm(MwsfdPly *ply, int slot)
{
    return ply->sfhInf[slot].maxfrm;
}

/* How the current frame is to be composed (MWSFD_COMPO_*), by its file's header; opaque without one. */
int mwsffrm_GetCurFxType(MwsfdPly *ply)
{
    int slot = ply->sfhNo % MWSFD_NSFH;

    if (ply->sfhInf[slot].valid == 0)
        return MWSFD_COMPO_OPAQ;
    return mwsffrm_GetSfhInfFxType(ply, slot);
}

int mwsffrm_GetSfhInfFxType(MwsfdPly *ply, int slot)
{
    return ply->sfhInf[slot].compoMode;
}

int mwsffrm_GetCurSfhNo(MwsfdPly *ply)
{
    return ply->sfhNo;
}

int mwPlyGetNumRemainFrm(MwsfdPly *ply)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E409171: mwPlyGetNumRemainFrm: handle is invalid.");
        return 0;
    }
    return SFD_GetNumRemainFrm(mwPlyGetSfdHn(ply));
}
