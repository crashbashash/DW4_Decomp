/* CRI ADXB AIFF reader: plays big-endian PCM from an AIFF ("FORM" ... "AIFF") file through an ADXB decoder
 * handle. The samples reach the output as they are, the 8-bit ones scaled to 16 bits. */
#include "dw4/cri/adxbpcm.h"
#include <string.h>

/* The exponent at which the upper 16 bits of an 80-bit float are its whole value. */
#define AIFF_EXP_INT16 0x400E

/* AIFF chunk ids read as little-endian words */
enum AiffChunk {
    AIFF_FORM = 0x4D524F46,
    AIFF_AIFF = 0x46464941,
    AIFF_COMM = 0x4D4D4F43,
    AIFF_SSND = 0x444E5353
};

/* matching construct: SWAP32 of a chunk length; natural: 96 words differ */
#define SWAP32_LEN(x) \
    ((((x) >> 24) & 0xFF) | (((x) >> 8) & 0xFF00) | (((x) << 8) & 0xFF0000) | ((unsigned int)(x) << 24))

/* Walks the chunks: COMM gives the channel count, sample count, bit depth and the 80-bit sample rate, SSND the
 * start of the samples. */
unsigned char *AIFF_GetInfo(unsigned char *buf, int *sfreq, int *nch, int *bits, int *nsmpl)
{
    unsigned char *cur = buf;
    unsigned char *end;
    unsigned char *data;
    unsigned int id = GET32(cur);
    int size;
    int type;
    unsigned short half;
    unsigned int ofst;
    unsigned short exp;
    unsigned short mant;
    int nframe;
    int have_ssnd;
    int have_comm;

    cur += 4;
    size = GET32(cur);
    size = SWAP32_LEN(size);
    cur += 4;
    type = GET32(cur);
    cur += 4;
    data = 0;
    have_ssnd = 0;
    have_comm = 0;
    if (id != AIFF_FORM) {
        return 0;
    }
    if (type != AIFF_AIFF) {
        return 0;
    }
    end = cur + size - 4;
    while (cur < end) {
        id = GET32(cur);
        cur += 4;
        size = GET32(cur);
        size = SWAP32_LEN(size);
        cur += 4;
        switch (id) {
        case AIFF_COMM:
            if (!have_comm) {
                if (size < 18) {
                    return 0;
                }
                have_comm = 1;
                half = GET16(cur);
                cur += 2;
                *nch = SWAP16(half);
                nframe = GET32(cur);
                cur += 4;
                *nsmpl = SWAP32(nframe);
                half = GET16(cur);
                cur += 2;
                *bits = SWAP16(half);
                /* the rate is an 80-bit float; its upper 16 bits hold any rate below 65536 */
                exp = GET16(cur);
                cur += 2;
                mant = GET16(cur);
                cur += 8;
                *sfreq = (unsigned short)SWAP16(mant) >> (AIFF_EXP_INT16 - (unsigned short)SWAP16(exp));
                if (have_ssnd) {
                    return data;
                }
            }
            break;
        case AIFF_SSND:
            if (!have_ssnd) {
                have_ssnd = 1;
                ofst = GET32(cur);
                cur += 4;
                ofst = SWAP32(ofst);
                data = cur + ofst;
                if (have_comm) {
                    return data;
                }
            }
            break;
        default:
            cur += (size + 1) & ~1;
            break;
        }
    }
    return data;
}

int ADXB_CheckAiff(unsigned char *hdr)
{
    if (memcmp(hdr, "FORM", 4) == 0 && memcmp(hdr + 8, "AIFF", 4) == 0) {
        return 1;
    }
    return 0;
}

/* Header fields in ADX_DecodeInfo's form; the header is at least 4096 bytes. */
int ADX_DecodeInfoAiff(unsigned char *buf, int len, short *hdrlen, signed char *hdrtype, signed char *fmtbps,
                       signed char *blklen, signed char *nch, int *sfreq, int *nsmpl, int *blksmpl)
{
    int freq;
    int ch;
    int bits;
    int smpl;
    unsigned char *data;

    if (len < 4096) {
        *hdrlen = 0;
        return -1;
    }
    data = AIFF_GetInfo(buf, &freq, &ch, &bits, &smpl);
    if (data == 0) {
        return -1;
    }
    *hdrlen = data - buf;
    if (*hdrlen <= 0) {
        return -1;
    }
    *sfreq = freq;
    *nch = ch;
    *fmtbps = bits;
    *nsmpl = smpl;
    *hdrtype = -1;
    *blklen = *nch * *fmtbps / 8;
    *blksmpl = 1;
    return 0;
}

int ADXB_DecodeHeaderAiff(AdxbObj *adxb, unsigned char *hdr, int size)
{
    short hdrlen;

    adxb->hdcdflag = 1;
    if (ADX_DecodeInfoAiff(hdr, size, &hdrlen, &adxb->code, &adxb->bps, &adxb->blklen, &adxb->nch,
                           &adxb->sfreq, &adxb->total_nsmpl, &adxb->blknsmpl) < 0) {
        return 0;
    }
    adxb->lp_eofst = 0;
    adxb->lp_epos = 0;
    adxb->lp_sofst = 0;
    adxb->lp_spos = 0;
    adxb->lp_ins_nsmpl = 0;
    adxb->cof = 0;
    adxb->lp_type = 0;
    adxb->nloop = 0;
    adxb->dp.nch = adxb->nch;
    adxb->dp.blksize = adxb->blklen;
    adxb->dp.pcmbuf = adxb->pcmbuf;
    adxb->fmttype = ADXB_FORMAT_AIFF;
    adxb->dp.blknsmpl = adxb->blknsmpl;
    adxb->curwpos = 0;
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->total_ndecsmpl = 0;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    if (adxb->bps == 8) {
        adxb->cdctype = ADXB_PCM_8;
    } else {
        adxb->cdctype = ADXB_PCM_16;
    }
    return hdrlen;
}

/* 16-bit samples, byte-swapped from big-endian. */
void ADXB_ExecOneAiff16(AdxbObj *adxb)
{
    AdxDecPara *dp;
    unsigned short *in;
    short *out_l;
    short *out_r;
    unsigned int sample;
    int nsmpl;
    int i;

    dp = &adxb->dp;
    in = (unsigned short *)dp->ibuf;
    if (adxb->stat == ADXB_STAT_START) {
        if (ADXPD_GetStat(adxb->xpd) == ADXPD_STAT_STOP) {
            adxb->getwrfunc(adxb->getwrobj, &dp->wpos, &dp->nroom, &dp->lp_nsmpl);
            nsmpl = dp->pcmbsize - dp->wpos;
            nsmpl = MIN(dp->nroom, nsmpl);
            nsmpl = MIN(dp->niblk, nsmpl);
            out_l = dp->pcmbuf + dp->wpos;
            if (adxb->nch == 2) {
                out_r = dp->pcmbuf + (dp->pcmbdist + dp->wpos);
                for (i = 0; i < nsmpl; i++) {
                    sample = in[i * 2];
                    out_l[i] = (sample >> 8) | (sample << 8);
                    sample = in[i * 2 + 1];
                    out_r[i] = (sample >> 8) | (sample << 8);
                }
            } else {
                for (i = 0; i < nsmpl; i++) {
                    sample = in[i];
                    out_l[i] = (sample >> 8) | (sample << 8);
                }
            }
            adxb->stat = ADXB_STAT_DECODE;
            adxb->ndecsmpl = nsmpl;
            adxb->ndeclen = nsmpl * adxb->nch * 2;
        }
    }
    adxb_pcm_end_step(adxb);
}

void ADXB_ExecOneAiff8(AdxbObj *adxb)
{
    AdxDecPara *dp;
    unsigned char *in;
    short *out_l;
    short *out_r;
    int nsmpl;
    int i;

    dp = &adxb->dp;
    in = (unsigned char *)dp->ibuf;
    if (adxb->stat == ADXB_STAT_START) {
        if (ADXPD_GetStat(adxb->xpd) == ADXPD_STAT_STOP) {
            adxb->getwrfunc(adxb->getwrobj, &dp->wpos, &dp->nroom, &dp->lp_nsmpl);
            nsmpl = dp->pcmbsize - dp->wpos;
            nsmpl = MIN(dp->nroom, nsmpl);
            nsmpl = MIN(dp->niblk, nsmpl);
            out_l = dp->pcmbuf + dp->wpos;
            if (adxb->nch == 2) {
                out_r = dp->pcmbuf + (dp->pcmbdist + dp->wpos);
                for (i = 0; i < nsmpl; i++) {
                    out_l[i] = in[i * 2] << 8;
                    out_r[i] = in[i * 2 + 1] << 8;
                }
            } else {
                for (i = 0; i < nsmpl; i++) {
                    out_l[i] = in[i] << 8;
                }
            }
            adxb->stat = ADXB_STAT_DECODE;
            adxb->ndecsmpl = nsmpl;
            adxb->ndeclen = nsmpl * adxb->nch;
        }
    }
    adxb_pcm_end_step(adxb);
}

void ADXB_ExecOneAiff(AdxbObj *adxb)
{
    if (adxb->cdctype == ADXB_PCM_8) {
        ADXB_ExecOneAiff8(adxb);
        return;
    }
    ADXB_ExecOneAiff16(adxb);
}
