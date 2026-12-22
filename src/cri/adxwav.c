/* CRI ADXB WAV reader: plays PCM from a RIFF WAVE file through an ADXB decoder handle. */
#include "dw4/cri/adxbpcm.h"
#include <string.h>

#define RIFF_CHUNK_HDR 8    /* a chunk's name and length, before its body */
#define WAVE_FORMAT_PCM 1

/* The chunk names the header scan looks for. */
static char *wav_fmt_chunk = "fmt ";
static char *wav_data_chunk = "data";

/* The "fmt " chunk body (CRI's tWAVEFORMATEX) */
typedef struct tWAVEFORMATEX {
    short wFormatTag;
    short nChannels;
    int nSamplesPerSec;
    int nAvgBytesPerSec;
    short nBlockAlign;
    short wBitsPerSample;
    short cbSize;
} WAVEFORMATEX;

/* Finds the "fmt " and "data" chunks, reads the format fields into ADX_DecodeInfo's form, and turns 8-bit and
 * 4-bit declarations into the sample formats the decode steps take. */
int ADX_DecodeInfoWav(unsigned char *buf, int len, short *hdrlen, signed char *hdrtype, signed char *fmtbps,
                    signed char *blklen, signed char *nch, int *sfreq, int *nsmpl, int *blksmpl, short *pcmfmt)
{
    int i;
    WAVEFORMATEX *fmt;
    int size;

    for (i = 0; i < len; i++) {
        if (memcmp(buf + i, wav_fmt_chunk, 4) == 0) {
            break;
        }
    }
    if (i == len) {
        return -1;
    }
    if (i & 3) {
        return -1;
    }
    fmt = (WAVEFORMATEX *)(buf + i + RIFF_CHUNK_HDR);
    if (fmt->wFormatTag > WAVE_FORMAT_PCM) {
        return -1;
    }
    for (i = 0; i < len; i++) {
        if (memcmp(buf + i, wav_data_chunk, 4) == 0) {
            break;
        }
    }
    if (i == len) {
        return -1;
    }
    *hdrlen = i + RIFF_CHUNK_HDR;
    size = *(int *)(buf + i + 4);
    *hdrtype = -1;
    *sfreq = fmt->nSamplesPerSec;
    *nch = fmt->nChannels;
    *fmtbps = fmt->wBitsPerSample;
    *blklen = fmt->nBlockAlign;
    *nsmpl = size / *blklen;
    *blksmpl = 1;
    if (*fmtbps == 16) {
        *pcmfmt = ADXB_PCM_16;
    } else if (*fmtbps == 8) {
        *pcmfmt = ADXB_PCM_8;
    } else if (*fmtbps == 4) {
        *blklen = *nch * 2;
        *blksmpl = 4;
        *nsmpl = size / 2 / *nch;
        *fmtbps = 16;
        *pcmfmt = ADXB_PCM_4;
    }
    if (*fmtbps == 0) {
        return -1;
    }
    if (*blklen == 0) {
        return -1;
    }
    if (*nch != 1 && *nch != 2) {
        return -1;
    }
    if (*sfreq == 0) {
        return -1;
    }
    return 0;
}

int ADXB_DecodeHeaderWav(AdxbObj *adxb, unsigned char *hdr, int size)
{
    short hdrlen;

    adxb->hdcdflag = 1;
    if (ADX_DecodeInfoWav(hdr, size, &hdrlen, &adxb->code, &adxb->bps, &adxb->blklen, &adxb->nch,
                        &adxb->sfreq, &adxb->total_nsmpl, &adxb->blknsmpl, &adxb->cdctype) < 0) {
        return 0;
    }
    adxb->lp_eofst = 0;
    adxb->lp_epos = 0;
    adxb->lp_sofst = 0;
    adxb->lp_spos = 0;
    adxb->cof = 0;
    adxb->lp_ins_nsmpl = 0;
    adxb->lp_type = 0;
    adxb->nloop = 0;
    adxb->dp.nch = adxb->nch;
    adxb->dp.blksize = adxb->blklen;
    adxb->dp.blknsmpl = adxb->blknsmpl;
    adxb->curwpos = 0;
    adxb->dp.pcmbuf = adxb->pcmbuf;
    adxb->total_ndecsmpl = 0;
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    adxb->fmttype = ADXB_FORMAT_WAV;
    return hdrlen;
}

void ADXB_ExecOneWav16(AdxbObj *adxb)
{
    AdxDecPara *dp;
    short *in;
    short *out_l;
    short *out_r;
    int nsmpl;
    int i;

    dp = &adxb->dp;
    in = (short *)dp->ibuf;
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
                    out_l[i] = in[i * 2];
                    out_r[i] = in[i * 2 + 1];
                }
            } else {
                for (i = 0; i < nsmpl; i++) {
                    out_l[i] = in[i];
                }
            }
            adxb->stat = ADXB_STAT_DECODE;
            adxb->ndecsmpl = nsmpl;
            adxb->ndeclen = nsmpl * adxb->nch * 2;
        }
    }
    adxb_pcm_end_step(adxb);
}

void ADXB_ExecOneWav8(AdxbObj *adxb)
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
                    out_l[i] = (in[i * 2] - 128) << 8;
                    out_r[i] = (in[i * 2 + 1] - 128) << 8;
                }
            } else {
                for (i = 0; i < nsmpl; i++) {
                    out_l[i] = (in[i] - 128) << 8;
                }
            }
            adxb->stat = ADXB_STAT_DECODE;
            adxb->ndecsmpl = nsmpl;
            adxb->ndeclen = nsmpl * adxb->nch;
        }
    }
    adxb_pcm_end_step(adxb);
}

/* 16-bit samples whose two bytes per channel are interleaved: low left, low right, high left, high right. */
void ADXB_ExecOneWav4(AdxbObj *adxb)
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
                    out_l[i] = in[i * 4] | (in[i * 4 + 2] << 8);
                    out_r[i] = in[i * 4 + 1] | (in[i * 4 + 3] << 8);
                }
            } else {
                for (i = 0; i < nsmpl; i++) {
                    out_l[i] = in[i * 2] | (in[i * 2 + 1] << 8);
                }
            }
            adxb->stat = ADXB_STAT_DECODE;
            adxb->ndecsmpl = nsmpl;
            adxb->ndeclen = nsmpl * adxb->nch * 2;
        }
    }
    adxb_pcm_end_step(adxb);
}

int ADXB_CheckWav(unsigned char *hdr)
{
    if (memcmp(hdr, "RIFF", 4) == 0 && memcmp(hdr + 8, "WAVE", 4) == 0) {
        return 1;
    }
    return 0;
}

void ADXB_ExecOneWav(AdxbObj *obj)
{
    if (obj->cdctype == ADXB_PCM_4) {
        ADXB_ExecOneWav4(obj);
    } else if (obj->cdctype == ADXB_PCM_8) {
        ADXB_ExecOneWav8(obj);
    } else if (obj->cdctype == ADXB_PCM_16) {
        ADXB_ExecOneWav16(obj);
    }
}
