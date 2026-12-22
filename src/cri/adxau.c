/* CRI ADXB AU reader: plays PCM from a Sun/NeXT audio (".snd") file through an ADXB decoder handle: 16-bit,
 * 8-bit scaled to 16 bits, or 8-bit u-law expanded through a table. */
#include "dw4/cri/adxbpcm.h"
#include <string.h>

/* The two spellings of the file id, ".sd" and ".snd", read as little-endian words. */
#define AU_ID_SD 0x0064732E
#define AU_ID_SND 0x646E732E

#define AU_NSMPL_UNKNOWN 0x7FFF0000

/* AU header encodings */
enum AuEncoding {
    AU_ENC_ULAW_8 = 1,
    AU_ENC_LINEAR_8 = 2,
    AU_ENC_LINEAR_16 = 3
};

/* The sample of each byte of ITU-T G.711 mu-law. */
static short adxb_ulaw_tbl[256] = {
    -32124, -31100, -30076, -29052, -28028, -27004, -25980, -24956,
    -23932, -22908, -21884, -20860, -19836, -18812, -17788, -16764,
    -15996, -15484, -14972, -14460, -13948, -13436, -12924, -12412,
    -11900, -11388, -10876, -10364, -9852, -9340, -8828, -8316,
    -7932, -7676, -7420, -7164, -6908, -6652, -6396, -6140,
    -5884, -5628, -5372, -5116, -4860, -4604, -4348, -4092,
    -3900, -3772, -3644, -3516, -3388, -3260, -3132, -3004,
    -2876, -2748, -2620, -2492, -2364, -2236, -2108, -1980,
    -1884, -1820, -1756, -1692, -1628, -1564, -1500, -1436,
    -1372, -1308, -1244, -1180, -1116, -1052, -988, -924,
    -876, -844, -812, -780, -748, -716, -684, -652,
    -620, -588, -556, -524, -492, -460, -428, -396,
    -372, -356, -340, -324, -308, -292, -276, -260,
    -244, -228, -212, -196, -180, -164, -148, -132,
    -120, -112, -104, -96, -88, -80, -72, -64,
    -56, -48, -40, -32, -24, -16, -8, 0,
    32124, 31100, 30076, 29052, 28028, 27004, 25980, 24956,
    23932, 22908, 21884, 20860, 19836, 18812, 17788, 16764,
    15996, 15484, 14972, 14460, 13948, 13436, 12924, 12412,
    11900, 11388, 10876, 10364, 9852, 9340, 8828, 8316,
    7932, 7676, 7420, 7164, 6908, 6652, 6396, 6140,
    5884, 5628, 5372, 5116, 4860, 4604, 4348, 4092,
    3900, 3772, 3644, 3516, 3388, 3260, 3132, 3004,
    2876, 2748, 2620, 2492, 2364, 2236, 2108, 1980,
    1884, 1820, 1756, 1692, 1628, 1564, 1500, 1436,
    1372, 1308, 1244, 1180, 1116, 1052, 988, 924,
    876, 844, 812, 780, 748, 716, 684, 652,
    620, 588, 556, 524, 492, 460, 428, 396,
    372, 356, 340, 324, 308, 292, 276, 260,
    244, 228, 212, 196, 180, 164, 148, 132,
    120, 112, 104, 96, 88, 80, 72, 64,
    56, 48, 40, 32, 24, 16, 8, 0,
};

/* Reads the big-endian header words, sets the sample format and returns the start of the sample data. */
unsigned char *AU_GetInfo(unsigned char *buf, int len, int *sfreq, int *nch, int *bits, int *nsmpl, int *fmt)
{
    unsigned char *cur = buf;
    unsigned int id = GET32(cur);
    unsigned int ofst;
    unsigned int size;
    unsigned int enc;
    int be_nch;
    int ch;

    cur += 4;
    if (id != AU_ID_SD && id != AU_ID_SND) {
        return 0;
    }
    ofst = GET32(cur);
    ofst = SWAP32(ofst);
    cur += 4;
    if (len < (int)ofst) {
        return 0;
    }
    size = GET32(cur);
    size = SWAP32(size);
    cur += 4;
    enc = GET32(cur);
    enc = SWAP32(enc);
    cur += 4;
    switch (enc) {
    case AU_ENC_ULAW_8:
        *fmt = ADXB_PCM_ULAW;
        *bits = 8;
        break;
    case AU_ENC_LINEAR_8:
        *fmt = ADXB_PCM_8;
        *bits = 8;
        break;
    case AU_ENC_LINEAR_16:
        *fmt = ADXB_PCM_16;
        *bits = 16;
        break;
    default:
        return 0;
    }
    *sfreq = GET32(cur);
    cur += 4;
    *sfreq = SWAP32(*sfreq);
    be_nch = GET32(cur);
    cur += 4;
    ch = SWAP32(be_nch);
    *nch = ch;
    if (*fmt == ADXB_PCM_ULAW) {
        *nsmpl = (int)size / ch;
    } else if (*fmt == ADXB_PCM_8) {
        *nsmpl = (int)size / ch;
    } else if (*fmt == ADXB_PCM_16) {
        *nsmpl = (int)size / (int)sizeof(short) / ch;
    } else {
        *nsmpl = AU_NSMPL_UNKNOWN;
    }
    return buf + ofst;
}

int ADXB_CheckAu(unsigned char *hdr)
{
    if (memcmp(hdr, ".snd", 4) == 0 || memcmp(hdr, ".sd", 4) == 0) {
        return 1;
    }
    return 0;
}

/* Header fields in ADX_DecodeInfo's form, plus the sample format. */
int ADX_DecodeInfoAu(unsigned char *buf, int len, short *hdrlen, signed char *hdrtype, signed char *fmtbps,
                     signed char *blklen, signed char *nch, int *sfreq, int *nsmpl, int *blksmpl, int *fmt)
{
    int freq;
    int ch;
    int bits;
    int smpl;
    unsigned char *data;

    if (len < 8) {
        *hdrlen = 0;
        return -1;
    }
    data = AU_GetInfo(buf, len, &freq, &ch, &bits, &smpl, fmt);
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

int ADXB_DecodeHeaderAu(AdxbObj *adxb, unsigned char *hdr, int size)
{
    short hdrlen;
    int fmt;

    adxb->hdcdflag = 1;
    if (ADX_DecodeInfoAu(hdr, size, &hdrlen, &adxb->code, &adxb->bps, &adxb->blklen, &adxb->nch,
                         &adxb->sfreq, &adxb->total_nsmpl, &adxb->blknsmpl, &fmt) < 0) {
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
    adxb->fmttype = ADXB_FORMAT_AU;
    adxb->dp.blknsmpl = adxb->blknsmpl;
    adxb->curwpos = 0;
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->total_ndecsmpl = 0;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    adxb->cdctype = fmt;
    return hdrlen;
}

void ADXB_ExecOneAu16(AdxbObj *adxb)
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

void ADXB_ExecOneAu8(AdxbObj *adxb)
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

void ADXB_ExecOneAuUlaw(AdxbObj *adxb)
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
                    out_l[i] = adxb_ulaw_tbl[in[i * 2]];
                    out_r[i] = adxb_ulaw_tbl[in[i * 2 + 1]];
                }
            } else {
                for (i = 0; i < nsmpl; i++) {
                    out_l[i] = adxb_ulaw_tbl[in[i]];
                }
            }
            adxb->stat = ADXB_STAT_DECODE;
            adxb->ndecsmpl = nsmpl;
            adxb->ndeclen = nsmpl * adxb->nch;
        }
    }
    adxb_pcm_end_step(adxb);
}

void ADXB_ExecOneAu(AdxbObj *adxb)
{
    if (adxb->cdctype == ADXB_PCM_ULAW) {
        ADXB_ExecOneAuUlaw(adxb);
    } else if (adxb->cdctype == ADXB_PCM_8) {
        ADXB_ExecOneAu8(adxb);
    } else {
        ADXB_ExecOneAu16(adxb);
    }
}
