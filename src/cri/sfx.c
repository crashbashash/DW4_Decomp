/* CRI SFX: the handles of SFX and their settings. MWSFD makes one with each player (mwsfsfx.c). */
#include "dw4/cri/sfx.h"
#include "dw4/cri/sud.h"
#include <string.h>
#include "dw4/cri/sj.h"

/* the application's error function, and how many errors there were, also without a function */
typedef struct SfxCbSlot {
    SfxErrFn fn;
    void *obj;
    int count;
} SfxCbSlot;

typedef struct SfxLib {
    int nhn;
    int maxhn;
    SfxCbSlot err;
    int ccirFx;
    SfxHn hn[SFX_MAX_HN];
    int pad984[4];
} SfxLib;

static int sfx_init_cnt = 0;
static int sfxcnv_forcesplit = 0;
static SfxLib sfx_libwork = {0};
static char *volatile sfx_version_ptr;

char *sfx_GetVersionStr(void);
void sfx_InitLibWork(void);
SfxHn *sfx_SearchFreeHn(void);
void sfx_InitHn(SfxHn *hn, char *work, int wksize);
int sfx_IsEnoughHnWorkSize(int wksize, int width, int height);
void SFXSET_SetTblPtn(SfxHn *hn, int value);
void sfxset_ShiftBufInfByLine(SfxPlane *plane, int lines);
void sfx_ClipBufInf(SfxPlane *plane, int top, int left);
void SFXSUD_Init(void);
void SFXSUD_Finish(void);

void SFX_Init(void) {
    int *initialised = &sfx_init_cnt;
    if (*initialised > 0) {
        return;
    }
    sfx_version_ptr = sfx_GetVersionStr();
    sfx_InitLibWork();
    SFXSUD_Init();
    SFXZ_Init();
    SFXA_Init();
    sfxcnv_forcesplit = 0;
    (*initialised)++;
}

char *sfx_GetVersionStr(void) {
    return "\nCRI SFX/PS2EE Ver.2.08 Build:Oct  6 2004 11:36:34\n";
}

void sfx_InitLibWork(void) {
    memset(&sfx_libwork, 0, sizeof(sfx_libwork));
    sfx_libwork.maxhn = SFX_MAX_HN;
    SFX_SetCcirFx(1);
    CFT_Init();
    CFT_Ycc420plnToArgb8888Init();
}

void SFX_Finish(void) {
    if (sfx_init_cnt > 0) {
        SFXZ_Finish();
        SFXA_Finish();
        SFXSUD_Finish();
        CFT_Finish();
        sfx_init_cnt--;
    }
}

void SFX_SetErrFn(SfxErrFn fn, void *obj) {
    SfxCbSlot *err = &sfx_libwork.err;
    err->fn = fn;
    err->obj = obj;
}

SfxHn *SFX_Create(char *work, int wksize, int width, int height) {
    SfxHn *hn;
    SfxZHn *zhn;
    SfxaHn *ahn;
    hn = sfx_SearchFreeHn();
    if (hn == 0) return hn;
    if (sfx_IsEnoughHnWorkSize(wksize, width, height) != 1) {
        SFXLIB_Error(0, 0, "E201194: sfx_InitHn: work size is short.");
        return 0;
    }
    sfx_InitHn(hn, work, wksize);
    zhn = SFXZ_Create();
    if (zhn == 0) {
        SFXLIB_Error(0, 0, "E201281: SfxZHn: can't create.");
        SFX_Destroy(hn);
        return 0;
    }
    hn->zhn = zhn;
    ahn = SFXA_Create();
    if (ahn == 0) {
        SFXLIB_Error(0, 0, "E202011: SfxAHn: can't create.");
        SFX_Destroy(hn);
        return 0;
    }
    hn->ahn = ahn;
    sfx_libwork.nhn++;
    return hn;
}

SfxHn *sfx_SearchFreeHn(void) {
    int maxhn = sfx_libwork.maxhn;
    SfxHn *tbl = sfx_libwork.hn;
    SfxHn *hn;
    int i;

    for (i = 0; i < maxhn; i++) {
        hn = &tbl[i];
        if (hn->used == 0) {
            return hn;
        }
    }
    return 0;
}

/* A new handle with its defaults. Its work area is the conversion table; tbl are the first four KB of it, for tables of 256
 * words. */
void sfx_InitHn(SfxHn *hn, char *work, int wksize) {
    char *base;
    memset(hn, 0, sizeof(SfxHn));
    base = (char *)(((int)work + SFX_WORK_ALIGN - 1) & ~(SFX_WORK_ALIGN - 1));
    hn->width = 0;
    hn->height = 0;
    hn->zscale = 1;
    hn->used = 1;
    hn->fxtype = SFX_COMPO_OPAQ;
    hn->zoffset = 0;
    hn->tblPtn = SFX_TBL_NONE;
    hn->tbl[0] = base;
    hn->tbl[1] = base + SFX_LUMI_TBL_SIZE;
    hn->tbl[2] = base + 2 * SFX_LUMI_TBL_SIZE;
    hn->tbl[3] = base + 3 * SFX_LUMI_TBL_SIZE;
    hn->work = work;
    hn->wksize = wksize;
    hn->splitField = -1;
    hn->cnvBottomUp = 0;
    hn->compo = SFX_COMPO_AUTO;
}

int sfx_IsEnoughHnWorkSize(int wksize, int width, int height) {
    return wksize >= SFX_WORK_SIZE;
}

void SFX_Destroy(SfxHn *hn) {
    SfxaHn *ahn;
    if (hn != 0) {
        ahn = hn->ahn;
        hn->used = 0;
        SFXZ_Destroy(hn->zhn);
        SFXA_Destroy(ahn);
        sfx_libwork.nhn -= 1;
    }
}

void SFXLIB_Error(void *obj, void *info, char *msg) {
    SfxCbSlot *slot = &sfx_libwork.err;
    SfxErrFn fn = slot->fn;
    void *cbobj = slot->obj;
    slot->count++;
    if (fn != 0) {
        fn(cbobj, msg);
    }
}

/* A setting of the application (MWSFD_SetCcirFx), 1 at first. Nothing but its getter reads it. */
void SFX_SetCcirFx(int value) {
    sfx_libwork.ccirFx = value;
}

int SFX_GetCcirFx(void) {
    return sfx_libwork.ccirFx;
}

void SFX_SetForceSplit(int value) {
    sfxcnv_forcesplit = value;
}

int SFX_GetForceSplit(void) {
    return sfxcnv_forcesplit;
}

void SFX_SetZTblCbFn(SfxHn *hn, SfxZCbFn fn) {
    hn->zhn->cbfn = fn;
}

void SFX_SetZTblCbArg(SfxHn *hn, int arg) {
    hn->zhn->cbarg = arg;
}

void SFX_SetCompoMode(SfxHn *hn, int value) {
    hn->compo = value;
}

int SFX_GetCompoMode(SfxHn *hn) {
    return hn->compo;
}

void SFX_SetFxType(SfxHn *hn, int value) {
    hn->fxtype = value;
}

int SFX_GetFxType(SfxHn *hn) {
    return hn->fxtype;
}

void SFX_SetOutBufSize(SfxHn *hn, int width, int height) {
    hn->width = width;
    hn->height = height;
}

/* The size SFX_SetOutBufSize has set. The width is also the result, which the only caller does not use. */
int SFX_GetOutBufSize(SfxHn *hn, int *width, int *height) {
    int outWidth = hn->width;
    *width = outWidth;
    *height = hn->height;
    return outWidth;
}

void SFX_SetUnitWidth(SfxHn *hn, int value) {
    hn->unitWidth = value;
}

void SFX_SetCnvTable(SfxHn *hn, int index, void *table) {
    SFXSET_SetTblPtn(hn, SFX_TBL_USER);
    hn->tbl[index] = table;
}

void *SFX_GetCnvTable(SfxHn *hn, int index) {
    return hn->tbl[index];
}

void SFXSET_SetTblPtn(SfxHn *hn, int value) {
    hn->tblPtn = value;
}

int SFXSET_GetTblPtn(SfxHn *hn) {
    return hn->tblPtn;
}

/* The tag SFXINFS of the movie's additional information; the Z handle takes SFXZ out of it. */
void SFX_SetTagInf(SfxHn *hn, char *data, int size) {
    SfxChunk *zinf = &hn->zinf;
    SfxZHn *zhn;
    SjChunk in;
    SjChunk out;
    zinf->data = data;
    zinf->size = size;
    zhn = hn->zhn;
    in.data = data;
    in.len = size;
    if (SJ_SearchTag(&in, "SFXZ", "SFXINFE", &out) == 0)
        SFXZ_SetTagInf(zhn, 0, 0);
    else
        SFXZ_SetTagInf(zhn, out.data, out.len);
    zinf->valid = 1;
}

void SFX_GetTagInf(SfxHn *hn, char **data, int *size) {
    SfxChunk *zinf = &hn->zinf;
    char *tag;
    int len;
    if (zinf->valid != 1) {
        *data = 0;
        *size = 0;
        return;
    }
    tag = zinf->data;
    len = zinf->size;
    *size = len;
    *data = tag;
}

void SFX_SetOutZscale(SfxHn *hn, int value) {
    hn->zscale = value;
}

int SFX_GetOutZscale(SfxHn *hn) {
    return hn->zscale;
}

void SFX_SetOutZoffset(SfxHn *hn, int value) {
    hn->zoffset = value;
}

int SFX_GetOutZoffset(SfxHn *hn) {
    return hn->zoffset;
}

void SFX_SetZclip(SfxHn *hn, float zmin, float zmax) {
    SFXZ_SetZclip(hn->zhn, zmin, zmax);
}

void SFX_GetZclip(SfxHn *hn, float *zmin, float *zmax) {
    SFXZ_GetZclip(hn->zhn, zmin, zmax);
}

void SFX_GetZfrmRange(SfxHn *hn, SfxFrame *frm, int *znear, int *zfar) {
    SFXZ_GetZfrmRange(hn->zhn, frm->fno, znear, zfar);
}

void SFX_SetALumiPrm(SfxHn *hn, int lo, int hi, int mode) {
    SFXA_SetLumiPrm(hn->ahn, lo, hi, mode);
}

void SFX_GetALumiPrm(SfxHn *hn, int *lo, int *hi, int *mode) {
    SFXA_GetLumiPrm(hn->ahn, lo, hi, mode);
}

void SFX_SetAlp3Prm(SfxHn *hn, int alpha0, int alpha1, int alpha2) {
    SFXA_SetAlp3Prm(hn->ahn, alpha0 & 0xFF, alpha1 & 0xFF, alpha2 & 0xFF);
    SFXSET_SetTblPtn(hn, SFX_TBL_NONE);
}

void SFX_GetAlp3Prm(SfxHn *hn, unsigned char *alpha0, unsigned char *alpha1, unsigned char *alpha2) {
    SFXA_GetAlp3Prm(hn->ahn, alpha0, alpha1, alpha2);
}

void SFX_SetColAdj(SfxHn *hn, int value) {
    hn->colAdj = value;
}

int SFX_GetColAdj(SfxHn *hn) {
    return hn->colAdj;
}

void SFX_SetSplitField(SfxHn *hn, int value) {
    hn->splitField = value;
}

int SFX_GetSplitField(SfxHn *hn) {
    return hn->splitField;
}

void SFX_SetProgOut(SfxHn *hn, int value) {
    hn->progOut = value;
}

int SFX_GetProgOut(SfxHn *hn) {
    return hn->progOut;
}

void SFX_SetCnvBottomUp(SfxHn *hn, int value) {
    hn->cnvBottomUp = value;
}

int SFX_GetCnvBottomUp(SfxHn *hn) {
    return hn->cnvBottomUp;
}

void SFX_ShiftYccPtrByLine(SfxFrame *frm, int lines) {
    lines = lines / 2 * 2;
    sfxset_ShiftBufInfByLine(&frm->plane[0], lines);
    sfxset_ShiftBufInfByLine(&frm->plane[1], lines >> 1);
    sfxset_ShiftBufInfByLine(&frm->plane[2], lines >> 1);
}

void sfxset_ShiftBufInfByLine(SfxPlane *plane, int lines) {
    int pitch = plane->pitch;
    int addr = plane->addr;
    plane->height -= lines;
    plane->addr = addr + lines * pitch;
}

void SFX_SetMaxRowToYccPln(SfxFrame *frm, int height) {
    height = height / 2 * 2;
    frm->plane[0].height = height;
    frm->plane[1].height = height >> 1;
    frm->plane[2].height = height >> 1;
}

/* Leaves out the lines above top and the pixels before left, in even numbers for the chroma. */
void sfx_ClipFrame(SfxFrame *frm, int left, int top) {
    top = top / 2 * 2;
    left = left / 2 * 2;
    sfx_ClipBufInf(&frm->plane[0], top, left);
    sfx_ClipBufInf(&frm->plane[1], top >> 1, left >> 1);
    sfx_ClipBufInf(&frm->plane[2], top >> 1, left >> 1);
}

void sfx_ClipBufInf(SfxPlane *plane, int top, int left) {
    plane->height = plane->height - top;
    plane->addr = plane->addr + top * plane->pitch + left;
}

/* Sets the highest alpha, one value for all handles. A table the handle has was made with the old one, so it is forgotten
 * (SFX_TBL_NONE) and made anew at the next conversion, and the three levels of alpha become 0, half and all of it. */
void SFX_SetMaxAlpha(SfxHn *hn, int value) {
    unsigned int alpha;
    alpha = value & 0xFF;
    CFT_SetMaxAlpha(value);
    SFXSET_SetTblPtn(hn, SFX_TBL_NONE);
    SFX_SetAlp3Prm(hn, 0, alpha >> 1, alpha);
}

int SFX_GetMaxAlpha(SfxHn *hn) {
    return CFT_GetMaxAlpha();
}

void SFX_SetOptimizeSpeed(int sw) {
    CFT_SetOptimizeSpeed(sw);
}

/* SUD reads the record of CRI's encoder in the user data of a picture (sud.c). */
void SFXSUD_Init(void) {
    SUD_Init();
}

void SFXSUD_Finish(void) {
    SUD_Finish();
}

void SFX_SetPicUsrDat(SfxHn *hn, char *ud, int size) {
    SfxUsrDat *sud = &hn->sud;

    sud->data = ud;
    sud->size = size;
}

int SFX_IsEnablePicUsr(SfxHn *hn) {
    return hn->sud.data != 0;
}

/* What the encoder's record in the picture's user data says, 0 without one: its version; whether each half of the picture is
 * a field; whether the colours need adjusting (CCS); whether it is interlaced; its scan. */
int SFX_GetSudVersion(SfxHn *hn) {
    SfxUsrDat *sud = &hn->sud;

    return SUD_AnalyVersion(sud->data, sud->size);
}

int SFX_GetTypeDivField(SfxHn *hn) {
    SfxUsrDat *sud = &hn->sud;

    return SUD_AnalyTypeDivField(sud->data, sud->size);
}

int SFX_GetTypeCcs(SfxHn *hn) {
    SfxUsrDat *sud = &hn->sud;

    return SUD_AnalyTypeCcs(sud->data, sud->size);
}

int SFX_GetTypeIntl(SfxHn *hn) {
    SfxUsrDat *sud = &hn->sud;

    return SUD_AnalyTypeIntl(sud->data, sud->size);
}

int SFX_GetExtScan(SfxHn *hn) {
    SfxUsrDat *sud = &hn->sud;

    return SUD_AnalyExtScan(sud->data, sud->size);
}

/* A flag and four numbers at the end of the record, from version 2 on. What they mean is not known; the records of the
 * game's movies end before them. */
int SFX_GetExtFlag(SfxHn *hn) {
    SfxUsrDat *sud = &hn->sud;

    return SUD_AnalyExtFlag(sud->data, sud->size);
}

int SFX_GetExtVal0(SfxHn *hn) {
    SfxUsrDat *sud = &hn->sud;

    return SUD_AnalyExtVal0(sud->data, sud->size);
}

int SFX_GetExtVal1(SfxHn *hn) {
    SfxUsrDat *sud = &hn->sud;

    return SUD_AnalyExtVal1(sud->data, sud->size);
}

int SFX_GetExtVal2(SfxHn *hn) {
    SfxUsrDat *sud = &hn->sud;

    return SUD_AnalyExtVal2(sud->data, sud->size);
}

int SFX_GetExtVal3(SfxHn *hn) {
    SfxUsrDat *sud = &hn->sud;

    return SUD_AnalyExtVal3(sud->data, sud->size);
}
