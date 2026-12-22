/* CRI MPS: the parser of MPEG-1 system streams (ISO/IEC 11172-1, 2.4.3): pack header, system header, packet header. It reads
 * headers only; the caller takes the data behind a packet header itself. */
#include "dw4/cri/mps.h"
#include "dw4/cri/mpsbits.h"

int mpsdec_DecOneHd(MpsHn *mps, unsigned char *pos, int n, int *len, int *flags);
void mpsdec_DecPackHd(MpsHn *mps, unsigned char *pos, int *len);
void mpsdec_DecSysHd(MpsHn *mps, unsigned char *pos, int *len);
void mpsdec_DecPketHd(MpsHn *mps, unsigned char *pos, int *len, int pketLenSize);
unsigned char *mpsdmx_SearchStartCode(unsigned char *p, int size, unsigned char code);

int MPS_SetPketLenField(MpsHn *mps, int size) {
    int result = MPSLIB_CheckHn(mps);

    if (result != 0) {
        return MPSLIB_SetErr(0, MPS_ERR_DEC_HN(MPS_FN_SET_PKET_LEN_FIELD));
    }
    mps->pketLenSize = size;
    return result;
}

void MPS_SetSystemFn(MpsHn *mps, MpsSysHdFn fn, void *obj) {
    if (MPSLIB_CheckHn(mps) == 0) {
        mps->sysHdFn = fn;
        mps->sysHdObj = obj;
    }
}

void MPS_SetPsMapFn(MpsHn *mps, MpsCbFn fn, void *obj) {
    if (MPSLIB_CheckHn(mps) == 0) {
        mps->psMapFn = fn;
        mps->psMapObj = obj;
    }
}

void MPS_SetPesFn(MpsHn *mps, MpsCbFn fn, void *obj) {
    if (MPSLIB_CheckHn(mps) == 0) {
        mps->pesFn = fn;
        mps->pesObj = obj;
    }
}

/* Parses the headers at pos, up to and with the first packet header: *len their bytes, *flags the kinds met (MPS_SC_*). */
int MPS_DecHd(MpsHn *mps, unsigned char *pos, int n, int *len, int *flags) {
    *len = 0;
    *flags = 0;
    if (MPSLIB_CheckHn(mps) != 0) {
        return MPSLIB_SetErr(0, MPS_ERR_DEC_HN(MPS_FN_DEC_HD));
    }
    return mps->decode(mps, pos, n, len, flags);
}

int MPSDEC_DecHdMpeg1(MpsHn *mps, unsigned char *pos, int n, int *len, int *flags) {
    int hdLen;
    int hdFlags;
    int more;
    int found;
    int kind;
    MpsSysHd *sysHd;

    while (n >= 4) {
        more = mpsdec_DecOneHd(mps, pos, n, &hdLen, &hdFlags);
        found = *flags | hdFlags;
        pos += hdLen;
        n -= hdLen;
        *len += hdLen;
        *flags = found;
        if (more == 0) break;
    }
    if (*flags & MPS_SC_SYSHDR) {
        sysHd = &mps->sysHd;
        kind = 0;
        if (sysHd->audioBound == 0) {
            kind = (sysHd->videoBound != 0) ? 1 : 2;
        }
        mps->sysHdKind[kind] = *sysHd;
    }
    return 0;
}

/* Parses the unit at pos; returns non-zero when decoding may go on past it (a pack or system header). */
int mpsdec_DecOneHd(MpsHn *mps, unsigned char *pos, int n, int *len, int *flags) {
    int more;
    int kind;

    *len = 0;
    kind = MPS_CheckDelim(pos);
    *flags = kind;
    more = 0;
    switch (kind) {
    case MPS_SC_PACK:
        more = 1;
        mpsdec_DecPackHd(mps, pos, len);
        break;
    case MPS_SC_SYSHDR:
        more = 1;
        mpsdec_DecSysHd(mps, pos, len);
        break;
    case MPS_SC_PES:
        mpsdec_DecPketHd(mps, pos, len, mps->pketLenSize);
        if (mps->pesFn != 0) {
            mps->pesFn(mps->pesObj, (unsigned char)mps->pes.streamId);
        }
        break;
    }
    return more;
}

/* The pack header of an MPEG-1 system stream: a 33-bit system clock reference and the mux rate. */
void mpsdec_DecPackHd(MpsHn *mps, unsigned char *pos, int *len) {
    MpsPackHd *pack = &mps->pack;
    unsigned int cur, nxt;
    int bit;
    char *rp;
    unsigned int prefix, scrHi, scrMid, scrLo, muxRate;

    BITS_INIT(pos + 4, cur, nxt, bit, rp);
    BITS_GET2(prefix, cur, nxt, bit, rp);
    BITS_SKIP(2, cur, nxt, bit, rp);
    BITS_GET(scrHi, 3, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_GET(scrMid, 15, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_GET(scrLo, 15, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_GET(muxRate, 22, cur, nxt, bit, rp);
    pack->scr = ((long long)(scrHi & 7) << 30) | ((long long)(scrMid & 0x7fff) << 15) | (scrLo & 0x7fff);
    pack->isMpeg1 = prefix == 0;
    pack->muxRate = muxRate;
    *len = 12;
}

/* The system header: bounds and flags, then one P-STD buffer bound per stream (3 bytes, the first bit set); the system-header
 * callback gets them all. *len is its length. cur, nxt, bit and rp are the bit reader (mpsbits.h). */
void mpsdec_DecSysHd(MpsHn *mps, unsigned char *pos, int *len) {
    MpsSysHd *sysHd = &mps->sysHd;
    MpsSysHdInf inf;
    unsigned int cur, nxt;
    int bit;
    char *rp;
    unsigned int streamId, bufferBoundScale, bufferSizeBound, reserved;
    unsigned char *end;
    unsigned char *next;

    BITS_INIT(pos + 4, cur, nxt, bit, rp);
    BITS_GET(sysHd->headerLength, 16, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_GET(sysHd->rateBound, 22, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_GET(sysHd->audioBound, 6, cur, nxt, bit, rp);
    BITS_GET1(sysHd->fixedFlag, cur, nxt, bit, rp);
    BITS_GET1(sysHd->cspsFlag, cur, nxt, bit, rp);
    BITS_GET1(sysHd->audioLockFlag, cur, nxt, bit, rp);
    BITS_GET1(sysHd->videoLockFlag, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_GET(sysHd->videoBound, 5, cur, nxt, bit, rp);
    BITS_GET(reserved, 8, cur, nxt, bit, rp);
    inf.streamCount = 0;
    while ((int)cur < 0) {
        BITS_GET(streamId, 8, cur, nxt, bit, rp);
        BITS_SKIP(2, cur, nxt, bit, rp);
        BITS_GET1(bufferBoundScale, cur, nxt, bit, rp);
        BITS_GET(bufferSizeBound, 13, cur, nxt, bit, rp);
        inf.stream[inf.streamCount].streamId = streamId;
        inf.stream[inf.streamCount].bufferBoundScale = bufferBoundScale;
        inf.stream[inf.streamCount].bufferSizeBound = bufferSizeBound;
        inf.streamCount++;
    }
    end = (unsigned char *)rp + ((bit + 7) >> 3);
    next = end - 8;
    *len = next - pos;
    /* one byte too much in front of the next packet belongs to the header */
    if (MPS_CheckDelim(next) == 0 && MPS_CheckDelim(end - 7) == MPS_SC_PES) {
        *len += 1;
    }
    if (mps->sysHdFn != 0) {
        inf.rateBound = sysHd->rateBound;
        inf.audioBound = sysHd->audioBound;
        inf.fixedFlag = sysHd->fixedFlag;
        inf.cspsFlag = sysHd->cspsFlag;
        inf.audioLockFlag = sysHd->audioLockFlag;
        inf.videoLockFlag = sysHd->videoLockFlag;
        inf.videoBound = sysHd->videoBound;
        inf.packetRateRestrictionFlag = reserved >> 7;
        inf.reserved = reserved & 0x7F;
        mps->sysHdFn(mps->sysHdObj, &inf);
    }
}

/* A time stamp, in the locals of mpsdec_DecPketHd: 4 bits that say which it is, then 33 bits in three parts with a marker bit
 * behind each. */
#define GET_TIME_STAMP(dst) \
    { \
        BITS_SKIP(4, cur, nxt, bit, rp); \
        BITS_GET(tsHi, 3, cur, nxt, bit, rp); \
        BITS_SKIP(1, cur, nxt, bit, rp); \
        BITS_GET(tsMid, 15, cur, nxt, bit, rp); \
        BITS_SKIP(1, cur, nxt, bit, rp); \
        BITS_GET(tsLo, 15, cur, nxt, bit, rp); \
        BITS_SKIP(1, cur, nxt, bit, rp); \
        (dst) = ((long long)(tsHi & 7) << 30) | ((long long)(tsMid & 0x7fff) << 15) | (tsLo & 0x7fff); \
    }

/* The packet header of an MPEG-1 PES packet: stream id, length (of 2 or 4 bytes), the optional P-STD buffer size and the
 * time stamps. cur, nxt, bit and rp are the bit reader (mpsbits.h). */
void mpsdec_DecPketHd(MpsHn *mps, unsigned char *pos, int *len, int pketLenSize) {
    MpsPesInf *pes = &mps->pes;
    unsigned int cur, nxt;
    int bit;
    char *rp;
    unsigned int streamId, bufferBoundScale, bufferSizeBound, tsHi, tsMid, tsLo, peek;
    int streamKind, streamNo;
    int headerBase;
    unsigned char *end;

    BITS_INIT(pos + 3, cur, nxt, bit, rp);
    BITS_GET(streamId, 8, cur, nxt, bit, rp);
    pes->streamId = streamId;
    if (streamId - MPS_STMID_VIDEO < MPS_NSTM_VIDEO) {
        streamKind = MPS_PES_VIDEO;
        streamNo = streamId - MPS_STMID_VIDEO;
    } else if (streamId - MPS_STMID_AUDIO < MPS_NSTM_AUDIO) {
        streamKind = MPS_PES_AUDIO;
        streamNo = streamId - MPS_STMID_AUDIO;
    } else if (streamId == MPS_STMID_PRV1) {
        streamKind = MPS_PES_PRIVATE;
        streamNo = 1;
    } else if (streamId == MPS_STMID_PRV2) {
        streamKind = MPS_PES_PRIVATE;
        streamNo = 2;
    } else if (streamId == MPS_STMID_PADDING) {
        streamKind = MPS_PES_PADDING;
        streamNo = 0;
    } else {
        streamKind = MPS_PES_OTHER;
        streamNo = 0;
    }
    pes->streamKind = streamKind;
    pes->streamNo = streamNo;
    if (pketLenSize == 2) {
        BITS_GET(pes->packetLength, 16, cur, nxt, bit, rp);
        headerBase = 6;
    } else {
        BITS_GET32(pes->packetLength, cur, nxt, bit, rp);
        headerBase = 8;
    }
    if (streamId - MPS_STMID_PADDING < 2) { /* padding and private stream 2 have nothing more */
        *len = headerBase;
        pes->dataSize = pes->packetLength;
        return;
    }
    for (;;) {
        BITS_PEEK(peek, 8, cur, nxt, bit);
        if (peek != 0xFF) { /* stuffing */
            break;
        }
        BITS_SKIP(8, cur, nxt, bit, rp);
    }
    BITS_PEEK(peek, 2, cur, nxt, bit);
    if (peek == 1) { /* the buffer size, in units of 128 or 1024 bytes */
        BITS_SKIP(2, cur, nxt, bit, rp);
        BITS_GET1(bufferBoundScale, cur, nxt, bit, rp);
        BITS_GET(bufferSizeBound, 13, cur, nxt, bit, rp);
        bufferSizeBound <<= 7;
        if (bufferBoundScale != 0) {
            bufferSizeBound <<= 3;
        }
        pes->stdBufferSize = bufferSizeBound;
    }
    BITS_PEEK(peek, 4, cur, nxt, bit);
    if (peek == 2) { /* a PTS alone */
        GET_TIME_STAMP(pes->pts);
        pes->dts = -1;
    } else if (peek == 3) { /* a PTS and a DTS */
        GET_TIME_STAMP(pes->pts);
        GET_TIME_STAMP(pes->dts);
    } else { /* neither: one byte, 0x0F */
        BITS_SKIP(8, cur, nxt, bit, rp);
        pes->pts = -1;
        pes->dts = -1;
    }
    end = (unsigned char *)rp + ((bit + 7) >> 3) - 8;
    *len = end - pos;
    pes->dataSize = pes->packetLength + headerBase - *len;
}

/* The kind of the start code at p (MPS_SC_*), 0 when there is none. */
int MPS_CheckDelim(unsigned char *p) {
    unsigned char code;

    if (p[0] == 0 && p[1] == 0 && p[2] == 1) {
        code = p[3];
        switch (code) {
        case 0xBA: return MPS_SC_PACK;
        case 0xBB: return MPS_SC_SYSHDR;
        case 0xB9: return MPS_SC_END;
        }
        if (code >= 0xBC) return MPS_SC_PES;
    }
    return 0;
}

/* Whether the first pack header in buf is an MPEG-1 one (its SCR field starts with the bits 00). */
int MPS_IsMpeg1(unsigned char *buf, int size) {
    unsigned char *p = mpsdmx_SearchStartCode(buf, size, 0xBA);

    if (p == 0) {
        return 0;
    }
    p += 4;
    size -= p - buf;
    if (size <= 0) {
        return 0;
    }
    return (*p >> 6) == 0;
}

/* Returns the first start code 00 00 01 <code> in the size bytes at p, or 0. */
unsigned char *mpsdmx_SearchStartCode(unsigned char *p, int size, unsigned char code) {
    int i;

    for (i = 0; i + 3 < size; i++, p++) {
        if (p[0] == 0 && p[1] == 0 && p[2] == 1 && p[3] == code) {
            return p;
        }
    }
    return 0;
}

void MPSGET_Init(void) {
}

void MPSGET_Finish(void) {
}
