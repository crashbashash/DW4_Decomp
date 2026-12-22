#ifndef DW4_CRI_MPVBITS_H
#define DW4_CRI_MPVBITS_H

/* Big-endian bit reader over a byte stream, expanded in place by the MPEG header parsers: the two words
 * `cur` (bits being consumed, consumed bits shifted out) and `nxt`, the bit position `pos` in cur,
 * and the byte pointer `rp` after nxt. */

#define BITS_LOAD(w, rp) \
    { \
        (w) = *(rp)++; \
        (w) <<= 8; \
        (w) |= (unsigned char)*(rp)++; \
        (w) <<= 8; \
        (w) |= (unsigned char)*(rp)++; \
        (w) <<= 8; \
        (w) |= (unsigned char)*(rp)++; \
    }

/* Opens the reader on src: cur holds the word containing src, shifted so that src's first bit is bit 31. */
#define BITS_INIT(src, cur, nxt, pos, rp) \
    { \
        (rp) = (char *)((int)(src) & ~3); \
        (pos) = ((char *)(src) - (rp)) << 3; \
        BITS_LOAD(cur, rp); \
        (cur) <<= (pos); \
        BITS_LOAD(nxt, rp); \
    }

#define BITS_GET1(dst, cur, nxt, pos, rp) \
    { \
        (dst) = (cur) >> 31; \
        if ((pos) == 31) { \
            (cur) = (nxt); \
            (pos) = 0; \
            BITS_LOAD(nxt, rp); \
        } else { \
            (pos) += 1; \
            (cur) <<= 1; \
        } \
    }

#define BITS_GET32(dst, cur, nxt, pos, rp) \
    { \
        if ((pos) != 0) { \
            (dst) = (cur) | ((nxt) >> (32 - (pos))); \
            (cur) = (nxt) << (pos); \
        } else { \
            (dst) = (cur); \
            (cur) = (nxt); \
        } \
        BITS_LOAD(nxt, rp); \
    }

#define BITS_SKIP(n, cur, nxt, pos, rp) \
    { \
        (pos) += (n); \
        if ((pos) >= 32) { \
            (pos) -= 32; \
            (cur) = (nxt) << (pos); \
            BITS_LOAD(nxt, rp); \
        } else { \
            (cur) <<= (n); \
        } \
    }

/* The next n bits without consuming them. */
#define BITS_PEEK(dst, n, cur, nxt, pos) \
    do { \
        (dst) = (cur) >> (32 - (n)); \
        if ((pos) > 32 - (n)) { \
            (dst) |= (nxt) >> (64 - (n) - (pos)); \
        } \
    } while (0)

#define BITS_GET(dst, n, cur, nxt, pos, rp) \
    { \
        if ((pos) >= 32 - (n)) { \
            (pos) -= 32 - (n); \
            if ((pos) != 0) { \
                (cur) |= (nxt) >> ((n) - (pos)); \
                (dst) = (cur) >> (32 - (n)); \
                (cur) = (nxt) << (pos); \
            } else { \
                (dst) = (cur) >> (32 - (n)); \
                (cur) = (nxt); \
            } \
            BITS_LOAD(nxt, rp); \
        } else { \
            (dst) = (cur) >> (32 - (n)); \
            (pos) += (n); \
            (cur) <<= (n); \
        } \
    }

#endif
