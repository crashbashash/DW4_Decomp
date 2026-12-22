/* CRI MPV: start codes (ISO/IEC 11172-2, 2.4.1.2) and the test for pictures without a change. sfmpv.c steps through the stream
 * with them. */
#include "dw4/cri/mpv.h"
#include "dw4/cri/mpvbits.h"

/* How a start code is searched for: the bytes met so far of 00 00 01 and a code. */
enum {
    ZERO_NONE = 0,
    ZERO_ONE = 1,
    ZERO_TWO = 2,        /* or more */
    PREFIX = 3           /* the next byte is the code */
};

/* macroblock_address_increment (table B.1), by increment: the code's length, and the code shifted by 8 */
static short mpvemp_mbai[36] = {
    0x0000, 0x0101, 0x0303, 0x0203, 0x0304, 0x0204, 0x0305, 0x0205,
    0x0707, 0x0607, 0x0b08, 0x0a08, 0x0908, 0x0808, 0x0708, 0x0608,
    0x170a, 0x160a, 0x150a, 0x140a, 0x130a, 0x120a, 0x230b, 0x220b,
    0x210b, 0x200b, 0x1f0b, 0x1e0b, 0x1d0b, 0x1c0b, 0x1b0b, 0x1a0b,
    0x190b, 0x180b, 0x0f0b, 0x080b
};

/* The start codes of MPEG video, 00 00 01 and one byte; the slices have the numbers of their macroblock rows. */
#define SC_PICTURE 0x100
#define SC_FIRST_SLICE 0x101
#define SC_SECOND_SLICE 0x102
#define SC_LAST_SLICE 0x1AF
#define SC_USER_DATA 0x1B2
#define SC_SEQUENCE_HEADER 0x1B3
#define SC_EXTENSION 0x1B5
#define SC_SEQUENCE_END 0x1B7
#define SC_GROUP 0x1B8

/* The kind of the start code at p (MpvDelim), 0 for none or one of no interest. */
int MPV_CheckDelim(const unsigned char *p) {
    unsigned int code = p[0];
    int kind;
    code <<= 8;
    code |= p[1];
    code <<= 8;
    code |= p[2];
    code <<= 8;
    code |= p[3];
    if (code == SC_PICTURE) {
        kind = MPV_DLM_PIC;
    } else if (code == SC_FIRST_SLICE) {
        kind = MPV_DLM_SLICE | MPV_DLM_FIRST_SLICE;
    } else if (code - SC_SECOND_SLICE < SC_LAST_SLICE + 1 - SC_SECOND_SLICE) {
        kind = MPV_DLM_SLICE;
    } else if (code == SC_USER_DATA) {
        kind = MPV_DLM_USR;
    } else if (code == SC_SEQUENCE_HEADER) {
        kind = MPV_DLM_SEQ;
    } else if (code == SC_EXTENSION) {
        kind = MPV_DLM_EXT;
    } else if (code == SC_SEQUENCE_END) {
        kind = MPV_DLM_END;
    } else if (code == SC_GROUP) {
        kind = MPV_DLM_GOP;
    } else {
        kind = 0;
    }
    return kind;
}

/* The last start code of the kinds in mask in the len bytes before end. Goes backwards: state 0 passes over the code byte,
 * 1 looks for the 01 before it, 2 for a zero, 3 for the other. */
char *MPV_BsearchDelim(char *end, int len, int mask)
{
    char c;
    unsigned int state = 0;
    char *p = end;
    char *start = end - len;
    while (start < p) {
        p--;
        c = *p;
        switch (state) {
        case 0:
            state = 1;
            break;
        case 1:
            if (c == 1)
                state = 2;
            break;
        case 2:
            if (c == 0)
                state = 3;
            else if (c != 1)
                state = 1;
            break;
        case 3:
            if (c == 0) {
                if (mask & MPV_CheckDelim((const unsigned char *)p))
                    return p;
                state = 0;
            } else
                state = c != 1 ? 1 : 2;
            break;
        }
    }
    return 0;
}

/* The first start code of the kinds in mask, or 0. */
char *MPV_SearchDelim(char *buf, int len, int mask)
{
    char *p = buf;
    char *end = buf + len;
    unsigned int state = ZERO_NONE;
    char c;
    char *hit;
    while (p < end) {
        c = *p++;
        switch (state) {
        case ZERO_NONE:
            if (c == 0)
                state = ZERO_ONE;
            break;
        case ZERO_ONE:
            state = c != 0 ? ZERO_NONE : ZERO_TWO;
            break;
        case ZERO_TWO:
            if (c == 1)
                state = PREFIX;
            else if (c != 0)
                state = ZERO_NONE;
            break;
        case PREFIX:
            hit = p - 4;
            if (mask & MPV_CheckDelim((const unsigned char *)hit))
                return hit;
            state = ZERO_NONE;
            break;
        }
    }
    return 0;
}

/* The same, copying all bytes up to it and with it; returns the end of what was read. */
char *MPV_CopyStm(char *dst, char *src, int len, int mask)
{
    char *p = src;
    char *end = src + len;
    unsigned int state = ZERO_NONE;
    char c;
    while (p < end) {
        c = *p++;
        *dst++ = c;
        switch (state) {
        case ZERO_NONE:
            if (c == 0)
                state = ZERO_ONE;
            break;
        case ZERO_ONE:
            state = c != 0 ? ZERO_NONE : ZERO_TWO;
            break;
        case ZERO_TWO:
            if (c == 1)
                state = PREFIX;
            else if (c != 0)
                state = ZERO_NONE;
            break;
        case PREFIX:
            if (mask & MPV_CheckDelim((const unsigned char *)(p - 4)))
                return p;
            state = ZERO_NONE;
            break;
        }
    }
    return p;
}

/* The codes (ISO/IEC 11172-2, annex B) of an empty picture: a macroblock copied from one reference picture, without coefficients,
 * with motion vectors of zero (11); and the escape for a long run of skipped macroblocks. */
#define MB_BACKWARD_ZERO 0x0B       /* 010 11 */
#define MB_BACKWARD_ZERO_BITS 5
#define MB_FORWARD_ZERO_B 0x0B      /* 0010 11 */
#define MB_FORWARD_ZERO_B_BITS 6
#define MB_FORWARD_ZERO_P 0x07      /* 001 11 (table B.2b) */
#define MB_FORWARD_ZERO_P_BITS 5
#define MB_ESCAPE 0x08              /* macroblock_escape: 33 more macroblocks */
#define MB_ESCAPE_BITS 11
#define MB_ESCAPE_INC 33
#define QUANTIZER_SCALE_BITS 5
/* Whether the B picture whose first slice is at buf (nbyte bytes, nmb macroblocks) shows nothing new: one slice with only the
 * first and the last macroblock, both copied from one reference picture. All between them are skipped: the code of the last must
 * be the distance nmb - 1. */
int MPV_IsEmptyBpic(unsigned char *buf, int nbyte, int nmb) {
    int bit;
    char *rp;
    unsigned int cur, nxt;
    int left;
    unsigned int val;
    int code;
    int len;
    int pos;
    char *after;

    BITS_INIT(buf, cur, nxt, bit, rp);
    BITS_GET32(val, cur, nxt, bit, rp);
    if (val != SC_FIRST_SLICE) {
        return 0;
    }
    BITS_GET(val, QUANTIZER_SCALE_BITS, cur, nxt, bit, rp);
    BITS_GET1(val, cur, nxt, bit, rp);    /* extra_bit_slice */
    if (val != 0) {
        return 0;
    }
    BITS_GET1(val, cur, nxt, bit, rp);    /* macroblock_address_increment: 1 is the code of one */
    if (val == 0) {
        return 0;
    }
    /* the first macroblock; the backward code is a bit shorter, so either bit may follow it */
    BITS_PEEK(val, MB_FORWARD_ZERO_B_BITS, cur, nxt, bit);
    switch (val) {
    case MB_BACKWARD_ZERO << 1:
    case (MB_BACKWARD_ZERO << 1) | 1:
        BITS_SKIP(MB_BACKWARD_ZERO_BITS, cur, nxt, bit, rp);
        break;
    case MB_FORWARD_ZERO_B:
        BITS_SKIP(MB_FORWARD_ZERO_B_BITS, cur, nxt, bit, rp);
        break;
    default:
        return 0;
    }
    /* the last macroblock's address: 33 for each escape, then one code for the rest (mpvemp_mbai) */
    left = nmb - 1;
    for (;;) {
        BITS_PEEK(val, MB_ESCAPE_BITS, cur, nxt, bit);
        if (val != MB_ESCAPE) {
            break;
        }
        BITS_SKIP(MB_ESCAPE_BITS, cur, nxt, bit, rp);
        left -= MB_ESCAPE_INC;
        if (left <= MB_ESCAPE_INC) {
            break;
        }
    }
    if (left <= 0 || left > MB_ESCAPE_INC) {
        return 0;
    }
    code = mpvemp_mbai[left];
    len = code & 0xFF;
    BITS_GET(val, len, cur, nxt, bit, rp);
    if (val != code >> 8) {
        return 0;
    }
    /* and the last macroblock itself */
    BITS_PEEK(val, MB_FORWARD_ZERO_B_BITS, cur, nxt, bit);
    switch (val) {
    case MB_BACKWARD_ZERO << 1:
    case (MB_BACKWARD_ZERO << 1) | 1:
        BITS_SKIP(MB_BACKWARD_ZERO_BITS, cur, nxt, bit, rp);
        break;
    case MB_FORWARD_ZERO_B:
        BITS_SKIP(MB_FORWARD_ZERO_B_BITS, cur, nxt, bit, rp);
        break;
    default:
        return 0;
    }
    after = rp;
    after += (bit + 7) >> 3;
    after -= 8; /* rp is 8 bytes on: cur and nxt are read already */
    pos = after - (char *)buf;
    if (pos > nbyte) {
        return 0;
    }
    return 1;
}

/* Whether the P picture whose first slice is at buf shows nothing new: one slice with only the first and the last macroblock, both copied
 * from the I or P picture before. B pictures behind it would still be decoded from it, so it must be followed by a sequence end or a closed
 * group. */
int MPV_IsEmptyPpic(unsigned char *buf, int nbyte, int nmb) {
    int bit;
    char *rp;
    unsigned int cur, nxt;
    int left;
    unsigned int val;
    int code;
    int len;
    int pos;
    char *after;
    char *delim;
    int kind;

    BITS_INIT(buf, cur, nxt, bit, rp);
    BITS_GET32(val, cur, nxt, bit, rp);
    if (val != SC_FIRST_SLICE) {
        return 0;
    }
    BITS_GET(val, QUANTIZER_SCALE_BITS, cur, nxt, bit, rp);
    BITS_GET1(val, cur, nxt, bit, rp);    /* extra_bit_slice */
    if (val != 0) {
        return 0;
    }
    BITS_GET1(val, cur, nxt, bit, rp);    /* macroblock_address_increment: 1 is the code of one */
    if (val == 0) {
        return 0;
    }
    BITS_PEEK(val, MB_FORWARD_ZERO_P_BITS, cur, nxt, bit);
    if (val != MB_FORWARD_ZERO_P) {
        return 0;
    }
    BITS_SKIP(MB_FORWARD_ZERO_P_BITS, cur, nxt, bit, rp);
    /* the last macroblock's address: 33 for each escape, then one code for the rest (mpvemp_mbai) */
    left = nmb - 1;
    for (;;) {
        BITS_PEEK(val, MB_ESCAPE_BITS, cur, nxt, bit);
        if (val != MB_ESCAPE) {
            break;
        }
        BITS_SKIP(MB_ESCAPE_BITS, cur, nxt, bit, rp);
        left -= MB_ESCAPE_INC;
        if (left <= MB_ESCAPE_INC) {
            break;
        }
    }
    if (left <= 0 || left > MB_ESCAPE_INC) {
        return 0;
    }
    code = mpvemp_mbai[left];
    len = code & 0xFF;
    BITS_GET(val, len, cur, nxt, bit, rp);
    if (val != code >> 8) {
        return 0;
    }
    BITS_PEEK(val, MB_FORWARD_ZERO_P_BITS, cur, nxt, bit);
    if (val != MB_FORWARD_ZERO_P) {
        return 0;
    }
    BITS_SKIP(MB_FORWARD_ZERO_P_BITS, cur, nxt, bit, rp);
    after = rp + ((bit + 7) >> 3) - 8; /* rp is 8 bytes on: cur and nxt are read already */
    pos = after - (char *)buf;
    if (pos > nbyte) {
        return 0;
    }
    for (;;) {
        delim = MPV_SearchDelim(after, nbyte - pos, MPV_DLM_M_PIC);
        if (delim == 0) {
            return 0;
        }
        kind = MPV_CheckDelim((unsigned char *)delim);
        if (kind & MPV_DLM_PIC) {
            /* A bug of the original: meant to accept a B picture, but these are not the bits of picture_coding_type. They are
             * the second to the fourth of vbv_delay, behind it, and 3 only by chance. */
            if ((((delim[5] & 3) << 1) | ((unsigned int)delim[6] >> 31)) != M2V_PICTYPE_B) {
                return 0;
            }
            after = delim + 1;
            pos = delim + 1 - (char *)buf;
            continue;
        }
        if (kind & MPV_DLM_SEQ) {
            after = delim + 1;
            pos = delim + 1 - (char *)buf;
            continue;
        }
        if (kind & MPV_DLM_END) {
            pos = delim + MPV_DLM_LEN - (char *)buf;
            if (pos > nbyte) {
                return 0;
            }
            break;
        }
        if (kind & MPV_DLM_GOP) {
            if (delim[7] & 0x40) { /* closed_gop, behind the start code (4 bytes) and 25 bits of time code */
                pos = delim + 7 - (char *)buf;
                if (pos > nbyte) {
                    return 0;
                }
                break;
            }
            return 0;
        }
        return 0;
    }
    return 1;
}
