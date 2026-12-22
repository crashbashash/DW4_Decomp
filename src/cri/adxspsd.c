/* CRI ADXB SPSD reader: plays raw PCM from an SPSD header through an ADXB decoder handle. */
#include "dw4/cri/adxbpcm.h"
#include <string.h>

/* The codecs of an SPSD header; both 4-bit ones are Yamaha's ADPCM. */
enum SpsdCodec {
    SPSD_CODEC_PCM_16 = 0,
    SPSD_CODEC_PCM_8 = 1,
    SPSD_CODEC_ADPCM = 2,
    SPSD_CODEC_ADPCM_LONG = 3
};

typedef struct AdxbSpsdHeader {
    char id[4];                 /* "SPSD" */
    char rsv4[3];
    unsigned char hdr_units;    /* the header's size / 16 */
    unsigned char codec;
    unsigned char chmask;       /* the low two bits: channels, less one */
    char rsv10[2];
    int data_size;
    char rsv16[26];
    unsigned short sfreq;
} AdxbSpsdHeader;

/* Header fields in ADX_DecodeInfo's form, plus the sample format. Only pcm_fmt keeps what the switch finds: the rest is
 * overwritten behind it with the values of 16-bit samples. */
int ADX_DecodeInfoSpsd(AdxbSpsdHeader *hdr, int size, short *hdrlen, signed char *type, signed char *bits,
                     signed char *blklen, signed char *nch, int *sfreq, int *nsmpl, int *blksmpl,
                     short *pcm_fmt)
{
    *hdrlen = hdr->hdr_units << 4;
    *nch = (hdr->chmask & 3) + 1;
    *sfreq = hdr->sfreq;
    switch (hdr->codec) {
    case SPSD_CODEC_PCM_16:
        *bits = 16;
        *blklen = *nch * 2;
        *blksmpl = 1;
        *pcm_fmt = ADXB_PCM_16;
        *nsmpl = hdr->data_size / 2;
        break;
    case SPSD_CODEC_PCM_8:
        *bits = 8;
        {
            int ch = *nch;  /* matching construct: its own variable; natural: 1 word differs */

            *blklen = ch;
        }
        *blksmpl = 1;
        *pcm_fmt = ADXB_PCM_8;
        *nsmpl = hdr->data_size;
        break;
    case SPSD_CODEC_ADPCM:
    case SPSD_CODEC_ADPCM_LONG:
        *bits = 4;
        {
            int ch = *nch;  /* matching construct: its own variable; natural: 1 word differs */

            *blklen = ch;
        }
        *blksmpl = 2;
        *pcm_fmt = ADXB_PCM_4;
        *nsmpl = hdr->data_size * 2;
        break;
    }
    /* whatever the codec said, the samples are taken as 16 bits */
    *blklen = 2;
    *blksmpl = 1;
    *nsmpl = hdr->data_size / 2;
    *bits = 16;
    *type = -1;
    return 0;
}

int ADXB_DecodeHeaderSpsd(AdxbObj *adxb, unsigned char *hdr, int size)
{
    short hdrlen;

    adxb->hdcdflag = 1;
    /* the header is read through its layout */
    if (ADX_DecodeInfoSpsd((AdxbSpsdHeader *)hdr, size, &hdrlen, &adxb->code, &adxb->bps, &adxb->blklen,
                           &adxb->nch, &adxb->sfreq, &adxb->total_nsmpl, &adxb->blknsmpl, &adxb->cdctype) < 0) {
        return 0;
    }
    adxb->cof = 0;
    adxb->lp_type = 0;
    adxb->lp_eofst = 0;
    adxb->lp_epos = 0;
    adxb->lp_sofst = 0;
    adxb->lp_spos = 0;
    adxb->nloop = 0;
    adxb->lp_ins_nsmpl = 0;
    adxb->dp.nch = adxb->nch;
    adxb->dp.blksize = adxb->blklen;
    adxb->dp.blknsmpl = adxb->blknsmpl;
    adxb->fmttype = ADXB_FORMAT_SPSD;
    adxb->dp.pcmbuf = adxb->pcmbuf;
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->total_ndecsmpl = 0;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    adxb->curwpos = 0;
    return hdrlen;
}

void ADXB_ExecOneSpsd(AdxbObj *adxb)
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

int ADXB_CheckSpsd(unsigned char *hdr)
{
    return memcmp(hdr, "SPSD", 4) == 0;
}
