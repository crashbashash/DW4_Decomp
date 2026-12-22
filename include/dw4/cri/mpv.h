/* The CRI MPV (M2V) decoder library's handle pool and work area (src/cri/mpv.c). */
#ifndef DW4_CRI_MPV_H
#define DW4_CRI_MPV_H

#include "dw4/cri/sj.h"
#include "dw4/cri/m2v.h"

/* The conditions of a decoder (MPV_SetCond). The macroblock decoder they were made for is not in this library: pictures are
 * decoded by Sony's libmpeg, so most of them have no reader. */
enum {
    MPV_COND_RECOVER = 1,         /* damaged data is passed over and counted instead of reported (mpvhdec_RecoverSj) */
    MPV_COND_2 = 2,               /* SFD_COND_DEC_COND2; also the kit of 2002, which has that decoder, does not read it */
    MPV_COND_FAST_HALFPEL = 3,
    MPV_COND_IPIC_ONLY = 4,
    MPV_COND_ADJUST_Y16 = 5,
    MPV_COND_BUFFMT = 6,          /* the output format, as SfdBufFmt */
    MPV_COND_MBCB_INTERVAL = 7,   /* macroblocks between two calls of the next */
    MPV_COND_MBCB_FN = 8,         /* MPV_MbCbFn when none is set */
    MPV_COND_MAX = 16
};

/* The start codes, one bit each (MPV_CheckDelim), and the masks the searches take. */
typedef enum MpvDelim {
    MPV_DLM_SLICE = 0x01,
    MPV_DLM_FIRST_SLICE = 0x02,   /* set besides MPV_DLM_SLICE for the slice at the top of a picture */
    MPV_DLM_PIC = 0x04,
    MPV_DLM_GOP = 0x08,
    MPV_DLM_EXT = 0x10,
    MPV_DLM_USR = 0x20,
    MPV_DLM_SEQ = 0x40,
    MPV_DLM_END = 0x80
} MpvDelim;
#define MPV_DLM_M_SEQ (MPV_DLM_END | MPV_DLM_SEQ)    /* a sequence begins or ends */
#define MPV_DLM_M_GOP (MPV_DLM_M_SEQ | MPV_DLM_GOP)
#define MPV_DLM_M_PIC (MPV_DLM_M_GOP | MPV_DLM_PIC)  /* the end of the picture before */
#define MPV_DLM_ANY (-1)

#define MPV_DLM_LEN 4                 /* a start code: 00 00 01 and its number */
#define MPV_VBV_UNIT 2048             /* bytes: vbv_buffer_size counts in these */
#define MPV_BITRATE_UNIT 400          /* bits per second: bit_rate counts in these */
#define MPV_BITRATE_VARIABLE 0x3FFFF  /* bit_rate_value of a variable bit rate, in 400 bit/s */

/* The error codes of MPV and M2V: a function called without a handle or with a free one, and the rest. Each function has a
 * number, the same in both libraries. */
#define MPV_ERR_HN(function) (0xFF030200 | (function))
#define MPV_FN_DESTROY 0x01
#define MPV_FN_SET_COND 0x02
#define MPV_FN_SET_ERR_FUNC 0x03
#define MPV_FN_GET_ERR_INF 0x04
#define MPV_FN_SKIP_FRM 0x0A
#define MPV_FN_PIC_ATR 0x0C             /* to decode it and to get it */
#define MPV_FN_GET_BIT_RATE 0x0D
#define MPV_FN_GET_LINK_FLG 0x0E
#define MPV_FN_GET_VBV_BUF_SIZ 0x0F
#define MPV_FN_GET_COND 0x10
#define MPV_ERR_NO_DELIM 0xFF030305    /* the data ended before the next picture */
#define MPV_ERR_BUILD 0xFF03FF02       /* the library does not fit its headers */
#define MPV_ERR_CACHE_MODE 0xFF03FF05
/* What decoding returns for damaged data: MPV_COND_RECOVER decides which of the two. */
#define MPV_ERR_DATA (-2)
#define MPV_ERR_DATA_RECOVERED (-3)

#define MPV_HN_FREE 1
#define MPV_HN_USED 2
#define MPV_HN_SIZE 1016  /* the part of a pool entry a handle uses */
#define MPV_POOL_SIZE 7136
#define MPV_TABLES_SIZE 0x420  /* of the macroblock decoder this library does not have */
/* the work of MPV_Init for n handles: the 64-byte alignment, the handles, the tables and the pool */
#define MPV_WORK_SIZE(n) (64 + (n) * 1024 + MPV_TABLES_SIZE + MPV_POOL_SIZE)

/* the header level the user data that follows belongs to */
typedef enum MpvUdLevel {
    MPV_UDLVL_SEQ = 1,
    MPV_UDLVL_GOP = 2,
    MPV_UDLVL_PIC = 3
} MpvUdLevel;

/* the kind of stream a handle decodes */
enum {
    MPV_STRM_UNKNOWN = 0,
    MPV_STRM_MPEG1 = 1,
    MPV_STRM_MPEG2 = 2
};

/* counts of DCT blocks, which only the macroblock decoder left out of this library kept */
typedef struct MpvDctInf {
    char pad0[24];
    int count[2];   /* 24 */
} MpvDctInf;

/* the motion vector range of one direction of a P or B picture */
typedef struct MpvMotionRange {
    int fullPel;     /* full_pel_forward_vector, or the backward one */
    int rSize;       /* f_code - 1 */
    int shift;       /* 27 - rSize */
    int f;           /* 1 << rSize */
} MpvMotionRange;

typedef void (*MpvErrFn)(void *obj, int code);

/* the error object a handle reports through: code is stored, then fn(arg, code) is called */
typedef struct MpvErrObj {
    MpvErrFn fn;
    void *arg;
    int code;
    int skipReqCnt;   /* 12: skip requests */
    int skipPicCnt;   /* 16: of them, those with MPV_COND_RECOVER on */
} MpvErrObj;

/* one entry of the handle pool; entries are 1024 bytes apart */
typedef struct MpvHn {
    char pad0[44];
    char *mbBuf;              /* 44: pool + 4384 */
    char *blkBuf;             /* 48: pool + 4352 */
    char *dctBuf;             /* 52: pool + 4448 */
    char pad56[8];
    unsigned char *clampY;    /* 64: the saturation table centre */
    char pad68[52];
    MpvDctInf dct;            /* 120 */
    char pad152[120];
    unsigned char *clampC;    /* 272 */
    char pad276[116];
    int stat;                 /* 392: MPV_HN_FREE or MPV_HN_USED */
    int rsv;                  /* 396: cleared by mpvlib_InitHn, read nowhere */
    int cond[MPV_COND_MAX];   /* 400: conditions, copied from the library defaults */
    M2vPicAtr picInf;         /* 464 */
    MpvErrObj err;            /* 592: reset by MPVERR_InitErrInf */
    char pad612[64];
    int pelAspectRatio;       /* 676 */
    int bitRate;              /* 680: bit_rate_value */
    int vbvBufferSize;        /* 684: vbv_buffer_size_value, in 2048-byte units */
    int constrainedParams;    /* 688: constrained_parameters_flag */
    int closedGop;            /* 692 */
    int brokenLink;           /* 696 */
    int vbvDelay;             /* 700 */
    char pad704[20];
    void (*mcFunc[4])(struct MpvHn *mpv); /* 724: motion compensation: [0] the current, [1] backward, [2] forward, [3] both */
    char pad740[8];
    MpvMotionRange fwd;       /* 748: forward_f_code and full_pel_forward_vector */
    char pad764[20];
    MpvMotionRange bwd;       /* 784 */
    char pad800[32];
    int lastMbAddr;           /* 832: macroblocks in a picture, less one */
    char pad836[20];
    int strmType;             /* 856: MPV_STRM_* */
    int stc[3];               /* 860: the three values of the "STCCODE" user data */
    char pad872[24];
    int skipReq;              /* 896 */
    int skipCnt;              /* 900 */
    SjChunk chunk;         /* 904: the chunk being decoded */
    char pad912[4];
    int idcPrec;              /* 916: 3 from the "IDCPREC" user data, else 0 */
    char pad920[12];
    int maxCount;             /* 932: MPV_COND_MBCB_INTERVAL */
    char pad936[8];
    M2vObj *lower;            /* 944: the lower-layer decoder handle */
    MpvUdLevel usrDatLevel;   /* 948: the level the next user data belongs to */
    M2vUsrSj bufEnt[4];       /* 952: the user-data sink of each level */
    M2vPicUsr picusr;         /* 1000 */
    char pad1012[MPV_HN_SIZE - 1012];
    char pad1016[1024 - MPV_HN_SIZE];
} MpvHn;

/* the scratchpad pool (MPV_POOL_SIZE bytes) the handles share: the block, macroblock and DCT work and
 * the copy of the clamp table */
typedef struct MpvPool {
    char pad0[4352];
    char blk[32];             /* 4352 */
    char mb[64];              /* 4384 */
    char dct[1664];           /* 4448 */
    unsigned char clamp[1024]; /* 6112: mpv_clip_0_255_tbl, copied by MPVCMC_Init */
} MpvPool;

/* the library work area */
typedef struct MpvLib {
    int cond[MPV_COND_MAX];   /* 0: default conditions for new handles */
    int iixFlag;              /* 64: MPVLIB_ConvIix changes addresses; nothing sets it, nor the next */
    int oixFlag;              /* 68 */
    char pad72[4];
    char *tables;             /* 76: MPV_TABLES_SIZE */
    MpvPool *pool;            /* 80: shared by the handles */
    int nhn;                  /* 84 */
    MpvHn *hn;                /* 88 */
} MpvLib;

#define MPV_BUILD_MAGIC 0x5a5a5a5a

/* the build constants MPV_Init checks the library against */
typedef struct MpvBuildInf {
    int magic;     /* MPV_BUILD_MAGIC */
    int libSize;   /* sizeof(MpvLib) */
    int hnSize;    /* MPV_HN_SIZE */
    int poolSize;  /* MPV_POOL_SIZE */
} MpvBuildInf;

extern MpvErrObj mpv_err_global;  /* 0x4bccb8: the error object when no handle is given */

int MPV_GoNextDelimSj(SjObj *sj);
int MPV_MoveChunk(SjObj *sj, int line, int n);

int MPV_Init(int nhn, void *work);
void MPV_Finish(void);
MpvHn *MPV_Create(void);
int MPV_Destroy(MpvHn *hn);
void MPV_MbCbFn(void);
int MPV_SetCond(MpvHn *hn, int no, int value);
int MPV_GetCond(MpvHn *hn, int no, int *value);
int MPVLIB_CheckHn(MpvHn *hn);
int MPVM2V_DecodePicAtr(MpvHn *hn, SjObj *sj);

void MPVERR_Init(void);
void MPVERR_InitErrInf(MpvErrObj *err);
int MPV_SetErrFunc(MpvHn *mpv, MpvErrFn fn, void *obj);
int MPVERR_SetCode(MpvHn *mpv, int code);
void MPVHDEC_Init(void);
struct SfdFrmPara;
int MPV_DecodeFrmSj(MpvHn *mpv, SjObj *sj, struct SfdFrmPara *para);
int MPV_SkipFrmSj(MpvHn *mpv, SjObj *sj);
int MPV_GetPicAtr(MpvHn *mpv, M2vPicAtr *out);
int MPV_GetBitRate(MpvHn *mpv, int *bitRate);
void MPV_GetDctCnt(MpvHn *hn, int *count0, int *count1);
int MPV_GetVbvBufSiz(MpvHn *mpv, int *size, int *delay, int *bytes);
int MPV_GetLinkFlg(MpvHn *mpv, int *closedGop, int *brokenLink);

void MPV_SetUsrSj(MpvHn *mpv, int index, SjObj *sj, M2vUsrDatFn fn, void *obj);
void MPV_SetPicUsrBuf(MpvHn *mpv, char *buf, int size);
void MPV_GetPicUsr(MpvHn *mpv, char **buf, int *len);
int MPV_DecodePicAtrSj(MpvHn *mpv, SjObj *sj);
int MPV_DecodePicAtr(MpvHn *mpv, SjChunk *buf, int *used);

int MPV_CheckDelim(const unsigned char *p);
char *MPV_SearchDelim(char *buf, int len, int mask);
char *MPV_BsearchDelim(char *end, int len, int mask);
int MPV_IsEmptyBpic(unsigned char *buf, int nbyte, int nmb);
int MPV_IsEmptyPpic(unsigned char *buf, int nbyte, int nmb);

int mpvhook_IsInstalled(void);
void mpvhook_Init(int nobj, char *work, unsigned int size);
void mpvhook_Finish(void);
M2vObj *mpvhook_Create(void);
void mpvhook_Destroy(M2vObj *lower);
void mpvhook_SetCond(M2vObj *lower, int no, M2vCondFn fn);
void mpvhook_SetUsrSj(M2vObj *lower, int index, SjObj *sj, M2vUsrDatFn fn, void *obj);
void mpvhook_SetPicUsrBuf(M2vObj *lower, char *buf, int size);
void mpvhook_GetPicUsr(M2vObj *lower, char **buf, int *len);
int mpvhook_DecodePicAtr(M2vObj *lower, SjObj *sj);
void mpvhook_GetPicAtr(M2vObj *lower, M2vPicAtr *picatr);
void mpvhook_GetBitRate(M2vObj *lower, int *bit_rate);
void mpvhook_GetVbvBufSiz(M2vObj *lower, int *vbv_size, int *vbv_delay, int *reserved);
void mpvhook_GetLinkFlg(M2vObj *lower, int *closed_gop, int *broken_link);
const char *mpvhook_GetVersionStr(void);
int mpvhook_IsDecodable(char *buf, int size);
void mpvhook_MbCbFn(void);
void mpvhook_SetErrFunc(M2vObj *lower, int (*func)(void *obj), void *obj);
void mpvhook_GetErrInf(M2vObj *lower, M2vErrInf *inf);
void mpvhook_DecodeFrm(void);
void mpvhook_SkipFrm(M2vObj *lower, SjObj *sj);
void mpv_InstallHooks(void);

#endif
