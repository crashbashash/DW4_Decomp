/* MWSFSFX: the frame effects of MWSFD, the way to SFX: a frame and the player's settings in SFX's form. MWSFTAG, in the middle, takes
 * the additional information of a movie, text with tags in private stream 2, from which SFX has its own. */
#include "dw4/cri/mwply.h"
#include "dw4/cri/sfx.h"
#include <string.h>
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/m2v.h"
#include "dw4/cri/sj.h"

#define AINF_UOCH 2                  /* SFD's user output for private stream 2 */
#define AINF_BUF_SIZE 0x20000

void mwsfsfx_SfxErrCbFn(void *ctx, char *msg);
void mwsfsfx_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);
int mwsfsfx_CnvFrmFmtTypeToSfx(unsigned int format);
void mwsfsfx_SetYcc420plnInfToSfx(MwsfdFrm *frm, SfxFrame *prm);
int mwsfsfx_SetNfrm(MwsfdFrm *frm, SfxFrame *prm);
void mwsfsfx_SetSfxBufInf(SfxPlane *plane, int addr, int pitch, int height);
void mwsfsfx_SetSfxInfTag(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);
void mwsfsfx_SetPicFmtToSfx(MwsfdPly *ply, SfxFrame *prm);
int mwsfsfx_CnvPicStructToSfx(MwsfdPly *ply);
SfxChromaFmt mwsfsfx_CnvChromaFmtToSfx(MwsfdPly *ply);
int mwsfsfx_CnvChromaPosToSfx(MwsfdChromaPos position);
void MWSFSFX_SetOutBufSize(MwsfdPly *ply, int width, int height, int unitWidth);
void mwsftag_GetAinfFromSj(MwsfdPly *ply);
void mwsftag_GetSFXinfFromAinf(MwsfdPly *ply);
int MWSFTAG_ClearUsrSj(MwsfdPly *ply);

void MWSFSFX_Init(void)
{
    SFX_Init();
    SFX_SetErrFn(mwsfsfx_SfxErrCbFn, 0);
}

void mwsfsfx_SfxErrCbFn(void *ctx, char *msg)
{
    MWSFSVM_Error(msg);
}

void MWSFSFX_Finish(void)
{
    SFX_Finish();
}

int MWSFSFX_CalcHnWorkSiz(int width, int height)
{
    return SFX_WORK_SIZE;
}

SfxHn *MWSFSFX_Create(char *work, int wksize, int width, int height)
{
    return SFX_Create(work, wksize, width, height);
}

void MWSFSFX_Destroy(void *sfx)
{
    SFX_Destroy(sfx);
}

void *MWSFSFX_GetSfxHn(MwsfdPly *ply)
{
    return ply->sfx;
}

void MWSFSFX_SetSfxHn(MwsfdPly *ply, void *sfx)
{
    ply->sfx = sfx;
}

void MWSFD_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm)
{
    mwsfsfx_CnvFrmInfToSfx(ply, frm, prm);
}

void mwsfsfx_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm)
{
    prm->frmfmt = mwsfsfx_CnvFrmFmtTypeToSfx(frm->buffmt);
    mwsfsfx_SetYcc420plnInfToSfx(frm, prm);
    mwsfsfx_SetNfrm(frm, prm);
    mwsfsfx_SetSfxInfTag(ply, frm, prm);
    mwsfsfx_SetPicFmtToSfx(ply, prm);
}

int mwsfsfx_CnvFrmFmtTypeToSfx(unsigned int format)
{
    int result;

    switch (format) {
    case MWSFD_BUFFMT_MB_YCC420:
        result = SFX_FRMFMT_MB_YCC420;
        break;
    case MWSFD_BUFFMT_MB_ARGB8888:
        result = SFX_FRMFMT_MB_ARGB8888;
        break;
    case MWSFD_BUFFMT_PLN_YCC420:
        result = SFX_FRMFMT_PLN_YCC420;
        break;
    default:
        MWSFSVM_Error("E201184 : MwsfdBufFmt value is invalid.");
        result = SFX_FRMFMT_PLN_YCC420;
        break;
    }
    return result;
}

void mwsfsfx_SetYcc420plnInfToSfx(MwsfdFrm *frm, SfxFrame *prm)
{
    MwsfdPlanes planes;
    int width = frm->width;
    int height = frm->height;
    int buffmt = frm->buffmt;

    prm->width = width;
    prm->height = height;
    if (buffmt != MWSFD_BUFFMT_PLN_YCC420) {
        mwsfsfx_SetSfxBufInf(&prm->plane[0], (int)frm->bufadr, width, height);
        return;
    }
    mwPlyCalcYccPlane((char *)frm->bufadr, width, height, &planes);
    mwsfsfx_SetSfxBufInf(&prm->plane[0], (int)planes.y, planes.ywidth, height);
    mwsfsfx_SetSfxBufInf(&prm->plane[1], (int)planes.cb, planes.cbwidth, height);
    mwsfsfx_SetSfxBufInf(&prm->plane[2], (int)planes.cr, planes.crwidth, height);
}

int mwsfsfx_SetNfrm(MwsfdFrm *frm, SfxFrame *prm)
{
    return prm->fno = frm->fno_per_file;
}

void mwsfsfx_SetSfxBufInf(SfxPlane *plane, int addr, int pitch, int height)
{
    plane->addr = addr;
    plane->pitch = pitch;
    plane->height = height;
}

void mwsfsfx_SetSfxInfTag(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm)
{
    char *data;
    int size;

    SFX_GetTagInf(ply->sfx, &data, &size);
    prm->tagData = data;
    prm->tagSize = size;
    prm->rsv[0] = 0;
    prm->rsv[1] = 0;
}

void mwsfsfx_SetPicFmtToSfx(MwsfdPly *ply, SfxFrame *prm)
{
    SfxPicFmt *dst = &prm->fmt;
    MwsfdPicInf *src;

    dst->pictureStructure = mwsfsfx_CnvPicStructToSfx(ply);
    src = &ply->pic;
    dst->chromaFormat = mwsfsfx_CnvChromaFmtToSfx(ply);
    dst->progressiveFrame = src->progressiveFrame;
    dst->topFieldFirst = src->topFieldFirst;
    dst->repeatFirstField = src->repeatFirstField;
    dst->chromaPosH = mwsfsfx_CnvChromaPosToSfx(src->chromaPosH);
    dst->chromaPosV = mwsfsfx_CnvChromaPosToSfx(src->chromaPosV);
}

int mwsfsfx_CnvPicStructToSfx(MwsfdPly *ply)
{
    int result = M2V_PICSTRUCT_FRAME;

    switch (ply->pic.pictureStructure) {
    case M2V_PICSTRUCT_TOP_FIELD:
        result = M2V_PICSTRUCT_TOP_FIELD;
        break;
    case M2V_PICSTRUCT_BOTTOM_FIELD:
        result = M2V_PICSTRUCT_BOTTOM_FIELD;
        break;
    case M2V_PICSTRUCT_FRAME:
        result = M2V_PICSTRUCT_FRAME;
        break;
    default:
        MWSFSVM_Error("E301272 : picture_structure is invalid.");
        break;
    }
    return result;
}

SfxChromaFmt mwsfsfx_CnvChromaFmtToSfx(MwsfdPly *ply)
{
    SfxChromaFmt result = SFX_CHROMA_FMT_420;

    switch (ply->pic.chromaFormat) {
    case M2V_CHROMA_420:
        result = SFX_CHROMA_FMT_420;
        break;
    case M2V_CHROMA_422:
        result = SFX_CHROMA_FMT_422;
        break;
    case M2V_CHROMA_444:
        result = SFX_CHROMA_FMT_444;
        break;
    default:
        MWSFSVM_Error("E301273 : chroma_format is invalid.");
        break;
    }
    return result;
}

int mwsfsfx_CnvChromaPosToSfx(MwsfdChromaPos position)
{
    int result = M2V_CHROMAPOS_CENTRE;

    switch (position) {
    case MWSFD_CHROMAPOS_COSITED:
        result = M2V_CHROMAPOS_COSITED;
        break;
    case MWSFD_CHROMAPOS_CENTRE:
        result = M2V_CHROMAPOS_CENTRE;
        break;
    default:
        MWSFSVM_Error("E301274 : chromapos is invalid.");
        break;
    }
    return result;
}

void MWSFD_SetSfxCnvTbl(MwsfdPly *ply, int index, void *table)
{
    SFX_SetCnvTable(ply->sfx, index, table);
}

void *MWSFD_GetSfxCnvTbl(MwsfdPly *ply, int index)
{
    return SFX_GetCnvTable(ply->sfx, index);
}

void mwPlyFxCnvFrmZ16(MwsfdPly *ply, MwsfdFrm *frm, int zbuf)
{
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E2011911: mwPlyFxCnvFrmZ16: handle is invalid.");
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error("E2011912: mwPlyFxCnvFrmZ16: getfrm is failed.");
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmZ16(sfx, &prm, zbuf);
    }
}

void mwPlyFxCnvFrmZ32(MwsfdPly *ply, MwsfdFrm *frm, int zbuf)
{
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E2011913: mwPlyFxCnvFrmZ32: handle is invalid.");
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error("E2011914: mwPlyFxCnvFrmZ32: getfrm is failed.");
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmZ32(sfx, &prm, zbuf);
    }
}

void mwPlyFxSetCompoMode(MwsfdPly *ply, int mode)
{
    int compo = mode;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E201214: mwPlyFxSetCompoMode: handle is invalid.");
        return;
    }
    if (ply->addInfSj == 0) {
        if (mode == MWSFD_COMPO_Z) {
            MWSFSVM_Error("E204011: mwPlyFxSetCompoMode: COMPO_Z needs setting in MWPLY Creation.");
            return;
        }
        if (mode == MWSFD_COMPO_AUTO) {
            MWSFSVM_Error("E204012: mwPlyFxSetCompoMode: COMPO_AUTO needs setting in MWPLY Creation.");
            return;
        }
    }
    compo = mode;
    if (ply->vtbl->getStat(ply) == MWSFD_STAT_PLAYING && compo == MWSFD_COMPO_AUTO) {
        compo = mwPlyGetFxType(ply);
        if (compo == -1) {
            compo = MWSFD_COMPO_OPAQ;
        }
    }
    MWSFSFX_SetCompoMode(ply, compo);
}

void MWSFSFX_SetCompoMode(MwsfdPly *ply, int mode)
{
    SFX_SetCompoMode(MWSFSFX_GetSfxHn(ply), mode);
}

int mwPlyFxGetCompoMode(MwsfdPly *ply)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E2011915: mwPlyFxGetCompoMode: handle is invalid.");
        return 0;
    }
    return SFX_GetCompoMode(MWSFSFX_GetSfxHn(ply));
}

void MWSFSFX_SetFxType(MwsfdPly *ply, int value)
{
    SFX_SetFxType(MWSFSFX_GetSfxHn(ply), value);
}

void MWSFSFX_SetColAdj(MwsfdPly *ply, int value)
{
    SFX_SetColAdj(ply->sfx, value);
}

void MWSFD_SetColAdj(MwsfdPly *ply, int value)
{
    MWSFSFX_SetColAdj(ply, value);
}

void MWSFD_GetColAdj(MwsfdPly *ply)
{
    SFX_GetColAdj(ply->sfx);
}

void mwPlyFxSetOutBufPitchHeight(MwsfdPly *ply, int width, int height)
{
    MWSFSFX_SetOutBufSize(ply, width, height, 0);
}

void mwPlyFxGetOutBufPitchHeight(MwsfdPly *ply, int *width, int *height)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E307092: mwPlyFxGetOutBufPitchHeight: handle is invalid.");
        return;
    }
    SFX_GetOutBufSize(MWSFSFX_GetSfxHn(ply), width, height);
}

void mwPlyFxSetOutBufSize(MwsfdPly *ply, int width, int height)
{
    MWSFSFX_SetOutBufSize(ply, width, height, 0);
}

void mwPlyFxGetOutBufSize(MwsfdPly *ply, int *width, int *height)
{
    mwPlyFxGetOutBufPitchHeight(ply, width, height);
}

void MWSFSFX_SetOutBufSize(MwsfdPly *ply, int width, int height, int unitWidth)
{
    void *sfx;

    if (!MWSFD_IsEnableHndl(ply)) {
        MWSFSVM_Error("E306091: MWSFSFX_SetOutBufSize: handle is invalid.");
        return;
    }
    sfx = MWSFSFX_GetSfxHn(ply);
    SFX_SetOutBufSize(sfx, width, height);
    SFX_SetUnitWidth(sfx, unitWidth);
}

void mwPlyFxSetOutZscale(MwsfdPly *ply, int value)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E2011918: mwPlyFxSetOutZscale: handle is invalid.");
        return;
    }
    SFX_SetOutZscale(MWSFSFX_GetSfxHn(ply), value);
}

int mwPlyFxGetOutZscale(MwsfdPly *ply)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E2011919: mwPlyFxGetOutZscale: handle is invalid.");
        return 0;
    }
    return SFX_GetOutZscale(MWSFSFX_GetSfxHn(ply));
}

void mwPlyFxSetOutZoffset(MwsfdPly *ply, int value)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E2011920: mwPlyFxSetOutZoffset: handle is invalid.");
        return;
    }
    SFX_SetOutZoffset(MWSFSFX_GetSfxHn(ply), value);
}

int mwPlyFxGetOutZoffset(MwsfdPly *ply)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E2011921: mwPlyFxGetOutZoffset: handle is invalid.");
        return 0;
    }
    return SFX_GetOutZoffset(MWSFSFX_GetSfxHn(ply));
}

int mwsftag_IsPlayM1V(MwsfdPly *ply)
{
    return ply->cre.type == MWSFD_FTYPE_MPV;
}

/* Whether the movie's additional information (its tags) is needed: for the depth range of each frame with MWSFD_COMPO_Z, and
 * with MWSFD_COMPO_AUTO, where only the movie's header says whether it is of that kind. */
int MWSFTAG_IsUseAinfSj(MwsfdCreInf *cre)
{
    int result;

    switch (cre->compoMode) {
    case MWSFD_COMPO_AUTO:
    case MWSFD_COMPO_Z:
        result = 1;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

SjObj *MWSFTAG_CreateAinfSj(MwsfdPly *ply)
{
    SjObj *sj;

    if (MWSFTAG_IsUseAinfSj(&ply->cre) == 0) {
        return 0;
    }
    sj = SJRBF_Create(ply->addInfBase, ply->addInfSize, 0);
    if (sj == 0) {
        MWSFSVM_Error("E201211 mwPlyCreate: can't create AddInfSJ");
        mwSfdDestroy(ply);
        return 0;
    }
    return sj;
}

void MWSFTAG_DestroyAinfSj(MwsfdPly *ply)
{
    SjObj *sj = ply->addInfSj;

    if (sj != 0) {
        SJ_Destroy(sj);
    }
}

int MWSFTAG_SetAinfSj(MwsfdPly *ply)
{
    SjObj *sj;

    if (mwsftag_IsPlayM1V(ply) == 1) {
        return 0;
    }
    sj = ply->addInfSj;
    if (sj == 0) {
        return 0;
    }
    if (SFD_SetUsrSj(ply->sfd, AINF_UOCH, sj, 0) != 0) {
        return -1;
    }
    return 0;
}

void MWSFTAG_InitTagInf(MwsfdPly *ply)
{
    MwsfdAddInf *inf = &ply->addInf;

    inf->valid = 0;
    inf->addr = 0;
    inf->size = 0;
    ply->usrBuf.concatCnt = -1;
}

void MWSFTAG_ResetAinfSj(MwsfdPly *ply)
{
    SjObj *sj = ply->addInfSj;

    if (sj != 0) {
        SJ_Reset(sj);
    }
}

void MWSFTAG_SetTagInf(MwsfdPly *ply)
{
    MwsfdAddInf *inf = &ply->addInf;

    if (ply->addInfSj != 0 && inf->valid != 1) {
        mwsftag_GetAinfFromSj(ply);
        mwsftag_GetSFXinfFromAinf(ply);
    }
}

void MWSFTAG_UpdateTagInf(MwsfdPly *ply)
{
    if (ply->addInfSj == 0) {
        return;
    }
    mwsftag_GetAinfFromSj(ply);
    mwsftag_GetSFXinfFromAinf(ply);
}

/* Takes the text between CRITAGS and CRITAGE out of the ring, into the application's buffer if there is one. */
void mwsftag_GetAinfFromSj(MwsfdPly *ply)
{
    SjChunk in;
    SjChunk out;
    SjChunk chunk;
    MwsfdAddInf *inf = &ply->addInf;
    SjObj *sj = ply->addInfSj;
    MwsfdUsrBuf *ub;
    int size;

    size = SJ_GetNumData(sj, SJ_LIN_DATA);
    if (size == 0) {
        inf->addr = 0;
        inf->size = 0;
        inf->valid = 1;
        return;
    }
    in.data = ply->addInfBase;
    in.len = size;
    if (SJ_SearchTag(&in, "CRITAGS", "CRITAGE", &out) == 0) {
        inf->addr = 0;
        inf->size = 0;
        inf->valid = 1;
        return;
    }
    ub = &ply->usrBuf;
    if (ub->buf != 0) {
        memcpy(ub->buf, out.data, out.len);
        inf->addr = ub->buf;
        inf->size = out.len;
        inf->valid = 1;
        SJ_GetChunk(sj, SJ_LIN_DATA, SJCK_LEN_MAX, &chunk);
        SJ_PutChunk(sj, SJ_LIN_FREE, &chunk);
        SJ_Reset(sj);
        return;
    }
    inf->addr = out.data;
    inf->size = out.len;
    inf->valid = 1;
    MWSFTAG_ClearUsrSj(ply);
}

void mwPlyAttachAddInfBuf(MwsfdPly *ply, char *buf, int size)
{
    MwsfdUsrBuf *ub = &ply->usrBuf;

    if (size < AINF_BUF_SIZE) {
        MWSFSVM_Error("W2121001 : mwPlyAttachAddInfBuf(): bufsize is short.");
    }
    ub->buf = buf;
    ub->size = size;
}

void mwsftag_GetSFXinfFromAinf(MwsfdPly *ply)
{
    SjChunk in;
    SjChunk out;
    MwsfdAddInf *inf = &ply->addInf;
    void *sfx = ply->sfx;

    if (inf->addr == 0) {
        SFX_SetTagInf(sfx, 0, 0);
        return;
    }
    in.data = inf->addr;
    in.len = inf->size;
    if (SJ_SearchTag(&in, "SFXINFS", "SFXINFE", &out) == 0) {
        SFX_SetTagInf(sfx, 0, 0);
        return;
    }
    SFX_SetTagInf(sfx, out.data, out.len);
}

/* Takes the ring for the additional information away from SFD again; -1 when SFD refuses. A file of MPEG video alone has none,
 * and without a ring there is nothing to do. */
int MWSFTAG_ClearUsrSj(MwsfdPly *ply)
{
    if (mwsftag_IsPlayM1V(ply) == 1) {
        return 0;
    }
    if (ply->addInfSj == 0) {
        return 0;
    }
    if (SFD_SetUsrSj(ply->sfd, AINF_UOCH, 0, 0) != 0) {
        return -1;
    }
    return 0;
}

void mwPlyFxSetZclip(MwsfdPly *ply, float zmin, float zmax)
{
    SFX_SetZclip(ply->sfx, zmin, zmax);
}

void mwPlyFxGetZclip(MwsfdPly *ply, float *zmin, float *zmax)
{
    SFX_GetZclip(ply->sfx, zmin, zmax);
}

void MWSFD_GetAinfAll(MwsfdPly *ply, char **addr, int *size)
{
    MwsfdAddInf *inf = &ply->addInf;

    *addr = inf->addr;
    *size = inf->size;
}

/* The part of the movie's additional information that is about its composition (the tag SFXINFS); 0 and 0 when it has none. */
void MWSFD_GetAinfFx(MwsfdPly *ply, char **data, int *size)
{
    SjChunk zinf;

    SFX_GetTagInf(ply->sfx, &zinf.data, &zinf.len);
    *data = zinf.data;
    *size = zinf.len;
}

void MWSFD_GetZfrmRange(MwsfdPly *ply, MwsfdFrm *frm, int *znear, int *zfar)
{
    SfxFrame prm;
    void *sfx = MWSFSFX_GetSfxHn(ply);

    mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
    SFX_GetZfrmRange(sfx, &prm, znear, zfar);
}

void mwPlyFxSetLumiPrm(MwsfdPly *ply, int lo, int hi, int key)
{
    SFX_SetALumiPrm(MWSFSFX_GetSfxHn(ply), lo, hi, key == MWSFD_LUMIKEY_WHITE);
}

/* The luminance key set with mwPlyFxSetLumiPrm: from which luminance (lo) to which (hi) the alpha changes, and whether black or
 * white is the transparent end. SFX has the latter as 1 for white. */
void mwPlyFxGetLumiPrm(MwsfdPly *ply, int *lo, int *hi, MwsfdLumiKey *key)
{
    int first;
    int last;
    int isWhite;
    int high;
    MwsfdLumiKey lumikey;

    SFX_GetALumiPrm(MWSFSFX_GetSfxHn(ply), &first, &last, &isWhite);
    high = last;
    lumikey = (isWhite ^ 1) != 0 ? 0 : isWhite;
    *lo = first;
    *key = lumikey;
    *hi = high;
}

/* The alphas of a picture whose luminance holds three layers, from the darkest to the brightest: see CFT_MakeArgb8888Alp3110Tbl.
 * Nothing in the game uses them. */
void mwPlyFxSetAlp3Prm(MwsfdPly *ply, unsigned char alpha0, unsigned char alpha1, unsigned char alpha2)
{
    SFX_SetAlp3Prm(MWSFSFX_GetSfxHn(ply), alpha0, alpha1, alpha2);
}

void mwPlyFxGetAlp3Prm(MwsfdPly *ply, unsigned char *alpha0, unsigned char *alpha1, unsigned char *alpha2)
{
    SFX_GetAlp3Prm(MWSFSFX_GetSfxHn(ply), alpha0, alpha1, alpha2);
}

void MWSFD_MakeTblZ16(MwsfdPly *ply, MwsfdFrm *frm)
{
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E202283: MWSFD_MakeTblZ16: handle is invalid.");
        return;
    }
    if (frm->bufadr == 0) {
        MWSFSVM_Error("E202284: MWSFD_MakeTblZ16: getfrm is failed.");
        return;
    }
    sfx = MWSFSFX_GetSfxHn(ply);
    mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
    SFX_MakeTblZ16(sfx, &prm);
}

void MWSFD_MakeTblZ32(MwsfdPly *ply, MwsfdFrm *frm)
{
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E202285: MWSFD_MakeTblZ32: handle is invalid.");
        return;
    }
    if (frm->bufadr == 0) {
        MWSFSVM_Error("E202286: MWSFD_MakeTblZ32: getfrm is failed.");
        return;
    }
    sfx = MWSFSFX_GetSfxHn(ply);
    mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
    SFX_MakeTblZ32(sfx, &prm);
}

void MWSFSFX_SetPicUsrDat(MwsfdPly *ply, char *ud, int size)
{
    SFX_SetPicUsrDat(ply->sfx, ud, size);
}

/* From here to MWSFD_GetFrmExtVal3: what CRI's record in the picture's user data says (sud.c), here whether the colours need
 * adjusting. */
int MWSFSFX_IsFrmCcs(MwsfdPly *ply)
{
    return SFX_GetTypeCcs(ply->sfx);
}

/* The version of the record. Nothing calls it. */
int MWSFSFX_GetSudVersion(MwsfdPly *ply)
{
    return SFX_GetSudVersion(ply->sfx);
}

int MWSFD_IsFrmDivField(MwsfdPly *ply)
{
    return SFX_GetTypeDivField(ply->sfx);
}

/* The same for the application, which does not ask. */
int MWSFD_IsFrmCcs(MwsfdPly *ply)
{
    return MWSFSFX_IsFrmCcs(ply);
}

int MWSFD_IsFrmIntl(MwsfdPly *ply)
{
    return SFX_GetTypeIntl(ply->sfx);
}

int MWSFD_GetFrmExtScan(MwsfdPly *ply)
{
    return SFX_GetExtScan(ply->sfx);
}

/* The flag and the four numbers at the end of the record. What they mean is not known; nothing asks for them, and the records of the
 * game's movies end before them. */
int MWSFD_GetFrmExtFlag(MwsfdPly *ply)
{
    return SFX_GetExtFlag(ply->sfx);
}

int MWSFD_GetFrmExtVal0(MwsfdPly *ply)
{
    return SFX_GetExtVal0(ply->sfx);
}

int MWSFD_GetFrmExtVal1(MwsfdPly *ply)
{
    return SFX_GetExtVal1(ply->sfx);
}

int MWSFD_GetFrmExtVal2(MwsfdPly *ply)
{
    return SFX_GetExtVal2(ply->sfx);
}

int MWSFD_GetFrmExtVal3(MwsfdPly *ply)
{
    return SFX_GetExtVal3(ply->sfx);
}

/* Three settings, each with its question: they are kept, but nothing in the library reads them, and the game does not set them. The
 * third holds for all players. */
void MWSFD_SetSplitField(MwsfdPly *ply, int value)
{
    SFX_SetSplitField(ply->sfx, value);
}

int MWSFD_GetSplitField(MwsfdPly *ply)
{
    return SFX_GetSplitField(ply->sfx);
}

void MWSFD_SetProgOut(MwsfdPly *ply, int value)
{
    SFX_SetProgOut(ply->sfx, value);
}

int MWSFD_GetProgOut(MwsfdPly *ply)
{
    return SFX_GetProgOut(ply->sfx);
}

void MWSFD_SetCcirFx(int value)
{
    SFX_SetCcirFx(value);
}

int MWSFD_GetCcirFx(void)
{
    return SFX_GetCcirFx();
}

void MWSFD_SetMaxAlpha(MwsfdPly *ply, int value)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E304162: MWSFD_GetMaxAlpha: handle is invalid.");
        return;
    }
    SFX_SetMaxAlpha(MWSFSFX_GetSfxHn(ply), value);
}

int MWSFD_GetMaxAlpha(MwsfdPly *ply)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E304161: MWSFD_GetMaxAlpha: handle is invalid.");
        return 0;
    }
    return SFX_GetMaxAlpha(MWSFSFX_GetSfxHn(ply));
}

void MWSFD_SetZTblCbFn(MwsfdPly *ply, SfxZCbFn fn)
{
    SFX_SetZTblCbFn(MWSFSFX_GetSfxHn(ply), fn);
}

void MWSFSFX_DecideCompoMode(MwsfdPly *ply)
{
    int mode;

    if (ply->compoSet == MWSFD_COMPO_AUTO) {
        mode = mwPlyGetFxType(ply);
        if (mode != -1) {
            ply->compoMode = mode;
        } else {
            ply->compoMode = MWSFD_COMPO_OPAQ;
        }
    }
    SFX_SetCompoMode(MWSFSFX_GetSfxHn(ply), ply->compoMode);
}

void mwPlySetCnvBottomUp(MwsfdPly *ply, int value)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E404010: mwPlySetCnvBottomUp: handle is invalid.");
        return;
    }
    SFX_SetCnvBottomUp(MWSFSFX_GetSfxHn(ply), value);
}

int mwPlyGetCnvBottomUp(MwsfdPly *ply)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E404011: mwPlyGetCnvBottomUp: handle is invalid.");
        return 0;
    }
    return SFX_GetCnvBottomUp(MWSFSFX_GetSfxHn(ply));
}

void MWSFD_SetOptimizeSpeed(int sw)
{
    SFX_SetOptimizeSpeed(sw);
}
