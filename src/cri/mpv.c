/* CRI MPV: the MPEG video library of Sofdec. sfmpv.c uses it to read picture headers and find start codes; pictures themselves are
 * decoded by Sony's libmpeg (sfmpvps2.c). Here are start-up, the handles, the conditions and the way to M2V, which reads
 * MPEG-2 headers. The 64-bit multiply and divide functions at the end serve all of Sofdec. */
#include "dw4/cri/mpv.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"

#define MPV_VERSION "\nCRI MPV/PS2EE Ver.1.933 Build:Oct  6 2004 11:36:22\n\0Append: GCC2096 SCE2810\n"

static char *volatile mpv_version_ptr;
static MpvLib mpvlib_libwork;
static MpvHn *mpvlib_mpvobj;               /* the handle last given to MPVLIB_CheckHn */
#define MPV_NLOWER 8
static char mpv_lower_work[MPV_NLOWER * M2V_OBJ_WORK_SIZE + 64];     /* the handles of M2V */
static int mpv_reserved = 0;            /* no function reads it */
static unsigned char *mpv_clip_0_255_base = 0;    /* the entry for 0 in the table below, or in its copy (MPVCMC_Init) */
static unsigned char mpv_clip_0_255_tbl[1024] __attribute__((aligned(16))) = {0};

int mpv_IsLowerReady(void);
void mpvcmc_InitClip0255(void);
void MPVM2V_Finish(void);
void mpvlib_FreeLc(void *p, int size);
void mpvlib_AllocLc(void *p, int size);
MpvHn *mpvlib_SearchFreeHn(void);
MpvHn *mpvlib_InitHn(MpvHn *hn);
M2vObj *MPVM2V_Create(MpvHn *hn);
void mpvlib_InitObj(MpvHn *hn);
void mpvlib_InitPicAtr(M2vPicAtr *inf);
void MPVM2V_Destroy(MpvHn *hn);
void mpvlib_SetCondAll(int no, int value);
void MPVM2V_SetCond(MpvHn *hn, int no, int value);
void mpvm2v_CopyPicAtr(MpvHn *hn);
int UTY_MulDiv(int a, int b, int c);

void MPVM2V_Init(void);
int MPVLIB_ConvOix(int address);
void mpvlib_ChkCacheMode(void);
void MPVCMC_Init(unsigned char *copy);
void mpvlib_InitObjTbl(void);
void mpvlib_InitUseLib(MpvPool *pool);
void mpvlib_InitWork(int nhn, char *work);
int mpvlib_ChkFatal(void);

char *MPV_GetVersionStr(void) {
    return MPV_VERSION;
}

static const int mpvlib_cond_dfl[MPV_COND_MAX] = {
    [MPV_COND_RECOVER] = 1,
    [MPV_COND_2] = 1,
    [MPV_COND_BUFFMT] = 2,
    [MPV_COND_MBCB_INTERVAL] = 0x7FFFFFFF,
    [MPV_COND_MBCB_FN] = (int)MPV_MbCbFn
};
static const MpvBuildInf mpv_build_inf = {MPV_BUILD_MAGIC, sizeof(MpvLib), MPV_HN_SIZE, MPV_POOL_SIZE};
static const unsigned char mpv_endian_mark[4] = {4, 3, 2, 1};

/* Whether MPV can read a stream: it has a sequence header. Without M2V it must be MPEG-1, where no extension follows that. */
int MPV_IsDecodable(unsigned char *data, int size) {
    unsigned char *p = MPV_SearchDelim(data, size, MPV_DLM_SEQ);

    if (p == 0) {
        return 0;
    }
    if (mpv_IsLowerReady() != 0) {
        return 1;
    }
    p += 4; /* behind the start code */
    size -= p - data;
    if (size <= 0) {
        return 0;
    }
    p = MPV_SearchDelim(p, size, MPV_DLM_ANY);
    if (p == 0) {
        return 0;
    }
    if (MPV_CheckDelim(p) & MPV_DLM_EXT) {
        return 0;
    }
    return 1;
}

int MPV_Init(int nhn, void *work) {
    int result;
    MpvPool *pool;

    mpv_version_ptr = MPV_VERSION;
    result = mpvlib_ChkFatal();
    if (result != 0) {
        if (result != MPV_ERR_CACHE_MODE) {
            for (;;) {
            }
        }
        return result;
    }
    mpvlib_ChkCacheMode();
    mpvlib_InitWork(nhn, (char *)MPVLIB_ConvOix((int)work));
    pool = mpvlib_libwork.pool;
    MPVERR_Init();
    MPVHDEC_Init();
    MPVCMC_Init(pool->clamp);
    mpvlib_InitObjTbl();
    mpvlib_InitUseLib(pool);
    MPVM2V_Init();
    return 0;
}

/* Whether the library is whole and built for this machine: its mark must be there, and mpv_endian_mark must begin with the byte 4, as
 * the word 0x01020304 does here. Returns 0 or the error. */
int mpvlib_ChkFatal(void) {
    if (mpv_build_inf.magic != MPV_BUILD_MAGIC) {
        return MPVERR_SetCode(0, MPV_ERR_BUILD);
    }
    if (mpv_endian_mark[0] != 4) { /* the other byte order: nothing would work */
        for (;;) {
            ((void (*)(void))-1)(); /* a crash on purpose: there is no code at address -1 */
        }
    }
    return 0;
}

/* Empty: the error MPV_ERR_CACHE_MODE, which the callers look for, is raised nowhere in this version. */
void mpvlib_ChkCacheMode(void) {
}

/* These two would move a work address into another area of the address map; the flags are never set. */
#define MPV_ADDRESS_BIT 0x02000000
int MPVLIB_ConvIix(int address) {
    if (mpvlib_libwork.iixFlag != 0) {
        address |= MPV_ADDRESS_BIT;
    }
    return address;
}

int MPVLIB_ConvOix(int address) {
    if (mpvlib_libwork.oixFlag != 0) {
        address |= MPV_ADDRESS_BIT;
    }
    return address;
}

/* Builds the saturation table. With `copy` it keeps a copy there and points mpv_clip_0_255_base at the copy's entry for 0. */
void MPVCMC_Init(unsigned char *copy) {
    mpvcmc_InitClip0255();
    if (copy != 0) {
        UTY_MemcpyDword(copy, mpv_clip_0_255_tbl, sizeof(mpv_clip_0_255_tbl) / 4);
        mpv_clip_0_255_base = copy + 384;
    }
}

/* 384 zeros, the ramp 0..255 and 384 x 0xFF: mpv_clip_0_255_base[v] saturates v in -384..639 to 0..255 */
void mpvcmc_InitClip0255(void) {
    unsigned char *p = mpv_clip_0_255_tbl;
    int i;

    for (i = 0; i < 384; i++) {
        *p++ = 0;
    }
    for (i = 0; i < 256; i++) {
        *p++ = i;
    }
    for (i = 0; i < 384; i++) {
        *p++ = 0xFF;
    }
    mpv_clip_0_255_base = &mpv_clip_0_255_tbl[384];
}

void mpvlib_InitObjTbl(void) {
    MpvHn *hn = mpvlib_libwork.hn;
    int nhn = mpvlib_libwork.nhn;
    int i;

    for (i = 0; i < nhn; i++, hn++) {
        hn->stat = MPV_HN_FREE;
    }
}

void mpvlib_InitObj(MpvHn *hn) {
    MpvPool *pool = mpvlib_libwork.pool;

    hn->mbBuf = pool->mb;
    hn->blkBuf = pool->blk;
    hn->dctBuf = pool->dct;
    hn->clampY = mpv_clip_0_255_base;
    hn->clampC = mpv_clip_0_255_base;
}

void mpvlib_InitUseLib(MpvPool *pool) {
}

void mpvlib_InitWork(int nhn, char *work) {
    char *base;
    char *tables;
    char *pool;

    base = (char *)(((int)work + 63) & ~63);
    UTY_MemsetDword(base, 0, nhn * (sizeof(MpvHn) / 4) + (MPV_TABLES_SIZE + MPV_POOL_SIZE) / 4);
    tables = base + nhn * sizeof(MpvHn);
    pool = tables + MPV_TABLES_SIZE;
    mpvlib_AllocLc(pool, MPV_POOL_SIZE);
    UTY_MemcpyDword(&mpvlib_libwork, (int *)mpvlib_cond_dfl, MPV_COND_MAX);
    mpvlib_libwork.tables = tables;
    mpvlib_libwork.pool = (MpvPool *)pool;
    mpvlib_libwork.nhn = nhn;
    mpvlib_libwork.hn = (MpvHn *)base;
}

void mpvlib_InitPicAtr(M2vPicAtr *inf) {
    inf->horizontal_size = 0;
    inf->vertical_size = 0;
    inf->mb_width = 0;
    inf->mb_height = 0;
    inf->frame_rate_code = 0;
    inf->temporal_reference = 0;
    inf->picture_coding_type = 0;
    inf->drop_frame_flag = 0;
    inf->time_code_hours = 0;
    inf->time_code_minutes = 0;
    inf->time_code_seconds = 0;
    inf->time_code_pictures = 0;
    inf->gsc_count = 0;
    inf->shc_count = 0;
    inf->picture_structure = M2V_PICSTRUCT_FRAME;
    inf->chroma_format = M2V_CHROMA_420;
    inf->chroma_pos_h = M2V_CHROMAPOS_CENTRE;
    inf->chroma_pos_v = M2V_CHROMAPOS_CENTRE;
    inf->bit_rate = 0;
    inf->vbv_buffer_size = 0;
    inf->display_horizontal_size = -1;
    inf->display_vertical_size = -1;
    inf->field_count = 0;
    inf->progressive_frame = -1;
    inf->top_field_first = -1;
    inf->repeat_first_field = -1;
    inf->second_field = 0;
    inf->aspect_ratio_information = 1;
    inf->constrained_parameters_flag = 0;
    inf->frame_rate_extension_n = 0;
    inf->frame_rate_extension_d = 0;
    inf->profile_and_level_indication = -1;
    inf->progressive_sequence = -1;
    inf->low_delay = -1;
    inf->video_format = -1;
    inf->colour_description = 0;
    inf->colour_primaries = -1;
    inf->transfer_characteristics = -1;
    inf->matrix_coefficients = -1;
}

void MPV_Finish(void) {
    MPVM2V_Finish();
    mpvlib_FreeLc(mpvlib_libwork.pool, MPV_POOL_SIZE);
}

MpvHn *MPV_Create(void) {
    MpvHn *hn;

    hn = mpvlib_SearchFreeHn();
    if (hn == 0) {
        return 0;
    }
    mpvlib_AllocLc(hn, MPV_HN_SIZE);
    hn = mpvlib_InitHn(hn);
    hn->lower = MPVM2V_Create(hn);
    return hn;
}

MpvHn *mpvlib_SearchFreeHn(void) {
    MpvHn *hn = mpvlib_libwork.hn;
    int nhn = mpvlib_libwork.nhn;
    int i;

    for (i = 0; i < nhn; i++, hn++) {
        if (hn->stat == MPV_HN_FREE) {
            return hn;
        }
    }
    return 0;
}

MpvHn *mpvlib_InitHn(MpvHn *hn) {
    int i;

    mpvlib_InitObj(hn);
    hn->rsv = 0;
    UTY_MemcpyDword(hn->cond, mpvlib_libwork.cond, MPV_COND_MAX);
    MPVERR_InitErrInf(&hn->err);
    mpvlib_InitPicAtr(&hn->picInf);
    hn->skipReq = 0;
    hn->skipCnt = 0;
    hn->maxCount = hn->cond[MPV_COND_MBCB_INTERVAL];
    hn->strmType = MPV_STRM_UNKNOWN;
    hn->stc[0] = 0;
    hn->stc[1] = 0;
    hn->stc[2] = 0;
    hn->idcPrec = 0;
    for (i = 0; i < 4; i++) {
        MPV_SetUsrSj(hn, i, 0, 0, 0);
    }
    MPV_SetPicUsrBuf(hn, 0, 0);
    hn->stat = MPV_HN_USED;
    return hn;
}

void MPV_GetDctCnt(MpvHn *hn, int *count0, int *count1) {
    MpvDctInf *dct = &hn->dct;

    *count0 = dct->count[0];
    *count1 = dct->count[1];
}

int MPV_Destroy(MpvHn *hn) {
    if (MPVLIB_CheckHn(hn) != 0) {
        return MPVERR_SetCode(0, MPV_ERR_HN(MPV_FN_DESTROY));
    }
    MPVM2V_Destroy(hn);
    mpvlib_FreeLc(hn, MPV_HN_SIZE);
    hn->stat = MPV_HN_FREE;
    return 0;
}

/* Called where the library's and a handle's work memory comes into use and goes out of it. Empty here; what Lc stands for is not known. */
void mpvlib_AllocLc(void *p, int size) {
}

void mpvlib_FreeLc(void *p, int size) {
}

/* The function called between macroblocks when the application has set none (MPV_COND_MBCB_FN): it does nothing. */
void MPV_MbCbFn(void) {
}

/* sets condition `no` of a handle, or with no handle the default of every new and every live handle */
int MPV_SetCond(MpvHn *hn, int no, int value) {
    int *cond;

    if (no == MPV_COND_MBCB_FN && value == 0) {
        value = (int)MPV_MbCbFn;
    }
    if (hn == 0) {
        mpvlib_SetCondAll(no, value);
        cond = mpvlib_libwork.cond;
    } else {
        if (MPVLIB_CheckHn(hn) != 0) {
            return MPVERR_SetCode(0, MPV_ERR_HN(MPV_FN_SET_COND));
        }
        cond = hn->cond;
    }
    cond[no] = value;
    MPVM2V_SetCond(hn, no, value);
    return 0;
}

void mpvlib_SetCondAll(int no, int value) {
    MpvHn *hn = mpvlib_libwork.hn;
    int nhn = mpvlib_libwork.nhn;
    int i;

    for (i = 0; i < nhn; i++, hn++) {
        if (hn->stat == MPV_HN_USED) {
            hn->cond[no] = value;
        }
    }
}

/* Condition `no` (MPV_COND_*) of a handle, or without one the default for new ones. */
int MPV_GetCond(MpvHn *hn, int no, int *value) {
    int *cond;

    if (hn == 0) {
        cond = mpvlib_libwork.cond;
    } else {
        if (MPVLIB_CheckHn(hn) != 0) {
            return MPVERR_SetCode(0, MPV_ERR_HN(MPV_FN_GET_COND));
        }
        cond = hn->cond;
    }
    *value = cond[no];
    return 0;
}

int MPVLIB_CheckHn(MpvHn *hn) {
    mpvlib_mpvobj = hn;
    if (hn == 0) {
        return -1;
    }
    if (hn->stat != MPV_HN_USED) {
        return -1;
    }
    return 0;
}

int mpv_IsLowerReady(void) {
    return mpvhook_IsInstalled();
}

void MPVM2V_Init(void) {
    mpv_InstallHooks();
    mpvhook_Init(MPV_NLOWER, mpv_lower_work, sizeof(mpv_lower_work));
}

void MPVM2V_Finish(void) {
    mpvhook_Finish();
}

M2vObj *MPVM2V_Create(MpvHn *hn) {
    return mpvhook_Create();
}

void MPVM2V_Destroy(MpvHn *hn) {
    mpvhook_Destroy(hn->lower);
}

void MPVM2V_SetCond(MpvHn *hn, int no, int value) {
    M2vObj *lower = 0;

    if (hn != 0) {
        lower = hn->lower;
    }
    mpvhook_SetCond(lower, no, (M2vCondFn)value);
}

/* MPV_DecodePicAtrSj for an MPEG-2 stream: M2V reads the headers. -1 without M2V, MPV_ERR_DATA when they are damaged. */
int MPVM2V_DecodePicAtr(MpvHn *hn, SjObj *sj) {
    M2vUsrSj *ent;
    int i;

    if (mpvhook_IsInstalled() != 0) {
        for (i = 0, ent = hn->bufEnt; i < 4; i++) {
            mpvhook_SetUsrSj(hn->lower, i, ent->sj, ent->fn, ent->obj);
            ent++;
        }
        mpvhook_SetPicUsrBuf(hn->lower, hn->picusr.buf, hn->picusr.size);
        if (mpvhook_DecodePicAtr(hn->lower, sj) != 0) {
            return MPV_ERR_DATA;
        }
        mpvhook_GetPicUsr(hn->lower, 0, &hn->picusr.len);
        mpvm2v_CopyPicAtr(hn);
        return 0;
    }
    return -1;
}

/* Takes over the picture's attributes from M2V, which has read the headers, into the MPV handle. */
void mpvm2v_CopyPicAtr(MpvHn *hn) {
    M2vPicAtr inf;
    int bitRate;
    int vbvSize, vbvDelay, reserved;
    int closedGop, brokenLink;

    mpvhook_GetPicAtr(hn->lower, &inf);
    mpvhook_GetBitRate(hn->lower, &bitRate);
    mpvhook_GetVbvBufSiz(hn->lower, &vbvSize, &vbvDelay, &reserved);
    mpvhook_GetLinkFlg(hn->lower, &closedGop, &brokenLink);
    hn->picInf = inf;
    hn->bitRate = bitRate;
    hn->vbvBufferSize = vbvSize / MPV_VBV_UNIT;
    hn->vbvDelay = vbvDelay;
    hn->closedGop = closedGop;
    hn->brokenLink = brokenLink;
}

int UTY_MulAbDivC(int a, int b, int c) {
    return UTY_MulDiv(a, b, c);
}

/* a * b / c through a 64-bit product; c == 0 saturates to INT_MIN/INT_MAX by the sign of a * b */
int UTY_MulDiv(int a, int b, int c) {
    if (c == 0) {
        return ((a ^ b) < 0) ? (int)0x80000000 : 0x7FFFFFFF;
    }
    return (long)a * b / c;
}

/* a * b / c rounded to nearest on magnitudes, the sign restored; c == 0 saturates as UTY_MulDiv */
int UTY_MulDivRound(long long a, long long b, long long c) {
    int sign;
    long long divisor;

    if (c == 0) {
        return ((a ^ b) < 0) ? 0x80000000 : 0x7fffffff;
    }
    divisor = c;
    sign = 1;
    if (a < 0) {
        sign = -1;
        a = -a;
    }
    if (b < 0) {
        sign = -sign;
        b = -b;
    }
    if (divisor < 0) {
        divisor = -divisor;
        sign = -sign;
    }
    a = (a * b + divisor / 2) / divisor;
    if (sign < 0) {
        a = -a;
    }
    return a;
}

/* the 64-bit result of UTY_MulDivRound; c == 0 saturates to the 64-bit limit of the result's sign */
long long UTY_MulDivRound64(long long a, long long b, long long c) {
    int sign;

    if (c == 0) {
        return ((a ^ b) >= 0) ? 0x7FFFFFFFFFFFFFFFLL : (long long)0x8000000000000000ULL;
    }
    sign = 1;
    if (a < 0) {
        sign = -1;
        a = -a;
    }
    if (b < 0) {
        sign = -sign;
        b = -b;
    }
    if (c < 0) {
        c = -c;
        sign = -sign;
    }
    a = (a * b + c / 2) / c;
    return (sign < 0) ? -a : a;
}
