/* CRI MPV: errors, skipping a picture, and what the headers read last have said. */
#include "dw4/cri/mpv.h"
#include "dw4/cri/sj.h"

void mpverr_SetCodeSub(MpvErrObj *err, int code);

MpvErrObj mpv_err_global = {0};

void MPVERR_Init(void) {
    MPVERR_InitErrInf(&mpv_err_global);
}

void MPVERR_InitErrInf(MpvErrObj *err) {
    err->fn = 0;
    err->arg = 0;
    err->code = 0;
    err->skipReqCnt = 0;
    err->skipPicCnt = 0;
}

int MPV_SetErrFunc(MpvHn *mpv, MpvErrFn fn, void *obj) {
    MpvErrObj *err;
    int status = MPVLIB_CheckHn(mpv);

    if (status != 0) {
        return MPVERR_SetCode(0, MPV_ERR_HN(MPV_FN_SET_ERR_FUNC));
    }
    err = &mpv->err;
    err->fn = fn;
    err->arg = obj;
    return status;
}

int MPV_GetErrInf(MpvHn *mpv, MpvErrObj *out) {
    int status = MPVLIB_CheckHn(mpv);

    if (status != 0) {
        return MPVERR_SetCode(0, MPV_ERR_HN(MPV_FN_GET_ERR_INF));
    }
    *out = mpv->err;
    return status;
}

int MPVERR_SetCode(MpvHn *mpv, int code) {
    if (mpv == 0) {
        mpverr_SetCodeSub(&mpv_err_global, code);
    } else {
        mpverr_SetCodeSub(&mpv->err, code);
    }
    return code;
}

/* Records code and, when it is an error, passes it to the error callback. */
void mpverr_SetCodeSub(MpvErrObj *err, int code) {
    err->code = code;
    if (code != 0 && err->fn != 0) {
        err->fn(err->arg, code);
    }
}

/* Decodes a picture from memory through a temporary memory stream joint; *used gets the bytes taken. */
int MPV_DecodeFrm(MpvHn *mpv, SjChunk *buf, int *used, struct SfdFrmPara *para) {
    SjObj *sj = SJMEM_Create(buf->data, buf->len);
    int result;

    if (sj == 0) {
        return -1;
    }
    result = MPV_DecodeFrmSj(mpv, sj, para);
    *used = buf->len - SJ_GetNumData(sj, SJ_LIN_DATA);
    SJ_Destroy(sj);
    return result;
}

/* Finds the next picture, group, sequence header or sequence end in a buffer; *ofst gets its offset,
 * or the buffer's length when there is none. */
int MPV_SkipFrm(MpvHn *mpv, SjChunk *buf, int *ofst) {
    char *data;
    int len;
    char *hit;
    int code;

    if (MPVLIB_CheckHn(mpv) != 0) {
        return MPVERR_SetCode(0, MPV_ERR_HN(MPV_FN_SKIP_FRM));
    }
    data = buf->data;
    len = buf->len;
    hit = MPV_SearchDelim(data, len, MPV_DLM_M_PIC);
    code = MPV_ERR_NO_DELIM;
    if (hit == 0) {
        *ofst = len;
    } else {
        *ofst = hit - data;
        code = 0;
    }
    return MPVERR_SetCode(mpv, code);
}

void MPVFRM_Init(void) {
}

/* No macroblock decoder is in this library. */
int MPV_DecodeFrmSj(MpvHn *mpv, SjObj *sj, struct SfdFrmPara *para) {
    return -1;
}

/* As MPV_SkipFrm, skipping through a stream joint up to the delimiter. */
int MPV_SkipFrmSj(MpvHn *mpv, SjObj *sj) {
    int code;
    int kind;

    if (MPVLIB_CheckHn(mpv) != 0) {
        return MPVERR_SetCode(0, MPV_ERR_HN(MPV_FN_SKIP_FRM));
    }
    code = MPV_ERR_NO_DELIM;
    for (;;) {
        kind = MPV_GoNextDelimSj(sj);
        if (kind == 0) {
            break;
        }
        if (kind & MPV_DLM_M_PIC) {
            code = 0;
            break;
        }
        if (MPV_MoveChunk(sj, SJ_LIN_DATA, MPV_DLM_LEN) != MPV_DLM_LEN) {
            break;
        }
    }
    return MPVERR_SetCode(mpv, code);
}

int MPV_GetPicAtr(MpvHn *mpv, M2vPicAtr *out) {
    if (MPVLIB_CheckHn(mpv) != 0)
        return MPVERR_SetCode(0, MPV_ERR_HN(MPV_FN_PIC_ATR));
    *out = mpv->picInf;
    return 0;
}

int MPV_GetBitRate(MpvHn *mpv, int *bitRate) {
    if (MPVLIB_CheckHn(mpv) != 0) {
        return MPVERR_SetCode(0, MPV_ERR_HN(MPV_FN_GET_BIT_RATE));
    }
    *bitRate = mpv->bitRate;
    return 0;
}

/* The VBV buffer size in bytes, the VBV delay, and the bytes that delay holds at the bit rate
 * (-1 for a variable bit rate). */
int MPV_GetVbvBufSiz(MpvHn *mpv, int *size, int *delay, int *bytes) {
    if (MPVLIB_CheckHn(mpv) != 0) {
        return MPVERR_SetCode(0, MPV_ERR_HN(MPV_FN_GET_VBV_BUF_SIZ));
    }
    *size = mpv->vbvBufferSize * MPV_VBV_UNIT;
    *delay = mpv->vbvDelay;
    if (mpv->bitRate == MPV_BITRATE_VARIABLE) {
        *bytes = -1;
    } else {
        *bytes = mpv->vbvDelay * mpv->bitRate / (90000 * 8 / MPV_BITRATE_UNIT); /* the delay is in 1/90000 s */
    }
    return 0;
}

int MPV_GetLinkFlg(MpvHn *mpv, int *closedGop, int *brokenLink) {
    if (MPVLIB_CheckHn(mpv) != 0) {
        return MPVERR_SetCode(0, MPV_ERR_HN(MPV_FN_GET_LINK_FLG));
    }
    *closedGop = mpv->closedGop;
    *brokenLink = mpv->brokenLink;
    return 0;
}

void MPVHDEC_Init(void) {
}
