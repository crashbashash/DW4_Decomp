/* CRI MPV: the headers of an MPEG-1 video stream (ISO/IEC 11172-2, 2.4.2 and 2.4.3): sequence, group of pictures, picture, user
 * data. MPV_DecodePicAtrSj reads all of them in front of a picture, from start code to start code; for MPEG-2 it leaves
 * that to M2V (m2vhdec.c). */
#include "dw4/cri/mpv.h"
#include "dw4/cri/mpvbits.h"
#include <string.h>
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/sj.h"
#include <stdlib.h>

int mpvhdec_GetCodec(MpvHn *mpv, SjChunk *buf);
int mpvhdec_GetCurDelim(SjObj *sj);
int mpvhdec_RecoverSj(MpvHn *mpv, int mask, SjObj *sj);
int mpvhdec_DecShcSj(MpvHn *mpv, SjObj *sj);
int mpvhdec_DecGscSj(MpvHn *mpv, SjObj *sj);
int mpvhdec_DecPscSj(MpvHn *mpv, SjObj *sj);
int mpvhdec_DecEscSj(MpvHn *mpv, SjObj *sj, int type);
int mpvhdec_DecUdscSj(MpvHn *mpv, SjObj *sj, int type);
int mpvhdec_DecSeqUdsc(MpvHn *mpv, char *buf, int size);
int mpvhdec_AnalyUd(MpvHn *mpv, char *data, int len);

void MPV_SetUsrSj(MpvHn *mpv, int index, SjObj *sj, M2vUsrDatFn fn, void *obj) {
    M2vUsrSj *ent = &mpv->bufEnt[index];

    ent->sj = sj;
    ent->fn = fn;
    ent->obj = obj;
}

void MPV_SetPicUsrBuf(MpvHn *mpv, char *buf, int size) {
    M2vPicUsr *usr = &mpv->picusr;

    usr->buf = buf;
    usr->size = size;
    usr->len = 0;
}

void MPV_GetPicUsr(MpvHn *mpv, char **buf, int *len) {
    M2vPicUsr *usr = &mpv->picusr;

    if (buf != 0) {
        *buf = usr->buf;
    }
    if (len != 0) {
        *len = usr->len;
    }
}

/* Decodes the headers at the head of the stream joint, start code by start code, up to the first slice. */
int MPV_DecodePicAtrSj(MpvHn *mpv, SjObj *sj) {
    SjChunk ck;
    SjChunk head;
    int type;
    int kind;
    int err;

    if (MPVLIB_CheckHn(mpv) != 0) {
        return MPVERR_SetCode(0, MPV_ERR_HN(MPV_FN_PIC_ATR));
    }
    mpv->picusr.len = 0;
    SJ_GetChunk(sj, SJ_LIN_DATA, SJCK_LEN_MAX, &ck);
    SJ_UngetChunk(sj, SJ_LIN_DATA, &ck);
    head.data = ck.data;
    head.len = ck.len;
    if (mpvhdec_GetCodec(mpv, &head) == MPV_STRM_MPEG2) {
        return MPVM2V_DecodePicAtr(mpv, sj);
    }
    type = 0;
    for (;;) {
        err = mpvhdec_RecoverSj(mpv, MPV_DLM_ANY, sj);
        if (err != 0) {
            return MPVERR_SetCode(mpv, err);
        }
        kind = mpvhdec_GetCurDelim(sj);
        if (kind == 0 || (kind & (MPV_DLM_SLICE | MPV_DLM_FIRST_SLICE)) != 0) {
            break;
        }
        switch (kind) {
        case MPV_DLM_SEQ:
            type = MPV_DLM_SEQ;
            mpvhdec_DecShcSj(mpv, sj);
            break;
        case MPV_DLM_GOP:
            type = MPV_DLM_GOP;
            mpvhdec_DecGscSj(mpv, sj);
            break;
        case MPV_DLM_PIC:
            type = MPV_DLM_PIC;
            mpvhdec_DecPscSj(mpv, sj);
            break;
        case MPV_DLM_EXT:
            mpvhdec_DecEscSj(mpv, sj, type);
            break;
        case MPV_DLM_USR:
            mpvhdec_DecUdscSj(mpv, sj, type);
            break;
        }
    }
    return 0;
}

/* Classifies the start code at the head of the stream joint without taking any data. */
int mpvhdec_GetCurDelim(SjObj *sj) {
    SjChunk ck;

    SJ_GetChunk(sj, SJ_LIN_DATA, SJCK_LEN_MAX, &ck);
    SJ_UngetChunk(sj, SJ_LIN_DATA, &ck);
    if (ck.len < 4) {
        return 0;
    }
    return MPV_CheckDelim((unsigned char *)ck.data);
}

/* MPV_DecodePicAtrSj on a buffer, through a temporary memory stream joint; *used gets the bytes taken. */
int MPV_DecodePicAtr(MpvHn *mpv, SjChunk *buf, int *used) {
    SjObj *sj;
    int result;

    sj = SJMEM_Create(buf->data, buf->len);
    if (sj == 0) {
        return -1;
    }
    result = MPV_DecodePicAtrSj(mpv, sj);
    *used = buf->len - SJ_GetNumData(sj, SJ_LIN_DATA);
    SJ_Destroy(sj);
    return result;
}

/* The kind of the stream (MPV_STRM_*), found out once: MPEG-2 has an extension behind the sequence header. */
int mpvhdec_GetCodec(MpvHn *mpv, SjChunk *buf) {
    char *p;
    int kind;

    if (mpv->strmType != MPV_STRM_UNKNOWN) {
        return mpv->strmType;
    }
    p = MPV_SearchDelim(buf->data, buf->len, MPV_DLM_SEQ);
    if (p == 0) {
        return mpv->strmType;
    }
    p += 4;
    p = MPV_SearchDelim(p, buf->len - (p - buf->data), MPV_DLM_ANY);
    if (p == 0) {
        return mpv->strmType;
    }
    kind = MPV_CheckDelim((unsigned char *)p);
    if (kind & MPV_DLM_EXT) {
        mpv->strmType = MPV_STRM_MPEG2;
    } else if (kind != 0) {
        mpv->strmType = MPV_STRM_MPEG1;
    }
    return mpv->strmType;
}

/* The sequence header: picture size, rate, buffer size and the optional quantiser matrices of 64 bytes (skipped). cur, nxt, bit
 * and rp are the bit reader (mpvbits.h). */
int mpvhdec_DecShcSj(MpvHn *mpv, SjObj *sj) {
    M2vPicAtr *inf = &mpv->picInf;
    SjChunk *ck = &mpv->chunk;
    SjChunk rest;
    unsigned int cur, nxt;
    unsigned int val;
    int bit;
    char *rp;
    char *end;
    int i;

    mpv->usrDatLevel = MPV_UDLVL_SEQ;
    inf->shc_count++;
    SJ_GetChunk(sj, SJ_LIN_DATA, SJCK_LEN_MAX, ck);
    BITS_INIT(ck->data, cur, nxt, bit, rp);
    BITS_GET32(val, cur, nxt, bit, rp); /* the start code */
    BITS_GET(inf->horizontal_size, 12, cur, nxt, bit, rp);
    BITS_GET(inf->vertical_size, 12, cur, nxt, bit, rp);
    BITS_GET(mpv->pelAspectRatio, 4, cur, nxt, bit, rp);
    BITS_GET(val, 4, cur, nxt, bit, rp);
    inf->frame_rate_code = val;
    BITS_GET(mpv->bitRate, 18, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_GET(mpv->vbvBufferSize, 10, cur, nxt, bit, rp);
    BITS_GET1(mpv->constrainedParams, cur, nxt, bit, rp);
    BITS_GET1(val, cur, nxt, bit, rp);
    if (val != 0) {
        for (i = 0; i < 64; i++) {
            BITS_GET(val, 8, cur, nxt, bit, rp);
        }
    }
    BITS_GET1(val, cur, nxt, bit, rp);
    if (val != 0) {
        for (i = 0; i < 64; i++) {
            BITS_GET(val, 8, cur, nxt, bit, rp);
        }
    }
    inf->mb_width = (inf->horizontal_size + 15) >> 4;
    inf->mb_height = (inf->vertical_size + 15) >> 4;
    mpv->lastMbAddr = inf->mb_height * inf->mb_width - 1;
    inf->bit_rate = mpv->bitRate;
    inf->vbv_buffer_size = mpv->vbvBufferSize;
    inf->aspect_ratio_information = mpv->pelAspectRatio;
    inf->constrained_parameters_flag = mpv->constrainedParams;
    end = rp + ((bit + 7) >> 3);
    end -= 8;
    SJ_SplitChunk(ck, end - mpv->chunk.data, ck, &rest);
    SJ_PutChunk(sj, SJ_LIN_FREE, ck);
    SJ_UngetChunk(sj, SJ_LIN_DATA, &rest);
    return 0;
}

/* Decodes the group of pictures header at the head of the stream joint: its time code and flags. */
int mpvhdec_DecGscSj(MpvHn *mpv, SjObj *sj) {
    M2vPicAtr *inf = &mpv->picInf;
    SjChunk *ck = &mpv->chunk;
    SjChunk rest;
    unsigned int cur, nxt;
    unsigned int val;
    int bit;
    char *rp;
    char *end;

    mpv->usrDatLevel = MPV_UDLVL_GOP;
    inf->gsc_count++;
    SJ_GetChunk(sj, SJ_LIN_DATA, SJCK_LEN_MAX, ck);
    BITS_INIT(ck->data, cur, nxt, bit, rp);
    BITS_GET32(val, cur, nxt, bit, rp); /* the start code */
    /* the 25 bits of the time code, from the last: pictures and seconds of 6 bits each, a marker bit, minutes of 6 bits, hours
     * of 5, the drop flag */
    BITS_GET(val, 25, cur, nxt, bit, rp);
    inf->time_code_pictures = val & 0x3F;
    val >>= 6;
    inf->time_code_seconds = val & 0x3F;
    val >>= 7;
    inf->time_code_minutes = val & 0x3F;
    val >>= 6;
    inf->time_code_hours = val & 0x1F;
    inf->drop_frame_flag = val >> 5;
    BITS_GET1(mpv->closedGop, cur, nxt, bit, rp);
    BITS_GET1(mpv->brokenLink, cur, nxt, bit, rp);
    end = rp + ((bit + 7) >> 3) - 8;
    SJ_SplitChunk(ck, end - mpv->chunk.data, ck, &rest);
    SJ_PutChunk(sj, SJ_LIN_FREE, ck);
    SJ_UngetChunk(sj, SJ_LIN_DATA, &rest);
    return 0;
}

/* The picture header: temporal reference, coding type, VBV delay and the motion vector ranges of a P or B picture; the extra
 * picture bytes are skipped. An error when the header runs past the chunk. cur, nxt, bit and rp are the bit reader
 * (mpvbits.h). */
int mpvhdec_DecPscSj(MpvHn *mpv, SjObj *sj) {
    M2vPicAtr *inf = &mpv->picInf;
    SjChunk *ck = &mpv->chunk;
    SjChunk rest;
    unsigned int cur, nxt;
    unsigned int val;
    int bit;
    char *rp;
    int type;
    int rSize;
    MpvMotionRange *range;
    char *pos;
    char *end;

    mpv->usrDatLevel = MPV_UDLVL_PIC;
    SJ_GetChunk(sj, SJ_LIN_DATA, SJCK_LEN_MAX, ck);
    BITS_INIT(ck->data, cur, nxt, bit, rp);
    BITS_GET32(val, cur, nxt, bit, rp); /* the start code */
    BITS_GET(inf->temporal_reference, 10, cur, nxt, bit, rp);
    BITS_GET(val, 3, cur, nxt, bit, rp);
    inf->picture_coding_type = val;
    BITS_GET(mpv->vbvDelay, 16, cur, nxt, bit, rp);
    type = inf->picture_coding_type;
    if (type == M2V_PICTYPE_P || type == M2V_PICTYPE_B) {
        range = &mpv->fwd;
        BITS_GET1(range->fullPel, cur, nxt, bit, rp);
        BITS_GET(rSize, 3, cur, nxt, bit, rp);
        range->rSize = --rSize;
        range->shift = 27 - rSize; /* 32 bits less the 5 + rSize of a vector: moves its sign to the top */
        range->f = 1 << rSize;
    }
    if (type == M2V_PICTYPE_B) {
        range = &mpv->bwd;
        BITS_GET1(range->fullPel, cur, nxt, bit, rp);
        BITS_GET(rSize, 3, cur, nxt, bit, rp);
        range->rSize = --rSize;
        range->shift = 27 - rSize;
        range->f = 1 << rSize;
    }
    mpv->mcFunc[0] = mpv->mcFunc[2]; /* motion compensation starts out forward */
    for (;;) {
        val = cur >> 31; /* extra_bit_picture: a byte follows */
        if (val == 0) {
            BITS_SKIP(1, cur, nxt, bit, rp);
            break;
        }
        BITS_SKIP(9, cur, nxt, bit, rp); /* the bit and its byte */
        pos = rp + ((bit + 7) >> 3) - 8; /* rp is 8 bytes on: cur and nxt are read already */
        if (mpv->chunk.len <= pos - mpv->chunk.data) {
            return MPV_ERR_DATA_RECOVERED;
        }
    }
    end = rp + ((bit + 7) >> 3) - 8;
    SJ_SplitChunk(ck, end - mpv->chunk.data, ck, &rest);
    SJ_PutChunk(sj, SJ_LIN_FREE, ck);
    SJ_UngetChunk(sj, SJ_LIN_DATA, &rest);
    return 0;
}

/* Extension data is reserved in MPEG-1: skipped. The start code is taken out of the stream joint, then all up to the next one.
 * The arithmetic is what is left of a bit reader; base ends up at ck->data + 4. */
int mpvhdec_DecEscSj(MpvHn *mpv, SjObj *sj, int type) {
    SjChunk *ck = &mpv->chunk;
    SjChunk rest;
    char *base;
    int bits;

    SJ_GetChunk(sj, SJ_LIN_DATA, SJCK_LEN_MAX, ck);
    base = (char *)((int)ck->data & ~3);
    bits = (ck->data - base) * 8;
    base += bits >> 3;
    base += 4;
    SJ_SplitChunk(ck, base - ck->data, ck, &rest);
    SJ_PutChunk(sj, SJ_LIN_FREE, ck);
    SJ_UngetChunk(sj, SJ_LIN_DATA, &rest);
    MPV_GoNextDelimSj(sj);
    return 0;
}

/* Decodes the user data at the head of the stream joint and moves past it: past the start code first, then up to the next one.
 * The arithmetic is what is left of a bit reader; base ends up at ck->data + 4. */
int mpvhdec_DecUdscSj(MpvHn *mpv, SjObj *sj, int type) {
    SjChunk *ck = &mpv->chunk;
    SjChunk rest;
    char *base;
    int bits;
    int ret;

    SJ_GetChunk(sj, SJ_LIN_DATA, SJCK_LEN_MAX, ck);
    base = (char *)((int)ck->data & ~3);
    bits = (ck->data - base) * 8;
    ret = mpvhdec_AnalyUd(mpv, ck->data, mpv->chunk.len);
    base += 8;
    base += bits >> 3;
    base -= 4;
    SJ_SplitChunk(ck, base - ck->data, ck, &rest);

    SJ_PutChunk(sj, SJ_LIN_FREE, ck);
    SJ_UngetChunk(sj, SJ_LIN_DATA, &rest);
    MPV_GoNextDelimSj(sj);
    return ret;
}

/* Puts the user data in data[0..len) into the stream joint registered for the header it follows, tells that one's callback, and
 * keeps a picture's for MPV_GetPicUsr. -1 when no start code ends it within len. */
int mpvhdec_AnalyUd(MpvHn *mpv, char *data, int len) {
    int result = 0;
    MpvUdLevel level = mpv->usrDatLevel;
    int used;
    int incomplete;
    SjChunk ck;
    SjChunk rest;
    SjObj *sj;
    int kept;

    /* the length, start code included: up to the next start code */
    for (used = 4; used < len - 3; used++) {
        if (MPV_CheckDelim((unsigned char *)(data + used)) != 0) {
            break;
        }
    }
    incomplete = -1;
    if (used != len - 3) {
        incomplete = 0;
    }
    if (level == MPV_UDLVL_SEQ) {
        result = mpvhdec_DecSeqUdsc(mpv, data, used);
    }
    sj = mpv->bufEnt[level].sj;
    if (sj != 0) {
        SJ_GetChunk(sj, SJ_LIN_FREE, used, &ck);
        memcpy(ck.data, data, ck.len);
        SJ_PutChunk(sj, SJ_LIN_DATA, &ck);
        if (ck.len < used) { /* round the ring's end */
            SJ_GetChunk(sj, SJ_LIN_FREE, used - ck.len, &rest);
            memcpy(rest.data, data + ck.len, rest.len);
            SJ_PutChunk(sj, SJ_LIN_DATA, &rest);
        }
        if (mpv->bufEnt[level].fn != 0) {
            mpv->bufEnt[level].fn(mpv->bufEnt[level].obj, level);
        }
    }
    if (level == MPV_UDLVL_PIC) {
        if (mpv->picusr.buf != 0) {
            kept = mpv->picusr.size;
            if (used < kept) {
                kept = used;
            }
            mpv->picusr.len = kept;
            memcpy(mpv->picusr.buf, data, kept);
        }
    }
    if (result != 0) {
        return result;
    }
    return incomplete;
}

/* a tag in the user data: its name, and where its numbers are, each as text in so many characters */
#define USRTAG_LEN 7
#define USRTAG_VALUE 16
#define USRTAG_NUM_LEN 8

/* The user data of a sequence header may have two tags of CRI's encoder: "IDCPREC", whether the IDCT is to be precise, and
 * "STCCODE", three numbers nothing reads. */
int mpvhdec_DecSeqUdsc(MpvHn *mpv, char *buf, int size) {
    int len = size - MPV_DLM_LEN;
    char *text = buf + MPV_DLM_LEN;
    int i;
    char *tag;

    for (i = 0; i < len; ) {
        tag = text + i;
        i++;
        if (strncmp(tag, "IDCPREC", USRTAG_LEN) == 0)
            mpv->idcPrec = atoi(tag + USRTAG_VALUE) != 0 ? 3 : 0; /* 3: precise */
        if (strncmp(tag, "STCCODE", USRTAG_LEN) == 0) {
            mpv->stc[0] = atoi(tag + USRTAG_VALUE);
            mpv->stc[1] = atoi(tag + USRTAG_VALUE + USRTAG_NUM_LEN);
            mpv->stc[2] = atoi(tag + USRTAG_VALUE + 2 * USRTAG_NUM_LEN);
        }
        if (MPV_CheckDelim((unsigned char *)tag) != 0)
            break;
    }
    return 0;
}

/* Moves a (data, remaining, offset) cursor to the next start code and returns its class; with none the
 * whole remainder is skipped and 0 returned. */
int MPVHDEC_GoNextDelim(char **data, int *remaining, int *offset) {
    char *found;
    int skip;
    int kind;

    found = MPV_SearchDelim(*data, *remaining, MPV_DLM_ANY);
    kind = 0;
    if (found == 0) {
        skip = *remaining;
    } else {
        kind = MPV_CheckDelim((unsigned char *)found);
        skip = found - *data;
    }
    *remaining -= skip;
    *data += skip;
    *offset += skip;
    return kind;
}

/* Consumes the stream joint up to its next start code and returns that code's class (0 when the data
 * runs out; the last three bytes are kept for a start code split across chunks). */
int MPV_GoNextDelimSj(SjObj *sj) {
    SjChunk ck;
    SjChunk rest;
    char *p;
    int kind;

    for (;;) {
        SJ_GetChunk(sj, SJ_LIN_DATA, SJCK_LEN_MAX, &ck);
        if (ck.len < 4) {
            SJ_UngetChunk(sj, SJ_LIN_DATA, &ck);
            kind = 0;
            break;
        }
        p = MPV_SearchDelim(ck.data, ck.len, MPV_DLM_ANY);
        if (p == 0) {
            SJ_SplitChunk(&ck, ck.len - 3, &ck, &rest);
            SJ_PutChunk(sj, SJ_LIN_FREE, &ck);
            SJ_UngetChunk(sj, SJ_LIN_DATA, &rest);
        } else {
            kind = MPV_CheckDelim((unsigned char *)p);
            SJ_SplitChunk(&ck, p - ck.data, &ck, &rest);
            SJ_PutChunk(sj, SJ_LIN_FREE, &ck);
            SJ_UngetChunk(sj, SJ_LIN_DATA, &rest);
            break;
        }
    }
    return kind;
}

/* Skips to the next start code in mask; a pending skip request is counted, and is an error unless
 * MPV_COND_RECOVER is on. */
int mpvhdec_RecoverSj(MpvHn *mpv, int mask, SjObj *sj) {
    MpvErrObj *err = &mpv->err;
    int recover = mpv->cond[MPV_COND_RECOVER];
    int result;
    int kind;

    if (mpv->skipReq != 0) {
        mpv->skipReq = 0;
        mpv->skipCnt += 1;
        err->skipReqCnt += 1;
        if (recover == 0) {
            return MPV_ERR_DATA;
        }
        err->skipPicCnt += 1;
    }
    result = (recover == 0) ? MPV_ERR_DATA : MPV_ERR_DATA_RECOVERED;
    do {
        kind = MPV_GoNextDelimSj(sj);
        if (kind == 0) {
            break;
        }
        if (kind & mask) {
            result = 0;
            break;
        }
    } while (MPV_MoveChunk(sj, SJ_LIN_DATA, 4) == 4);
    return result;
}

/* Takes n bytes from a line of the stream joint and puts them to the other line; returns how many moved. */
int MPV_MoveChunk(SjObj *sj, int line, int n) {
    SjChunk ck;
    int other = line == SJ_LIN_FREE;

    SJ_GetChunk(sj, line, n, &ck);
    SJ_PutChunk(sj, other, &ck);
    return ck.len;
}

/* Nothing calls these two, and what they were for is not known. */
int mpvhdec_ReturnZero1(void) {
    return 0;
}

int mpvhdec_ReturnZero2(void) {
    return 0;
}
