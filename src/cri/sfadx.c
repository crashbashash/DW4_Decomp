/* SFADXT: the ADX audio module of an SFD handle, on ADXT, CRI's ADX player. Each server step moves audio from the demultiplexer's
 * ring into a stream joint that ADXT plays. At the start, headers and silence are taken out and the first sample is
 * brought to the time of the first picture: sfadxt_ExcludeSilence, sfadxt_ExcludeHdr and sfadxt_AdjustSync follow each
 * other as SfdAdxCtx.step, and sfadxt_CopyData stays. The audio played is then the handle's clock (sfadxt_GetTime). */
#include "dw4/cri/sj.h"
#include "dw4/cri/mcp.h"
#include <string.h>
#include <math.h>
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/sfdply.h"
#include "dw4/cri/sfadxt.h"
#include "dw4/cri/adxdcd.h"

#define LOG_1000 6.90775528f         /* log(1000): SFTIM_SPEED_NORMAL */
#define CENTS_PER_LOG 1731.23405f    /* 1200 / log(2): cents are 1200 to an octave */

#define ADX_HDR_LEN 288           /* the header CRI's encoder writes, ending in "(c)CRI" */
#define SFADXT_COPY_MAX 0x19000   /* bytes copied in a server step */
#define MUXVER_ADX_HDR 108        /* from version 1.08 the multiplexer leaves the ADX header in the stream, and no silence before it */

int sfadxt_stat = 0;

static SfdAdxCfg sfadxt_para;
static int sfadxt_adxterr;

int SFADXT_Init(void);
int SFADXT_Finish(void);
void SFADXT_ExecServer(SfdPly *hn);
int SFADXT_Destroy(SfdPly *hn);
int SFADXT_Standby(void);
int SFADXT_Start(SfdPly *hn);
int SFADXT_Pause(SfdPly *hn, unsigned int mode);
void SFADXT_GetWrite(SfdPly *hn);
void SFADXT_AddWrite(SfdPly *hn);
void SFADXT_GetRead(SfdPly *hn);
void SFADXT_AddRead(SfdPly *hn);
int SFADXT_Seek(SfdPly *hn);

void SFADXT_SetOutPan(SfdPly *hn, int ch, int pan);
int SFADXT_GetOutPan(SfdPly *hn, int ch);
void SFADXT_SetOutVol(SfdPly *hn, int vol);
int SFADXT_GetOutVol(SfdPly *hn);
void SFADXT_SetSpeed(SfdPly *hn, int speed);
void sfadxt_HeadDecCallBack(SfdPly *hn);
int sfadxt_ExecServerSub(SfdPly *hn);
void sfadxt_PrepSupply(SfdPly *hn);
int sfadxt_SupplyData(SfdPly *hn, int *avail);
void sfadxt_GetFreeChunk(SjObj *sj, int n, SjChunk *ck);
void sfadxt_PutDataChunk(SjObj *sj, int len, SjChunk *ck);
void sfadxt_CopyData(SfdPly *hn, char *buf, int size, int *used);
void sfadxt_AdjustSync(SfdPly *hn, char *buf, int size, int *used);
int sfadxt_AdjDiscard(char *buf, int length, int *end);
int sfadxt_InsertSilence(SfdPly *hn, int nch, int nsmpl);
void sfadxt_ExcludeHdr(SfdPly *hn, char *buf, int size, int *used);
char *sfadxt_SearchAlign(SfdPly *hn, char *buf, int size);
void sfadxt_ExcludeSilence(SfdPly *hn, char *buf, int size, int *used);
int sfadxt_GetNchSfreq(SfdPly *hn, int *nch, int *sfreq);
void sfadxt_ChkPrepFlg(SfdPly *hn);
int sfadxt_IsPrepEnd(SfdPly *hn);
void sfadxt_ChkTermFlg(SfdPly *hn, int avail);
int sfadxt_RingGetRead(SfdPly *hn, char **addr, int *size);
int sfadxt_RingAddRead(SfdPly *hn, int n);
void sfadxt_UpdateFlowCnt(SfdPly *hn);
int sfadxt_GetTermSrc(SfdPly *hn);
int sfadxt_GetTermDst(SfdPly *hn);
void sfadxt_SetTermDst(SfdPly *hn, int value);
void sfadxt_SetAdxtHd(SfdPly *hn);
int sfadxt_IsEndDecinfo(AdxtObj *adxt);
void sfadxt_SetSvrFreq(SfdPly *hn);
int sfadxt_InitInf(SfdPly *hn, SfdAdxCtx *ctx);
int SFADXT_Create(SfdPly *hn);
AdxtObj *sfadxt_CreateEx(SfdAdxCfg *cfg);
AdxtObj *sfadxt_RestoreAdxtHn(void);
void sfadxt_SetTimeFn(SfdPly *hn);
int sfadxt_GetTime(void *sfd, int *time, int *unit);
void sfadxt_GetTimeTst(SfdTst *tst, AdxtObj *adxt, int *time, int *unit);
int sfadxt_DestroySub(AdxtObj *adxt);
int sfadxt_SaveAdxtHn(AdxtObj *adxt);
int SFADXT_Stop(SfdPly *hn);
void sfadxt_WaitStart(SfdPly *hn, int wait);
void sfadxt_DoPause(SfdPly *hn, int sw);
void sfadxt_WtPause(AdxtObj *adxt, SfdTst *tst, int sw);
void sfadxt_GetTimeOneFrmAudio(SfdPly *hn, int *nsmpl, int sfreq);
SfdRecAudio *sfadxt_GetHd(SfdPly *hn);

const SfdTrnFn SFD_tr_ad_adxt[14] = {
    SFADXT_Init,
    SFADXT_Finish,
    (SfdTrnFn)SFADXT_ExecServer,
    SFADXT_Create,
    SFADXT_Destroy,
    SFADXT_Standby,
    SFADXT_Start,
    SFADXT_Stop,
    SFADXT_Pause,
    (SfdTrnFn)SFADXT_GetWrite,
    (SfdTrnFn)SFADXT_AddWrite,
    (SfdTrnFn)SFADXT_GetRead,
    (SfdTrnFn)SFADXT_AddRead,
    SFADXT_Seek
};

/* a silent ADX frame */
static const char sfadx_silent_block[ADX_BLK_LEN] = {0};

#define COPYRIGHT_LEN 6     /* "(c)CRI" */

/* Whether an ADX stream begins here: the header's mark, and CRI's name at its end. *headerSize is the header's length. */
int SFADXT_IsHeader(unsigned char *header, int length, int *headerSize) {
    *headerSize = ADX_HDR_LEN;
    if (length < ADX_HDR_LEN) {
        return 0;
    }
    if (header[0] != ADX_MARK_HEADER >> 8) {
        return 0;
    }
    if (header[1] != (ADX_MARK_HEADER & 0xFF)) {
        return 0;
    }
    return strncmp(header + ADX_HDR_LEN - COPYRIGHT_LEN, "(c)CRI", COPYRIGHT_LEN) == 0;
}

/* Whether the block here is an ADX stream's footer; it is as long as a block. */
int SFADXT_IsEndcode(unsigned char *header, int length, int *headerSize) {
    *headerSize = ADX_BLK_LEN;
    if (length < ADX_BLK_LEN) {
        return 0;
    }
    if (header[0] != ADX_MARK_FOOTER >> 8) {
        return 0;
    }
    return header[1] == (ADX_MARK_FOOTER & 0xFF);
}

void SFADXT_SetOutPan(SfdPly *hn, int ch, int pan) {
    ADXT_SetOutPan(hn->trn[SFD_TR_AUDIO].hn.adxt->adxt, ch, pan);
}

int SFADXT_GetOutPan(SfdPly *hn, int ch) {
    return ADXT_GetOutPan(hn->trn[SFD_TR_AUDIO].hn.adxt->adxt, ch);
}

void SFADXT_SetOutVol(SfdPly *hn, int vol) {
    ADXT_SetOutVol(hn->trn[SFD_TR_AUDIO].hn.adxt->adxt, vol);
}

int SFADXT_GetOutVol(SfdPly *hn) {
    return ADXT_GetOutVol(hn->trn[SFD_TR_AUDIO].hn.adxt->adxt);
}

/* Transposes the sound by the speed: 1200 cents, an octave, for twice the speed. */
void SFADXT_SetSpeed(SfdPly *hn, int speed) {
    AdxtObj *adxt = hn->trn[SFD_TR_AUDIO].hn.adxt->adxt;
    int semitones;
    int cents;
    float transpose;
    if (adxt == 0) {
        return;
    }
    if (speed == SFTIM_SPEED_NORMAL) {
        semitones = 0;
        cents = 0;
    } else {
        transpose = (logf(speed) - LOG_1000) * CENTS_PER_LOG;
        semitones = transpose * 0.01f; /* a semitone has 100 cents */
        cents = (int)transpose - semitones * 100;
    }
    ADXT_SetTranspose(adxt, semitones, cents);
    return;
}

void SFD_SetAdxtPara(SfdAdxCfg *cfg) {
    sfadxt_para.bsize = cfg->bsize;
    sfadxt_para.buf = (char *)(((int)cfg->buf + 31) & ~31);
    sfadxt_para.xsize = cfg->xsize;
    sfadxt_para.maxnch = cfg->maxnch;
    sfadxt_para.work = (char *)(((int)cfg->work + 31) & ~31);
    sfadxt_para.rsv = cfg->rsv;
    sfadxt_para.worksize = cfg->worksize;
}

int SFADXT_Init(void) {
    ADXT_Init();
    SFA_Init();
    UTY_MemsetDword(&sfadxt_para, 0, sizeof(sfadxt_para) / 4);
    return 0;
}

int SFADXT_Finish(void) {
    SFA_Finish();
    ADXT_Finish();
    return 0;
}

/* Queues the length of the first file for the video module, which counts the frames of joined files by it. */
void sfadxt_HeadDecCallBack(SfdPly *hn) {
    SfdTim *tim = &hn->tim;
    AdxtObj *adxt = hn->trn[SFD_TR_AUDIO].hn.adxt->adxt;
    int nsmpl;
    int sfreq;
    if (tim->queue.wr == tim->queue.rd) {
        nsmpl = ADXT_GetNumSmpl(adxt);
        sfreq = ADXT_GetSfreq(adxt);
        if (nsmpl > 0 && sfreq > 0) {
            SFCON_WriteTotSmplQue(hn, nsmpl, sfreq);
            return;
        }
    }
}

void SFADXT_ExecServer(SfdPly *hn) {
    sfadxt_ExecServerSub(hn);
}

/* The audio module's server step, while the movie has sound and the output is not ended: moves data to ADXT, then sees what that
 * changes: prepared, ended, the header's values known. */
int sfadxt_ExecServerSub(SfdPly *hn) {
    int avail;
    int ret;
    if (SFSET_GetCond(hn, SFD_COND_AUDIO) == 0) {
        return 0;
    }
    if (sfadxt_GetTermDst(hn) == 1) {
        return 0;
    }
    sfadxt_PrepSupply(hn);
    ret = sfadxt_SupplyData(hn, &avail);
    sfadxt_ChkPrepFlg(hn);
    sfadxt_ChkTermFlg(hn, avail);
    sfadxt_SetAdxtHd(hn);
    sfadxt_SetSvrFreq(hn);
    sfadxt_HeadDecCallBack(hn);
    return ret;
}

/* The place for work before the data is moved; this build has none. */
void sfadxt_PrepSupply(SfdPly *hn) {
}

/* *avail is the audio data that was in the ring. */
int sfadxt_SupplyData(SfdPly *hn, int *avail) {
    char *addr;
    int size;
    int used;
    SfdAdxCtx *ctx;
    int ret;
    *avail = 0;
    ctx = hn->trn[SFD_TR_AUDIO].hn.adxt;
    if ((ret = sfadxt_RingGetRead(hn, &addr, &size)) != 0)
        return ret;
    *avail = size;
    ctx->step(hn, addr, size, &used);
    if ((ret = sfadxt_RingAddRead(hn, used)) != 0)
        return ret;
    sfadxt_UpdateFlowCnt(hn);
    return 0;
}

void sfadxt_GetFreeChunk(SjObj *sj, int n, SjChunk *ck) {
    SJ_GetChunk(sj, SJ_LIN_FREE, n, ck);
}

void sfadxt_PutDataChunk(SjObj *sj, int len, SjChunk *ck) {
    SjChunk rest;
    if (len == 0) {
        SJ_UngetChunk(sj, SJ_LIN_FREE, ck);
        return;
    }
    SJ_SplitChunk(ck, len, ck, &rest);
    SJ_PutChunk(sj, SJ_LIN_DATA, ck);
    SJ_UngetChunk(sj, SJ_LIN_FREE, &rest);
}

void sfadxt_CopyData(SfdPly *hn, char *buf, int size, int *used) {
    SfdAdxCtx *ctx = hn->trn[SFD_TR_AUDIO].hn.adxt;
    SjObj *sj = ctx->sj;
    SjChunk ck;
    int n;
    sfadxt_GetFreeChunk(sj, ctx->cfg.bsize, &ck);
    n = ck.len;
    if (size < n)
        n = size;
    if (n > SFADXT_COPY_MAX)
        n = SFADXT_COPY_MAX;
    MEM_Copy(ck.data, buf, n);
    sfadxt_PutDataChunk(sj, n, &ck);
    ctx->total += n;
    *used = n;
}

/* Brings the start of the audio to that of the video: drops the samples that lie before the first picture, or puts silence in
 * front. skipsmpl counts the samples left out so far, less the silence. While the first picture is not decoded, only samples
 * are dropped. */
void sfadxt_AdjustSync(SfdPly *hn, char *buf, int size, int *used) {
    SfdTim *tim = &hn->tim;
    SfdAdxCtx *ctx;
    int nch;
    int sfreq;
    int decoded;
    int end;
    int endlen;
    int astart;
    int vstart;
    int diff;
    int dropped;
    int need;
    int len;
    int silence;
    int inserted;
    *used = 0;
    ctx = hn->trn[SFD_TR_AUDIO].hn.adxt;
    if (sfadxt_GetNchSfreq(hn, &nch, &sfreq) != 0) {
        ctx->step = sfadxt_CopyData;
        return;
    }
    astart = SFTIM_GetAudioStartSample(tim, sfreq);
    if (astart < 0)
        return;
    if (SFSET_GetCond(hn, SFD_COND_VIDEO) == 0) {
        SFTIM_SetStartTime(tim, astart, sfreq);
        ctx->step = sfadxt_CopyData;
        return;
    }
    vstart = SFTIM_GetVideoStartSample(tim, sfreq, &decoded);
    if (vstart < 0)
        return;
    dropped = 0;
    SFTIM_SetStartTime(tim, vstart, sfreq);
    diff = vstart - astart - ctx->skipsmpl;
    if (diff >= 0) {
        need = (diff >> ADX_BLK_SMPL_SHIFT) * nch * ADX_BLK_LEN;
        end = 0;
        if (need > 0) {
            len = size / (nch * ADX_BLK_LEN) * nch * ADX_BLK_LEN;
            len = len < need ? len : need;
            dropped = sfadxt_AdjDiscard(buf, len, &end);
            ctx->skipsmpl += dropped / (nch * ADX_BLK_LEN) << ADX_BLK_SMPL_SHIFT;
            need -= len;
        }
        if (need <= 0 && decoded != 0) {
            ctx->step = sfadxt_CopyData;
            end = ADXT_IsEndcode(buf, size, &endlen);
        }
        if (end != 0) /* the audio ends before the first picture */
            SFSET_SetCond(hn, SFD_COND_AUDIO, 0);
    } else if (decoded != 0) {
        silence = -diff;
        silence = silence / ADX_BLK_SMPL * ADX_BLK_SMPL;
        if (silence > 0) {
            inserted = sfadxt_InsertSilence(hn, nch, silence);
            ctx->skipsmpl -= inserted;
            silence -= inserted;
        }
        if (silence <= 0)
            ctx->step = sfadxt_CopyData;
    }
    *used = dropped;
    hn->plyInf.audByte += dropped;
}

/* The bytes of blocks that can be dropped: length, or up to the end code. */
int sfadxt_AdjDiscard(char *buf, int length, int *end) {
    int endlen;
    int pos;
    *end = 0;
    for (pos = 0; pos < length; pos += ADX_BLK_LEN) {
        if (ADXT_IsEndcode(buf, ADX_BLK_LEN, &endlen) != 0) {
            *end = 1;
            break;
        }
        buf += ADX_BLK_LEN;
    }
    return pos;
}

int sfadxt_InsertSilence(SfdPly *hn, int nch, int nsmpl) {
    return ADXT_InsertSilence(hn->trn[SFD_TR_AUDIO].hn.adxt->adxt, nch, nsmpl);
}

/* ADXT has made up a header already (SFADXT_Seek), so the stream's is dropped, or what an old stream has of a block. */
void sfadxt_ExcludeHdr(SfdPly *hn, char *buf, int size, int *used) {
    SfdAdxCtx *ctx;
    int len;
    int n;
    *used = 0;
    ctx = hn->trn[SFD_TR_AUDIO].hn.adxt;
    if (size < ADX_HDR_LEN)
        return;
    if (ADXT_IsHeader(buf, size, &len) != 0)
        n = len;
    else if (SFHDS_GetMuxVerNum(hn) < MUXVER_ADX_HDR)
        n = sfadxt_SearchAlign(hn, buf, size) - buf;
    else
        n = 0;
    *used = n;
    ctx->step = sfadxt_AdjustSync;
    hn->plyInf.audByte += n;
}

/* The first whole block: an offset at which no block begins with a set top bit, which only headers and end codes do. When every
 * offset meets such a byte, the one whose end code comes last. */
char *sfadxt_SearchAlign(SfdPly *hn, char *buf, int size) {
    int endlen;
    char *end = buf + size;
    char *base;
    char *p;
    char *lastBase = 0;
    int found = 0;
    char *last = 0;
    for (base = buf; base < buf + 2 * ADX_BLK_LEN; base += 2) {
        found = 0;
        for (p = base; p < end; p += ADX_BLK_LEN) {
            if (*p < 0) {
                found = 1;
                if (ADXT_IsEndcode(p, ADX_BLK_LEN, &endlen) != 0 && last < p) {
                    last = p;
                    lastBase = base;
                }
                break;
            }
        }
        if (!found)
            break;
    }
    if (found) {
        if (lastBase == 0) {
            SFLIB_SetErr(hn, SFD_ERR_ADXT_ALIGN);
            return buf;
        }
        base = lastBase;
    }
    return base;
}

/* Drops the silent blocks an old stream begins with. */
void sfadxt_ExcludeSilence(SfdPly *hn, char *buf, int size, int *used) {
    SfdAdxCtx *ctx;
    int pos;
    int nch;
    int sfreq;
    *used = 0;
    ctx = hn->trn[SFD_TR_AUDIO].hn.adxt;
    if (SFHDS_GetMuxVerNum(hn) >= MUXVER_ADX_HDR) {
        ctx->step = sfadxt_ExcludeHdr;
        return;
    }
    for (pos = 0; pos < size - ADX_BLK_LEN; pos += ADX_BLK_LEN) {
        if (memcmp(buf, sfadx_silent_block, ADX_BLK_LEN) != 0) {
            ctx->step = sfadxt_ExcludeHdr;
            break;
        }
        buf += ADX_BLK_LEN;
    }
    *used = pos;
    hn->plyInf.audByte += pos;
    if (sfadxt_GetNchSfreq(hn, &nch, &sfreq) == 0)
        ctx->skipsmpl += pos / (nch * ADX_BLK_LEN) * ADX_BLK_SMPL;
}

int sfadxt_GetNchSfreq(SfdPly *hn, int *nch, int *sfreq) {
    SfdRecAudio *info = sfadxt_GetHd(hn);
    if (info == 0) {
        return -1;
    }
    *nch = info->nch;
    *sfreq = info->sfreq;
    return 0;
}

void sfadxt_ChkPrepFlg(SfdPly *hn) {
    SfdTrnSlot *trn = &hn->trn[SFD_TR_AUDIO];
    int dst = trn->bufOut[0];
    int src = trn->bufIn;
    if (SFBUF_GetPrepFlg(hn, dst) != 1 && SFBUF_GetPrepFlg(hn, src) == 1 && sfadxt_IsPrepEnd(hn) != 0) {
        SFBUF_SetPrepFlg(hn, dst, 1);
    }
}

int sfadxt_IsPrepEnd(SfdPly *hn) {
    return ADXT_GetStat(hn->trn[SFD_TR_AUDIO].hn.adxt->adxt) == ADXT_STAT_PLAYING;
}

/* The module has ended when ADXT has, on an error of it, or when the stream ends (avail 0) without ever a byte of audio. */
void sfadxt_ChkTermFlg(SfdPly *hn, int avail) {
    SfdAdxCtx *ctx = hn->trn[SFD_TR_AUDIO].hn.adxt;
    AdxtObj *adxt = ctx->adxt;
    SfdTst *tst = &hn->tim.tst;
    int stat;
    int err;
    stat = ADXT_GetStat(adxt);
    err = ADXT_GetErrCode(adxt);
    if (err != 0)
        sfadxt_adxterr = err;
    if (SFSET_GetCond(hn, SFD_COND_REPORT_ADXT_ERR) == 0)
        err = 0;
    switch (err) {
    case ADXT_ERR_OK:
        break;
    case ADXT_ERR_SHRTBUF:
        SFLIB_SetErr(hn, SFD_ERR_ADXT_SHRTBUF);
        break;
    case ADXT_ERR_SNDBLK:
        SFLIB_SetErr(hn, SFD_ERR_ADXT_SNDBLK);
        break;
    default:
        SFLIB_SetErr(hn, SFD_ERR_ADXT_OTHER);
        break;
    }
    if (stat == ADXT_STAT_DECEND || stat == ADXT_STAT_PLAYEND)
        SFTST_SetAdjFlg(tst, 0);
    if (stat == ADXT_STAT_PLAYEND || err != 0)
        sfadxt_SetTermDst(hn, 1);
    if (sfadxt_GetTermSrc(hn) != 1 || avail != 0)
        return;
    ADXT_TermSupply(adxt);
    if (ctx->total != 0)
        return;
    sfadxt_SetTermDst(hn, 1);
}

/* The unread audio data of the movie: the first piece in the ring, up to the ring's end. The rest comes with the next call. */
int sfadxt_RingGetRead(SfdPly *hn, char **addr, int *size) {
    SfdBufStat stat;
    int ret = SFBUF_RingGetRead(hn, hn->trn[SFD_TR_AUDIO].bufIn, &stat);
    *addr = stat.ck0.data;
    *size = stat.ck0.len;
    return ret;
}

int sfadxt_RingAddRead(SfdPly *hn, int n) {
    int ret = SFBUF_RingAddRead(hn, hn->trn[SFD_TR_AUDIO].bufIn, n);
    if (ret != 0)
        return ret;
    return 0;
}

void sfadxt_UpdateFlowCnt(SfdPly *hn) {
    SfdTrnSlot *trn = &hn->trn[SFD_TR_AUDIO];
    SfdAdxCtx *ctx = trn->hn.adxt;
    SjObj *sj;
    int wtot;
    int rtot;
    SFBUF_RingGetSj(hn, trn->bufIn, &sj);
    if (sj != 0) {
        sfbuf_GetSjPos(sj, &wtot, &rtot);
        hn->plyInf.audInWr = sfbuf_MergeTotal(hn->plyInf.audInWr, wtot);
        hn->plyInf.audInRd = sfbuf_MergeTotal(hn->plyInf.audInRd, rtot);
        sfbuf_GetSjPos(ctx->sj, &wtot, &rtot);
        hn->plyInf.audSjWr = sfbuf_MergeTotal(hn->plyInf.audSjWr, wtot);
        hn->plyInf.audSjRd = sfbuf_MergeTotal(hn->plyInf.audSjRd, rtot);
    }
}

int sfadxt_GetTermSrc(SfdPly *hn) {
    return SFBUF_GetTermFlg(hn, hn->trn[SFD_TR_AUDIO].bufIn);
}

int sfadxt_GetTermDst(SfdPly *hn) {
    return SFBUF_GetTermFlg(hn, hn->trn[SFD_TR_AUDIO].bufOut[0]);
}

void sfadxt_SetTermDst(SfdPly *hn, int value) {
    SFBUF_SetTermFlg(hn, hn->trn[SFD_TR_AUDIO].bufOut[0], value);
}

void sfadxt_SetAdxtHd(SfdPly *hn) {
    SfdRecAudio *info = sfadxt_GetHd(hn);
    AdxtObj *adxt;
    int byteRate;
    if (info != 0 && info->valid == 0) {
        adxt = hn->trn[SFD_TR_AUDIO].hn.adxt->adxt;
        if (sfadxt_IsEndDecinfo(adxt) != 0) {
            info->sfreq = ADXT_GetSfreq(adxt);
            info->nsmpl = ADXT_GetNumSmpl(adxt);
            info->nch = ADXT_GetNumChan(adxt);
            byteRate = info->sfreq * info->nch * 9 / 16; /* ADX_BLK_LEN / ADX_BLK_SMPL, halved */
            info->unit = 1;
            info->valid = 1;
            info->byteRate = byteRate;
        }
    }
}

int sfadxt_IsEndDecinfo(AdxtObj *adxt) {
    if ((unsigned int)ADXT_GetStat(adxt) < ADXT_STAT_PREP) {
        return 0;
    }
    return 1;
}

void sfadxt_SetSvrFreq(SfdPly *hn) {
    SfdAdxCtx *ctx = hn->trn[SFD_TR_AUDIO].hn.adxt;
    AdxtObj *adxt = ctx->adxt;
    int freq = SFSET_GetCond(hn, SFD_COND_ADXT_SVR_FREQ);
    if (ctx->svrfreq != freq) {
        ctx->svrfreq = freq;
        ADXT_SetSvrFreq(adxt, freq);
    }
}

/* Creates ADXT and the stream joint it plays from, and starts it paused: it decodes ahead until SFADXT_Start. */
int SFADXT_Create(SfdPly *hn) {
    SfdAdxCtx *ctx = &hn->adxt;
    SfdAdxCfg *cfg = &ctx->cfg;
    SfdAoap *aoap;
    AdxtObj *adxt;
    SjObj *sj;
    int ret;

    if (SFSET_GetCond(hn, SFD_COND_AUDIO) == 0) {
        return 0;
    }
    hn->trn[SFD_TR_AUDIO].hn.adxt = ctx;
    ret = sfadxt_InitInf(hn, ctx);
    if (ret != 0) {
        return ret;
    }
    adxt = sfadxt_CreateEx(cfg);
    if (adxt == 0) {
        return SFLIB_SetErr(0, SFD_ERR_ADXT_CREATE);
    }
    sj = SJRBF_Create(cfg->buf, cfg->bsize, cfg->xsize);
    if (sj == 0) {
        return SFLIB_SetErr(0, SFD_ERR_ADXT_SJ);
    }
    ctx->adxt = adxt;
    ctx->sj = sj;
    aoap = &hn->aoap;
    hn->trn[SFD_TR_AUDIO_OUT].hn.aoap = aoap;
    aoap->rna = (int)adxt->rna;
    aoap->setOutPan = SFADXT_SetOutPan;
    aoap->getOutPan = SFADXT_GetOutPan;
    aoap->setOutVol = SFADXT_SetOutVol;
    aoap->getOutVol = SFADXT_GetOutVol;
    aoap->setSpeed = SFADXT_SetSpeed;
    ADXT_StartSj(adxt, sj);
    sfadxt_WaitStart(hn, 1);
    sfadxt_SetTimeFn(hn);
    return 0;
}

int sfadxt_InitInf(SfdPly *hn, SfdAdxCtx *ctx) {
    SfdRatio limit[4]; /* microseconds */
    if (sfadxt_para.buf == 0 || sfadxt_para.work == 0)
        return SFLIB_SetErr(0, SFD_ERR_ADXT_PARA);
    ctx->cfg = sfadxt_para;
    ctx->adxt = 0;
    ctx->sj = 0;
    ctx->time = -1;
    ctx->unit = 1;
    ctx->pause = 0;
    ctx->discard = 0;
    ctx->seeked = 0;
    ctx->skipsmpl = 0;
    ctx->step = sfadxt_CopyData;
    ctx->noHdr = 0;
    ctx->svrfreq = -1;
    ctx->total = 0;
    ctx->rsv = 0;
    limit[0].num = SFSET_GetCond(hn, SFD_COND_TST_TOLERANCE);
    limit[0].den = 1000000;
    limit[1].num = SFSET_GetCond(hn, SFD_COND_TST_EXCESS_ERR);
    limit[1].den = 1000000;
    limit[2].num = SFSET_GetCond(hn, SFD_COND_TST_ADJ_START);
    limit[2].den = 1000000;
    limit[3].num = SFSET_GetCond(hn, SFD_COND_TST_ADJ_POFF);
    limit[3].den = 1000000;
    SFTST_Create(&hn->tim.tst);
    SFTST_SetTstFlg(&hn->tim.tst, SFSET_GetCond(hn, SFD_COND_TST));
    SFTST_SetTolerance(&hn->tim.tst, &limit[0]);
    SFTST_SetExcessErr(&hn->tim.tst, &limit[1]);
    SFTST_SetAdjStart(&hn->tim.tst, &limit[2]);
    SFTST_SetAdjPoff(&hn->tim.tst, &limit[3]);
    SFTST_SetMovaveRange(&hn->tim.tst, SFSET_GetCond(hn, SFD_COND_TST_MOVAVE_RANGE));
    UTY_InitTmr(SFSET_GetCond(hn, SFD_COND_TIMER_CH));
    return 0;
}

/* The ADXT player of a new handle; in a reset the one the old handle had. ADXT is not to start anew by itself after an error:
 * SFD looks after that. */
AdxtObj *sfadxt_CreateEx(SfdAdxCfg *cfg) {
    AdxtObj *adxt;
    AdxtObj *ready;
    if (SFPLY_GetResetFlg() != 1) {
        adxt = ADXT_Create(cfg->maxnch, cfg->work, cfg->worksize);
    } else {
        adxt = sfadxt_RestoreAdxtHn();
    }
    ready = 0;
    if (adxt != 0) {
        ADXT_SetAutoRcvr(adxt, ADXT_RMODE_NOACT);
        ready = adxt;
    }
    return ready;
}

AdxtObj *sfadxt_RestoreAdxtHn(void) {
    return SFLIB_libwork.reset.adxt;
}

void sfadxt_SetTimeFn(SfdPly *hn) {
    SFTIM_SetTimeFn(hn, sfadxt_GetTime, SFD_SYNCMODE_AUDIO);
    SFSET_SetCond(hn, SFD_COND_SYNCMODE, SFD_SYNCMODE_AUDIO);
}

/* The time of the audio as the clock: it never goes back. */
int sfadxt_GetTime(void *sfd, int *time, int *unit) {
    SfdPly *hn = sfd;
    SfdAdxCtx *ctx = hn->trn[SFD_TR_AUDIO].hn.adxt;
    AdxtObj *adxt = ctx->adxt;
    SfdTst *tst = &hn->tim.tst;
    int now_unit;
    int now;
    if (SFTIM_ChkRegularTime(hn, time, unit) == 0)
        return 0;
    if (hn->stat == SFD_STAT_PLAY) {
        sfadxt_GetTimeTst(tst, adxt, &now, &now_unit);
        if (ctx->time < now) {
            /* matching construct: the unit read before the time is stored; natural (stored directly): up to 2 words differ, by what
             * the headers declare */
            int newUnit = now_unit;
            ctx->time = now;
            ctx->unit = newUnit;
        }
    }
    *time = ctx->time;
    *unit = ctx->unit;
    return 0;
}

/* ADXT's time moves in steps of the sound output; the stabiliser (sfdtst.c) smooths it by a second clock. */
void sfadxt_GetTimeTst(SfdTst *tst, AdxtObj *adxt, int *time, int *unit) {
    SfdRatio master;
    SfdRatio help;
    SfdRatio out;
    int smpl;
    int sfreq;
    sfadxt_stat = ADXT_GetStat(adxt);
    ADXT_GetTime(adxt, &smpl, &sfreq);
    master.num = smpl;
    master.den = sfreq;
    help.num = UTY_GetTmr();
    help.den = UTY_GetTmrUnit();
    SFTST_Calc(tst, &master, &help, &out);
    *time = out.num;
    *unit = out.den;
}

/* Destroys the audio module of a handle. In a reset the ADXT player is only stopped and kept for the handle made next;
 * sfadxt_para keeps the buffers the application gave for that one too. */
int SFADXT_Destroy(SfdPly *hn) {
    SfdAdxCtx *ctx = hn->trn[SFD_TR_AUDIO].hn.adxt;
    AdxtObj *adxt = ctx->adxt;
    SjObj *sj = ctx->sj;
    int ret;
    if (adxt == 0)
        return 0;
    sfadxt_para = ctx->cfg;
    if (SFPLY_GetResetFlg() != 1) {
        ret = sfadxt_DestroySub(adxt);
    } else {
        SFADXT_Stop(hn);
        ret = sfadxt_SaveAdxtHn(adxt);
    }
    SJ_Destroy(sj);
    UTY_FinishTmr();
    return ret;
}

int sfadxt_DestroySub(AdxtObj *adxt) {
    ADXT_Destroy(adxt);
    return 0;
}

/* A reset of the handle keeps the ADXT handle for the new one. */
int sfadxt_SaveAdxtHn(AdxtObj *adxt) {
    SFLIB_libwork.reset.adxt = adxt;
    return 0;
}

int SFADXT_Standby(void) {
    return 0;
}

/* SFD_TRF_START: the movie begins. ADXT has been held back, decoding ahead, since SFADXT_Create; now it is let go. */
int SFADXT_Start(SfdPly *hn) {
    sfadxt_WaitStart(hn, 0);
    return 0;
}

int SFADXT_Stop(SfdPly *hn) {
    ADXT_Stop(hn->trn[SFD_TR_AUDIO].hn.adxt->adxt);
    return 0;
}

int SFADXT_Pause(SfdPly *hn, unsigned int mode) {
    SfdAdxCtx *ctx;
    AdxtObj *adxt;
    int sfreq;
    int frmsmpl;
    int nsmpl;
    int rest;
    SfdRatio frm;
    ctx = hn->trn[SFD_TR_AUDIO].hn.adxt;
    adxt = ctx->adxt;
    switch (mode) {
    case SFD_PAUSE_OFF:
        ctx->discard = 0;
        sfadxt_DoPause(hn, 0);
        break;
    case SFD_PAUSE_ON:
        sfadxt_DoPause(hn, 1);
        break;
    case SFD_PAUSE_STEP: /* the samples of one video frame are left out, and those that could not be the last time */
        if (sfadxt_IsEndDecinfo(adxt) == 0)
            break;
        sfreq = ADXT_GetSfreq(adxt);
        sfadxt_GetTimeOneFrmAudio(hn, &frmsmpl, sfreq);
        nsmpl = frmsmpl + ctx->discard;
        rest = nsmpl - ADXT_DiscardSmpl(adxt, nsmpl);
        frm.num = frmsmpl;
        frm.den = sfreq;
        ctx->discard = rest;
        SFTST_GoNextFrame(&hn->tim.tst, &frm);
        break;
    }
    return 0;
}

/* Holds the audio back until the movie starts: a new handle has ADXT load already but pauses it (wait 1), and SFADXT_Start lets it go (0).
 * It stays paused when the application has paused the handle meanwhile (hn->pause); then sfadxt_DoPause lets it go. */
void sfadxt_WaitStart(SfdPly *hn, int wait) {
    SfdAdxCtx *ctx = hn->trn[SFD_TR_AUDIO].hn.adxt;
    SfdTst *tst = &hn->tim.tst;
    AdxtObj *adxt;
    ctx->pause = wait;
    adxt = ctx->adxt;
    if (wait != 0 || hn->pause != 1) {
        sfadxt_WtPause(adxt, tst, wait);
    }
}

/* Pauses the movie's audio for the application (sw 1) or lets it go on (0). It stays paused while it is held back until the start
 * (ctx->pause); then sfadxt_WaitStart lets it go. */
void sfadxt_DoPause(SfdPly *hn, int sw) {
    SfdAdxCtx *ctx = hn->trn[SFD_TR_AUDIO].hn.adxt;
    SfdTst *tst = &hn->tim.tst;
    AdxtObj *adxt = ctx->adxt;
    if (sw != 0 || ctx->pause != 1) {
        sfadxt_WtPause(adxt, tst, sw);
    }
}

void sfadxt_WtPause(AdxtObj *adxt, SfdTst *tst, int sw) {
    ADXT_Pause(adxt, sw);
    SFTST_Pause(tst, sw);
}

void sfadxt_GetTimeOneFrmAudio(SfdPly *hn, int *nsmpl, int sfreq) {
    int time;
    int unit;
    SFTIM_GetTimeOneFrmVideo(hn, &time, &unit);
    *nsmpl = UTY_MulDiv(sfreq, time, unit);
}

void SFADXT_GetWrite(SfdPly *hn) {
    SFLIB_SetErr(hn, SFD_ERR_ADXT_NO_IO);
}

void SFADXT_AddWrite(SfdPly *hn) {
    SFLIB_SetErr(hn, SFD_ERR_ADXT_NO_IO);
}

void SFADXT_GetRead(SfdPly *hn) {
    SFLIB_SetErr(hn, SFD_ERR_ADXT_NO_IO);
}

void SFADXT_AddRead(SfdPly *hn) {
    SFLIB_SetErr(hn, SFD_ERR_ADXT_NO_IO);
}

/* After a seek the stream has no ADX header where playback starts: one is made up from what the first analysis found. */
int SFADXT_Seek(SfdPly *hn) {
    SfdRecAudio *info;
    SfdAdxCtx *ctx;
    AdxtObj *adxt;
    info = sfadxt_GetHd(hn);
    if (info == 0)
        return 0;
    ctx = hn->trn[SFD_TR_AUDIO].hn.adxt;
    adxt = ctx->adxt;
    if (ctx->seeked != 0)
        return 0;
    if (info->valid == 0)
        return 0;
    ADXT_InsertHdrSfa(adxt, info->nch, info->sfreq, info->nsmpl);
    ADXT_SetTimeOfst(adxt, 0);
    ctx->seeked = 1;
    ctx->step = sfadxt_ExcludeSilence;
    return 0;
}

SfdRecAudio *sfadxt_GetHd(SfdPly *hn) {
    SfdRec *rec = hn->see.rec;
    SfdAdxCtx *ctx = hn->trn[SFD_TR_AUDIO].hn.adxt;
    if (rec == 0) {
        return 0;
    }
    if (ctx->noHdr > 0) {
        return 0;
    }
    return &rec->audio;
}
