/* CRI ADX decoding: the fields of an ADX header and footer, the filter coefficients of a cutoff frequency, and the
 * 4-bit ADPCM block decoders that ADXPD runs. The header fields are big-endian. */
#include <math.h>
#include <string.h>
#include "dw4/cri/adxdcd.h"

static int adx_decode_output_mono_flag = 0;  /* nothing sets it */

#define ADX_AINF_ID 0x41494E46  /* "AINF" */

/* Lengths of the parts of a header: up to the version byte, the initial samples of version 4, and one loop record. */
#define HDR_BASE_LEN 20
#define HDR_IDLY_LEN 12
#define HDR_LOOP_LEN 20
#define HDR_HEAD_LEN 4          /* the mark and the length field, which the length does not count */
#define HDR_VER 18              /* the places of the version and the flag byte */
#define HDR_FLAG 19
#define HDR_IDLY_WORD 12        /* the 16-bit word at which the initial samples begin */
#define HDR_CRI "(c)CRI"        /* a header ends with this */
#define HDR_CRI_LEN 6
#define ADX_MIN_CHECK 0x8000    /* ADX_IsAdxFmt takes no smaller piece of a file for ADX */

/* What the readers of a header return, 0 for success. */
#define ADX_ERR_SHORT (-1)      /* too few bytes, or a header without the part asked for */
#define ADX_ERR_MARK (-2)       /* not the mark the header or the footer begins with */

/* What a header without the initial samples has at least when it holds a loop, and when it holds an AINF chunk. */
#define HDR_MIN_LOOP 48
#define HDR_MIN_AINF 60
/* The bytes after a header's length field: the fixed ones, and those with a loop block. */
#define HDINFO_LEN 34
#define HDINFO_LOOP_LEN 58

#define ADX_COEF_SHIFT 12       /* the coefficients are in 1/4096 */
#define ADX_COEF_ONE 4096.0f
#define ADX_PI 3.14159265f
#define ADX_KEY_MASK 0x7FFF
#define ADX_MIN_HDR 16
#define ADX_SCALE_END 0x8000    /* the bit of a block's scale that marks the end of the data */
#define ADX_SCALE_MASK 0x1FFF
#define ADX_SCALE_BITS 16       /* a block begins with its scale */

/* Clamps a sample to 16 bits. A bare if: do { } while (0) around it changes the decoders' code. */
#define ADX_CLAMP16(v) \
    if ((v) > 32767 || (v) < -32768) { \
        if ((v) < -32768) { \
            (v) = -32768; \
        } else if ((v) > 32767) { \
            (v) = 32767; \
        } \
    }

#define SWAP16(x) (((x) >> 8) | (((x) << 8) & 0xFF00))
/* 16- and 32-bit fields at byte offset o of b; RDB32 reads byte by byte */
#define RD16(b, o) (((*(short *)((b) + (o)) >> 8) & 0xFF) | ((*(short *)((b) + (o)) << 8) & 0xFF00))
#define SWAP32(x) (((unsigned int)(x) >> 24) | ((x) << 24) | ((((x) << 8) & 0xFF0000) | (((x) >> 8) & 0xFF00)))
#define RD32(b, o) SWAP32(*(int *)((b) + (o)))
#define RDB32(b, o) (((b)[o] << 24) | ((b)[(o) + 1] << 16) | ((b)[(o) + 2] << 8) | (b)[(o) + 3])
/* the mark a header begins with, and the length it gives of what follows the length itself */
#define HDR_MARK(words) ((unsigned short)SWAP16((words)[0]))
#define HDR_LEN(words, hdr) ((short)(((words)[1] << 8) & 0xFF00 | (hdr)[3]))
/* a block's scale */
#define RD_SCALE(p) ((short)(((*(short *)(p) & 0xFF00) >> 8) | ((*(short *)(p) << 8) & 0xFF00)))

/* The two predictor coefficients, in 1/4096, of a high-pass filter with the given cutoff. A sample is predicted from the last
 * one times k0 plus the one before times k1, which is a filter with the double pole computed here. */
void ADX_GetCoefficient(int cutoff, int sfreq, short *k0, short *k1)
{
    float root2_minus_cos, root2_minus_1, pole, root2, cos_w;

    root2 = sqrtf(2.0f);
    cos_w = cosf(((float)cutoff * (2.0f * ADX_PI)) / (float)sfreq);
    root2_minus_cos = root2 - cos_w;
    root2_minus_1 = sqrtf(2.0f) - 1.0f;
    pole = (root2_minus_cos - sqrtf((root2_minus_cos + root2_minus_1) * (root2_minus_cos - root2_minus_1))) / root2_minus_1;
    *k0 = (short)(int)(2.0f * pole * ADX_COEF_ONE);
    *k1 = (short)(int)(-pole * pole * ADX_COEF_ONE);
}

/* Finds the next header mark; pos gets its offset. */
int ADX_ScanInfoCode(unsigned char *buf, int size, short *pos)
{
    int i;
    int found = 0x7FFFFFFF;
    int mark;

    /* matching construct: a variable for the mark; natural (the constant in the loop): 20 words differ */
    mark = SWAP16(ADX_MARK_HEADER);
    for (i = 0; i < size - 1; i += 2) {
        if (*(short *)(buf + i) == mark) {
            if (i < found) {
                found = i;
            }
            break;
        }
    }
    if (found != 0x7FFFFFFF) {
        *pos = found;
        return 0;
    }
    *pos = 0;
    return -1;
}

/* Is the buffer an ADX header that ends with the (c)CRI copyright? Returns 1 and the data offset if so. */
int ADX_IsAdxFmt(unsigned char *hdr, int size, short *ofst)
{
    int hdrlen;
    int copyright;

    if (size < ADX_MIN_HDR) {
        return 0;
    }
    if ((hdr[1] | (hdr[0] << 8)) != ADX_MARK_HEADER) {
        return 0;
    }
    hdrlen = ((hdr[2] << 8) | hdr[3]) + HDR_HEAD_LEN;
    /* the six copyright bytes end the header, just before the data */
    copyright = hdrlen - HDR_CRI_LEN;
    if (size < ADX_MIN_CHECK) {
        return 0;
    }
    if (memcmp(hdr + copyright, HDR_CRI, HDR_CRI_LEN) != 0) {
        return 0;
    }
    if (ofst != 0) {
        *ofst = hdrlen;
    }
    return 1;
}

/* The fields every ADX header has. blksmpl: how many samples a block holds, 0 for data that does not come in blocks. */
int ADX_DecodeInfo(unsigned char *hdr, int size, short *hdrlen, signed char *code, signed char *bps,
                   signed char *blklen, signed char *nch, int *sfreq, int *nsmpl, int *blksmpl)
{
    if (size < ADX_MIN_HDR) {
        return ADX_ERR_SHORT;
    }
    if ((hdr[1] | (hdr[0] << 8)) != ADX_MARK_HEADER) {
        return ADX_ERR_MARK;
    }
    *hdrlen = ((hdr[2] << 8) | hdr[3]) + HDR_HEAD_LEN;
    *code = hdr[4];
    *blklen = hdr[5];
    *bps = hdr[6];
    *nch = hdr[7];
    *sfreq = RDB32(hdr, 8);
    *nsmpl = RDB32(hdr, 12);
    if (*bps == 0) {
        *blksmpl = 0;
    } else {
        *blksmpl = (*blklen * 8 - ADX_SCALE_BITS) / *bps;
    }
    return 0;
}

/* Reads the cutoff frequency for the prediction filter from an ADX header, at byte 16. 0 when it is there, -1 when the header is
 * too short for it (18 bytes, of which the length field counts 14), -2 when it is no ADX header. */
int ADX_DecodeInfoExADPCM2(unsigned char *hdr, int size, short *cof)
{
    const unsigned short *words = (const unsigned short *)hdr;

    if (size < 18) {
        return ADX_ERR_SHORT;
    }
    if (HDR_MARK(words) != ADX_MARK_HEADER) {
        return ADX_ERR_MARK;
    }
    if (HDR_LEN(words, hdr) < 14) {
        return ADX_ERR_SHORT;
    }
    *cof = SWAP16(words[8]);
    return 0;
}

int ADX_DecodeInfoExVer(unsigned char *hdr, int size, unsigned char *ver, unsigned char *flag)
{
    const unsigned short *words = (const unsigned short *)hdr;

    if (size < HDR_BASE_LEN) {
        return ADX_ERR_SHORT;
    }
    if (HDR_MARK(words) != ADX_MARK_HEADER) {
        return ADX_ERR_MARK;
    }
    if (HDR_LEN(words, hdr) < HDR_BASE_LEN - HDR_HEAD_LEN) {
        return ADX_ERR_SHORT;
    }
    *ver = hdr[HDR_VER];
    *flag = hdr[HDR_FLAG];
    return 0;
}

/* The two samples per channel the decoder starts from; zero before version 4. */
int ADX_DecodeInfoExIdly(unsigned char *hdr, int size, unsigned short *dly1, unsigned short *dly2)
{
    const unsigned short *words = (const unsigned short *)hdr;
    unsigned char ver;
    unsigned char flag;

    if (ADX_DecodeInfoExVer(hdr, size, &ver, &flag) != 0) {
        return ADX_ERR_SHORT;
    }
    if (ver >= ADX_VER_IDLY) {
        if (size < HDR_BASE_LEN + HDR_IDLY_LEN) {
            return ADX_ERR_SHORT;
        }
        if (HDR_MARK(words) != ADX_MARK_HEADER) {
            return ADX_ERR_MARK;
        }
        if (HDR_LEN(words, hdr) < HDR_BASE_LEN + HDR_IDLY_LEN - HDR_HEAD_LEN) {
            return ADX_ERR_SHORT;
        }
        dly1[0] = SWAP16(words[HDR_IDLY_WORD]);
        dly2[0] = SWAP16(words[HDR_IDLY_WORD + 1]);
        dly1[1] = SWAP16(words[HDR_IDLY_WORD + 2]);
        dly2[1] = SWAP16(words[HDR_IDLY_WORD + 3]);
    } else {
        dly2[1] = 0;
        dly1[1] = 0;
        dly2[0] = 0;
        dly1[0] = 0;
    }
    return 0;
}

/* The loop block, at 20 or, after the initial samples of version 4, at 32: the samples inserted before the data so
 * that the loop starts on a block, the loop count (one; another number, none too, gives -2), the loop's type, and its start and
 * end in samples and in bytes. */
int ADX_DecodeInfoExLoop(unsigned char *hdr, int size, int *ins_nsmpl, short *nloop, short *type, int *spos,
                         int *sofst, int *epos, int *eofst)
{
    const unsigned short *words = (const unsigned short *)hdr;
    unsigned char ver;
    unsigned char flag;
    int result;
    int minsize;
    int pos;

    *nloop = 0;
    result = ADX_DecodeInfoExVer(hdr, size, &ver, &flag);
    if (result != 0) {
        return result;
    }
    minsize = HDR_MIN_LOOP;
    if (ver == ADX_VER_IDLY) {
        minsize = HDR_MIN_LOOP + HDR_IDLY_LEN;
    }
    if (size < minsize) {
        return ADX_ERR_SHORT;
    }
    if (HDR_MARK(words) != ADX_MARK_HEADER) {
        return ADX_ERR_MARK;
    }
    if (HDR_LEN(words, hdr) < minsize - 4) {
        return ADX_ERR_SHORT;
    }
    pos = HDR_BASE_LEN;
    if (ver == ADX_VER_IDLY) {
        pos = HDR_BASE_LEN + HDR_IDLY_LEN;
    }
    *ins_nsmpl = (short)RD16(hdr, pos);
    pos += 2;
    *nloop = RD16(hdr, pos);
    pos += 2;
    if (*nloop != 1) {
        return ADX_ERR_MARK;
    }
    pos += 2;
    *type = RD16(hdr, pos);
    pos += 2;
    *spos = RD32(hdr, pos);
    pos += 4;
    *sofst = RD32(hdr, pos);
    pos += 4;
    *epos = RD32(hdr, pos);
    pos += 4;
    *eofst = RD32(hdr, pos);
    return 0;
}

/* The AINF chunk after the loop block: its length, the 16-byte data id, the default output volume and the pans. */
int ADX_DecodeInfoAinf(unsigned char *hdr, int size, int *ainflen, char *dataid, short *outvol, short *outpan)
{
    const unsigned short *words = (const unsigned short *)hdr;
    unsigned char ver;
    unsigned char flag;
    int result;
    int minsize;
    int pos;
    short nloop;
    int id;

    *ainflen = 0;
    result = ADX_DecodeInfoExVer(hdr, size, &ver, &flag);
    if (result != 0) {
        return result;
    }
    minsize = HDR_MIN_AINF;
    if (ver == ADX_VER_IDLY) {
        minsize = HDR_MIN_AINF + HDR_IDLY_LEN;
    }
    if (size < minsize) {
        return ADX_ERR_SHORT;
    }
    if (HDR_MARK(words) != ADX_MARK_HEADER) {
        return ADX_ERR_MARK;
    }
    if (HDR_LEN(words, hdr) < minsize - 4) {
        return ADX_ERR_SHORT;
    }
    pos = HDR_BASE_LEN;
    if (ver == ADX_VER_IDLY) {
        pos = HDR_BASE_LEN + HDR_IDLY_LEN;
    }
    pos += 2;
    nloop = RD16(hdr, pos);
    pos += 2;
    if (nloop != 0) {
        pos += HDR_LOOP_LEN;
    }
    id = RDB32(hdr, pos);
    pos += 4;
    if (id != ADX_AINF_ID) {
        return ADX_ERR_MARK;
    }
    *ainflen = RD32(hdr, pos);
    pos += 4;
    memcpy(dataid, hdr + pos, ADX_DATAID_LEN);
    pos += ADX_DATAID_LEN;
    *outvol = RD16(hdr, pos);
    pos += 4;
    outpan[0] = RD16(hdr, pos);
    pos += 2;
    outpan[1] = RD16(hdr, pos);
    return 0;
}

int ADX_DecodeFooter(unsigned char *ftr, int size, short *ftrlen)
{
    const unsigned short *words = (const unsigned short *)ftr;

    if (size < ADX_MIN_HDR) {
        return ADX_ERR_SHORT;
    }
    if (HDR_MARK(words) != ADX_MARK_FOOTER) {
        return ADX_ERR_MARK;
    }
    *ftrlen = ((words[1] << 8) & 0xFF00 | ftr[3]) + 4;
    return 0;
}

/* The length to write into a header at ofst so that the data after it starts on a multiple of align: len bytes more
 * than the fixed fields, with room for the loop block or without. */
int ADX_CalcHdrInfoLen(int loop, int len, int ofst, unsigned int align)
{
    if (loop == 0) {
        return ((len + (ofst + align) + HDINFO_LEN - 1) / align) * align - ofst;
    }
    return ((len + (ofst + align) + HDINFO_LOOP_LEN - 1) / align) * align - ofst;
}

/* The signed value of a 4-bit sample. */
static const int adx_nibble_tbl[16] = {0, 1, 2, 3, 4, 5, 6, 7, -8, -7, -6, -5, -4, -3, -2, -1};

/* Decodes nblk blocks of 4-bit ADX into obuf; dly holds the two previous samples, and the scale is scrambled with
 * the key stream in *seed (mul, add). Stops early at the first end block (scale top bit set) and returns the
 * blocks done. */
int ADX_DecodeMono4(unsigned char *ibuf, int nblk, short *obuf, short *dly, short k0, short k1,
                    unsigned short *seed, short mul, short add)
{
    unsigned char *in = ibuf;
    int i;
    int j;
    int word;
    int scale;
    int key;
    int byte;
    int nib;
    int smpl;
    int prev1 = dly[0];
    int prev2 = dly[1];

    for (i = 0; i < nblk; i++) {
        word = RD_SCALE(in);
        if (word & ADX_SCALE_END) {
            return i;
        }
        scale = ((word ^ *seed) & ADX_SCALE_MASK) + 1;
        key = *seed * mul + add;
        *seed = key & ADX_KEY_MASK;
        in += 2;
        for (j = 0; j < ADX_BLK_SMPL; j += 2) {
            byte = (signed char)*in;
            nib = byte >> 4;
            in++;
            smpl = ((k0 * prev1 + k1 * prev2) >> ADX_COEF_SHIFT) + nib * scale;
            ADX_CLAMP16(smpl);
            prev2 = prev1;
            prev1 = smpl;
            *obuf++ = prev1;
            byte = adx_nibble_tbl[byte & 0xF];
            smpl = ((k0 * prev1 + k1 * prev2) >> ADX_COEF_SHIFT) + byte * scale;
            ADX_CLAMP16(smpl);
            prev2 = prev1;
            prev1 = smpl;
            *obuf++ = prev1;
        }
    }
    dly[0] = prev1;
    dly[1] = prev2;
    return nblk;
}

/* Stereo 4-bit ADX mixed down to mono: decodes both channels like ADX_DecodeSte4 does and writes (l + r) * 0.7 to
 * both outputs. */
int ADX_DecodeSte4AsMono(unsigned char *ibuf, int nblk, short *obufl, short *dlyl, short *obufr, short *dlyr,
                 short k0, short k1, unsigned short *seed, short mul, short add)
{
    unsigned char *in = ibuf;
    int i;
    int j;
    int npair = nblk / 2;
    int word;
    int scale_l;
    int scale_r;
    int key;
    int byte_l;
    int byte_r;
    int nib_l;
    int nib_r;
    int smpl;
    int left1 = dlyl[0];
    int left2 = dlyl[1];
    int right1 = dlyr[0];
    int right2 = dlyr[1];

    for (i = 0; i < npair; i++) {
        word = RD_SCALE(in);
        if (word & ADX_SCALE_END) {
            return i * 2;
        }
        scale_l = ((word ^ *seed) & ADX_SCALE_MASK) + 1;
        key = (*seed * mul + add) & ADX_KEY_MASK;
        *seed = key;
        word = RD_SCALE(in + ADX_BLK_LEN);
        if (word & ADX_SCALE_END) {
            return i * 2;
        }
        scale_r = ((word ^ key) & ADX_SCALE_MASK) + 1;
        *seed = (mul * key + add) & ADX_KEY_MASK;
        in += 2;
        for (j = 0; j < ADX_BLK_SMPL; j += 2) {
            byte_l = (signed char)in[0];
            nib_l = byte_l >> 4;
            byte_r = (signed char)in[ADX_BLK_LEN];
            nib_r = byte_r >> 4;
            in++;
            smpl = ((k0 * left1 + k1 * left2) >> ADX_COEF_SHIFT) + nib_l * scale_l;
            ADX_CLAMP16(smpl);
            left2 = left1;
            left1 = smpl;
            smpl = ((k0 * right1 + k1 * right2) >> ADX_COEF_SHIFT) + nib_r * scale_r;
            ADX_CLAMP16(smpl);
            right2 = right1;
            right1 = smpl;
            smpl = (left1 + right1) * 7 / 10;
            ADX_CLAMP16(smpl);
            *obufl++ = *obufr++ = smpl;
            byte_l = adx_nibble_tbl[byte_l & 0xF];
            byte_r = adx_nibble_tbl[byte_r & 0xF];
            smpl = ((k0 * left1 + k1 * left2) >> ADX_COEF_SHIFT) + byte_l * scale_l;
            ADX_CLAMP16(smpl);
            left2 = left1;
            left1 = smpl;
            smpl = ((k0 * right1 + k1 * right2) >> ADX_COEF_SHIFT) + byte_r * scale_r;
            ADX_CLAMP16(smpl);
            right2 = right1;
            right1 = smpl;
            smpl = (left1 + right1) * 7 / 10;
            ADX_CLAMP16(smpl);
            *obufl++ = *obufr++ = smpl;
        }
        in += ADX_BLK_LEN;
    }
    dlyl[0] = left1;
    dlyl[1] = left2;
    dlyr[0] = right1;
    dlyr[1] = right2;
    return nblk;
}

/* Stereo 4-bit ADX: each block pair is a left block followed by a right block, both scales scrambled with the key
 * stream in *seed. Writes the two channels to obufl and obufr; returns early (with the blocks done) at an end block. */
int ADX_DecodeSte4AsSte(unsigned char *ibuf, int nblk, short *obufl, short *dlyl, short *obufr, short *dlyr,
                 short k0, short k1, unsigned short *seed, short mul, short add)
{
    unsigned char *in = ibuf;
    int i;
    int j;
    int npair = nblk / 2;
    int word;
    int scale_l;
    int scale_r;
    int key;
    int byte_l;
    int byte_r;
    int nib_l;
    int nib_r;
    int smpl;
    int left1 = dlyl[0];
    int left2 = dlyl[1];
    int right1 = dlyr[0];
    int right2 = dlyr[1];

    for (i = 0; i < npair; i++) {
        word = RD_SCALE(in);
        if (word & ADX_SCALE_END) {
            return i * 2;
        }
        scale_l = ((word ^ *seed) & ADX_SCALE_MASK) + 1;
        key = (*seed * mul + add) & ADX_KEY_MASK;
        *seed = key;
        word = RD_SCALE(in + ADX_BLK_LEN);
        if (word & ADX_SCALE_END) {
            return i * 2;
        }
        scale_r = ((word ^ key) & ADX_SCALE_MASK) + 1;
        *seed = (mul * key + add) & ADX_KEY_MASK;
        in += 2;
        for (j = 0; j < ADX_BLK_SMPL; j += 2) {
            byte_l = (signed char)in[0];
            nib_l = byte_l >> 4;
            byte_r = (signed char)in[ADX_BLK_LEN];
            nib_r = byte_r >> 4;
            in++;
            smpl = ((k0 * left1 + k1 * left2) >> ADX_COEF_SHIFT) + nib_l * scale_l;
            ADX_CLAMP16(smpl);
            left2 = left1;
            left1 = smpl;
            smpl = ((k0 * right1 + k1 * right2) >> ADX_COEF_SHIFT) + nib_r * scale_r;
            ADX_CLAMP16(smpl);
            right2 = right1;
            right1 = smpl;
            *obufl++ = left1;
            *obufr++ = right1;
            byte_l = adx_nibble_tbl[byte_l & 0xF];
            byte_r = adx_nibble_tbl[byte_r & 0xF];
            smpl = ((k0 * left1 + k1 * left2) >> ADX_COEF_SHIFT) + byte_l * scale_l;
            ADX_CLAMP16(smpl);
            left2 = left1;
            left1 = smpl;
            smpl = ((k0 * right1 + k1 * right2) >> ADX_COEF_SHIFT) + byte_r * scale_r;
            ADX_CLAMP16(smpl);
            right2 = right1;
            right1 = smpl;
            *obufl++ = left1;
            *obufr++ = right1;
        }
        in += ADX_BLK_LEN;
    }
    dlyl[0] = left1;
    dlyl[1] = left2;
    dlyr[0] = right1;
    dlyr[1] = right2;
    return nblk;
}

/* Decodes stereo blocks, into one sound for both sides when adx_decode_output_mono_flag says so. dlyl and dlyr hold each side's
 * last two samples, k0 and k1 are the predictor's coefficients, and seed, mul and add are the key of the scales. */
int ADX_DecodeSte4(unsigned char *ibuf, int nblk, short *obufl, short *dlyl, short *obufr, short *dlyr,
                 short k0, short k1, unsigned short *seed, short mul, short add)
{
    if (adx_decode_output_mono_flag == 0) {
        return ADX_DecodeSte4AsSte(ibuf, nblk, obufl, dlyl, obufr, dlyr, k0, k1, seed, mul, add);
    }
    return ADX_DecodeSte4AsMono(ibuf, nblk, obufl, dlyl, obufr, dlyr, k0, k1, seed, mul, add);
}
