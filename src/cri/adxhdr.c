/* CRI ADXHDR: reads a whole ADX header into one structure and writes a plain one; ADXT_GetHdrInfo is how a game
 * asks. */
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxdcd.h"
#include <string.h>
#include "dw4/cri/adxerrs.h"

#define ADXHDR_BASE_LEN 16      /* the fixed fields after the header's length */
#define ADXHDR_IDLY_LEN 12      /* what version 4 has after them: the initial samples */
#define ADXHDR_EXT_LEN 4        /* the loop count */
#define ADXHDR_LOOP_LEN 20      /* one loop record */
#define ADXHDR_PLY_LEN 12       /* one channel's playback record */
#define ADXHDR_CRI_LEN 6        /* the copyright "(c)CRI" that ends the header */
#define ADXHDR_NO_LOOP_LEN 10   /* the zeros between the fixed fields and the copyright of a plain header */
#define ADXHDR_MIN_LEN 36       /* a header with the fixed fields only */
#define ADXHDR_VER_AHX 6

/* What ADX_DecodeHeader and ADX_EncodeHeader return, 0 for success. */
#define ADXHDR_ERR_SHORT (-1)   /* too few bytes for the mark or for any header */
#define ADXHDR_ERR_LEN (-2)     /* fewer bytes than the header's length asks for */
#define ADXHDR_ERR_MARK (-4)    /* not an ADX header */

/* CRI's ADXLOOPPRM: one loop record of the header. */
typedef struct AdxLoopPrm {
    short no;
    short type;
    int spos;
    int sofst;
    int epos;
    int eofst;
} AdxLoopPrm;

/* CRI's ADXPLYPRM: one channel's playback record; each value is valid only when its flag is set. */
typedef struct AdxPlyPrm {
    short volflg;
    short vol;
    signed char dslvflg;
    signed char dslv;       /* direct level */
    signed char fxchflg;
    signed char fxch;       /* effect channel */
    signed char fxlvflg;
    signed char fxlv;       /* effect level */
    signed char panflg;
    signed char pan;
} AdxPlyPrm;

/* CRI's ADXHDR: the decoded ADX header. */
typedef struct AdxHdr {
    signed char code;
    signed char blksize;
    signed char bps;
    signed char nch;
    int sfreq;
    int total_nsmpl;
    short cof;
    short nloop;
    AdxLoopPrm loopprm[1];
    AdxPlyPrm plyprm[2];
    signed char ver;
    signed char rev;
    signed char rsv1;
    signed char rsv2;
} AdxHdr;

void ADXHDR_WriteBeShort(unsigned char *bytes, short value)
{
    bytes[1] = value;
    bytes[0] = (unsigned short)value >> 8;
}

void ADXHDR_WriteLeShort(unsigned char *bytes, short value)
{
    bytes[0] = value;
    bytes[1] = (unsigned short)value >> 8;
}

void ADXHDR_WriteBeLong(unsigned char *bytes, unsigned int value)
{
    bytes[0] = value >> 24;
    bytes[1] = value >> 16;
    bytes[2] = value >> 8;
    bytes[3] = value;
}

void ADXHDR_WriteLeLong(unsigned char *bytes, unsigned int value)
{
    bytes[0] = value;
    bytes[1] = value >> 8;
    bytes[2] = value >> 16;
    bytes[3] = value >> 24;
}

void adxhdr_get_base_info(unsigned char *src, AdxHdr *hdr)
{
    hdr->code = *src++;
    hdr->blksize = *src++;
    hdr->bps = *src++;
    hdr->nch = *src++;
    hdr->sfreq = (src[0] << 24) | (src[1] << 16) | (src[2] << 8) | src[3];
    src += 4;
    hdr->total_nsmpl = (src[0] << 24) | (src[1] << 16) | (src[2] << 8) | src[3];
    src += 4;
    hdr->cof = (src[0] << 8) | src[1];
    src += 2;
    hdr->ver = src[0];
    hdr->rev = src[1];
}

void adxhdr_get_ext_info(unsigned char *src, AdxHdr *hdr)
{
    unsigned char *field = src + 2;

    hdr->nloop = field[1] | (field[0] << 8);
}

void adxhdr_get_loop_prm(unsigned char *src, AdxLoopPrm *dst)
{
    dst->no = (src[0] << 8) | src[1];
    src += 2;
    dst->type = (src[0] << 8) | src[1];
    src += 2;
    dst->spos = (src[0] << 24) | (src[1] << 16) | (src[2] << 8) | src[3];
    src += 4;
    dst->sofst = (src[0] << 24) | (src[1] << 16) | (src[2] << 8) | src[3];
    src += 4;
    dst->epos = (src[0] << 24) | (src[1] << 16) | (src[2] << 8) | src[3];
    src += 4;
    dst->eofst = (src[0] << 24) | (src[1] << 16) | (src[2] << 8) | src[3];
}

void adxhdr_get_ply_prm(unsigned char *src, AdxPlyPrm *dst)
{
    dst->volflg = (src[0] << 8) | src[1];
    src += 2;
    if (dst->volflg > 0) {
        dst->vol = (src[0] << 8) | src[1];
    }
    src += 2;
    dst->dslvflg = *src++;
    if (dst->dslvflg > 0) {
        dst->dslv = *src;
    }
    src++;
    dst->fxchflg = *src++;
    if (dst->fxchflg > 0) {
        dst->fxch = *src;
    }
    src++;
    dst->fxlvflg = *src++;
    if (dst->fxlvflg > 0) {
        dst->fxlv = *src;
    }
    src++;
    dst->panflg = *src++;
    if (dst->panflg > 0) {
        dst->pan = *src;
    }
}

int ADX_DecodeHeader(void *data, int size, int *hdrlen, AdxHdr *hdr)
{
    unsigned char *buf = data;
    int mark;
    int len;
    int i;

    if (hdrlen != 0) {
        *hdrlen = 0;
    }
    if (size < 4) {
        return ADXHDR_ERR_SHORT;
    }
    mark = buf[1] | (buf[0] << 8);
    buf += 2;
    if (mark != ADX_MARK_HEADER) {
        return ADXHDR_ERR_MARK;
    }
    len = (buf[0] << 8) | buf[1];
    buf += 2;
    if (hdrlen != 0) {
        *hdrlen = len;
    }
    if (hdr == 0) {
        return 0;
    }
    if (size < len + 4) {
        return ADXHDR_ERR_LEN;
    }
    len -= ADXHDR_CRI_LEN;
    if (len < ADXHDR_BASE_LEN) {
        return ADXHDR_ERR_LEN;
    }
    adxhdr_get_base_info(buf, hdr);
    buf += ADXHDR_BASE_LEN;
    len -= ADXHDR_BASE_LEN;
    if (hdr->ver == ADX_VER_IDLY) {
        buf += ADXHDR_IDLY_LEN;
        len -= ADXHDR_IDLY_LEN;
    }
    if (len < ADXHDR_EXT_LEN) {
        return 0;
    }
    adxhdr_get_ext_info(buf, hdr);
    buf += ADXHDR_EXT_LEN;
    if (len < hdr->nloop * ADXHDR_LOOP_LEN) {
        return 0;
    }
    for (i = 0; i < hdr->nloop; i++) {
        adxhdr_get_loop_prm(buf, &hdr->loopprm[i]);  /* A bug of the original: buf does not move on to the next one */
    }
    len -= hdr->nloop * ADXHDR_LOOP_LEN;
    for (i = 0; i < hdr->nch; i++) {
        if (len < ADXHDR_PLY_LEN) {
            return 0;
        }
        len -= ADXHDR_PLY_LEN;
        adxhdr_get_ply_prm(buf, &hdr->plyprm[i]);
        buf += ADXHDR_PLY_LEN;
    }
    return 0;
}

/* Writes what follows the length field of a plain header: the fixed fields, zeros where a loop would be told, and the
 * copyright with the zero behind it. */
void adxhdr_set_base_info(unsigned char *dst, AdxHdr *hdr)
{
    unsigned char *copyright = (unsigned char *)"(c)CRI";
    int i;

    *dst++ = hdr->code;
    *dst++ = hdr->blksize;
    *dst++ = hdr->bps;
    *dst++ = hdr->nch;
    ADXHDR_WriteBeLong(dst, hdr->sfreq);
    dst += 4;
    ADXHDR_WriteBeLong(dst, hdr->total_nsmpl);
    dst += 4;
    ADXHDR_WriteBeShort(dst, hdr->cof);
    dst += 2;
    *dst++ = hdr->ver;
    *dst++ = hdr->rev;
    for (i = ADXHDR_NO_LOOP_LEN - 1; i >= 0; i--) {
        *dst++ = 0;
    }
    for (i = ADXHDR_CRI_LEN; i >= 0; i--) {
        *dst++ = *copyright++;
    }
}

int ADX_EncodeHeader(unsigned char *buffer, int size, int *written, AdxHdr *hdr)
{
    if (written != 0) {
        *written = 0;
    }
    if (size < ADXHDR_MIN_LEN) {
        return ADXHDR_ERR_SHORT;
    }
    buffer[1] = ADX_MARK_HEADER & 0xFF;
    buffer[0] = ADX_MARK_HEADER >> 8;
    ADXHDR_WriteBeShort(buffer + 2, ADXHDR_MIN_LEN - 4);
    adxhdr_set_base_info(buffer + 4, hdr);
    *written = ADXHDR_MIN_LEN;
    return 0;
}

void ADXT_GetHdrInfo(void *buf, int size, AdxtHdrInfo *out)
{
    AdxtHdrInfo info;
    AdxHdr hdr;
    int hdrlen[4];
    int result;

    if (buf == 0 || out == 0) {
        ADXERR_CallErrFunc1("E02041201: NULL pointer is specified.(ADXT_GetHdrInfo)");
        return;
    }
    memset(&info, 0, sizeof(info));
    memset(&hdr, 0, sizeof(hdr));
    result = ADX_DecodeHeader(buf, size, hdrlen, &hdr);
    if (result == ADXHDR_ERR_MARK) {
        ADXERR_CallErrFunc1("E02041201: Can not get header information.(ADXT_GetHdrInfo)");
        return;
    }
    if (result < 0) {
        ADXERR_CallErrFunc1("E02041201: Buffer size is too short.(ADXT_GetHdrInfo)");
        return;
    }
    if (hdr.ver == ADXHDR_VER_AHX) {
        info.fmt = ADXT_FMT_AHX;
    } else {
        info.fmt = ADXT_FMT_ADX;
    }
    info.sfreq = hdr.sfreq;
    info.nch = hdr.nch;
    info.bps = hdr.bps;
    info.nsmpl = hdr.total_nsmpl;
    info.lptype = hdr.nloop;
    info.lpstart = hdr.loopprm[0].spos;
    info.lpend = hdr.loopprm[0].epos;
    *out = info;
}
