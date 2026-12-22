/* CRI ADXENC: the ADXSJE encoder, from 16-bit PCM in one joint per channel to an ADX stream in another, with the
 * filters it needs, and ADXKEY, its copy of the key generator SKG. Only ADXT_InsertHdrSfa uses it, for the header. */
#include <stdlib.h>
#include <string.h>
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxenc.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxdcd.h"
#include "dw4/cri/skg.h"

#define ADXSJE_MAX_OBJ 8
#define ADXSJE_MAX_FILT 16
#define ADXSJE_SCT_LEN 2048             /* a looped stream is padded to whole sectors */
#define ADXSJE_AINF_LEN 36              /* the AINF chunk with its id and length */
#define ADXSJE_AINF_ID 0x41494E46       /* "AINF" */
#define ADXSJE_CINF_ID 0x43494E46       /* "CINF" */
#define ADXSJE_SFA_HDINFO 284           /* header length of a Sofdec audio stream */
#define ADXSJE_MAX_NSMPL 0x7fff0000
#define ADXSJE_HDR_HEAD 4               /* the mark and the length field, which the length does not count */
#define ADXSJE_HDR_ALIGN 4
#define ADXSJE_DEF_BPS 4
#define ADXSJE_SCALE_LEN 2              /* a block begins with its scale */
#define ADXSJE_CINF_HEAD 4
#define ADXSJE_FULL_LEVEL 32767.0
#define ADXSJE_CODE_ADPCM 3             /* the encoding of a standard ADX file */
#define ADXSJE_VERSION 0x100
#define ADXSJE_KEY_MASK 0x7fff
#define ADXSJE_COEF_SHIFT 12            /* the filter coefficients are in 1/4096 */

/* The quantizer: a 4-bit level is a residual scaled to 16 bits and divided by 32768 / 7, rounded to nearest. */
#define ADXSJE_MAX_LEVEL 7
#define ADXSJE_MIN_LEVEL (-8)
#define ADXSJE_LEVEL_STEP 4681
#define ADXSJE_LEVEL_HALF 2340

#define CLAMP16(v) ((v) > 32767 ? 32767 : ((v) < -32768 ? -32768 : (v)))

enum AdxSjeStat {
    ADXSJE_STAT_STOP = 0,
    ADXSJE_STAT_PREP = 1,       /* waits for the first samples, then writes the header */
    ADXSJE_STAT_EXEC = 2,
    ADXSJE_STAT_END = 3
};

/* CRI's _iir_filt: the second-order predictor the encoder runs to rebuild what the decoder will hear. */
typedef struct IirFilt {
    signed char used;   /* 0x00 */
    char rsv1;          /* 0x01 */
    short rsv2;         /* 0x02 */
    short k0;           /* 0x04 */
    short k1;           /* 0x06 */
    short d0;           /* 0x08: the last two samples */
    short d1;           /* 0x0a */
} IirFilt;

/* CRI's predict_filt: one channel's prediction residual, its scale and its quantized nibbles. */
typedef struct PredictFilt {
    char used;                  /* 0x00 */
    char rsv1;                  /* 0x01 */
    short rsv2;                 /* 0x02 */
    short k0;                   /* 0x04 */
    short k1;                   /* 0x06 */
    short d0;                   /* 0x08 */
    short d1;                   /* 0x0a */
    short d0_0;                 /* 0x0c */
    short d1_0;                 /* 0x0e */
    short d0_1;                 /* 0x10 */
    short d1_1;                 /* 0x12 */
    int nsmpl;                  /* 0x14 */
    short rsig[ADX_BLK_SMPL];   /* 0x18: the residuals of a block */
    signed char rsig_q[ADX_BLK_SMPL];   /* 0x58: the same as 4-bit levels */
    int max;                    /* 0x78: the largest residual */
    short gain;                 /* 0x7c: the block's scale */
    char rsv3[2];
    double dgain;               /* 0x80: what scales the largest residual to 32767 */
    IirFilt *iflt;              /* 0x88: the decoder's side */
    char rsv4[4];
} PredictFilt;

/* CRI's ADX_SJENC, grown in this build from 728 to 760 bytes by the AINF and common-information members. */
struct AdxEnc {
    signed char used;           /* 0x00 */
    signed char stat;           /* 0x01: AdxSjeStat */
    signed char maxnch;         /* 0x02 */
    signed char endflag;        /* 0x03 */
    SjObj *sji[2];              /* 0x04 */
    SjObj *sjo;                 /* 0x0c */
    SjChunk cki[2];             /* 0x10 */
    SjChunk cko;                /* 0x20 */
    int total_encsmpl;          /* 0x28 */
    int total_encdtlen;         /* 0x2c */
    int encpos;                 /* 0x30 */
    int maxencsmpl;             /* 0x34 */
    int org_nsmpl;              /* 0x38 */
    int total_nsmpl;            /* 0x3c */
    int strm_nsmpl;             /* 0x40 */
    int nsmpl_blk;              /* 0x44 */
    int hdinfo_size;            /* 0x48 */
    int code;                   /* 0x4c */
    int blklen;                 /* 0x50 */
    int bps;                    /* 0x54 */
    int nch;                    /* 0x58 */
    int sfreq;                  /* 0x5c */
    int encd_nsmpl;             /* 0x60: the sample count the header gives */
    int cof;                    /* 0x64 */
    int ins_nsmpl;              /* 0x68 */
    int nloop;                  /* 0x6c */
    int lp_spos;                /* 0x70 */
    int lp_sofst;               /* 0x74 */
    int lp_epos;                /* 0x78 */
    int lp_eofst;               /* 0x7c */
    PredictFilt *pflt[2];       /* 0x80 */
    short preblk_d0[2];         /* 0x88 */
    short preblk_d1[2];         /* 0x8c */
    short osig[2][ADX_BLK_SMPL];    /* 0x90: the block's samples */
    short rsig[2][ADX_BLK_SMPL];    /* 0x110: its residuals */
    short rsig_g[2][ADX_BLK_SMPL];  /* 0x190: scaled to 16 bits */
    short rsig_q[2][ADX_BLK_SMPL];  /* 0x210: as the decoder will rebuild them */
    short gain[2];              /* 0x290 */
    char rsv1[4];
    double dgain[2];            /* 0x298 */
    int sdata[2][4];            /* 0x2a8: one block's packed nibbles per channel */
    short idly0[2];             /* 0x2c8: the samples the decoder starts from */
    short idly1[2];             /* 0x2cc */
    unsigned short key;         /* 0x2d0: the key stream: key = key * km + ka per block */
    unsigned short km;          /* 0x2d2 */
    unsigned short ka;          /* 0x2d4 */
    signed char ainf_flg;       /* 0x2d6: the header carries an AINF block */
    char dataid[ADX_DATAID_LEN];            /* 0x2d7 */
    char rsv2;
    short outvol;               /* 0x2e8 */
    short outpan[2];            /* 0x2ea */
    signed char cinf_flg;       /* 0x2ee: the header carries common information of the caller's */
    char rsv3;
    void *cinf;                 /* 0x2f0 */
    int cinf_len;               /* 0x2f4 */
};

static int adxkey_init_cnt = 0;
static void (*adxkey_err_func)(void *obj, const char *msg) = 0;
static void *adxkey_err_obj = 0;
static int AdxGainDataMax;
static char *cri_str;
static AdxEnc adxsje_obj[ADXSJE_MAX_OBJ];
static IirFilt adxsje_iirflt_obj[ADXSJE_MAX_FILT];
static PredictFilt adxsje_prdflt_obj[ADXSJE_MAX_FILT];

int adxsje_calc_rsig(AdxEnc *enc, int ch);
void adxsje_set_rsig(AdxEnc *enc, int ch);
int adxsje_output_header(AdxEnc *enc, SjObj *sjo);

int ADXKEY_NopFunc(void)
{
    return 0;
}

int ADXKEY_EntryErrFunc(void (*func)(void *obj, const char *msg), void *obj)
{
    adxkey_err_func = func;
    adxkey_err_obj = obj;
    return 0;
}

int ADXKEY_CallErrFunc(const char *msg)
{
    if (adxkey_err_func != 0) {
        adxkey_err_func(adxkey_err_obj, msg);
    }
    return 0;
}

int ADXKEY_Init(void)
{
    adxkey_init_cnt += 1;
    return 0;
}

int ADXKEY_Finish(void)
{
    adxkey_init_cnt -= 1;
    return 0;
}

int ADXKEY_GenerateKey(const char *str, int len, unsigned short *k0, unsigned short *k1, unsigned short *k2)
{
    int i;
    short key0;
    short key1;
    short key2;

    if (adxkey_init_cnt == 0) {
        ADXKEY_Init();
    }
    *k0 = 0;
    *k1 = 0;
    *k2 = 0;
    if (str == 0 && len <= 0) {
        return 0;
    }
    key0 = skg_tbl[SKG_KEY0_START];
    for (i = 0; i < len; i++) {
        key0 = skg_tbl[key0 * skg_tbl[SKG_CHAR + str[i]] % SKG_TBL_NUM];
    }
    key1 = skg_tbl[SKG_KEY1_START];
    for (i = 0; i < len; i++) {
        key1 = skg_tbl[key1 * skg_tbl[SKG_CHAR + str[i]] % SKG_TBL_NUM];
    }
    key2 = skg_tbl[SKG_KEY2_START];
    for (i = 0; i < len; i++) {
        key2 = skg_tbl[key2 * skg_tbl[SKG_CHAR + str[i]] % SKG_TBL_NUM];
    }
    *k0 = key0;
    *k1 = key1;
    *k2 = key2;
    return 0;
}

int ADXKEY_GetDefKey(unsigned short *k0, unsigned short *k1, unsigned short *k2)
{
    if (adxkey_init_cnt == 0) {
        ADXKEY_Init();
    }
    ADXKEY_GenerateKey("CRI-MW", SKG_DEF_KEY_LEN, k0, k1, k2);
    return 0;
}

int ADXKEY_GetNextKey(unsigned short *seed, unsigned short *mul, unsigned short *add)
{
    *seed = *seed * *mul + *add;
    return 0;
}

static char *adxenc_build = "\nADXENC/PS2EE Ver.1.09 Build:Oct  6 2004 11:47:27\n";

int ADXSJE_GetVersion(void)
{
    return ADXSJE_VERSION;
}

const char *ADXSJE_GetVerStr(void)
{
    return "ADXENC.DLL Ver.1.09 Oct  6 2004";
}

static int AdxGainDataMax = 4096;  /* the largest scale of a block */

/* Where the blocks begin that come after the first nsmpl samples, in bytes from the start of the file. hdrlen is the length the header gives,
 * which leaves out its first 4 bytes, the mark and the length itself. */
int adxsje_nsmpl_to_ofst(int nch, int hdrlen, int nsmpl)
{
    return (nsmpl + ADX_BLK_SMPL - 1) / ADX_BLK_SMPL * nch * ADX_BLK_LEN + hdrlen + 4;
}

/* For a loop from lp_spos to lp_epos: the silence to insert so that it starts on a block, the header length that puts
 * its start on a sector, and its ends in bytes. */
void ADXSJE_CalcLpInfo(int nch, int lp_spos, int lp_epos, int *hdrlen, int *ins_nsmpl, int *lp_sofst,
                      int *lp_eofst)
{
    int unit = nch == 1 ? ADX_BLK_SMPL * 2 : ADX_BLK_SMPL;
    int nblk;
    int body;
    int hdr;
    int tail;

    *ins_nsmpl = (unit - lp_spos % unit) % unit;
    nblk = (lp_spos + *ins_nsmpl) / ADX_BLK_SMPL * nch;
    body = nblk * ADX_BLK_LEN;
    hdr = ADX_CalcHdrInfoLen(1, 0, ADXSJE_HDR_HEAD, ADXSJE_HDR_ALIGN);
    tail = (ADXSJE_SCT_LEN - (body + hdr + ADXSJE_HDR_HEAD) % ADXSJE_SCT_LEN) % ADXSJE_SCT_LEN;
    *hdrlen = hdr + tail;
    *lp_sofst = adxsje_nsmpl_to_ofst(nch, *hdrlen, lp_spos + *ins_nsmpl);
    *lp_eofst = adxsje_nsmpl_to_ofst(nch, *hdrlen, lp_epos + *ins_nsmpl);
}

int ADXSJE_GetInfo(unsigned char *data, int size, int *bps, int *nch, int *sfreq, int *nsmpl)
{
    short hdrlen;
    signed char code8;
    signed char bps8;
    signed char blklen8;
    signed char nch8;
    int blksmpl;
    int result = ADX_DecodeInfo(data, size, &hdrlen, &code8, &bps8, &blklen8, &nch8, sfreq, nsmpl, &blksmpl);

    *nch = nch8;
    *bps = bps8;
    return result;
}

/* Writes nitem items of size bytes, big-endian, all or none; returns how many. */
int adxsje_write68(void *src, int size, int nitem, SjObj *sj)
{
    SjChunk ck;
    int nbyte = size * nitem;
    int i;
    int *src32;
    int *dst32;
    short *src16;
    short *dst16;
    int word;

    SJ_GetChunk(sj, SJ_LIN_FREE, nbyte, &ck);
    if (ck.len < nbyte) {
        SJ_UngetChunk(sj, SJ_LIN_FREE, &ck);
        return 0;
    }
    if (size == 4) {
        src32 = src;
        dst32 = (int *)ck.data;
        for (i = 0; i < nitem; i++) {
            word = *src32++;
            *dst32++ = ((word >> 24) & 0xff) | ((word >> 8) & 0xff00) | ((word << 8) & 0xff0000) | (word << 24);
        }
    } else if (size == 2) {
        src16 = src;
        dst16 = (short *)ck.data;
        for (i = 0; i < nitem; i++) {
            *dst16++ = ((*src16 >> 8) & 0xff) | ((*src16 << 8) & 0xff00);
            src16++;
        }
    } else if (size == 1) {
        memcpy(ck.data, src, (unsigned short)nitem);
    } else {
        for (;;) {
        }
    }
    SJ_PutChunk(sj, SJ_LIN_DATA, &ck);
    return nitem;
}

void iirflt_init(void)
{
    memset(adxsje_iirflt_obj, 0, sizeof(adxsje_iirflt_obj));
}

IirFilt *iirflt_create(void)
{
    IirFilt *flt;
    int i;

    for (i = 0; i < ADXSJE_MAX_FILT; i++) {
        flt = &adxsje_iirflt_obj[i];
        if (flt->used == 0) {
            break;
        }
    }
    if (i < ADXSJE_MAX_FILT) {
        return flt;
    }
    return 0;
}

void iirflt_destroy(IirFilt *flt)
{
    if (flt != 0) {
        flt->used = 0;
        memset(flt, 0, sizeof(IirFilt));
    }
}

void iirflt_set_coef(IirFilt *flt, short k0, short k1)
{
    flt->k0 = k0;
    flt->k1 = k1;
}

void iirflt_set_delay(IirFilt *flt, short d0, short d1)
{
    flt->d0 = d0;
    flt->d1 = d1;
}

void iirflt_get_delay(IirFilt *flt, unsigned short *d0, unsigned short *d1)
{
    unsigned short last = flt->d0;

    *d0 = last;
    *d1 = flt->d1;
}

/* One sample as the decoder rebuilds it: the prediction plus the residual. */
short iirflt_put_sig(IirFilt *flt, short input)
{
    int smpl;
    short output;

    if (flt != 0) {
        smpl = ((flt->k0 * flt->d0 + flt->k1 * flt->d1) >> ADXSJE_COEF_SHIFT) + input;
        if (smpl < 32767) {
            output = smpl < -32768 ? -32768 : smpl;
        } else {
            output = 32767;
        }
        flt->d1 = flt->d0;
        flt->d0 = output;
        return output;
    }
    return input;
}

PredictFilt *pflt_create(int nsmpl)
{
    IirFilt *iflt = iirflt_create();
    PredictFilt *flt;
    int i;

    if (iflt == 0) {
        return 0;
    }
    for (i = 0; i < ADXSJE_MAX_FILT; i++) {
        flt = &adxsje_prdflt_obj[i];
        if (flt->used == 0) {
            break;
        }
    }
    /* A bug of the original: written, into the last filter, even when none is free */
    flt->nsmpl = nsmpl;
    flt->iflt = iflt;
    if (i < ADXSJE_MAX_FILT) {
        flt->used = 1;
        return flt;
    }
    return 0;
}

void pflt_destroy(PredictFilt *flt)
{
    if (flt != 0) {
        flt->used = 0;
        memset(flt, 0, sizeof(PredictFilt));
    }
}

void pflt_set_coef(PredictFilt *f, short k0, short k1)
{
    f->k0 = k0;
    f->k1 = k1;
}

void pflt_calc_coef(PredictFilt *f, int cof, int sfreq)
{
    short k0;
    short k1;

    ADX_GetCoefficient((short)cof, sfreq, &k0, &k1);
    pflt_set_coef(f, k0, k1);
    iirflt_set_coef(f->iflt, k0, k1);
}

void pflt_set_delay(PredictFilt *f, short d0, short d1)
{
    f->d0 = d0;
    f->d1 = d1;
}

/* The residual of sample i against the prediction; the first sample starts a new block. */
void pflt_put_sig(PredictFilt *f, int i, short input)
{
    int j;
    int resid;
    short resid16;
    int level;
    unsigned short prev;

    if (i == 0) {
        for (j = 0; j < f->nsmpl; j++) {
            f->rsig[j] = 0;
        }
        f->max = 0;
    }
    if (f != 0) {
        resid = input - ((f->k0 * f->d0) >> ADXSJE_COEF_SHIFT) - ((f->k1 * f->d1) >> ADXSJE_COEF_SHIFT);
        f->rsig[i] = resid16 = CLAMP16(resid);
        level = abs(resid16);
        if (f->max < level) {
            f->max = level;
        }
        prev = f->d0;
        f->d0 = input;
        f->d1 = prev;
    }
}

/* The scale that brings the block's largest residual into 4 bits, and the factor that brings it to full level. */
void pflt_calc_gain(PredictFilt *f)
{
    int needed = (f->max - 1) / ADXSJE_MAX_LEVEL + 1;
    int scale = (needed < AdxGainDataMax) ? needed : AdxGainDataMax;

    scale = (scale < 1) ? 1 : scale;
    f->gain = scale;
    if (f->max == 0) {
        f->dgain = ADXSJE_FULL_LEVEL;
    } else {
        f->dgain = ADXSJE_FULL_LEVEL / f->max;
    }
}

static char *cri_str = "(c)CRI";
static AdxEnc adxsje_obj[ADXSJE_MAX_OBJ] = {0};
static IirFilt adxsje_iirflt_obj[ADXSJE_MAX_FILT] = {0};
static PredictFilt adxsje_prdflt_obj[ADXSJE_MAX_FILT] = {0};

/* Sample i of the block's residual, what the prediction left over; 0 without a filter. */
short pflt_get_rsig(PredictFilt *f, int i)
{
    short value = 0;

    if (f != 0) {
        value = f->rsig[i];
    }
    return value;
}

/* Sample i of the block's residual as it goes into the ADX data: a level of 4 bits, -8 to 7, which the block's scale makes large again.
 * 0 without a filter. Nothing calls it: the encoder works the levels out again in adxsje_set_rsig. */
int pflt_get_rsig_q(PredictFilt *f, int i)
{
    int value = 0;

    if (f != 0) {
        value = f->rsig_q[i];
    }
    return value;
}

void pflt_set_rsig_q(PredictFilt *f, int i, signed char level)
{
    f->rsig_q[i] = level;
}

/* Takes nsmpl samples of every channel, or nothing when one has fewer. */
int adxsje_get_pcm_data(AdxEnc *enc, int pos, int nsmpl, short **osig)
{
    SjChunk ck;
    int i;
    int ngot;
    SjObj **sji;

    sji = enc->sji;
    ngot = 0;
    for (i = 0; i < enc->nch; i++) {
        ngot = SJ_GetNumData(sji[i], SJ_LIN_DATA) / sizeof(short);
        if (ngot < nsmpl) {
            return 0;
        }
    }
    for (i = 0; i < enc->nch; i++) {
        for (ngot = 0; ngot < nsmpl;) {
            SJ_GetChunk(sji[i], SJ_LIN_DATA, nsmpl * 2, &ck);
            memcpy(&osig[i][ngot], ck.data, ck.len);
            ngot += (short)(ck.len / sizeof(short));
            SJ_PutChunk(sji[i], SJ_LIN_FREE, &ck);
        }
    }
    return ngot;
}

/* Finds the block's scale, then its levels, filtering against the samples the decoder will have. */
int adxsje_calc_rsig(AdxEnc *enc, int ch)
{
    PredictFilt *pflt;
    IirFilt *iflt;
    unsigned short d0;
    unsigned short d1;
    short sample;
    short resid;
    int level;
    int i;

    pflt = enc->pflt[ch];
    iflt = pflt->iflt;
    pflt_set_delay(pflt, enc->preblk_d0[ch], enc->preblk_d1[ch]);
    /* matching construct: *(osig[ch] + i), here and below; natural (osig[ch][i]): 53 words differ */
    for (i = 0; i < enc->nsmpl_blk; i++) {
        pflt_put_sig(pflt, i, *(enc->osig[ch] + i));
    }
    pflt_calc_gain(pflt);
    iirflt_set_delay(pflt->iflt, enc->preblk_d0[ch], enc->preblk_d1[ch]);
    for (i = 0; i < enc->nsmpl_blk; i++) {
        sample = *(enc->osig[ch] + i);
        iirflt_get_delay(iflt, &d0, &d1);
        pflt_set_delay(pflt, d0, d1);
        pflt_put_sig(pflt, i, sample);
        level = pflt_get_rsig(pflt, i) * pflt->dgain;
        level = (short)CLAMP16(level);
        level = (level < 0 ? level - ADXSJE_LEVEL_HALF : level + ADXSJE_LEVEL_HALF) / ADXSJE_LEVEL_STEP;
        level = level >= ADXSJE_MAX_LEVEL ? ADXSJE_MAX_LEVEL : (level < ADXSJE_MIN_LEVEL ? ADXSJE_MIN_LEVEL : level);
        pflt_set_rsig_q(pflt, i, level);
        level *= pflt->gain;
        resid = CLAMP16(level);
        iirflt_put_sig(pflt->iflt, resid);
    }
    return 0;
}

/* Quantizes channel ch's block: the filter residuals, scaled to 16 bits, become 4-bit levels packed big-end first into
 * enc->sdata[ch]; recon gets what the levels stand for, on the residuals' 16-bit scale. */
void adxsje_set_rsig(AdxEnc *enc, int ch)
{
    int nput = 0;
    PredictFilt *pflt;
    short *resid = enc->rsig[ch];
    short *norm = enc->rsig_g[ch];
    short *recon = enc->rsig_q[ch];
    unsigned char *data = (unsigned char *)enc->sdata[ch];
    int per_byte = 8 / enc->bps;
    int ofst;
    int level;
    int i;
    int nib;

    pflt = enc->pflt[ch];
    ofst = -1;
    for (i = 0; i < enc->nsmpl_blk; i++) {
        resid[i] = pflt_get_rsig(pflt, i);
        level = resid[i] * pflt->dgain;
        level = CLAMP16(level);
        norm[i] = level;
        if (norm[i] < 0) {
            level = (level - ADXSJE_LEVEL_HALF) / ADXSJE_LEVEL_STEP;
        } else {
            level = (level + ADXSJE_LEVEL_HALF) / ADXSJE_LEVEL_STEP;
        }
        nib = level >= ADXSJE_MAX_LEVEL ? ADXSJE_MAX_LEVEL : (level < ADXSJE_MIN_LEVEL ? ADXSJE_MIN_LEVEL : level);
        level = nib * pflt->gain * pflt->dgain;
        level = CLAMP16(level);
        recon[i] = level;
        if (i % per_byte == 0) {
            ofst++;
            data[ofst] = 0;
            nput = 1;
        }
        nib = ((nib << (8 - enc->bps)) & 0xff) >> (8 - enc->bps);
        data[ofst] |= nib << ((per_byte - nput) * enc->bps);
        nput++;
    }
}

/* Encodes the next block of every channel into sdata; a last short one is filled up with silence. */
int adxsje_encode_blk(AdxEnc *enc)
{
    short *osig[2];
    unsigned short d0;
    unsigned short d1;
    int nsmpl;
    int i;
    int ch;
    PredictFilt *pflt;
    IirFilt *iflt;

    osig[0] = enc->osig[0];
    osig[1] = enc->osig[1];
    nsmpl = enc->total_nsmpl - enc->encpos;
    if (enc->nsmpl_blk < nsmpl) {
        nsmpl = enc->nsmpl_blk;
    }
    if (adxsje_get_pcm_data(enc, enc->encpos, nsmpl, osig) == 0) {
        return 0;
    }
    if (nsmpl < enc->nsmpl_blk) {
        for (i = 0; i < enc->nch; i++) {
            if (osig[i] != 0) {
                memset(osig[i] + nsmpl, 0, (enc->nsmpl_blk - nsmpl) * 2);
            }
        }
    }
    enc->encpos += enc->nsmpl_blk;
    for (ch = 0; ch < enc->nch; ch++) {
        adxsje_calc_rsig(enc, ch);
        pflt = enc->pflt[ch];
        iflt = pflt->iflt;
        enc->gain[ch] = pflt->gain;
        enc->dgain[ch] = pflt->dgain;
        iirflt_get_delay(iflt, &d0, &d1);
        enc->preblk_d0[ch] = d0;
        enc->preblk_d1[ch] = d1;
        adxsje_set_rsig(enc, ch);
    }
    return enc->nsmpl_blk;
}

/* Writes one block per channel, its scale scrambled with the key; silence gets scale 0. */
int adxsje_output_sdata(AdxEnc *enc)
{
    int *sdata;
    SjObj *sjo;
    short scale;
    char byte;
    int total = 0;
    int i;

    sjo = enc->sjo;
    for (i = 0; i < enc->nch; i++) {
        scale = enc->key ^ (enc->gain[i] - 1);
        sdata = enc->sdata[i];
        enc->key = (enc->key * enc->km + enc->ka) & ADXSJE_KEY_MASK;
        if (sdata[0] == 0 && sdata[1] == 0 && sdata[2] == 0 && sdata[3] == 0) {
            scale = 0;
        }
        byte = scale >> 8;
        adxsje_write68(&byte, 1, 1, sjo);
        byte = scale;
        adxsje_write68(&byte, 1, 1, sjo);
        adxsje_write68(sdata, 1, ADX_BLK_LEN - 2, sjo);
        total += ADX_BLK_LEN;
    }
    return total;
}

int adxsje_encode_data(AdxEnc *enc)
{
    SjObj *sjo;
    int total = 0;

    sjo = enc->sjo;
    do {
        if (SJ_GetNumData(sjo, SJ_LIN_FREE) / ADX_BLK_LEN / enc->nch <= 0) {
            break;
        }
        if (adxsje_encode_blk(enc) == 0) {
            break;
        }
        total += adxsje_output_sdata(enc);
    } while (enc->encpos < enc->total_nsmpl);
    return total;
}

/* The footer: its mark, its length and zeros, to the end of a sector when the stream loops. */
int adxsje_write_end_code(AdxEnc *enc)
{
    int len;
    unsigned short word;
    char zero;
    int rest;
    int i;
    SjObj *sjo;
    int ofst;

    sjo = enc->sjo;
    ofst = enc->total_encdtlen;
    if (enc->nloop <= 0) {
        len = enc->blklen;
    } else {
        len = (ofst + enc->blklen + ADXSJE_SCT_LEN - 1) / ADXSJE_SCT_LEN * ADXSJE_SCT_LEN - ofst;
    }
    rest = len - 4;
    if (SJ_GetNumData(sjo, SJ_LIN_FREE) < len) {
        return 0;
    }
    word = ADX_MARK_FOOTER;
    adxsje_write68(&word, 2, 1, sjo);
    word = rest;
    adxsje_write68(&word, 2, 1, sjo);
    zero = 0;
    for (i = 0; i < rest; i++) {
        adxsje_write68(&zero, 1, 1, sjo);
    }
    return len;
}

/* Writes one item of the header and counts its bytes; a short write abandons the header. */
#define ADXSJE_PUT(p, size, n)                                    \
    if (adxsje_write68((p), (size), (n), sj) != (n)) {            \
        goto fail;                                                \
    }                                                             \
    len += (size) * (n)

/* Writes the ADX header: the fixed part, the loop records, the AINF and CINF chunks, zero padding and the
 * copyright string. Returns its size, or 0 when the output stream has no room or a write falls short. */
int adxsje_output_header(AdxEnc *enc, SjObj *sj)
{
    SjChunk ck;
    int word;
    unsigned short mark;
    short hdinfo_size;
    short half;
    signed char byte;
    int padlen;
    int crilen = strlen(cri_str);
    int room;
    int len;
    int i;

    SJ_GetChunk(sj, SJ_LIN_FREE, SJCK_LEN_MAX, &ck);
    room = ck.len;
    SJ_UngetChunk(sj, SJ_LIN_FREE, &ck);
    if (room < enc->hdinfo_size + 4) {
        return 0;
    }
    mark = ADX_MARK_HEADER;
    if (adxsje_write68(&mark, 2, 1, sj) != 1) {
        goto fail;
    }
    hdinfo_size = enc->hdinfo_size;
    if (adxsje_write68(&hdinfo_size, 2, 1, sj) != 1) {
        goto fail;
    }
    /* the fixed part */
    len = 0;
    byte = enc->code;
    ADXSJE_PUT(&byte, 1, 1);
    byte = enc->blklen;
    ADXSJE_PUT(&byte, 1, 1);
    byte = enc->bps;
    ADXSJE_PUT(&byte, 1, 1);
    byte = enc->nch;
    ADXSJE_PUT(&byte, 1, 1);
    word = enc->sfreq;
    ADXSJE_PUT(&word, 4, 1);
    word = enc->encd_nsmpl;
    ADXSJE_PUT(&word, 4, 1);
    half = enc->cof;
    ADXSJE_PUT(&half, 2, 1);
    byte = ADX_VER_IDLY; /* the version with the two channels' initial samples */
    ADXSJE_PUT(&byte, 1, 1);
    if ((short)enc->key == 0) {  /* matching construct: the cast; natural: 1 word differs */
        byte = 0;
    } else {
        byte = ADX_FLAG_KEYSTR;
    }
    ADXSJE_PUT(&byte, 1, 1);
    word = 0;
    ADXSJE_PUT(&word, 4, 1);
    half = enc->idly0[0];
    ADXSJE_PUT(&half, 2, 1);
    half = enc->idly1[0];
    ADXSJE_PUT(&half, 2, 1);
    half = enc->idly0[1];
    ADXSJE_PUT(&half, 2, 1);
    half = enc->idly1[1];
    ADXSJE_PUT(&half, 2, 1);
    if (enc->nloop > 0) {
        /* the loops: the samples put before the first one, and the records */
        half = enc->ins_nsmpl;
        ADXSJE_PUT(&half, 2, 1);
        half = enc->nloop;
        ADXSJE_PUT(&half, 2, 1);
        for (i = 0; i < enc->nloop; i++) {
            half = i;
            ADXSJE_PUT(&half, 2, 1);
            half = 1;
            ADXSJE_PUT(&half, 2, 1);
            word = enc->lp_spos;
            ADXSJE_PUT(&word, 4, 1);
            word = enc->lp_sofst;
            ADXSJE_PUT(&word, 4, 1);
            word = enc->lp_epos;
            ADXSJE_PUT(&word, 4, 1);
            word = enc->lp_eofst;
            ADXSJE_PUT(&word, 4, 1);
        }
    }
    if (enc->ainf_flg == 1) {
        if (enc->nloop == 0) {
            word = 0;
            ADXSJE_PUT(&word, 4, 1);
        }
        /* volume and panning */
        word = ADXSJE_AINF_ID;
        ADXSJE_PUT(&word, 4, 1);
        word = ADXSJE_AINF_LEN - 12;
        ADXSJE_PUT(&word, 4, 1);
        ADXSJE_PUT(enc->dataid, 1, (int)sizeof(enc->dataid));
        half = enc->outvol;
        ADXSJE_PUT(&half, 2, 1);
        half = 0;
        ADXSJE_PUT(&half, 2, 1);
        half = enc->outpan[0];
        ADXSJE_PUT(&half, 2, 1);
        half = enc->outpan[1];
        ADXSJE_PUT(&half, 2, 1);
    }
    if (enc->cinf_flg == 1) {
        if (enc->nloop == 0) {
            word = 0;
            ADXSJE_PUT(&word, 4, 1);
        }
        /* a block of the application's */
        word = ADXSJE_CINF_ID;
        ADXSJE_PUT(&word, 4, 1);
        word = enc->cinf_len;
        ADXSJE_PUT(&word, 4, 1);
        if (enc->cinf_len != 0 && enc->cinf != 0) {
            ADXSJE_PUT(enc->cinf, 1, enc->cinf_len);
        }
    }
    byte = 0;
    padlen = enc->hdinfo_size - crilen;
    while (len < padlen) {
        ADXSJE_PUT(&byte, 1, 1);
    }
    ADXSJE_PUT(cri_str, 1, crilen);
    return len + 4;
fail:
    return 0;
}

void ADXSJE_Init(void)
{
    ADXKEY_Init();
    memset(adxsje_obj, 0, sizeof(adxsje_obj));
}

void ADXSJE_Finish(void)
{
    ADXKEY_Finish();
    memset(adxsje_obj, 0, sizeof(adxsje_obj));
}

/* Takes a free encoder for nch input streams and one output stream, with the defaults: 4-bit ADX at 44100 Hz
 * in 18-byte blocks, a cutoff of 500 and no loop. */
AdxEnc *ADXSJE_Create(int nch, SjObj **sji, SjObj *sjo)
{
    AdxEnc *enc;
    int i;
    int j;

    for (i = 0; i < ADXSJE_MAX_OBJ; i++) {
        if (adxsje_obj[i].used == 0) {
            break;
        }
    }
    if (i == ADXSJE_MAX_OBJ) {
        return 0;
    }
    enc = &adxsje_obj[i];
    enc->maxnch = nch;
    for (j = 0; j < nch; j++) {
        enc->sji[j] = sji[j];
    }
    enc->sjo = sjo;
    enc->stat = ADXSJE_STAT_STOP;
    enc->total_encsmpl = 0;
    enc->total_encdtlen = 0;
    enc->encpos = 0;
    enc->maxencsmpl = ADXSJE_MAX_NSMPL;
    enc->hdinfo_size = ADX_CalcHdrInfoLen(0, 0, ADXSJE_HDR_HEAD, ADXSJE_HDR_ALIGN);
    enc->code = ADXSJE_CODE_ADPCM;
    enc->nch = nch;
    enc->sfreq = ADX_DEF_SFREQ;
    enc->bps = ADXSJE_DEF_BPS;
    enc->blklen = ADX_BLK_LEN;
    enc->nsmpl_blk = (enc->blklen - ADXSJE_SCALE_LEN) * 8 / enc->bps;
    enc->encd_nsmpl = ADXSJE_MAX_NSMPL;
    enc->cof = ADX_DEF_COF;
    enc->ins_nsmpl = 0;
    enc->nloop = 0;
    enc->lp_spos = 0;
    enc->lp_sofst = 0;
    enc->lp_epos = 0;
    enc->lp_eofst = 0;
    enc->org_nsmpl = 0;
    enc->total_nsmpl = 0;
    enc->strm_nsmpl = ((enc->encd_nsmpl - 1) / enc->nsmpl_blk + 1) * enc->nsmpl_blk;
    enc->pflt[0] = pflt_create(enc->nsmpl_blk);
    enc->pflt[1] = pflt_create(enc->nsmpl_blk);
    enc->idly0[0] = enc->idly1[0] = 0;
    enc->idly0[1] = enc->idly1[1] = 0;
    enc->ainf_flg = 0;
    enc->outvol = 0;
    enc->outpan[0] = ADXT_PAN_AUTO;
    enc->outpan[1] = ADXT_PAN_AUTO;
    memset(enc->dataid, 0, sizeof(enc->dataid));
    enc->used = 1;
    return enc;
}

void ADXSJE_Destroy(AdxEnc *enc)
{
    if (enc == 0) {
        return;
    }
    ADXCRS_Lock();
    if (enc->pflt[0] != 0) {
        pflt_destroy(enc->pflt[0]);
    }
    if (enc->pflt[1] != 0) {
        pflt_destroy(enc->pflt[1]);
    }
    memset(enc, 0, 4);  /* used, stat, maxnch and endflag */
    ADXCRS_Unlock();
}

void ADXSJE_Start(AdxEnc *enc)
{
    SjChunk ck;
    int i;
    int len;

    for (i = 0; i < enc->nch; i++) {
        len = enc->ins_nsmpl * 2;
        if (len > 0) {
            SJ_GetChunk(enc->sji[i], SJ_LIN_FREE, len, &ck);
            if (ck.len != len) {
                SJ_UngetChunk(enc->sji[i], SJ_LIN_FREE, &ck);
                for (;;) {
                }
            }
            memset(ck.data, 0, ck.len);
            SJ_PutChunk(enc->sji[i], SJ_LIN_DATA, &ck);
        }
    }
    enc->total_encsmpl = 0;
    enc->total_encdtlen = 0;
    enc->encpos = 0;
    enc->endflag = 0;
    enc->stat = ADXSJE_STAT_PREP;
}

int ADXSJE_GetStat(AdxEnc *enc)
{
    return enc->stat;
}

void ADXSJE_Stop(AdxEnc *enc)
{
    enc->endflag = 1;
}

void ADXSJE_SetSfreq(AdxEnc *enc, int sfreq)
{
    enc->sfreq = sfreq;
}

void ADXSJE_SetHdInfoSize(AdxEnc *enc, int size)
{
    enc->hdinfo_size = size;
}

void ADXSJE_SetNumChan(AdxEnc *enc, int nch)
{
    enc->nch = nch;
}

void ADXSJE_SetOutBps(AdxEnc *enc, int bps)
{
    enc->bps = bps;
}

void ADXSJE_SetBlkSmpl(AdxEnc *enc, int nsmpl)
{
    enc->nsmpl_blk = nsmpl;
    if (enc->pflt[0] != 0) {
        pflt_destroy(enc->pflt[0]);
    }
    enc->pflt[0] = pflt_create(enc->nsmpl_blk);
    if (enc->pflt[1] != 0) {
        pflt_destroy(enc->pflt[1]);
    }
    enc->pflt[1] = pflt_create(enc->nsmpl_blk);
}

void ADXSJE_SetBlkLen(AdxEnc *enc, int len)
{
    enc->blklen = len;
}

void ADXSJE_SetTotalNumSmpl(AdxEnc *enc, int nsmpl)
{
    enc->total_nsmpl = nsmpl;
    enc->encd_nsmpl = nsmpl;
}

void ADXSJE_SetCof(AdxEnc *enc, int cof)
{
    enc->cof = cof;
}

void ADXSJE_SetNumLoop(AdxEnc *enc, int nloop)
{
    enc->nloop = nloop;
}

void ADXSJE_SetLpInsNsmpl(AdxEnc *enc, int nsmpl)
{
    enc->ins_nsmpl = nsmpl;
}

void ADXSJE_SetLpStartPos(AdxEnc *enc, int pos)
{
    enc->lp_spos = pos;
}

void ADXSJE_SetLpStartOfst(AdxEnc *enc, int ofst)
{
    enc->lp_sofst = ofst;
}

void ADXSJE_SetLpEndPos(AdxEnc *enc, int pos)
{
    enc->lp_epos = pos;
}

void ADXSJE_SetLpEndOfst(AdxEnc *enc, int ofst)
{
    enc->lp_eofst = ofst;
}

void ADXSJE_SetAinfOutputVol(AdxEnc *enc, int vol)
{
    if (enc->ainf_flg != 1) {
        enc->ainf_flg = 1;
        enc->hdinfo_size += ADXSJE_AINF_LEN;
    }
    enc->outvol = vol;
}

void ADXSJE_SetAinfOutputPan(AdxEnc *enc, int ch, int pan)
{
    if (enc->ainf_flg != 1) {
        enc->ainf_flg = 1;
        enc->hdinfo_size += ADXSJE_AINF_LEN;
    }
    enc->outpan[ch] = pan;
}

void ADXSJE_SetAinfDataId(AdxEnc *enc, const char *id)
{
    if (enc->ainf_flg != 1) {
        enc->ainf_flg = 1;
        enc->hdinfo_size += ADXSJE_AINF_LEN;
    }
    memset(enc->dataid, 0, sizeof(enc->dataid));
    strncpy(enc->dataid, id, sizeof(enc->dataid));
}

void ADXSJE_ClearAinf(AdxEnc *enc)
{
    if (enc->ainf_flg == 1) {
        enc->ainf_flg = 0;
        enc->hdinfo_size += ADXSJE_AINF_LEN;  /* A bug of the original: should shrink again */
    }
    enc->outvol = 0;
    enc->outpan[0] = ADXT_PAN_AUTO;
    enc->outpan[1] = ADXT_PAN_AUTO;
    memset(enc->dataid, 0, sizeof(enc->dataid));
}

void ADXSJE_SetCommonInf(AdxEnc *enc, void *cinf, int len)
{
    if (enc->cinf_flg != 1) {
        enc->cinf_flg = 1;
        enc->cinf = cinf;
        enc->cinf_len = len;
        enc->hdinfo_size += (len + ADXSJE_SCT_LEN - 1) / ADXSJE_SCT_LEN * ADXSJE_SCT_LEN + ADXSJE_CINF_HEAD;
    }
}

void ADXSJE_SetConfigSfa(AdxEnc *enc, int nch, int sfreq, int nsmpl)
{
    ADXSJE_SetNumChan(enc, nch);
    ADXSJE_SetSfreq(enc, sfreq);
    ADXSJE_SetTotalNumSmpl(enc, nsmpl);
    ADXSJE_SetHdInfoSize(enc, ADXSJE_SFA_HDINFO);
}

/* Has the stream scrambled with a key made from the string: a start value and the multiplier and addend for the next (SKG). */
void ADXSJE_SetExtString(AdxEnc *enc, const char *str)
{
    unsigned short k0, km, ka;

    ADXKEY_GenerateKey(str, strlen(str), &k0, &km, &ka);
    enc->key = k0;
    enc->km = km;
    enc->ka = ka;
}

int ADXSJE_GetEncDtLen(AdxEnc *enc)
{
    return enc->total_encdtlen;
}

int ADXSJE_GetEncNumSmpl(AdxEnc *enc)
{
    return enc->encpos;
}

void ADXSJE_SetEncPos(AdxEnc *enc, int pos)
{
    enc->encpos = pos;
}

int ADXSJE_GetEncPos(AdxEnc *enc)
{
    return enc->encpos;
}

void ADXSJE_SetInSj(AdxEnc *enc, unsigned int ch, SjObj *sj)
{
    if (ch < 2) {
        enc->sji[ch] = sj;
    }
}

void ADXSJE_SetOutSj(AdxEnc *enc, SjObj *sj)
{
    enc->sjo = sj;
}

void adxsje_encode_prep(AdxEnc *enc)
{
    SjChunk ck;
    SjObj *sjo;
    int i;
    int hdrlen;

    sjo = enc->sjo;
    for (i = 0; i < enc->nch; i++) {
        SJ_GetChunk(enc->sji[i], SJ_LIN_DATA, 2, &ck);
        if (ck.len == 0) {
            break;
        }
        enc->idly0[i] = enc->idly1[i] = *(short *)ck.data;
        SJ_UngetChunk(enc->sji[i], SJ_LIN_DATA, &ck);
    }
    if (i < enc->nch) {
        return;
    }
    for (i = 0; i < enc->nch; i++) {
        enc->preblk_d0[i] = enc->idly0[i];
        enc->preblk_d1[i] = enc->idly1[i];
    }
    hdrlen = adxsje_output_header(enc, sjo);
    if (hdrlen == 0) {
        return;
    }
    enc->total_encdtlen += hdrlen;
    for (i = 0; i < enc->nch; i++) {
        pflt_calc_coef(enc->pflt[i], enc->cof, enc->sfreq);
    }
    enc->stat = ADXSJE_STAT_EXEC;
}

void adxsje_encode_exec(AdxEnc *enc)
{
    int nbyte;

    /* matching construct: the goto; natural (while on endflag): 34 words differ */
again:
    if (enc->endflag == 0) {
        while ((nbyte = adxsje_encode_data(enc)) != 0) {
            enc->total_encdtlen += nbyte;
            if (enc->encpos >= enc->total_nsmpl) {
                enc->endflag = 1;
                goto again;
            }
        }
        return;
    }
    if (adxsje_write_end_code(enc) > 0) {
        enc->stat = ADXSJE_STAT_END;
    }
}

void ADXSJE_ExecHndl(AdxEnc *enc)
{
    if (enc->stat == ADXSJE_STAT_PREP) {
        adxsje_encode_prep(enc);
    } else if (enc->stat == ADXSJE_STAT_EXEC) {
        adxsje_encode_exec(enc);
    }
}

void ADXSJE_ExecServer(void)
{
    AdxEnc *enc = adxsje_obj;
    int i;

    for (i = 0; i < ADXSJE_MAX_OBJ; i++, enc++) {
        if (enc->used == 1) {
            ADXSJE_ExecHndl(enc);
        }
    }
}
