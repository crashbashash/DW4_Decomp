/* SFMPS: the demultiplexer module of an SFD handle, on MPS (mps.c). Each server step takes the packets out of the system stream's
 * ring and writes their data to the video ring, the audio ring or the user outputs. */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/mcp.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdmods.h"

#define NO_PTS 0x7FFFFFFFFFFFFFFF
#define PRV2_HDR_LEN (12 + 6)  /* a pack header and the header of a private stream 2 packet */
#define START_CODE_LEN 4
#define SFMPS_SUPPLY_MIN 64    /* a pack or packet is parsed when so many bytes of it are there */

/* The video stream's packets go to output 0, the audio's to output 1 and the user data to output 2. */
enum {
    SFMPS_OUT_VIDEO = 0,
    SFMPS_OUT_AUDIO = 1,
    SFMPS_OUT_USER = 2
};

static int copy_sj_error = 0;
static struct {
    MpsWork lib;
    MpsHn more[SFD_NHN - 1];  /* MpsWork has one handle */
} sfmps_libwork;

int sfmps_ChkFatal(void);
int sfmps_ExecServerSub(SfdPly *hn);
void sfmps_SetSysHdFn(SfdPly *hn);
int sfmps_DecodeSomeUnit(SfdPly *hn);
int sfmps_RingGetRead(SfdPly *hn, unsigned char **addr, int *len, int limit, int *total);
int sfmps_RingAddRead(SfdPly *hn, int len);
int sfmps_DecodeOneUnit(SfdPly *hn, unsigned char *addr, int len, int *used, int *skip, int total);
int sfmps_IsZero(unsigned char *p, int n);
int sfmps_IsEndOfRingBuf(SfdPly *hn, unsigned char *pos);
SfdSupplyPrm *sfmps_GetSupSj(SfdPly *hn);
int sfmps_CopySj(SjObj *sj, unsigned char *data, int len);
int sfmps_AutoVchPlay(SfdPly *hn, int dflt);
int sfmps_CopyUsrSj(SfdPly *hn, int index, unsigned char *data, int len);
int sfmps_ExecCopySj(SjObj *sj, unsigned char *data, int len);
void sfmps_SetTermDst(SfdPly *hn, int endcode);
int sfmps_GetTermDst(SfdPly *hn);
void sfmps_ProcPrep(SfdPly *hn);
void sfmps_ChkPrepFlg(SfdPly *hn);
int sfmps_GetPrepDst(SfdPly *hn);
void sfmps_SetPrepDst(SfdPly *hn, int value);
int sfmps_IsPrepEnd(SfdPly *hn, int ch);
void sfmps_AdjustAvPlay(SfdPly *hn);
void sfmps_GetStmNum(SfdPly *hn, int *audio, int *video);
void sfmps_SetMvInf(SfdPly *hn);
void sfmps_SetMpsHd(SfdPly *hn);
void sfmps_UpdateOther(SfdPly *hn);
void sfmps_AddTotals(SfdPly *hn, int bytes, int skip);
void sfmps_InitInf(SfdMpsPrm *prm);
void sfmps_ErrFn(void *hn, int code);
int sfmps_DestroySub(MpsHn *mps);
void sfmps_SetCustomPketLen(SfdPly *hn);
int sfmps_ReprocessHdr(SfdPly *hn, SfdMpsPrm *prm, SfdRecSys *rec);
SfdRecSys *sfmps_GetHd(SfdPly *hn);
int sfmps_IsEffectiveEndcode(SfdPly *hn, int kind);
void sfmps_ChkInEnd(SfdPly *hn, int *done);
int sfmps_CopyDstBuft(SfdPly *hn, int index, unsigned char *data, int len, long pts);
int sfmps_ChkSupply(SfdPly *hn, unsigned char *addr, int len, int total);
void sfmps_SkipNext(SfdPly *hn, unsigned char *buf, int size, int *skip);
int sfmps_CopyPketData(SfdPly *hn, unsigned char *data, int len, int *used, int *result);
void sfmps_Concat(SfdPly *hn);
void sfmps_SetMpsRaw(SfdPly *hn, MpsHn *mps, unsigned char *data, int len);
int sfmps_PutAndNotify(SjObj *sj, int (*cb)(void *obj, int id), void *obj, int id, unsigned char *data, int len);

/* The copy function of each PES stream kind (MPS_PES_*): audio, video, private, padding. */
typedef int (*SfmpsCopyFn)(SfdPly *hn, int stm, unsigned char *data, int len, long pts);
static const SfmpsCopyFn sfmps_CopyPketFn[4];

/* The packets of one stream id go into the application's stream joint instead. There is one callback for all of them. */
int SFD_SetElementOutSj(void *sfd, int id, SjObj *sj, int (*cb)(void *obj, int id), void *cbObj) {
    SfdPly *hn = sfd;
    SfdMpsPrm *prm;

    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_ELEMENT_OUT_SJ));
    }
    if ((unsigned int)(id - MPS_STMID_PSMAP) < SFMPS_NSTMID) {
        prm = hn->trn[SFD_TR_SYSTEM].hn.mps;
        prm->object[id - MPS_STMID_PSMAP] = sj;
        prm->stmCbObj = cbObj;
        prm->stmCb = cb;
    }
    return 0;
}

int SFD_GetVideoCh(void *sfd) {
    SfdPly *hn = sfd;
    if (hn == 0) {
        return -1;
    }
    return hn->trn[SFD_TR_SYSTEM].hn.mps->videoCh;
}

int SFD_GetAudioCh(void *sfd) {
    SfdPly *hn = sfd;
    if (hn == 0) {
        return -1;
    }
    return hn->trn[SFD_TR_SYSTEM].hn.mps->audioCh;
}

/* Starts the demultiplexer library for all handles. The endless loop never runs: sfmps_ChkFatal finds no fault in this build. */
int SFMPS_Init(void) {
    int ret;

    if (sfmps_ChkFatal() != 0) {
        for (;;) {
        }
    }
    ret = MPS_Init(SFD_NHN, &sfmps_libwork.lib);
    if (ret != 0) {
        return SFLIB_SetErr(0, SFD_ERR_MPS_INIT);
    }
    copy_sj_error = 0;
    return ret;
}

int sfmps_ChkFatal(void) {
    return 0;
}

int SFMPS_Finish(void) {
    MPS_Finish();
    return 0;
}

int SFMPS_ExecServer(SfdPly *hn) {
    return sfmps_ExecServerSub(hn);
}

/* The demultiplexer's server step: the packets at hand, and while the movie is prepared what can be learned from them. */
int sfmps_ExecServerSub(SfdPly *hn) {
    int ret;

    if (sfmps_GetTermDst(hn) == 1) {
        return 0;
    }
    sfmps_SetSysHdFn(hn);
    ret = sfmps_DecodeSomeUnit(hn);
    if (hn->stat == SFD_STAT_PREP) {
        sfmps_ProcPrep(hn);
    }
    return ret;
}

void sfmps_SetSysHdFn(SfdPly *hn) {
    MpsHn *mps = hn->trn[SFD_TR_SYSTEM].hn.mps->mps;
    MpsSysHdFn fn = (MpsSysHdFn)SFSET_GetCond(hn, SFD_COND_SYSHD_FN);

    MPS_SetSystemFn(mps, fn, (void *)SFSET_GetCond(hn, SFD_COND_SYSHD_OBJ));
}

/* Demultiplexes what the input ring holds, one pack, header or packet after the other, until nothing complete is left. total
 * counts the bytes taken, skip those of them that held nothing. */
int sfmps_DecodeSomeUnit(SfdPly *hn) {
    int ret = 0;
    int total = 0;
    int skip = 0;
    int limit = hn->cre.unit;
    unsigned char *addr;
    int len;
    int avail;
    int used;
    int unitSkip;

    while (total < 0x7FFFFFFF) {
        ret = sfmps_RingGetRead(hn, &addr, &len, limit, &avail);
        if (ret != 0) {
            break;
        }
        ret = sfmps_DecodeOneUnit(hn, addr, len, &used, &unitSkip, avail);
        if (ret != 0 || used == 0) {
            break;
        }
        ret = sfmps_RingAddRead(hn, used);
        if (ret != 0) {
            break;
        }
        skip += unitSkip;
        total += used;
    }
    sfmps_AddTotals(hn, total, skip);
    return ret;
}

/* The unread data of the input ring: addr and len are its first piece, up to the ring's end, *total is all of it. `limit` is not
 * used. */
int sfmps_RingGetRead(SfdPly *hn, unsigned char **addr, int *len, int limit, int *total) {
    SfdBufStat stat;
    int ret;

    ret = SFBUF_RingGetRead(hn, hn->trn[SFD_TR_SYSTEM].bufIn, &stat);
    if (ret == 0) {
        *len = stat.ck0.len;
        *addr = (unsigned char *)stat.ck0.data;
        *total = stat.ck0.len + stat.ck1.len;
    }
    return ret;
}

/* Gives len bytes of the input ring free: they are demultiplexed. */
int sfmps_RingAddRead(SfdPly *hn, int len) {
    int ret = SFBUF_RingAddRead(hn, hn->trn[SFD_TR_SYSTEM].bufIn, len);

    if (ret != 0) {
        return ret;
    }
    return 0;
}

/* Demultiplexes the pack, system header or packet at addr. *used bytes are consumed; *skip of them held nothing (padding, lost
 * data). The zeros up to the next sector after an end code are not counted as skipped: prm->skip follows how far they reach. */
int sfmps_DecodeOneUnit(SfdPly *hn, unsigned char *addr, int len, int *used, int *skip, int total) {
    SfdMpsPrm *prm;
    MpsHn *mps;
    int ret;
    int kind;
    int hdrLen;
    int flags;
    int ended;
    int copied;
    int result;

    *used = 0;
    *skip = 0;
    prm = hn->trn[SFD_TR_SYSTEM].hn.mps;
    mps = prm->mps;
    ret = 0;
    if (sfmps_ChkSupply(hn, addr, len, total) == 0) {
        return ret;
    }
    if (len >= START_CODE_LEN) {
        kind = MPS_CheckDelim(addr);
    } else {
        kind = 0;
    }
    MPS_SetPsMapFn(mps, (MpsCbFn)SFSET_GetCond(hn, SFD_COND_PSMAP_FN), (void *)SFSET_GetCond(hn, SFD_COND_PSMAP_OBJ));
    MPS_SetPesFn(mps, (MpsCbFn)SFSET_GetCond(hn, SFD_COND_PES_FN), (void *)SFSET_GetCond(hn, SFD_COND_PES_OBJ));
    if (MPS_DecHd(mps, addr, len, &hdrLen, &flags) != 0) {
        ret = SFLIB_SetErr(hn, SFD_ERR_MPS_DECHD);
    }
    if (flags & MPS_SC_SYSHDR) {
        sfmps_SetMpsRaw(hn, mps, addr, len);
    }
    /* an end code that another file follows, or that is ignored */
    if (flags == MPS_SC_END && SFCON_IsEndcodeSkip(hn) != 0) {
        sfmps_Concat(hn);
        *used = START_CODE_LEN;
        prm->skip = START_CODE_LEN;
    } else if (flags == MPS_SC_END && SFCON_IsSystemEndcodeSkip(hn) != 0) {
        *used = START_CODE_LEN;
        prm->skip = START_CODE_LEN;
    } else if (kind == 0) { /* no start code here: on to the next one */
        sfmps_SkipNext(hn, addr, len, skip);
        *used = *skip;
        if (*skip > 0 && prm->skip >= 0) {
            if (prm->skip >= hn->cre.unit) {
                prm->skip += *skip;
            } else if (prm->skip + *skip > hn->cre.unit) {
                *skip = *skip - (hn->cre.unit - prm->skip);
                prm->skip = hn->cre.unit + *skip;
            } else {
                prm->skip += *skip;
                *skip = 0;
            }
        }
    } else if (!(flags & MPS_SC_PES)) { /* headers without a packet behind them */
        sfmps_ChkInEnd(hn, &ended);
        if (ended == 0 && len > hn->cre.unit) {
            if (hdrLen > 0) {
                *used = hdrLen;
                *skip = hdrLen;
            } else {
                *used = 1;
                *skip = 1;
            }
        }
    } else { /* a packet: stays in the ring while its output has no room */
        ret = sfmps_CopyPketData(hn, addr + hdrLen, len - hdrLen, &copied, &result);
        if (result == 1) {
            *used = hdrLen + copied;
        }
        prm->skip = -1;
    }
    return ret;
}

/* How many bytes to skip before the next start code: the zero padding, or up to the first start code. */
void sfmps_SkipNext(SfdPly *hn, unsigned char *buf, int size, int *skip) {
    int sector;
    int count;

    *skip = 0;
    sector = hn->cre.unit;
    if (size >= sector + START_CODE_LEN - 1 && sfmps_IsZero(buf, sector) != 0) {
        *skip = sector;
        return;
    }
    count = 0;
    while (size >= START_CODE_LEN) {
        if (MPS_CheckDelim(buf++) & (MPS_SC_END | MPS_SC_PES | MPS_SC_PACK)) {
            *skip = count;
            return;
        }
        size--;
        count++;
    }
    /* the last bytes could begin a start code, unless the ring ends there */
    if (size >= 1 && size <= START_CODE_LEN - 1 && sfmps_IsEndOfRingBuf(hn, buf + size) != 0) {
        count += size;
    }
    *skip = count;
}

/* Whether len bytes are all zero: padding. */
int sfmps_IsZero(unsigned char *p, int len) {
    int i;

    for (i = 0; i < len; i++) {
        if (*p++ != 0) {
            return 0;
        }
    }
    return 1;
}

/* Whether pos is the end of the ring's memory. In a ring with an extra area the data goes on behind it: never. */
int sfmps_IsEndOfRingBuf(SfdPly *hn, unsigned char *pos) {
    SfdSupplyPrm *sup = sfmps_GetSupSj(hn);

    if (sup->kind == SFD_SUPPLY_INPUT_RING && (sup->xsize != 0 || sup->rsv != 0)) {
        return 0;
    }
    return pos == (unsigned char *)sup->buf + sup->size;
}

SfdSupplyPrm *sfmps_GetSupSj(SfdPly *hn) {
    return &hn->buf[hn->trn[SFD_TR_SYSTEM].bufIn].u.ring.sup;
}

/* The data of a packet goes to the application's stream joint for its id or to the copy function of its kind. *result is what
 * they returned: 1 taken (or dropped), 0 no room yet, else an error; *used the bytes taken. */
int sfmps_CopyPketData(SfdPly *hn, unsigned char *data, int len, int *used, int *result) {
    SfdMpsPrm *prm;
    MpsPesInf pes;
    int id;
    int kind;
    int no;
    long pts;
    int size;
    int ret = 0;
    SjObj *sj;

    *used = 0;
    *result = 0;
    prm = hn->trn[SFD_TR_SYSTEM].hn.mps;
    if (MPS_GetPketHd(prm->mps, &pes) != 0) {
        ret = SFLIB_SetErr(hn, SFD_ERR_MPS_PKETHD);
    }
    size = pes.dataSize;
    id = pes.streamId;
    kind = pes.streamKind;
    no = pes.streamNo;
    pts = pes.pts;
    if (size < 0) {
        return SFLIB_SetErr(hn, SFD_ERR_MPS_PKET_SIZE);
    }
    if (size == 0) {
        *used = 0;
        *result = 1;
        return 0;
    }
    if (len < size) {
        sfmps_ChkInEnd(hn, 0);
        return 0;
    }
    sj = prm->object[id - MPS_STMID_PSMAP];
    if (sj != 0) {
        *result = sfmps_PutAndNotify(sj, prm->stmCb, prm->stmCbObj, id, data, size);
    } else {
        *result = sfmps_CopyPketFn[kind](hn, no, data, size, pts);
    }
    if (*result != 0) {
        if (*result == 1) {
            *used = size;
        } else {
            ret = *result;
        }
    }
    return ret;
}

/* Puts the data of a packet into a ring of the application and, when it went in, runs its callback; `id` is the packet's stream
 * ID. 1, or 0 when the ring has no room yet. */
int sfmps_PutAndNotify(SjObj *sj, int (*notify)(void *obj, int id), void *obj, int id, unsigned char *data, int len) {
    int ret = sfmps_CopySj(sj, data, len);

    if (ret == 1 && notify != 0) {
        notify(obj, id);
    }
    return ret;
}

/* An audio packet. The first stream met is played; SFD_COND_AUDIO_CH changes to another, but only where the packets of one pack of
 * streams begin again. */
int sfmps_CopyAudio(SfdPly *hn, int stm, unsigned char *data, int len, long pts) {
    SfdTrnSlot *trn;
    SfdMpsPrm *prm;
    int sel;

    if (SFSET_GetCond(hn, SFD_COND_AUDIO) == 0) {
        return 1;
    }
    trn = &hn->trn[SFD_TR_SYSTEM];
    prm = trn->hn.mps;
    if (prm->audioCh == -1) {
        prm->audioCh = stm;
    }
    if (prm->firstAud == -1) {
        prm->firstAud = stm;
    }
    sel = SFSET_GetCond(hn, SFD_COND_AUDIO_CH);
    if (sel != -1) {
        if (SFSET_GetCond(hn, SFD_COND_CH_SWITCH_ANY) != 0 ? stm < prm->lastAud : stm == prm->firstAud) {
            prm->audioCh = sel;
        }
    }
    prm->lastAud = stm;
    if (prm->audioCh != stm) {
        return 1;
    }
    if (pts >= 0) {
        prm->startPts = pts < prm->startPts ? pts : prm->startPts;
        prm->firstPts = pts < prm->firstPts ? pts : prm->firstPts;
    }
    return sfmps_CopyDstBuft(hn, trn->bufOut[SFMPS_OUT_AUDIO], data, len, pts);
}

/* A video packet, the same. A change waits for a packet that begins with a sequence or group header. */
int sfmps_CopyVideo(SfdPly *hn, int stm, unsigned char *data, int len, long pts) {
    SfdTrnSlot *trn;
    SfdMpsPrm *prm;
    int sel;
    int ret;
    signed char *head = (signed char *)data;

    if (SFSET_GetCond(hn, SFD_COND_VIDEO) == 0) {
        return 1;
    }
    trn = &hn->trn[SFD_TR_SYSTEM];
    prm = trn->hn.mps;
    if (prm->videoCh == -1) {
        prm->videoCh = sfmps_AutoVchPlay(hn, stm);
    }
    if (prm->firstVid == -1) {
        prm->firstVid = stm;
    }
    sel = SFSET_GetCond(hn, SFD_COND_VIDEO_CH);
    if (sel != -1) {
        if (SFSET_GetCond(hn, SFD_COND_CH_SWITCH_ANY) != 0 ? stm < prm->lastVid : stm == prm->firstVid) {
            if (prm->videoCh != sel && len >= 4 && head[0] == 0 && head[1] == 0
                && (unsigned char)head[2] == 1 && ((unsigned char)head[3] == 0xB3 || (unsigned char)head[3] == 0xB8)) { /* sequence, group */
                prm->videoCh = sel;
            }
        }
    }
    prm->lastVid = stm;
    if (prm->videoCh != stm) {
        return 1;
    }
    len = SFMPVP_Put(hn, data, len);
    if (len <= 0) {
        return 0;
    }
    ret = sfmps_CopyDstBuft(hn, trn->bufOut[SFMPS_OUT_VIDEO], data, len, pts);
    if (ret != 1) {
        SFMPVP_Unput(hn, len);
    } else {
        SFMPVP_SearchPsc(hn, data, len);
    }
    return ret;
}

/* The video stream to play at the start: the first one met (dflt), or with SFD_COND_AUTO_VIDEO_CH 2 number 2 of several. */
int sfmps_AutoVchPlay(SfdPly *hn, int dflt) {
    int mode = SFSET_GetCond(hn, SFD_COND_AUTO_VIDEO_CH);
    int audio;
    int video;

    if (mode == 1) {
        return dflt;
    }
    if (mode < 2) {
        return dflt;
    }
    if (mode == 2) {
        sfmps_GetStmNum(hn, &audio, &video);
        return video >= 2 ? mode : dflt;
    }
    return dflt;
}

/* A packet of private stream 1 or 2 goes to the user output of that number; a CRI header to output 0, with its packet header. */
int sfmps_CopyPrvate(SfdPly *hn, int stm, unsigned char *data, int len) {
    int first;

    if (SFHDS_SetHdr(hn, stm, data, len, &first) != 0) {
        sfmps_SetCustomPketLen(hn);
        if (first != 0) {
            sfmps_CopyUsrSj(hn, 0, data - PRV2_HDR_LEN, len + PRV2_HDR_LEN);
        }
        return 1;
    }
    return sfmps_CopyUsrSj(hn, stm, data, len);
}

/* Copies a packet's data into the application's stream joint for user output `index`, and tells it so by the callbacks it gave.
 * 1: done, also when nobody wants that stream; else the ring has no room yet. */
int sfmps_CopyUsrSj(SfdPly *hn, int index, unsigned char *data, int len) {
    SfdUoch uoch;
    int ret;
    SfdUochFn begin;
    SfdUochFn end;
    void *arg;

    if (hn->trn[SFD_TR_SYSTEM].bufOut[SFMPS_OUT_USER] == SFD_BUF_NONE) {
        return 1;
    }
    SFBUF_GetUoch(hn, hn->trn[SFD_TR_SYSTEM].bufOut[SFMPS_OUT_USER], index, &uoch);
    begin = uoch.begin;
    end = uoch.end;
    arg = uoch.arg;
    if (uoch.sj == 0) {
        return 1;
    }
    ret = sfmps_CopySj(uoch.sj, data, len);
    if (ret == 1) {
        if (begin != 0) {
            begin(hn, index);
        }
        if (end != 0) {
            end(arg, index);
        }
    }
    return ret;
}

/* Writes data into a ring in up to two pieces when it has room for all of it. */
int sfmps_CopySj(SjObj *sj, unsigned char *data, int len) {
    int done;

    if (SJ_GetNumData(sj, SJ_LIN_FREE) < len) {
        return 0;
    }
    done = sfmps_ExecCopySj(sj, data, len);
    if (done == 0) {
        return 0;
    }
    len -= done;
    data += done;
    if (len > 0 && sfmps_ExecCopySj(sj, data, len) != len) {
        copy_sj_error++;
    }
    return 1;
}

int sfmps_ExecCopySj(SjObj *sj, unsigned char *data, int len) {
    SjChunk ck;

    SJ_GetChunk(sj, SJ_LIN_FREE, len, &ck);
    MEM_Copy(ck.data, (char *)data, ck.len);
    SJ_PutChunk(sj, SJ_LIN_DATA, &ck);
    return ck.len;
}

/* A padding packet only fills up a pack: it is dropped, and counts as done (1). */
int sfmps_CopyPadding(void) {
    return 1;
}

/* Writes a packet's data into the video or the audio ring, a video time stamp into the ring's queue. 1 when it went in. */
int sfmps_CopyDstBuft(SfdPly *hn, int index, unsigned char *data, int len, long pts) {
    SfdBufStat area;
    SfdItem item;
    SfmpsWrInf inf;
    int full;
    int ret;
    char *first;
    char *second;
    int firstLen;
    int tail;

    ret = SFBUF_RingGetWrite(hn, index, &area);
    if (ret != 0) {
        return ret;
    }
    firstLen = area.ck0.len;
    first = area.ck0.data;
    second = area.ck1.data;
    tail = area.tailLen;
    if (firstLen + area.ck1.len < len) {
        return 0;
    }
    if (index == SFD_BUF_VIDEO) {
        if (pts >= 0) {
            if (SFPTS_IsPtsQueFull(hn, SFD_BUF_VIDEO) != 0) {
                return 0;
            }
            item.pos = pts;
            item.addr = (unsigned int)first;
            item.size = len;
            ret = SFPTS_WritePtsQue(hn, SFD_BUF_VIDEO, &item, &full);
            if (ret != 0) {
                return ret;
            }
        }
    } else if (index == SFD_BUF_AUDIO) {
        if (sfmps_audio_fn != 0) {
            inf.pts = pts;
            inf.len = len;
            if (sfmps_audio_fn(&hn->tim.ptsm, &inf) == -1) {
                return 0;
            }
        }
    }
    if (firstLen >= len) {
        MEM_Copy(first, (char *)data, len);
    } else {
        MEM_Copy(first, (char *)data, firstLen);
        MEM_Copy(second, (char *)data + firstLen, len - firstLen);
    }
    ret = SFBUF_RingAddWrite(hn, index, len, tail);
    if (ret == 0) {
        ret = 1;
    }
    return ret;
}

void sfmps_SetTermDst(SfdPly *hn, int endcode) {
    SfdTrnSlot *trn = &hn->trn[SFD_TR_SYSTEM];

    SFBUF_SetTermFlg(hn, trn->bufOut[SFMPS_OUT_AUDIO], 1);
    SFBUF_SetTermFlg(hn, trn->bufOut[SFMPS_OUT_VIDEO], 1);
    SFBUF_SetTermFlg(hn, trn->bufOut[SFMPS_OUT_USER], 1);
    SFMPVP_Flush(hn, endcode);
}

int sfmps_GetTermDst(SfdPly *hn) {
    SfdTrnSlot *trn = &hn->trn[SFD_TR_SYSTEM];
    int audio;
    int video;
    int user;

    audio = SFBUF_GetTermFlg(hn, trn->bufOut[SFMPS_OUT_AUDIO]);
    video = SFBUF_GetTermFlg(hn, trn->bufOut[SFMPS_OUT_VIDEO]);
    user = SFBUF_GetTermFlg(hn, trn->bufOut[SFMPS_OUT_USER]);
    return audio & video & user;
}

void sfmps_Concat(SfdPly *hn) {
    SfdMpsPrm *prm = hn->trn[SFD_TR_SYSTEM].hn.mps;

    prm->nconcat++;
}

/* Whether the bytes at addr can be parsed. Not when the stream is over: at its end code, or when fewer than the 4 bytes of a
 * start code are left and no more come; the outputs are marked as ended then. And not when a pack or packet begins there of
 * which less than SFMPS_SUPPLY_MIN bytes have come. */
int sfmps_ChkSupply(SfdPly *hn, unsigned char *addr, int len, int total) {
    SfdTrnSlot *trn = &hn->trn[SFD_TR_SYSTEM];
    SfdMpsPrm *prm = trn->hn.mps;
    int from = trn->bufIn;
    int kind;
    int done;

    if (len >= START_CODE_LEN) {
        kind = MPS_CheckDelim(addr);
        if (kind == MPS_SC_END) {
            if (trn->readTot < 0) {
                trn->readTot = SFBUF_GetRTot(hn, from) + START_CODE_LEN; /* the end code included */
            }
            prm->endcode = 1;
        } else if (kind != 0) {
            prm->endcode = 0;
        }
    } else {
        kind = 0;
    }
    if (sfmps_IsEffectiveEndcode(hn, kind) != 0) {
        sfmps_SetTermDst(hn, 1);
        return 0;
    }
    if (total < START_CODE_LEN) {
        sfmps_ChkInEnd(hn, &done);
        if (done != 0) {
            return 0;
        }
    }
    if (len >= SFMPS_SUPPLY_MIN) {
        return 1;
    }
    if (kind != MPS_SC_PACK && kind != MPS_SC_PES) {
        return 1;
    }
    sfmps_ChkInEnd(hn, 0);
    return 0;
}

/* An end code ends the stream unless another file follows it in the ring. */
int sfmps_IsEffectiveEndcode(SfdPly *hn, int kind) {
    if (kind != MPS_SC_END) {
        return 0;
    }
    if (SFCON_IsEndcodeSkip(hn) || SFCON_IsSystemEndcodeSkip(hn)) {
        return 0;
    }
    return 1;
}

/* The end of the input ends the stream too. */
void sfmps_ChkInEnd(SfdPly *hn, int *done) {
    SfdTrnSlot *trn = &hn->trn[SFD_TR_SYSTEM];
    SfdMpsPrm *prm = trn->hn.mps;
    int end;

    if (SFBUF_GetTermFlg(hn, trn->bufIn) == 1) {
        sfmps_SetTermDst(hn, prm->endcode);
        end = 1;
    } else {
        end = 0;
    }
    if (done != 0) {
        *done = end;
    }
}

/* While a movie is prepared: finds out from what has come so far which streams it has, and keeps its size and times. (What
 * sfmps_GetStmNum gives is not used.) */
void sfmps_ProcPrep(SfdPly *hn) {
    int audio;
    int video;

    sfmps_GetStmNum(hn, &audio, &video);
    sfmps_ChkPrepFlg(hn);
    sfmps_SetMvInf(hn);
    sfmps_AdjustAvPlay(hn);
    sfmps_SetMpsHd(hn);
    sfmps_UpdateOther(hn);
}

void sfmps_ChkPrepFlg(SfdPly *hn) {
    int in;

    if (sfmps_GetPrepDst(hn) != 1) {
        in = hn->trn[SFD_TR_SYSTEM].bufIn;
        if (SFBUF_GetPrepFlg(hn, in) == 1 && sfmps_IsPrepEnd(hn, in) != 0) {
            sfmps_SetPrepDst(hn, 1);
        }
    }
}

int sfmps_GetPrepDst(SfdPly *hn) {
    SfdTrnSlot *trn = &hn->trn[SFD_TR_SYSTEM];
    int audio;
    int video;
    int user;

    audio = SFBUF_GetPrepFlg(hn, trn->bufOut[SFMPS_OUT_AUDIO]);
    video = SFBUF_GetPrepFlg(hn, trn->bufOut[SFMPS_OUT_VIDEO]);
    user = SFBUF_GetPrepFlg(hn, trn->bufOut[SFMPS_OUT_USER]);
    return audio | video | user;
}

void sfmps_SetPrepDst(SfdPly *hn, int value) {
    SfdTrnSlot *trn = &hn->trn[SFD_TR_SYSTEM];

    SFBUF_SetPrepFlg(hn, trn->bufOut[SFMPS_OUT_AUDIO], value);
    SFBUF_SetPrepFlg(hn, trn->bufOut[SFMPS_OUT_VIDEO], value);
    SFBUF_SetPrepFlg(hn, trn->bufOut[SFMPS_OUT_USER], value);
}

/* A movie without audio or without video is found out: nothing of it has come, the system headers name none, and the other one is
 * prepared. */
void sfmps_AdjustAvPlay(SfdPly *hn) {
    SfdMpsPrm *prm = hn->trn[SFD_TR_SYSTEM].hn.mps;

    if (SFSET_GetCond(hn, SFD_COND_AUDIO) != 0 && SFSET_GetCond(hn, SFD_COND_AUDIO_AUTO_OFF) != 0) {
        if (SFBUF_GetWTot(hn, SFD_BUF_AUDIO) == 0 && prm->audioBound == 0) {
            if (SFTRN_GetPrepFlg(hn, SFD_TR_VIDEO_OUT) != 0) {
                SFSET_SetCond(hn, SFD_COND_AUDIO, 0);
            }
        }
    }
    if (SFSET_GetCond(hn, SFD_COND_VIDEO) != 0 && SFSET_GetCond(hn, SFD_COND_VIDEO_AUTO_OFF) != 0
        && SFBUF_GetWTot(hn, SFD_BUF_VIDEO) == 0 && prm->videoBound == 0 && SFTRN_GetPrepFlg(hn, SFD_TR_AUDIO_OUT) != 0) {
        SFSET_SetCond(hn, SFD_COND_VIDEO, 0);
    }
}

/* The numbers of streams by the system headers met so far: the largest of the three kinds MPS keeps. */
void sfmps_GetStmNum(SfdPly *hn, int *audio, int *video) {
    MpsSysHd hd;
    int i;
    int maxAudio = 0;
    int maxVideo = 0;
    SfdMpsPrm *prm = hn->trn[SFD_TR_SYSTEM].hn.mps;
    MpsHn *mps = prm->mps;

    for (i = 0; i < 3; i++) {
        MPS_GetSysHd(mps, &hd, i);
        if (hd.audioBound >= maxAudio) {
            maxAudio = hd.audioBound;
        }
        if (hd.videoBound >= maxVideo) {
            maxVideo = hd.videoBound;
        }
    }
    prm->videoBound = maxVideo;
    prm->audioBound = maxAudio;
    *audio = maxAudio;
    *video = prm->videoBound;
}

void sfmps_SetMvInf(SfdPly *hn) {
    SfdMvInf *inf = &hn->mvInf;
    SfdMpsPrm *prm = hn->trn[SFD_TR_SYSTEM].hn.mps;
    MpsHn *mps = prm->mps;
    MpsPackHd pack;
    MpsSysHd sys;

    MPS_GetPackHd(mps, &pack);
    if (pack.muxRate > 0) {
        inf->muxRate = pack.muxRate;
    }
    MPS_GetSysHd(mps, &sys, 1);
    if (sys.fixedFlag != -1) {
        inf->fixedFlag = sys.fixedFlag;
    }
    if (inf->audioBound == -1) {
        inf->audioBound = prm->audioBound;
    }
    if (inf->videoBound == -1) {
        inf->videoBound = prm->videoBound;
    }
}

/* Sets the time of the first audio packet, counted from the stream's first one, and keeps the stream's parameters in the seek
 * record. */
void sfmps_SetMpsHd(SfdPly *hn) {
    SfdRecSys *rec = sfmps_GetHd(hn);
    SfdTim *tim = &hn->tim;
    SfdMpsPrm *prm;
    SfdMvInf *inf;
    long first;

    if (rec != 0) {
        prm = hn->trn[SFD_TR_SYSTEM].hn.mps;
        first = prm->firstPts;
        if (first != NO_PTS) {
            inf = &hn->mvInf;
            tim->ofsTime = first - rec->ptsMin;
            if (rec->valid == 0) {
                rec->scrBase = tim->baseTime;
                rec->byteRate = inf->muxRate * MPS_MUXRATE_UNIT;
                rec->ptsMin = prm->startPts;
                rec->unit = inf->fixedFlag; /* 0: the rate is not constant */
                rec->nvid = prm->videoBound;
                rec->naud = prm->audioBound;
                rec->stmidVid = prm->firstVid;
                rec->stmidAud = prm->firstAud;
            }
        }
    }
}

void sfmps_UpdateOther(SfdPly *hn) {
}

/* Keeps the pack and system header (the one with video, the one with audio) in the seek record. */
void sfmps_SetMpsRaw(SfdPly *hn, MpsHn *mps, unsigned char *data, int len) {
    SfdRecSys *rec;
    SfdSysHd *hd;
    char *dst;
    MpsSysHd sys;
    int n;

    rec = sfmps_GetHd(hn);
    if (rec == 0 || rec->valid != 0) {
        return;
    }
    MPS_GetLastSysHd(mps, &sys);
    n = len > SFREC_SYSHD_SIZE ? SFREC_SYSHD_SIZE : len;
    hd = &rec->syshd;
    if (sys.videoBound > 0) {
        hd->len[0] = n;
        dst = hd->data[0];
    } else if (sys.audioBound > 0) {
        hd->len[1] = n;
        dst = hd->data[1];
    } else {
        return;
    }
    MEM_Copy(dst, (char *)data, n);
}

void sfmps_AddTotals(SfdPly *hn, int bytes, int skip) {
    SjObj *sj = hn->buf[SFD_BUF_SYSTEM].u.ring.sup.sj;
    int wtot;
    int rtot;

    if (sj != 0) {
        sfbuf_GetSjPos(sj, &wtot, &rtot);
        hn->plyInf.sysFlow = sfbuf_MergeTotal(hn->plyInf.sysFlow, wtot);
        hn->plyInf.sysByte += bytes;
        hn->plyInf.sysSkip += skip;
    }
}

void SFMPS_Create(SfdPly *hn) {
    SfdMpsPrm *prm = &hn->mps;
    MpsHn *mps;

    hn->trn[SFD_TR_SYSTEM].hn.mps = prm;
    sfmps_InitInf(prm);
    mps = MPS_Create();
    if (mps == 0) {
        SFLIB_SetErr(0, SFD_ERR_MPS_CREATE);
    } else if (MPS_SetErrFn(mps, sfmps_ErrFn, hn) != 0) {
        sfmps_DestroySub(mps);
        SFLIB_SetErr(0, SFD_ERR_MPS_SETERRFN);
    } else {
        prm->mps = mps;
    }
}

void sfmps_InitInf(SfdMpsPrm *prm) {
    int i;

    prm->mps = 0;
    prm->videoBound = 0;
    prm->audioBound = 0;
    prm->startPts = NO_PTS;
    prm->firstPts = NO_PTS;
    prm->nconcat = 0;
    prm->lastVid = 0x7FFFFFFF;
    prm->lastAud = 0x7FFFFFFF;
    prm->firstVid = -1;
    prm->firstAud = -1;
    prm->videoCh = -1;
    prm->audioCh = -1;
    prm->endcode = 0;
    for (i = 0; i < SFMPS_NSTMID; i++) {
        prm->object[i] = 0;
    }
    prm->stmCb = 0;
    prm->stmCbObj = 0;
    prm->skip = -1;
}

void sfmps_ErrFn(void *hn, int code) {
    SFLIB_SetErr(hn, code);
}

void SFMPS_Destroy(SfdPly *hn) {
    if (sfmps_DestroySub(hn->trn[SFD_TR_SYSTEM].hn.mps->mps) != 0) {
        SFLIB_SetErr(hn, SFD_ERR_MPS_DESTROY);
    }
}

int sfmps_DestroySub(MpsHn *mps) {
    return MPS_Destroy(mps);
}

int SFMPS_Standby(void) {
    return 0;
}

int SFMPS_Start(void) {
    return 0;
}

int SFMPS_Stop(void) {
    return 0;
}

int SFMPS_Pause(void) {
    return 0;
}

void SFMPS_GetWrite(SfdPly *hn) {
    SFLIB_SetErr(hn, SFD_ERR_MPS_NO_IO);
}

void SFMPS_AddWrite(SfdPly *hn) {
    SFLIB_SetErr(hn, SFD_ERR_MPS_NO_IO);
}

void SFMPS_GetRead(SfdPly *hn) {
    SFLIB_SetErr(hn, SFD_ERR_MPS_NO_IO);
}

void SFMPS_AddRead(SfdPly *hn) {
    SFLIB_SetErr(hn, SFD_ERR_MPS_NO_IO);
}

/* After a seek the stream has no headers where playback starts: they and the first times come from the seek record. */
int SFMPS_Seek(SfdPly *hn) {
    SfdRecSys *rec = sfmps_GetHd(hn);
    SfdMpsPrm *prm;
    SfdTim *tim;
    int ret;

    if (rec == 0) {
        return 0;
    }
    if (rec->valid == 0) {
        return 0;
    }
    prm = hn->trn[SFD_TR_SYSTEM].hn.mps;
    SFHDS_ReprocessHdr(hn);
    sfmps_SetCustomPketLen(hn);
    tim = &hn->tim;
    ret = sfmps_ReprocessHdr(hn, prm, rec);
    if (ret == 0) {
        prm->firstVid = rec->stmidVid;
        tim->baseTime = rec->scrBase;
        prm->firstAud = rec->stmidAud;
        prm->startPts = rec->ptsMin;
    }
    return ret;
}

/* Called when a CRI header has come, from the stream or again after a seek. Empty in this build; by its name it took over a
 * packet length of the movie's own. */
void sfmps_SetCustomPketLen(SfdPly *hn) {
}

/* Parses the system headers of the seek record, as if they had come from the stream. */
int sfmps_ReprocessHdr(SfdPly *hn, SfdMpsPrm *prm, SfdRecSys *rec) {
    int consumed;
    int flags;
    SfdSysHd *hdr = &rec->syshd;
    MpsHn *mps = prm->mps;
    int errVideo = MPS_DecHd(mps, (unsigned char *)hdr->data[0], hdr->len[0], &consumed, &flags);
    int errAudio = MPS_DecHd(mps, (unsigned char *)hdr->data[1], hdr->len[1], &consumed, &flags);

    if (errVideo != 0 || errAudio != 0) {
        return SFLIB_SetErr(hn, SFD_ERR_MPS_SEEK);
    }
    return errAudio;
}

/* The system part of the seek record, which describes the first file only: 0 once a second one is played. */
SfdRecSys *sfmps_GetHd(SfdPly *hn) {
    if (hn->see.rec == 0) {
        return 0;
    }
    if (SFMPS_GetConcatCnt(hn) > 0) {
        return 0;
    }
    return &hn->see.rec->sys;
}

int SFMPS_GetConcatCnt(void *sfd) {
    SfdPly *hn = sfd;
    return hn->trn[SFD_TR_SYSTEM].hn.mps->nconcat;
}

/* Prepared once enough of the system stream is in, or as much as the ring holds. */
int sfmps_IsPrepEnd(SfdPly *hn, int ch) {
    int *cond = hn->cond;
    SfdSupplyPrm *sup = sfmps_GetSupSj(hn);
    int size = hn->cre.bufSize[SFD_BUF_SYSTEM];
    int need = cond[SFD_COND_PREP_SYSTEM_SIZE];
    int prep;
    if (size <= 0) size = sup->size;
    if (size <= 0) size = need;
    prep = (size < need) ? size : need;
    if (SFBUF_GetWTot(hn, SFD_BUF_SYSTEM) >= prep) return 1;
    return 0;
}

/* the module's entries (sftrn) */
const SfdTrnFn SFD_tr_sd_mps[14] = {
    (SfdTrnFn)SFMPS_Init,
    (SfdTrnFn)SFMPS_Finish,
    (SfdTrnFn)SFMPS_ExecServer,
    (SfdTrnFn)SFMPS_Create,
    (SfdTrnFn)SFMPS_Destroy,
    (SfdTrnFn)SFMPS_Standby,
    (SfdTrnFn)SFMPS_Start,
    (SfdTrnFn)SFMPS_Stop,
    (SfdTrnFn)SFMPS_Pause,
    (SfdTrnFn)SFMPS_GetWrite,
    (SfdTrnFn)SFMPS_AddWrite,
    (SfdTrnFn)SFMPS_GetRead,
    (SfdTrnFn)SFMPS_AddRead,
    (SfdTrnFn)SFMPS_Seek
};

static const SfmpsCopyFn sfmps_CopyPketFn[4] = {
    sfmps_CopyAudio, sfmps_CopyVideo, (SfmpsCopyFn)sfmps_CopyPrvate, (SfmpsCopyFn)sfmps_CopyPadding
};
