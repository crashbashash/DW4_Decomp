/* CRI ADXB (ADX basic decoder): recognises the header of a sound file and decodes its data, step by step, into a PCM
 * ring buffer or whatever the write callbacks name. ADX goes through ADXPD, the other formats through their readers. */
#include "dw4/cri/adxb.h"
#include <stdio.h>
#include <string.h>
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxdcd.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/skg.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define SWAP16(x) ((unsigned short)(((x) << 8) | ((x) >> 8)))

#define ADX_CODE_AHX 5      /* encodings from here on are AHX */
#define ADX_VER_KEY 4       /* the first header version whose flag byte asks for a key */

static void (*adxb_ahx_setextfunc)(void *ahx, unsigned short *keys) = 0;
void (*adxb_pl2_exec_func)(AdxbObj *adxb, int sample, short *out_l, short *out_r) = 0;
void (*adxb_pl2_reset_func)(AdxbObj *adxb) = 0;
/* the default key, from ADXB_SetDefExtString */
static unsigned short adxb_key0 = 0;
static unsigned short adxb_key1 = 0;
static unsigned short adxb_key2 = 0;
static AdxbObj adxb_obj[ADXB_MAX_OBJ] = {0};

void ADXB_EvokeDecode(AdxbObj *adxb);
int adxb_get_key(AdxbObj *adxb, unsigned char ver, unsigned char flag, int nsmpl, unsigned short *k0,
                 unsigned short *km, unsigned short *ka);
void adxb_dec_cb_proc(AdxbObj *adxb);

void ADXB_Init(void)
{
    ADXPD_Init();
    SKG_Init();
    memset(adxb_obj, 0, sizeof(adxb_obj));
}

void ADXB_Finish(void)
{
    ADXPD_Finish();
    SKG_Finish();
    memset(adxb_obj, 0, sizeof(adxb_obj));
}

short *adxb_DefGetWr(void *obj, int *wpos, int *nroom, int *lp_nsmpl)
{
    AdxbObj *adxb = obj;

    *wpos = adxb->curwpos;
    *nroom = adxb->pcmbsize - adxb->curwpos;
    *lp_nsmpl = adxb->total_nsmpl - adxb->total_ndecsmpl;
    return adxb->pcmbuf;
}

void adxb_DefAddWr(void *obj, int nbyte, int nsmpl)
{
    AdxbObj *adxb = obj;

    adxb->curwpos += nsmpl;
    adxb->total_ndecsmpl += nsmpl;
}

AdxbObj *ADXB_Create(int maxnch, short *pcmbuf, int pcmbsize, int pcmbdist)
{
    AdxbObj *adxb;
    int i;

    for (i = 0; i < ADXB_MAX_OBJ; i++) {
        if (adxb_obj[i].used == 0) {
            break;
        }
    }
    if (i == ADXB_MAX_OBJ) {
        return 0;
    }
    adxb = &adxb_obj[i];
    memset(adxb, 0, sizeof(*adxb));
    adxb->used = 1;
    adxb->xpd = ADXPD_Create();
    if (adxb->xpd == 0) {
        ADXB_Destroy(adxb);
        return 0;
    }
    adxb->maxnch = maxnch;
    adxb->pcmbuf = pcmbuf;
    adxb->pcmbsize = pcmbsize;
    adxb->pcmbdist = pcmbdist;
    adxb->getwrfunc = adxb_DefGetWr;
    adxb->getwrobj = adxb;
    adxb->addwrobj = adxb;
    adxb->addwrfunc = adxb_DefAddWr;
    adxb->ainf_len = 0;
    adxb->def_outvol = 0;
    adxb->def_pan[0] = ADXT_PAN_AUTO;
    adxb->def_pan[1] = ADXT_PAN_AUTO;
    memset(adxb->dataid, 0, sizeof(adxb->dataid));
    return adxb;
}

void ADXB_Destroy(AdxbObj *adxb)
{
    if (adxb != 0) {
        AdxPdObj *xpd = adxb->xpd;
        adxb->xpd = 0;
        ADXPD_Destroy(xpd);
        memset(adxb, 0, sizeof(*adxb));
        adxb->used = 0;
    }
}

/* Reads an ADX or AHX header and sets the decoder up for the data behind it. Returns the header's length, 0 when it is no such
 * header, or -1 when the data cannot be played. dly1 and dly2 hold, for each channel, the sample before the first and the one
 * before that. The key that hides the blocks' scales is a number k0 for the first block; each next one is the last * km + ka. */
int ADXB_DecodeHeaderAdx(AdxbObj *adxb, unsigned char *hdr, int size)
{
    unsigned short dly1[2];
    unsigned short dly2[2];
    unsigned short keys[4];  /* 0, then the key */
    short hdrlen;
    unsigned char ver;
    unsigned char flag;
    short k0;
    short km;
    short ka;

    adxb->hdcdflag = 1;
    if (ADX_DecodeInfo(hdr, size, &hdrlen, &adxb->code, &adxb->bps, &adxb->blklen, &adxb->nch, &adxb->sfreq,
                       &adxb->total_nsmpl, &adxb->blknsmpl) < 0) {
        return 0;
    }
    if (adxb->code >= ADX_CODE_AHX) {
        if (adxb->ahx == 0) {
            ADXERR_CallErrFunc2("E1060101 ADXB_DecodeHeaderAdx: ", "can't play AHX data by this handle");
            return -1;
        }
        adxb->bps = 8;
        adxb->blklen = adxb->nch * ADXB_AHX_FRMSMPL * sizeof(short);
        adxb->blknsmpl = ADXB_AHX_FRMSMPL;
        adxb->fmttype = ADXB_FORMAT_AHX;
        adxb->cof = 0;
        adxb->nloop = 0;
        adxb->lp_type = 0;
        adxb->lp_ins_nsmpl = 0;
        adxb->lp_spos = 0;
        adxb->lp_sofst = 0;
        adxb->lp_epos = 0;
        adxb->lp_eofst = 0;
        adxb->total_ndecsmpl = 0;
        if (ADX_DecodeInfoExVer(hdr, size, &ver, &flag) < 0) {
            return 0;
        }
        keys[0] = 0;
        if (adxb_get_key(adxb, ver, flag, adxb->total_nsmpl, &keys[1], &keys[2], &keys[3]) < 0) {
            return -1;
        }
        if (adxb_ahx_setextfunc != 0) {
            adxb_ahx_setextfunc(adxb->ahx, keys);
        }
    } else {
        if (ADX_DecodeInfoExVer(hdr, size, &ver, &flag) < 0) {
            return 0;
        }
        if (adxb_get_key(adxb, ver, flag, adxb->total_nsmpl, &k0, &km, &ka) < 0) {
            return -1;
        }
        ADXPD_SetExtPrm(adxb->xpd, k0, km, ka);
        if (ADX_DecodeInfoExADPCM2(hdr, size, &adxb->cof) < 0) {
            return 0;
        }
        if (ADX_DecodeInfoExIdly(hdr, size, dly1, dly2) < 0) {
            return 0;
        }
        ADXPD_SetCoef(adxb->xpd, adxb->sfreq, adxb->cof);
        ADXPD_SetDly(adxb->xpd, dly1, dly2);
        ADX_DecodeInfoExLoop(hdr, size, &adxb->lp_ins_nsmpl, &adxb->nloop, &adxb->lp_type, &adxb->lp_spos,
                             &adxb->lp_sofst, &adxb->lp_epos, &adxb->lp_eofst);
        ADX_DecodeInfoAinf(hdr, size, &adxb->ainf_len, adxb->dataid, &adxb->def_outvol, adxb->def_pan);
        adxb->fmttype = ADXB_FORMAT_ADX;
    }
    adxb->dp.nch = adxb->nch;
    adxb->dp.blksize = adxb->blklen;
    adxb->dp.blknsmpl = adxb->blknsmpl;
    adxb->dp.pcmbuf = adxb->pcmbuf;
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    adxb->curwpos = 0;
    return hdrlen;
}

void ADXB_ResetDefFmt(AdxbObj *adxb)
{
    adxb->def_fmttype = ADXB_FORMAT_ADX;
}

/* Takes headerless data as 48 kHz stereo of the default format. */
void ADXB_SetDefPrm(AdxbObj *adxb)
{
    adxb->hdcdflag = 1;
    adxb->sfreq = ADXB_DEF_SFREQ;
    adxb->nch = ADXB_DEF_NCH;
    adxb->bps = ADXB_DEF_BPS;
    adxb->total_nsmpl = ADXB_NSMPL_UNKNOWN;
    adxb->blklen = ADXB_BLKLEN_NONE;
    adxb->blknsmpl = ADXB_DEF_BLKSMPL;
    adxb->fmttype = adxb->def_fmttype;
    adxb->dp.nch = ADXB_DEF_NCH;
    adxb->dp.blksize = ADXB_BLKLEN_NONE;
    adxb->dp.blknsmpl = ADXB_DEF_BLKSMPL;
    adxb->dp.pcmbuf = adxb->pcmbuf;
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    adxb->curwpos = 0;
    adxb->cof = 0;
    adxb->nloop = 0;
    adxb->lp_type = 0;
    adxb->lp_ins_nsmpl = 0;
    adxb->lp_spos = 0;
    adxb->lp_sofst = 0;
    adxb->lp_epos = 0;
    adxb->lp_eofst = 0;
    adxb->total_ndecsmpl = 0;
}

/* Returns the header's length, 0 when more data is needed, or -1 when no reader knows it. */
int ADXB_DecodeHeader(AdxbObj *adxb, unsigned char *hdr, int size)
{
    if (SWAP16(*(unsigned short *)hdr) == ADX_MARK_HEADER) {
        return ADXB_DecodeHeaderAdx(adxb, hdr, size);
    }
    if (ADXB_CheckSpsd(hdr) != 0) {
        return ADXB_DecodeHeaderSpsd(adxb, hdr, size);
    }
    if (ADXB_CheckWav(hdr) != 0) {
        return ADXB_DecodeHeaderWav(adxb, hdr, size);
    }
    if (ADXB_CheckAiff(hdr) != 0) {
        return ADXB_DecodeHeaderAiff(adxb, hdr, size);
    }
    if (ADXB_CheckAu(hdr) != 0) {
        return ADXB_DecodeHeaderAu(adxb, hdr, size);
    }
    if (ADXB_CheckAc3(hdr) != 0) {
        return ADXB_DecodeHeaderAc3(adxb, hdr, size);
    }
    return -1;
}

void ADXB_EntryGetWrFunc(AdxbObj *adxb, AdxbGetWrFunc func, void *obj)
{
    adxb->getwrfunc = func;
    adxb->getwrobj = obj;
}

void ADXB_EntryAddWrFunc(AdxbObj *adxb, AdxbAddWrFunc func, void *obj)
{
    adxb->addwrfunc = func;
    adxb->addwrobj = obj;
}

short *ADXB_GetPcmBuf(AdxbObj *adxb)
{
    return adxb->pcmbuf;
}

int ADXB_GetFormat(AdxbObj *adxb)
{
    return adxb->fmttype;
}

int ADXB_GetSfreq(AdxbObj *adxb)
{
    return adxb->sfreq;
}

/* The channels of the output: a Pro Logic II encoder makes two of one. */
int ADXB_GetNumChan(AdxbObj *adxb)
{
    if (adxb->nch == 1 && adxb->pl2 != 0) {
        return 2;
    }
    return adxb->nch;
}

int ADXB_GetFmtBps(AdxbObj *adxb)
{
    return adxb->bps;
}

int ADXB_GetOutBps(AdxbObj *adxb)
{
    short fmttype = adxb->fmttype;

    if (fmttype == ADXB_FORMAT_ADX) {
        return 16;
    }
    if (fmttype == ADXB_FORMAT_SPSD) {
        if (adxb->cdctype == ADXB_PCM_4) {
            return 4;
        }
        if (adxb->cdctype == ADXB_PCM_8) {
            return 8;
        }
        return 16;
    }
    if (fmttype == ADXB_FORMAT_WAV) {
        if (adxb->cdctype == ADXB_PCM_4) {
            return 4;
        }
        return 16;
    }
    return 16;
}

int ADXB_GetBlkSmpl(AdxbObj *adxb)
{
    return adxb->blknsmpl;
}

int ADXB_GetBlkLen(AdxbObj *adxb)
{
    return adxb->blklen;
}

int ADXB_GetTotalNumSmpl(AdxbObj *adxb)
{
    return adxb->total_nsmpl;
}

int ADXB_GetCof(AdxbObj *adxb)
{
    return adxb->cof;
}

int ADXB_GetLpInsNsmpl(AdxbObj *adxb)
{
    return adxb->lp_ins_nsmpl;
}

int ADXB_GetNumLoop(AdxbObj *adxb)
{
    return adxb->nloop;
}

int ADXB_GetLpStartPos(AdxbObj *adxb)
{
    return adxb->lp_spos;
}

int ADXB_GetLpStartOfst(AdxbObj *adxb)
{
    int ofst = 0;

    if (adxb != 0) {
        ofst = adxb->lp_sofst;
    }
    return ofst;
}

int ADXB_GetLpEndPos(AdxbObj *adxb)
{
    return adxb->lp_epos;
}

int ADXB_GetLpEndOfst(AdxbObj *adxb)
{
    return adxb->lp_eofst;
}

int ADXB_GetAinfLen(AdxbObj *adxb)
{
    return adxb->ainf_len;
}

short ADXB_GetDefOutVol(AdxbObj *adxb)
{
    return adxb->def_outvol;
}

short ADXB_GetDefPan(AdxbObj *adxb, int ch)
{
    return adxb->def_pan[ch];
}

char *ADXB_GetDataId(AdxbObj *adxb)
{
    return adxb->dataid;
}

void ADXB_TakeSnapshot(AdxbObj *adxb)
{
    ADXPD_GetDly(adxb->xpd, adxb->dly1, adxb->dly2);
    ADXPD_GetExtPrm(adxb->xpd, &adxb->xp_key, &adxb->xp_km, &adxb->xp_ka);
}

void ADXB_RestoreSnapshot(AdxbObj *adxb)
{
    ADXPD_SetDly(adxb->xpd, adxb->dly1, adxb->dly2);
    ADXPD_SetExtPrm(adxb->xpd, adxb->xp_key, adxb->xp_km, adxb->xp_ka);
}

/* Makes the key of keyed files from the application's string: the first number, and the factor and the summand that lead
 * from one to the next. */
void ADXB_SetExtString(AdxbObj *adxb, const char *str)
{
    unsigned short k0;
    unsigned short km;
    unsigned short ka;

    SKG_GenerateKey(str, strlen(str), &k0, &km, &ka);
    adxb->k0 = k0;
    adxb->km = km;
    adxb->ka = ka;
}

void ADXB_SetDefExtString(const char *str)
{
    SKG_GenerateKey(str, strlen(str), &adxb_key0, &adxb_key1, &adxb_key2);
}

/* The key stream a header's flag asks for: made from the number of samples, from the caller's string, or none. */
int adxb_get_key(AdxbObj *adxb, unsigned char ver, unsigned char flag, int nsmpl,
                 unsigned short *k0, unsigned short *km, unsigned short *ka)
{
    char keystr[16];

    if (ver < ADX_VER_KEY) {
        *k0 = 0;
        *km = 0;
        *ka = 0;
    } else if (flag >= ADX_FLAG_NSMPL) {
        sprintf(keystr, "%08X", nsmpl);
        SKG_GenerateKey(keystr, 8, k0, km, ka);
    } else if (flag >= ADX_FLAG_KEYSTR) {
        if (adxb->k0 == 0 && adxb->km == 0 && adxb->ka == 0) {
            adxb->k0 = adxb_key0;
            adxb->km = adxb_key1;
            adxb->ka = adxb_key2;
        }
        *k0 = adxb->k0;
        *km = adxb->km;
        *ka = adxb->ka;
    } else {
        *k0 = 0;
        *km = 0;
        *ka = 0;
    }
    return 0;
}

int ADXB_GetStat(AdxbObj *adxb)
{
    return adxb->stat;
}

void ADXB_EntryData(AdxbObj *adxb, char *data, int len)
{
    if (adxb->fmttype == ADXB_FORMAT_ADX) {
        adxb->dp.ibuf = data;
        adxb->dp.niblk = len / adxb->blklen;
        adxb->dp.ndecsmpl = 0;
    } else {
        adxb->dp.ibuf = data;
        adxb->dp.niblk = len / (adxb->bps / 8 * adxb->nch);
        adxb->dp.ndecsmpl = 0;
    }
    adxb->ndecsmpl = 0;
    adxb->ndeclen = 0;
    adxb->rsv = 0;
    adxb->cb_ndeclen = 0;
}

void ADXB_Start(AdxbObj *adxb)
{
    if (adxb->stat == ADXB_STAT_STOP) {
        adxb->stat = ADXB_STAT_START;
    }
}

void ADXB_Stop(AdxbObj *adxb)
{
    if (adxb->pl2) {
        adxb_pl2_reset_func(adxb);
    }
    ADXPD_Stop(adxb->xpd);
    adxb->stat = ADXB_STAT_STOP;
}

void ADXB_Reset(AdxbObj *adxb)
{
    if (adxb->stat == ADXB_STAT_DECEND) {
        ADXPD_Reset(adxb->xpd);
        adxb->curwpos = 0;
        adxb->stat = ADXB_STAT_STOP;
    }
}

int ADXB_GetDecDtLen(AdxbObj *adxb)
{
    return adxb->ndeclen;
}

int ADXB_GetDecNumSmpl(AdxbObj *adxb)
{
    return adxb->ndecsmpl;
}

void ADXB_EntryDecFunc(AdxbObj *adxb, AdxbDecFunc func, void *obj)
{
    adxb->decfunc = func;
    adxb->decobj = obj;
}

AdxPdObj *ADXB_GetAdxpd(AdxbObj *adxb)
{
    return adxb->xpd;
}

void ADXB_EvokeExpandMono(AdxbObj *adxb, int nblk)
{
    AdxPdObj *xpd;
    AdxDecPara *dp;

    dp = &adxb->dp;
    xpd = adxb->xpd;
    ADXPD_EntryMono(xpd, (unsigned char *)dp->ibuf, nblk, dp->pcmbuf + dp->wpos, 0);
    ADXPD_Start(xpd);
}

void ADXB_EvokeExpandSte(AdxbObj *adxb, int nblk)
{
    short *obufl;
    AdxPdObj *xpd;
    AdxDecPara *dp;

    dp = &adxb->dp;
    xpd = adxb->xpd;
    obufl = dp->pcmbuf + dp->wpos;
    ADXPD_EntrySte(xpd, (unsigned char *)dp->ibuf, nblk * 2, obufl, obufl + dp->pcmbdist);
    ADXPD_Start(xpd);
}

/* Starts the decode of a mono stream that a Pro Logic II encoder makes stereo: it is decoded into the left channel, and
 * ADXB_ExecOneAdx makes the pair of it. */
void ADXB_EvokeExpandPl2(AdxbObj *adxb, int nblk)
{
    short *obufl;
    AdxPdObj *xpd;
    AdxDecPara *dp;

    dp = &adxb->dp;
    xpd = adxb->xpd;
    obufl = dp->pcmbuf + dp->wpos;
    ADXPD_EntryPl2(xpd, (unsigned char *)dp->ibuf, nblk, obufl, obufl + dp->pcmbdist);
    ADXPD_Start(xpd);
}

/* Starts the decode of as many blocks as the input holds, the output has room for and the stream still has: whole blocks, so up
 * to one block's samples may go past the end of the ring or of the stream. */
void ADXB_EvokeDecode(AdxbObj *adxb)
{
    AdxDecPara *dp = &adxb->dp;
    int nblk_in = dp->niblk / dp->nch;
    int bufsize = dp->pcmbsize;
    int blksmpl = dp->blknsmpl;
    int wpos;
    int lp_nsmpl;
    int nblk_lp;
    int nblk_buf;
    int npad;
    int nroom;
    int nsmpl_buf;
    int nblk;

    wpos = dp->wpos;
    lp_nsmpl = dp->lp_nsmpl;

    /* the blocks up to the end of the stream or loop, and up to the end of the ring, both rounded up; npad samples of the
     * stream's last block are behind its end */
    nblk_lp = (lp_nsmpl + blksmpl - 1) / blksmpl;
    nblk_buf = (bufsize - wpos + blksmpl - 1) / blksmpl;
    npad = blksmpl - (lp_nsmpl + blksmpl - 1) % blksmpl - 1;

    nroom = dp->nroom;
    nsmpl_buf = nblk_buf * blksmpl;

    /* the samples behind the end are thrown away: they need no room */
    if (nblk_lp < nblk_buf) {
        if (wpos + nsmpl_buf - npad < bufsize) {
            nblk_buf += 1;
        }
    }
    if (lp_nsmpl < nroom) {
        nroom += npad;
    }

    nblk = MIN(nroom / blksmpl, nblk_in);
    nblk = MIN(nblk_lp, nblk);
    nblk = MIN(nblk_buf, nblk);

    if (dp->nch == 2) {
        ADXB_EvokeExpandSte(adxb, nblk);
    } else if (adxb->pl2 != 0) {
        ADXB_EvokeExpandPl2(adxb, nblk);
    } else {
        ADXB_EvokeExpandMono(adxb, nblk);
    }
}

void memcpy2(short *dst, short *src, int count)
{
    while (count > 0) {
        *dst++ = *src++;
        count--;
    }
}

/* What was decoded past the end of the ring goes to its start. */
void ADXB_CopyExtraBufSte(short *pcmbuf, int bufsize, int bufdist, int nsmpl)
{
    memcpy2(pcmbuf, pcmbuf + bufsize, nsmpl);
    memcpy2(pcmbuf + bufdist, pcmbuf + (bufdist + bufsize), nsmpl);
}

void ADXB_CopyExtraBufMono(short *pcmbuf, int bufsize, int bufdist, int nsmpl)
{
    memcpy2(pcmbuf, pcmbuf + bufsize, nsmpl);
}

/* Counts what the finished run decoded, without the samples past the stream's end, and wraps the ring. */
void ADXB_EndDecode(AdxbObj *adxb)
{
    AdxDecPara *dp = &adxb->dp;
    int blksmpl = dp->blknsmpl;
    int nch;
    int lp_end = dp->lp_nsmpl + blksmpl - 1;
    int npad;
    int nblk_lp;
    int nblk;
    int nsmpl;
    int wpos;
    int bufsize = adxb->pcmbsize;
    int bufdist;
    int blksize;
    short *pcmbuf;

    pcmbuf = dp->pcmbuf;
    bufdist = adxb->pcmbdist;
    blksize = dp->blksize;
    nblk_lp = lp_end / blksmpl;
    npad = blksmpl - lp_end % blksmpl - 1;
    wpos = dp->wpos;
    nblk = ADXPD_GetNumBlk(adxb->xpd);
    nch = dp->nch;
    nsmpl = nblk * blksmpl / nch;
    nsmpl = (nblk < nblk_lp * nch) ? nsmpl : nsmpl - npad;
    wpos += nsmpl;
    adxb->ndeclen = nblk * blksize;
    adxb->ndecsmpl = nsmpl;
    if (wpos >= bufsize) {
        wpos -= bufsize;
        if (dp->nch == 2 || adxb->pl2 != 0) {
            ADXB_CopyExtraBufSte(pcmbuf, bufsize, bufdist, wpos);
        } else {
            ADXB_CopyExtraBufMono(pcmbuf, bufsize, bufdist, wpos);
        }
    }
}

void ADXB_ExecOneAdx(AdxbObj *adxb)
{
    AdxPdObj *xpd;
    int i;

    if (adxb->stat == ADXB_STAT_START) {
        if (ADXPD_GetStat(adxb->xpd) == ADXPD_STAT_STOP) {
            adxb->getwrfunc(adxb->getwrobj, &adxb->dp.wpos, &adxb->dp.nroom, &adxb->dp.lp_nsmpl);
            ADXB_EvokeDecode(adxb);
            adxb->stat = ADXB_STAT_DECODE;
        }
    }
    if (adxb->stat == ADXB_STAT_DECODE) {
        ADXPD_ExecHndl(adxb->xpd);
        if (ADXPD_GetStat(adxb->xpd) == ADXPD_STAT_DECEND) {
            if (adxb->pl2 != 0) {
                xpd = adxb->xpd;
                ADXCRS_Lock();
                for (i = 0; i < xpd->ndecblk * ADX_BLK_SMPL; i++) {
                    adxb_pl2_exec_func(adxb, xpd->xprm.obuf_l[i], &xpd->xprm.obuf_l[i], &xpd->xprm.obuf_r[i]);
                }
                ADXCRS_Unlock();
            }
            ADXB_EndDecode(adxb);
            ADXPD_Reset(adxb->xpd);
            adxb->addwrfunc(adxb->addwrobj, adxb->ndeclen, adxb->ndecsmpl);
            adxb->stat = ADXB_STAT_DECEND;
        }
    }
}

void ADXB_ExecHndl(AdxbObj *adxb)
{
    if (adxb->fmttype == ADXB_FORMAT_ADX) {
        ADXB_ExecOneAdx(adxb);
    } else if (adxb->fmttype == ADXB_FORMAT_AHX) {
        ADXB_ExecOneAhx(adxb);
    } else if (adxb->fmttype == ADXB_FORMAT_SPSD) {
        ADXB_ExecOneSpsd(adxb);
    } else if (adxb->fmttype == ADXB_FORMAT_AIFF) {
        ADXB_ExecOneAiff(adxb);
    } else if (adxb->fmttype == ADXB_FORMAT_AU) {
        ADXB_ExecOneAu(adxb);
    } else if (adxb->fmttype == ADXB_FORMAT_WAV) {
        ADXB_ExecOneWav(adxb);
    } else if (adxb->fmttype == ADXB_FORMAT_AC3) {
        ADXB_ExecOneAc3(adxb);
    }
    if (adxb->decfunc != 0) {
        adxb_dec_cb_proc(adxb);
    }
}

/* Tells the application's function how much was decoded: the input bytes since the last call, and the bytes of 16-bit samples of
 * the last decode step. It is called in every server pass, also when no step has ended: then with 0 input bytes. The addition is
 * for a count that has wrapped. */
void adxb_dec_cb_proc(AdxbObj *adxb)
{
    int nsmpl = adxb->ndecsmpl;
    int nbyte = adxb->ndeclen - adxb->cb_ndeclen;

    if (nbyte < 0) {
        nbyte += 0x7fffffff;
    }
    adxb->decfunc(adxb->decobj, nbyte, nsmpl * adxb->nch * 2);
    adxb->cb_ndeclen = adxb->ndeclen;
}

void ADXB_ExecServer(void)
{
    AdxbObj *adxb = adxb_obj;
    int i;

    for (i = 0; i < ADXB_MAX_OBJ; i++, adxb++) {
        if (adxb->used == 1) {
            ADXB_ExecHndl(adxb);
        }
    }
}
