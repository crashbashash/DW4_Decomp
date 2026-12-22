/* CRI ADXSJD: decodes an ADX stream from an input SJ into one output SJ per channel through an ADXB handle. */
#include "dw4/cri/adxb.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/adxsjd.h"
#include <string.h>
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/adxdcd.h"
#include "dw4/cri/cri_adxt.h"

/* the mark at the start of a header or a footer */
#define RD_MARK(p) ((unsigned short)((*(unsigned short *)(p) << 8) | ((unsigned char *)(p))[1]))

#define ADXSJD_MAX_HDR 0xc800
#define ADXSJD_MAX_WRLEN 0x4000     /* bytes one step may write per channel */
#define ADXSJD_NO_LIMIT 0x7FFFFFFF
#define ADXSJD_NO_TRAP 0x1fffffff   /* samples to the next trap when none is set */
#define ADXSJD_MIN_HDR 16           /* bytes that must be there before a header is tried */

int sfa_init_cnt = 0;
int adxsjd_use_reserved = 0;  /* no function reads it */
void (*adxsjd_header_hook)(AdxbObj *adxb, int sfreq) = 0;
AdxSjdObj adxsjd_obj[ADXSJD_MAX_OBJ] = {0};

void adxsjd_decode_prep(AdxSjdObj *sjd);
short *adxsjd_get_wr(void *obj, int *wpos, int *nroom, int *lp_nsmpl);
void adxsjd_decexec_start(AdxSjdObj *sjd);
void adxsjd_decexec_end(AdxSjdObj *sjd);
void adxsjd_insert_proc(AdxSjdObj *sjd);
void adxsjd_discard_proc(AdxSjdObj *sjd);

void SFA_Init(void)
{
    sfa_init_cnt += 1;
}

void SFA_Finish(void)
{
    sfa_init_cnt -= 1;
}

void ADXSJD_Init(void)
{
    ADXB_Init();
    memset(adxsjd_obj, 0, sizeof(adxsjd_obj));
}

void ADXSJD_Finish(void)
{
    memset(adxsjd_obj, 0, sizeof(adxsjd_obj));
}

void adxsjd_clear(AdxSjdObj *sjd)
{
    sjd->dtrpsmpl = -1;
    sjd->maxdecsmpl = ADXSJD_NO_LIMIT;
    sjd->skip = 0;
    sjd->hdrlen = 0;
    sjd->total_decsmpl = 0;
    sjd->total_decdtlen = 0;
    sjd->decpos = 0;
    sjd->dtrpcnt = 0;
    sjd->dtrpdtlen = 0;
    /* matching construct: the block; natural: 9 words differ */
    do {
        sjd->empty_end = 0;
    } while (0);
    sjd->fill = 0;
}

/* Takes a free decoder for the ADX data in the joint sji, which writes channel n into the ring of the joint sjo[n]. The
 * rings have to be alike and lie one behind the other: ADXB is only told the first one and the distance to the next. */
AdxSjdObj *ADXSJD_Create(SjObj *sji, int nch, SjObj **sjo)
{
    AdxSjdObj *sjd;
    SjObj *first_sjo = sjo[0];
    void *buf;
    int bsize;
    int xsize;
    int i;
    int ch;

    for (i = 0; i < ADXSJD_MAX_OBJ; i++) {
        if (adxsjd_obj[i].used == 0) {
            break;
        }
    }
    if (i == ADXSJD_MAX_OBJ) {
        return 0;
    }
    sjd = &adxsjd_obj[i];
    buf = SJRBF_GetBufPtr(first_sjo);
    bsize = SJRBF_GetBufSize(first_sjo) / 2;   /* in samples, as is xsize */
    xsize = SJRBF_GetXtrSize(first_sjo) / 2;
    sjd->adxb = ADXB_Create(nch, buf, bsize, bsize + xsize);
    if (sjd->adxb == 0) {
        return 0;
    }
    ADXB_EntryGetWrFunc(sjd->adxb, adxsjd_get_wr, sjd);
    sjd->sji = sji;
    sjd->maxnch = nch;
    for (ch = 0; ch < nch; ch++) {
        sjd->sjo[ch] = sjo[ch];
    }
    sjd->stat = ADXSJD_STAT_STOP;
    adxsjd_clear(sjd);
    sjd->dtrpfunc = 0;
    sjd->dtrpobj = 0;
    sjd->dfltfunc = 0;
    sjd->dfltobj = 0;
    sjd->used = 1;
    return sjd;
}

void ADXSJD_Destroy(AdxSjdObj *sjd)
{
    AdxbObj *adxb;

    if (sjd != 0) {
        adxb = sjd->adxb;
        if (adxb != 0) {
            sjd->adxb = 0;
            ADXB_Destroy(adxb);
        }
        ADXCRS_Lock();
        memset(sjd, 0, sizeof(AdxSjdObj));
        ADXCRS_Unlock();
    }
}

char ADXSJD_GetStat(AdxSjdObj *sjd)
{
    return sjd->stat;
}

void ADXSJD_SetInSj(AdxSjdObj *sjd, SjObj *sji)
{
    sjd->sji = sji;
    ADXB_SetAhxInSj(sjd->adxb, sji);
    ADXB_SetAc3InSj(sjd->adxb, sji);
}

void ADXSJD_SetOutSj(AdxSjdObj *sjd, int ch, SjObj *sjo)
{
    sjd->sjo[ch] = sjo;
}

void ADXSJD_SetMaxDecSmpl(AdxSjdObj *sjd, int nsmpl)
{
    sjd->maxdecsmpl = nsmpl;
    ADXB_SetAhxDecSmpl(sjd->adxb, nsmpl);
    ADXB_SetAc3DecSmpl(sjd->adxb, nsmpl);
}

void ADXSJD_TermSupply(AdxSjdObj *sjd)
{
    ADXB_AhxTermSupply(sjd->adxb);
    ADXB_Ac3TermSupply(sjd->adxb);
}

void ADXSJD_Start(AdxSjdObj *sjd)
{
    adxsjd_clear(sjd);
    sjd->stat = ADXSJD_STAT_DECHDR;
}

void ADXSJD_Stop(AdxSjdObj *sjd)
{
    ADXB_Stop(sjd->adxb);
    sjd->stat = ADXSJD_STAT_STOP;
}

/* Skips the zeros before the header, reads it and drops it from the input, unless its decoder wants it. */
void adxsjd_decode_prep(AdxSjdObj *sjd)
{
    SjObj *sji;
    AdxbObj *adxb;
    SjChunk ck;
    SjChunk rest;
    int i;
    int hdrlen;
    int type;

    sji = sjd->sji;
    adxb = sjd->adxb;
    SJ_GetChunk(sji, SJ_LIN_DATA, ADXSJD_MAX_HDR, &ck);
    for (i = 0; i < ck.len; i++) {
        if (ck.data[i] != 0) {
            break;
        }
    }
    SJ_SplitChunk(&ck, i, &rest, &ck);
    SJ_PutChunk(sji, SJ_LIN_FREE, &rest);
    if (ck.len < ADXSJD_MIN_HDR) {
        SJ_UngetChunk(sji, SJ_LIN_DATA, &ck);
        return;
    }
    hdrlen = ADXB_DecodeHeader(adxb, ck.data, ck.len);
    if (hdrlen == 0 || ck.len < hdrlen) {
        SJ_UngetChunk(sji, SJ_LIN_DATA, &ck);
        return;
    }
    if (hdrlen < 0) {
        if ((short)adxb->def_fmttype != ADXB_FORMAT_ADX) {
            ADXB_SetDefPrm(adxb);
            hdrlen = 0;
        } else {
            SJ_UngetChunk(sji, SJ_LIN_DATA, &ck);
            ADXERR_CallErrFunc2("E03010901 ADXB_DecodeHeader: ", "Can not decode this file format.");
            sjd->stat = ADXSJD_STAT_ERROR;
            return;
        }
    }
    sjd->hdrlen = hdrlen;
    if (ADXB_GetFormat(adxb) == ADXB_FORMAT_AU) {
        sjd->empty_end = 1;
    }
    if (ADXB_GetFormat(adxb) == ADXB_FORMAT_SPSD) {
        memcpy(sjd->hdr, ck.data, ck.len > (int)sizeof(sjd->hdr) ? (int)sizeof(sjd->hdr) : ck.len);
    }
    type = ADXB_GetFormat(adxb);
    if (type == ADXB_FORMAT_AHX || type == ADXB_FORMAT_EXT11 || type == ADXB_FORMAT_EXT12 || type == ADXB_FORMAT_EXT20
        || type == ADXB_FORMAT_AC3) {  /* the decoder reads the header itself */
        SJ_UngetChunk(sji, SJ_LIN_DATA, &ck);
    } else {
        SJ_SplitChunk(&ck, hdrlen, &ck, &rest);
        SJ_PutChunk(sji, SJ_LIN_FREE, &ck);
        SJ_UngetChunk(sji, SJ_LIN_DATA, &rest);
    }
    if (adxb->pl2 != 0 && adxsjd_header_hook != 0) {
        adxsjd_header_hook(adxb, adxb->sfreq);
    }
    sjd->stat = ADXSJD_STAT_DECODE;
}

/* ADXB asks where to decode to. Takes the free part of each channel's output joint and answers for the first, the others being
 * filled in step: *wpos the position in its ring, *nroom the samples it takes, at most one step's, *lp_nsmpl the samples up to
 * the trap (a loop's end). Returns the start of the ring. Positions are in samples of 2 bytes. */
short *adxsjd_get_wr(void *obj, int *wpos, int *nroom, int *lp_nsmpl)
{
    AdxSjdObj *sjd = obj;
    SjObj *sjo = sjd->sjo[0];
    int ch;
    int nsmpl;

    for (ch = 0; ch < ADXB_GetNumChan(sjd->adxb); ch++) {
        SJ_GetChunk(sjd->sjo[ch], SJ_LIN_FREE, ADXSJD_MAX_WRLEN, &sjd->cko[ch]);
    }
    *wpos = (sjd->cko[0].data - (char *)SJRBF_GetBufPtr(sjo)) / 2;
    nsmpl = sjd->cko[0].len / 2;
    *nroom = nsmpl < sjd->maxdecsmpl ? nsmpl : sjd->maxdecsmpl;
    if (sjd->dtrpsmpl >= 0) {
        *lp_nsmpl = sjd->dtrpsmpl - sjd->dtrpcnt;
    } else {
        *lp_nsmpl = ADXSJD_NO_TRAP;
    }
    return ADXB_GetPcmBuf(sjd->adxb);
}

/* Hands the next piece of input to the decoder, or ends: at the footer, after the last sample, or, for a format without
 * an end, once the input is empty. */
void adxsjd_decexec_start(AdxSjdObj *sjd)
{
    AdxbObj *adxb;
    SjObj *sji;
    SjChunk rest;
    short ftrlen;
    int i;
    int len;
    int found;

    adxb = sjd->adxb;
    sji = sjd->sji;
    if (sjd->dtrpsmpl >= 0 && sjd->dtrpcnt >= sjd->dtrpsmpl && sjd->dtrpfunc != 0) {
        sjd->dtrpfunc(sjd->dtrpobj);
    }
    if (sjd->empty_end == 1 && SJ_GetNumData(sji, SJ_LIN_DATA) == 0) {
        sjd->stat = ADXSJD_STAT_DECEND;
        return;
    }
    SJ_GetChunk(sji, SJ_LIN_DATA, SJCK_LEN_MAX, &sjd->cki);
    if (ADXB_GetFormat(adxb) == ADXB_FORMAT_ADX && sjd->cki.len >= 4 && RD_MARK(sjd->cki.data) == ADX_MARK_FOOTER) {
        sjd->stat = ADXSJD_STAT_DECEND;
        if (ADX_DecodeFooter(sjd->cki.data, sjd->cki.len, &ftrlen) == 0) {
            if (sjd->cki.len < ftrlen) {
                SJ_UngetChunk(sji, SJ_LIN_DATA, &sjd->cki);
                return;
            }
            SJ_SplitChunk(&sjd->cki, ftrlen, &sjd->cki, &rest);
            SJ_PutChunk(sji, SJ_LIN_FREE, &sjd->cki);
            SJ_UngetChunk(sji, SJ_LIN_DATA, &rest);
        }
        if (sjd->lnksw != 0) {  /* skip the padding up to the linked stream */
            for (;;) {
                SJ_GetChunk(sji, SJ_LIN_DATA, SJCK_LEN_MAX, &sjd->cki);
                len = sjd->cki.len;
                if (len == 0) {
                    break;
                }
                for (i = 0; i < sjd->cki.len; i++) {
                    if (sjd->cki.data[i] != 0) {
                        break;
                    }
                }
                found = i < len;
                SJ_SplitChunk(&sjd->cki, i, &sjd->cki, &rest);
                SJ_PutChunk(sji, SJ_LIN_FREE, &sjd->cki);
                SJ_UngetChunk(sji, SJ_LIN_DATA, &rest);
                if (found) {
                    break;
                }
            }
        }
        return;
    }
    if (sjd->decpos >= ADXSJD_GetTotalNumSmpl(sjd)) {
        sjd->stat = ADXSJD_STAT_DECEND;
        SJ_UngetChunk(sji, SJ_LIN_DATA, &sjd->cki);
        return;
    }
    if (ADXSJD_GetBlkSmpl(sjd) > SJ_GetNumData(sjd->sjo[0], SJ_LIN_FREE) / 2) {
        SJ_UngetChunk(sji, SJ_LIN_DATA, &sjd->cki);
        return;
    }
    if (ADXB_GetFormat(adxb) == ADXB_FORMAT_AHX) {
        SJ_UngetChunk(sji, SJ_LIN_DATA, &sjd->cki);
    }
    if (ADXB_GetFormat(adxb) == ADXB_FORMAT_AC3) {
        SJ_UngetChunk(sji, SJ_LIN_DATA, &sjd->cki);
    }
    ADXB_EntryData(adxb, sjd->cki.data, sjd->cki.len);
    ADXB_Start(adxb);
}

/* Passes on the samples of a finished step and gives the input it used back. */
void adxsjd_decexec_end(AdxSjdObj *sjd)
{
    AdxbObj *adxb;
    SjObj *sji;
    SjChunk ck;
    SjChunk rest;
    int nleft;
    int nbyte;
    int nsmpl;
    int ch;

    adxb = sjd->adxb;
    sji = sjd->sji;
    nleft = ADXB_GetTotalNumSmpl(adxb);
    nbyte = ADXB_GetDecDtLen(adxb);
    nsmpl = ADXB_GetDecNumSmpl(adxb);
    nleft -= sjd->decpos;
    if (nsmpl >= nleft) {
        nsmpl = nleft;
    }
    SJ_SplitChunk(&sjd->cki, nbyte, &ck, &rest);
    SJ_PutChunk(sji, SJ_LIN_FREE, &ck);
    SJ_UngetChunk(sji, SJ_LIN_DATA, &rest);
    for (ch = 0; ch < ADXB_GetNumChan(sjd->adxb); ch++) {
        SJ_SplitChunk(&sjd->cko[ch], nsmpl * 2, &ck, &rest);
        if (sjd->dfltfunc != 0) {
            sjd->dfltfunc(sjd->dfltobj, ch, ck.data, ck.len);
        }
        SJ_PutChunk(sjd->sjo[ch], SJ_LIN_DATA, &ck);
        SJ_UngetChunk(sjd->sjo[ch], SJ_LIN_FREE, &rest);
    }
    sjd->total_decsmpl += nsmpl;
    sjd->total_decdtlen += nbyte;
    sjd->decpos += nsmpl;
    sjd->dtrpcnt += nsmpl;
    sjd->dtrpdtlen += nbyte;
    ADXB_Reset(adxb);
}

/* The counts once more, for the formats that decode on their own. */
void adxsjd_decexec_extra(AdxSjdObj *sjd)
{
    AdxbObj *adxb = sjd->adxb;
    int total = ADXB_GetTotalNumSmpl(adxb);
    int nbyte = ADXB_GetDecDtLen(adxb);
    int nsmpl = ADXB_GetDecNumSmpl(adxb);
    int nleft = total - sjd->decpos;

    if (nsmpl < nleft) {
        nleft = nsmpl;
    }
    sjd->total_decsmpl += nleft;
    sjd->total_decdtlen += nbyte;
    sjd->decpos += nleft;
}

void adxsjd_decode_exec(AdxSjdObj *sjd)
{
    AdxbObj *adxb;
    short type;

    adxb = sjd->adxb;
    if (ADXB_GetStat(adxb) == ADXB_STAT_STOP) {
        adxsjd_decexec_start(sjd);
    }
    ADXB_ExecHndl(adxb);
    if (ADXB_GetStat(adxb) == ADXB_STAT_DECEND) {
        adxsjd_decexec_end(sjd);
    }
    type = adxb->fmttype;
    if (type == ADXB_FORMAT_AHX || type == ADXB_FORMAT_EXT20 || type == ADXB_FORMAT_EXT11 || type == ADXB_FORMAT_EXT12
        || type == ADXB_FORMAT_AC3) {
        adxsjd_decexec_extra(sjd);
    }
}

void ADXSJD_ExecHndl(AdxSjdObj *sjd)
{
    if (sjd->fill > 0) {
        ADXCRS_Lock();
        adxsjd_insert_proc(sjd);
        ADXCRS_Unlock();
    }
    if (sjd->stat == ADXSJD_STAT_DECODE) {
        adxsjd_decode_exec(sjd);
    } else if (sjd->stat == ADXSJD_STAT_DECHDR) {
        adxsjd_decode_prep(sjd);
    }
    if (sjd->skip > 0) {
        ADXCRS_Lock();
        adxsjd_discard_proc(sjd);
        ADXCRS_Unlock();
    }
}

/* Puts silence before the next samples, as much of it as every channel has room for. */
void adxsjd_insert_proc(AdxSjdObj *sjd)
{
    SjChunk ck;
    int i;
    int nbyte = sjd->fill * 2;
    int nsmpl;

    for (i = 0; i < sjd->maxnch; i++) {
        SJ_GetChunk(sjd->sjo[i], SJ_LIN_FREE, SJCK_LEN_MAX, &ck);
        if (ck.len <= nbyte) {
            nbyte = ck.len;
        }
        SJ_UngetChunk(sjd->sjo[i], SJ_LIN_FREE, &ck);
    }
    nsmpl = nbyte / 2;
    nbyte = nsmpl * 2;
    if (nbyte <= 0) {
        return;
    }
    for (i = 0; i < sjd->maxnch; i++) {
        SJ_GetChunk(sjd->sjo[i], SJ_LIN_FREE, nbyte, &ck);
        memset(ck.data, 0, nbyte);
        SJ_PutChunk(sjd->sjo[i], SJ_LIN_DATA, &ck);
    }
    sjd->fill -= nsmpl;
}

/* Drops decoded samples, as many as every channel holds. */
void adxsjd_discard_proc(AdxSjdObj *sjd)
{
    SjChunk ck;
    int i;
    int nbyte = sjd->skip * 2;
    int nsmpl;

    for (i = 0; i < sjd->maxnch; i++) {
        SJ_GetChunk(sjd->sjo[i], SJ_LIN_DATA, SJCK_LEN_MAX, &ck);
        if (ck.len <= nbyte) {
            nbyte = ck.len;
        }
        SJ_UngetChunk(sjd->sjo[i], SJ_LIN_DATA, &ck);
    }
    nsmpl = nbyte / 2;
    nbyte = nsmpl * 2;
    if (nbyte <= 0) {
        return;
    }
    for (i = 0; i < sjd->maxnch; i++) {
        SJ_GetChunk(sjd->sjo[i], SJ_LIN_DATA, nbyte, &ck);
        SJ_PutChunk(sjd->sjo[i], SJ_LIN_FREE, &ck);
    }
    sjd->skip -= nsmpl;
}

void ADXSJD_ExecServer(void)
{
    AdxSjdObj *sjd = adxsjd_obj;
    int i;

    for (i = ADXSJD_MAX_OBJ - 1; i >= 0; i--, sjd++) {
        if (sjd->used == 1) {
            ADXSJD_ExecHndl(sjd);
        }
    }
}

int ADXSJD_GetDecDtLen(AdxSjdObj *sjd)
{
    return sjd->total_decdtlen;
}

int ADXSJD_GetDecNumSmpl(AdxSjdObj *sjd)
{
    return sjd->total_decsmpl;
}

void ADXSJD_EntryDecFunc(AdxSjdObj *sjd, AdxbDecFunc func, void *obj)
{
    ADXB_EntryDecFunc(sjd->adxb, func, obj);
}

void ADXSJD_SetDecPos(AdxSjdObj *sjd, int pos)
{
    sjd->decpos = pos;
}

int ADXSJD_GetDecPos(AdxSjdObj *sjd)
{
    return sjd->decpos;
}

void ADXSJD_SetLnkSw(AdxSjdObj *sjd, int sw)
{
    sjd->lnksw = sw;
}

int ADXSJD_GetLnkSw(AdxSjdObj *sjd)
{
    return sjd->lnksw;
}

void ADXSJD_SetExtString(AdxSjdObj *sjd, const char *str)
{
    ADXB_SetExtString(sjd->adxb, str);
}

void ADXSJD_SetDefExtString(const char *str)
{
    ADXB_SetDefExtString(str);
}

void ADXSJD_ResetDefFmt(AdxSjdObj *sjd)
{
    ADXB_ResetDefFmt(sjd->adxb);
}

/* Shifts the sound against its clock: nsmpl samples of silence are inserted, or -nsmpl samples are dropped, before the next ones
 * go out. */
int ADXSJD_AdjustSmpl(AdxSjdObj *sjd, int nsmpl)
{
    ADXCRS_Lock();
    if (nsmpl > 0) {
        sjd->fill += nsmpl;
    } else {
        sjd->skip -= nsmpl;
    }
    ADXCRS_Unlock();
    return nsmpl;
}

void ADXSJD_EntryFltFunc(AdxSjdObj *sjd, void (*func)(void *obj, int ch, char *data, int len), void *obj)
{
    sjd->dfltfunc = func;
    sjd->dfltobj = obj;
}

/* The trap: a function that is called before decoding goes on once dtrpcnt, the samples decoded so far, has reached dtrpsmpl; -1 is no
 * trap. ADXT sets it to the start and end of a loop, or to the end of the file. */
void ADXSJD_EntryTrapFunc(AdxSjdObj *sjd, void (*func)(void *obj), void *obj)
{
    sjd->dtrpfunc = func;
    sjd->dtrpobj = obj;
}

void ADXSJD_SetTrapNumSmpl(AdxSjdObj *sjd, int nsmpl)
{
    sjd->dtrpsmpl = nsmpl;
}

int ADXSJD_GetTrapNumSmpl(AdxSjdObj *sjd)
{
    return sjd->dtrpsmpl;
}

void ADXSJD_SetTrapCnt(AdxSjdObj *sjd, int cnt)
{
    sjd->dtrpcnt = cnt;
}

int ADXSJD_GetTrapCnt(AdxSjdObj *sjd)
{
    return sjd->dtrpcnt;
}

void ADXSJD_SetTrapDtLen(AdxSjdObj *sjd, int len)
{
    sjd->dtrpdtlen = len;
}

int ADXSJD_GetTrapDtLen(AdxSjdObj *sjd)
{
    return sjd->dtrpdtlen;
}

int ADXSJD_GetFormat(AdxSjdObj *sjd)
{
    return ADXB_GetFormat(sjd->adxb);
}

int ADXSJD_GetSfreq(AdxSjdObj *sjd)
{
    return ADXB_GetSfreq(sjd->adxb);
}

int ADXSJD_GetNumChan(AdxSjdObj *sjd)
{
    return ADXB_GetNumChan(sjd->adxb);
}

int ADXSJD_GetOutBps(AdxSjdObj *sjd)
{
    return ADXB_GetOutBps(sjd->adxb);
}

int ADXSJD_GetBlkSmpl(AdxSjdObj *sjd)
{
    return ADXB_GetBlkSmpl(sjd->adxb);
}

int ADXSJD_GetBlkLen(AdxSjdObj *sjd)
{
    return ADXB_GetBlkLen(sjd->adxb);
}

int ADXSJD_GetTotalNumSmpl(AdxSjdObj *sjd)
{
    return ADXB_GetTotalNumSmpl(sjd->adxb);
}

int ADXSJD_GetCof(AdxSjdObj *sjd)
{
    return ADXB_GetCof(sjd->adxb);
}

int ADXSJD_GetNumLoop(AdxSjdObj *sjd)
{
    return ADXB_GetNumLoop(sjd->adxb);
}

int ADXSJD_GetLpInsNsmpl(AdxSjdObj *sjd)
{
    return ADXB_GetLpInsNsmpl(sjd->adxb);
}

int ADXSJD_GetLpStartPos(AdxSjdObj *sjd)
{
    return ADXB_GetLpStartPos(sjd->adxb);
}

int ADXSJD_GetLpStartOfst(AdxSjdObj *sjd)
{
    if (sjd == 0) {
        return 0;
    }
    return ADXB_GetLpStartOfst(sjd->adxb);
}

int ADXSJD_GetLpEndPos(AdxSjdObj *sjd)
{
    return ADXB_GetLpEndPos(sjd->adxb);
}

int ADXSJD_GetLpEndOfst(AdxSjdObj *sjd)
{
    return ADXB_GetLpEndOfst(sjd->adxb);
}

int ADXSJD_GetAinfLen(AdxSjdObj *sjd)
{
    return ADXB_GetAinfLen(sjd->adxb);
}

short ADXSJD_GetDefOutVol(AdxSjdObj *sjd)
{
    if (ADXB_GetAinfLen(sjd->adxb) > 0 && (sjd->stat == ADXSJD_STAT_DECODE || sjd->stat == ADXSJD_STAT_DECEND)) {
        return ADXB_GetDefOutVol(sjd->adxb);
    }
    return 0;
}

short ADXSJD_GetDefPan(AdxSjdObj *sjd, int ch)
{
    if (ADXB_GetAinfLen(sjd->adxb) > 0) {
        if (sjd->stat == ADXSJD_STAT_DECODE || sjd->stat == ADXSJD_STAT_DECEND) {
            return ADXB_GetDefPan(sjd->adxb, ch);
        }
    }
    return ADXT_PAN_AUTO;
}

char *ADXSJD_GetDataId(AdxSjdObj *sjd)
{
    if (ADXB_GetAinfLen(sjd->adxb) > 0 && (sjd->stat == ADXSJD_STAT_DECODE || sjd->stat == ADXSJD_STAT_DECEND)) {
        return ADXB_GetDataId(sjd->adxb);
    }
    return 0;
}

int ADXSJD_GetHdrLen(AdxSjdObj *sjd)
{
    return sjd->hdrlen;
}

int ADXSJD_GetFmtBps(AdxSjdObj *sjd)
{
    return ADXB_GetFmtBps(sjd->adxb);
}

char *ADXSJD_GetSpsdInfo(AdxSjdObj *sjd)
{
    return sjd->hdr;
}

void ADXSJD_TakeSnapshot(AdxSjdObj *sjd)
{
    ADXB_TakeSnapshot(sjd->adxb);
}

void ADXSJD_RestoreSnapshot(AdxSjdObj *sjd)
{
    ADXB_RestoreSnapshot(sjd->adxb);
}
