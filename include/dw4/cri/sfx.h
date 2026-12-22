/* CRI SFX: how the frames of a movie become pictures: colour tables, alpha from the luminance or the lower half of the frame, and a
 * Z buffer from it. In this build the Z conversion is the only one that converts; the game makes its pictures itself. */
#ifndef DW4_CRI_SFX_H
#define DW4_CRI_SFX_H

#include "dw4/cri/cft.h"

#ifdef __cplusplus
extern "C" {
#endif

/* the composition modes (SFX_SetCompoMode), MWSFD_COMPO_* and some without a name in CRI's header */
enum {
    SFX_COMPO_AUTO = 0,
    SFX_COMPO_OPAQ = 0x11,
    SFX_COMPO_ALPHFULL = 0x21,
    SFX_COMPO_ALPHLUMI = 0x31,
    SFX_COMPO_ALPH3 = 0x41,
    SFX_COMPO_ALPH3_110 = 0x51,
    SFX_COMPO_ALPH3_211 = 0x61,
    SFX_COMPO_71 = 0x71,
    SFX_COMPO_F1 = 0xF1,
    SFX_COMPO_Z = 0x101,
    SFX_COMPO_111 = 0x111,
    SFX_COMPO_1001 = 0x1001
};

/* the conversion tables (SFX_MakeTable, SfxHn.tblPtn) */
enum {
    SFX_TBL_NONE = 0,
    SFX_TBL_CCIR = 1,              /* luminance to alpha */
    SFX_TBL_ALPHLUMI = 2,
    SFX_TBL_ALPH3_110 = 4,
    SFX_TBL_ALPH3_211 = 5,
    SFX_TBL_Z16 = 11,
    SFX_TBL_Z32 = 13,
    SFX_TBL_COLADJ_ARGB8888 = 21,
    SFX_TBL_COLADJ_YCC422 = 22,
    SFX_TBL_USER = 100             /* given by SFX_SetCnvTable: never made anew */
};

/* the formats of a frame (SfxFrame.frmfmt), as MWSFD_BUFFMT_* */
enum {
    SFX_FRMFMT_MB_YCC420 = 1,
    SFX_FRMFMT_MB_ARGB8888 = 2,
    SFX_FRMFMT_PLN_YCC420 = 3
};

#define SFX_MAX_HN 8
#define SFX_TBL_SIZE 0x1800                     /* a colour table (CftColTbl) */
#define SFX_LUMI_TBL_SIZE (256 * 4)              /* a table with a word for each luminance */
#define SFX_WORK_ALIGN 32
#define SFX_WORK_SIZE (SFX_TBL_SIZE + SFX_WORK_ALIGN - 1)

/* a piece of the text a movie brings along (its tags); valid once it was looked for */
typedef struct SfxChunk {
    int valid;
    char *data;
    int size;
} SfxChunk;

typedef struct SfxPlane {
    int addr;
    int pitch;
    int height;
    int pad12;
} SfxPlane;

typedef enum SfxChromaFmt {
    SFX_CHROMA_FMT_NONE = 0,
    SFX_CHROMA_FMT_420 = 1,
    SFX_CHROMA_FMT_422 = 2,
    SFX_CHROMA_FMT_444 = 3
} SfxChromaFmt;

/* The picture format of a frame: its structure, chroma format and chroma positions. */
typedef struct SfxPicFmt {
    int pictureStructure;      /* 0 */
    SfxChromaFmt chromaFormat; /* 4 */
    int progressiveFrame;      /* 8 */
    int topFieldFirst;         /* 12 */
    int repeatFirstField;      /* 16 */
    int chromaPosH;            /* 20 */
    int chromaPosV;            /* 24 */
} SfxPicFmt;

/* A frame as SFX converts it: the buffer format, the three planes, the picture size, the frame number,
 * the tag information and the picture format. */
typedef struct SfxFrame {
    unsigned int frmfmt; /* 0 */
    SfxPlane plane[3];   /* 4 */
    int pad52[4];
    int width;           /* 68 */
    int height;          /* 72 */
    int fno;             /* 76 */
    char *tagData;       /* 80: the stream's SFXINFS tag block (SFX_GetTagInf) */
    int tagSize;         /* 84 */
    int rsv[2];          /* 88: cleared */
    SfxPicFmt fmt;       /* 96 */
    int pad120[5];
} SfxFrame;

typedef void (*SfxZCbFn)(unsigned int *orgtbl, unsigned int *tbl, float zmin, float zmax);

/* A Z handle: the frame's depth range comes from the tags of the movie, the clip range from the application. */
typedef struct SfxZHn {
    volatile int used;
    int zbit;                 /* 16 or 32 */
    SfxChunk info;            /* the tag SFXZ, */
    int pad20;
    SfxChunk hdr;             /* in it ZMHDR */
    int pad36;
    SfxChunk vfrm;            /* and ZMVFRM: the range of each frame */
    int pad52[2];
    float zmin;
    float zmax;
    SfxZCbFn cbfn;            /* makes the table in place of SFX */
    int cbarg;
} SfxZHn;

/* The luminance key: the alpha rises from none at lo to full at hi, or falls when white is transparent. */
typedef struct SfxaPrm {
    int mode;      /* MwsfdLumiKey */
    int lo;
    int hi;
} SfxaPrm;

/* An alpha handle: the parameters of the colour conversion table and the three alpha levels. */
typedef struct SfxaHn {
    volatile int used;
    int changed;              /* the parameters differ from the last colour table built */
    SfxaPrm prm;
    unsigned char alpha[3];
} SfxaHn;

/* The picture user data (SUD) of the frame. */
typedef struct SfxUsrDat {
    char *data;
    int size;
} SfxUsrDat;

/* An SFX handle. */
typedef struct SfxHn {
    volatile int used;
    int compo;          /* 4: the composition mode, SFX_COMPO_*; _AUTO before it is known */
    int fxtype;         /* 8: the one the movie's header asks for */
    int width;          /* 12: the output buffer size */
    int height;         /* 16 */
    int unitWidth;      /* 20: 1, the width is in pixels; 0, a byte pitch */
    SfxChunk zinf;      /* 24: the tag block */
    int pad36;
    SfxZHn *zhn;        /* 40 */
    int zscale;         /* 44 */
    int zoffset;        /* 48 */
    SfxaHn *ahn;        /* 52 */
    int colAdj;         /* 56: the movie's colours need adjusting (CCS) */
    int tblPtn;         /* 60: the table in tbl[0], SFX_TBL_* */
    void *tbl[4];       /* 64: the work, by KB; a colour table takes all of it */
    int pad80[2];
    char *work;         /* 88 */
    int wksize;         /* 92 */
    SfxUsrDat sud;      /* 96: the picture user data */
    int splitField;     /* 104: settings nothing in this library reads */
    int progOut;        /* 108 */
    int pad112;
    int cnvBottomUp;    /* 116 */
} SfxHn;

typedef void (*SfxErrFn)(void *obj, char *msg);

void SFX_Init(void);
void SFX_Finish(void);
void SFX_SetErrFn(SfxErrFn fn, void *obj);
SfxHn *SFX_Create(char *work, int wksize, int width, int height);
void SFX_Destroy(SfxHn *hn);
void SFXLIB_Error(void *obj, void *info, char *msg);
void SFX_SetCcirFx(int value);
int SFX_GetCcirFx(void);
void SFX_SetForceSplit(int value);
int SFX_GetForceSplit(void);
void SFX_SetCompoMode(SfxHn *hn, int value);
int SFX_GetCompoMode(SfxHn *hn);
void SFX_SetFxType(SfxHn *hn, int value);
int SFX_GetOutBufSize(SfxHn *hn, int *width, int *height);
void SFX_SetCnvTable(SfxHn *hn, int index, void *table);
void *SFX_GetCnvTable(SfxHn *hn, int index);
void SFX_SetTagInf(SfxHn *hn, char *data, int size);
void SFX_GetTagInf(SfxHn *hn, char **data, int *size);
void SFX_SetOutZscale(SfxHn *hn, int value);
int SFX_GetOutZscale(SfxHn *hn);
void SFX_SetOutZoffset(SfxHn *hn, int value);
int SFX_GetOutZoffset(SfxHn *hn);
void SFX_SetZclip(SfxHn *hn, float zmin, float zmax);
void SFX_GetZclip(SfxHn *hn, float *zmin, float *zmax);
void SFX_GetZfrmRange(SfxHn *hn, SfxFrame *frm, int *znear, int *zfar);
void SFX_SetALumiPrm(SfxHn *hn, int lo, int hi, int mode);
void SFX_GetALumiPrm(SfxHn *hn, int *lo, int *hi, int *mode);
void SFX_SetAlp3Prm(SfxHn *hn, int alpha0, int alpha1, int alpha2);
void SFX_GetAlp3Prm(SfxHn *hn, unsigned char *alpha0, unsigned char *alpha1, unsigned char *alpha2);
void SFX_SetColAdj(SfxHn *hn, int value);
int SFX_GetColAdj(SfxHn *hn);
void SFX_SetSplitField(SfxHn *hn, int value);
int SFX_GetSplitField(SfxHn *hn);
void SFX_SetProgOut(SfxHn *hn, int value);
int SFX_GetProgOut(SfxHn *hn);
void SFX_SetCnvBottomUp(SfxHn *hn, int value);
int SFX_GetCnvBottomUp(SfxHn *hn);
void sfx_ClipFrame(SfxFrame *frm, int left, int top);
void SFX_SetOutBufSize(SfxHn *hn, int width, int height);
void SFX_SetUnitWidth(SfxHn *hn, int value);
void SFX_SetMaxAlpha(SfxHn *hn, int value);
int SFX_GetMaxAlpha(SfxHn *hn);
void SFX_SetPicUsrDat(SfxHn *hn, char *ud, int size);
int SFX_GetSudVersion(SfxHn *hn);
int SFX_GetTypeDivField(SfxHn *hn);
int SFX_GetTypeCcs(SfxHn *hn);
int SFX_GetTypeIntl(SfxHn *hn);
int SFX_GetExtScan(SfxHn *hn);
int SFX_GetExtFlag(SfxHn *hn);
int SFX_GetExtVal0(SfxHn *hn);
int SFX_GetExtVal1(SfxHn *hn);
int SFX_GetExtVal2(SfxHn *hn);
int SFX_GetExtVal3(SfxHn *hn);
void SFX_SetZTblCbFn(SfxHn *hn, SfxZCbFn fn);
void SFX_SetZTblCbArg(SfxHn *hn, int arg);
void SFX_SetOptimizeSpeed(int sw);
void SFX_CnvFrmZ16(SfxHn *hn, SfxFrame *frm, int zbuf);
void SFX_CnvFrmZ32(SfxHn *hn, SfxFrame *frm, int zbuf);

int SFX_GetFxType(SfxHn *hn);
void *SFX_SetZbit(void *sfx, int zbit);
void SFX_MakeTable(SfxHn *hn, SfxFrame *frm, unsigned int ptn);
void SFX_MakeTblZ16(SfxHn *hn, SfxFrame *frm);
void SFX_MakeTblZ32(SfxHn *hn, SfxFrame *frm);
int SFXINF_GetStmInf(SfxFrame *frm, char *tag);

void SFXA_Init(void);
void SFXA_Finish(void);
SfxaHn *SFXA_Create(void);
void SFXA_Destroy(SfxaHn *hn);
void SFXA_MakeAlpLumiTbl(SfxaHn *hn, int fno, CftColTbl *table);
void SFXA_MakeAlp3110Tbl(SfxaHn *hn, int fno, CftColTbl *table);
void SFXA_MakeAlp3211Tbl(SfxaHn *hn, int fno, CftColTbl *table);
int SFXA_IsNeedUpdateLumiTbl(SfxaHn *hn);
void SFXA_SetLumiPrm(SfxaHn *hn, int lo, int hi, int mode);
void SFXA_GetLumiPrm(SfxaHn *hn, int *lo, int *hi, int *mode);
void SFXA_SetAlp3Prm(SfxaHn *hn, unsigned char alpha0, unsigned char alpha1, unsigned char alpha2);
void SFXA_GetAlp3Prm(SfxaHn *hn, unsigned char *alpha0, unsigned char *alpha1, unsigned char *alpha2);

void SFXZ_Init(void);
void SFXZ_Finish(void);
SfxZHn *SFXZ_Create(void);
void SFXZ_Destroy(SfxZHn *zhn);
void SFXZ_SetTagInf(SfxZHn *zhn, char *data, int size);
void SFXZ_GetZfrmRange(SfxZHn *zhn, int fno, int *znear, int *zfar);
void SFXZ_SetZclip(SfxZHn *zhn, float zmin, float zmax);
void SFXZ_GetZclip(SfxZHn *zhn, float *zmin, float *zmax);
int SFXZ_IsSetZclip(SfxZHn *zhn);
void SFXZ_MakeCnvZTbl(SfxZHn *zhn, int fno, unsigned int *buf);

#ifdef __cplusplus
}
#endif

#endif
