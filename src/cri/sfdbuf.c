/* SFBUF: the buffers between the stream modules of an SFD handle. The streams are in rings, which are CRI stream joints (their
 * own or, for the input, the application's), together with the time stamps of the data in them (sfdring.c). Decoded frames and
 * samples have buffer kinds of their own that this library's decoders do not use: a video frame is asked for from the
 * module that writes the buffer, and ADXT plays its samples itself. */
#include "dw4/cri/sj.h"
#include <string.h>
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

/* an audio ring's two free or filled areas, each with a pointer per channel (SFBUF_AringGetWrite, SFBUF_AringGetRead) */
typedef struct SfdBufAringInf {
    int usr;            /* 0 */
    int bits;           /* 4: up to 8 the samples are bytes, else halfwords */
    int nch;            /* 8 */
    int len[2];         /* 12: the two areas' lengths in samples */
    char *ptr[2][2];    /* 20: [area][channel] */
    int wtot;           /* 36 */
    int rtot;           /* 40 */
} SfdBufAringInf;

static const SjUuid *sfbuf_sjrbf_uuid;
static const SjUuid *sfbuf_sjmem_uuid;

void sfbuf_InitSjUuid(void);
void sfbuf_MakeBufPtr(char **areas, int *sizes, char *base);
int sfbuf_InitRingSj(SfdBufEnt *ents, char **areas, int *sizes, int index, int xsize);
int sfbuf_CreateSj(SfdSupplyPrm *prm, char *buf, int size, int xsize);
void sfbuf_DestroySjSub(SfdPly *hn, int index);
void sfbuf_InitVfrmBuf(SfdPly *hn, SfdBufEnt *ents, char **areas, int *sizes, int index);
void sfbuf_InitAringBuf(SfdBufEnt *ents, char **areas, int *sizes, int index);
void sfbuf_InitUoSjBuf(SfdBufEnt *ents, char **areas, int *sizes, int index);
void sfbuf_InitBufData(SfdBufEnt *ent, int mode, int used);
void sfbuf_InitUoSj(SfdUoch *uoch);
int sfbuf_ChkSupSj(SfdSupplyPrm *prm);
int sfbuf_SetSupplySjSub(SfdPly *hn, SfdSupplyPrm *prm, int index);
void sfbuf_SetSupSj(SfdBufRing *ring, SfdSupplyPrm *prm, SfdBufEnt *ent, int used);
void sfbuf_InitConti(SfdBufDlm *dlm);
int sfbuf_RingGetSub(SfdPly *hn, int index, SfdBufStat *stat, int line);
int sfbuf_RingAddSub(SfdPly *hn, int index, int len, int line);
void sfbuf_ResetConti(SfdBufRing *ring);
int sfbuf_PeekChunk(SjObj *sj, int line, SjChunk *first, SjChunk *second);
int sfbuf_MoveChunk(SjObj *sj, int line, int len);
int sfbuf_IsSjRbf(SjObj *sj);
int sfbuf_IsSjMem(SjObj *sj);

void SFBUF_Init(void *work) {
    sfbuf_InitSjUuid();
}

void SFBUF_Finish(void *work) {
}

/* Makes the buffers of a new handle from one work area, cut by the sizes in the creation parameters: the rings of the three
 * streams, the frames and samples behind the decoders, and the user outputs. The video ring has a sector of 2048 bytes more
 * behind its end, and the system stream's what is left over a whole number of units. */
int SFBUF_InitHn(void *sfd, SfdBufEnt *ents, SfdCrePrm *prm) {
    SfdPly *hn = sfd;
    int *sizes = prm->bufSize;
    char *areas[SFD_BUF_NUM];
    int ret;
    sfbuf_MakeBufPtr(areas, sizes, prm->bufWork);
    ret = sfbuf_InitRingSj(ents, areas, sizes, SFD_BUF_SYSTEM, sizes[SFD_BUF_SYSTEM] % prm->unit);
    if (ret != 0)
        return ret;
    ret = sfbuf_InitRingSj(ents, areas, sizes, SFD_BUF_VIDEO, 2048);
    if (ret != 0)
        return ret;
    ret = sfbuf_InitRingSj(ents, areas, sizes, SFD_BUF_AUDIO, 0);
    if (ret != 0)
        return ret;
    sfbuf_InitVfrmBuf(hn, ents, areas, sizes, SFD_BUF_VFRM);
    sfbuf_InitAringBuf(ents, areas, sizes, SFD_BUF_PCM);
    sfbuf_InitVfrmBuf(hn, ents, areas, sizes, SFD_BUF_VFRM_POST);
    sfbuf_InitAringBuf(ents, areas, sizes, SFD_BUF_PCM_POST);
    sfbuf_InitUoSjBuf(ents, areas, sizes, SFD_BUF_USER);
    return 0;
}

void sfbuf_MakeBufPtr(char **areas, int *sizes, char *work) {
    int i;
    for (i = 0; i < SFD_BUF_NUM; i++) {
        areas[i] = work;
        work += sizes[i];
    }
}

/* Makes one of the handle's rings from its part of the work area, with xsize extra bytes behind it. With size 0 the handle has
 * none of its own there: the application can supply one (SFBUF_SetSupplySj), or there is no such stream. */
int sfbuf_InitRingSj(SfdBufEnt *ents, char **areas, int *sizes, int index, int xsize) {
    SfdSupplyPrm prm;
    SfdBufEnt *ent = &ents[index];
    SfdBufRing *ring = &ent->u.ring;
    int size;
    int mode;
    int used;
    int status;
    int *sizep = &sizes[index];
    char **areap = &areas[index];

    size = *sizep;
    if (size == 0) {
        used = 0;
        mode = SFBUF_MODE_NONE;
    } else {
        used = 1;
        mode = SFBUF_MODE_RING;
        status = sfbuf_CreateSj(&prm, *areap, size, xsize);
        if (status != 0) {
            return status;
        }
        sfbuf_SetSupSj(ring, &prm, ent, 1);
    }
    sfbuf_InitBufData(ent, mode, used);
    return 0;
}

int sfbuf_CreateSj(SfdSupplyPrm *prm, char *buf, int size, int xsize) {
    int bsize;
    SjObj *sj;
    bsize = size - xsize;
    prm->kind = SFD_SUPPLY_INPUT_RING;
    prm->buf = buf;
    prm->size = bsize;
    if (bsize <= 0) {
        return SFLIB_SetErr(0, SFD_ERR_RING_SIZE);
    }
    prm->xsize = xsize;
    prm->rsv = 0;
    sj = SJRBF_Create(buf, bsize, xsize);
    prm->sj = sj;
    if (sj == 0) {
        return SFLIB_SetErr(0, SFD_ERR_RING_SJ);
    }
    return 0;
}

void SFBUF_DestroySj(void *sfd) {
    SfdPly *hn = sfd;
    sfbuf_DestroySjSub(hn, 0);
    sfbuf_DestroySjSub(hn, 1);
    sfbuf_DestroySjSub(hn, 2);
}

void sfbuf_DestroySjSub(SfdPly *hn, int index) {
    SfdBufEnt *ents = hn->buf;
    SfdBufEnt *ent = &ents[index];
    SfdSupplyPrm *prm = &ent->u.ring.sup;
    SjObj *sj;
    if (ent->mode == SFBUF_MODE_RING) {
        sj = prm->sj;
        if (sj != 0) {
            SJ_Destroy(sj);
            prm->sj = 0;
        }
    }
}

void sfbuf_InitVfrmBuf(SfdPly *hn, SfdBufEnt *ents, char **areas, int *sizes, int index) {
    char **area = &areas[index];
    int *size = &sizes[index];
    SfdBufVfrm *vfrm = &ents[index].u.vfrm;
    int i;
    sfbuf_InitBufData(&ents[index], SFBUF_MODE_VFRM, *size != 0);
    vfrm->data = *area;
    vfrm->size = *size;
    vfrm->rsv[0] = 0;
    vfrm->rsv[1] = 0;
    vfrm->vfrm = hn->vfrm;
    for (i = 0; i < SFMPV_NFRM; i++) {
        hn->vfrm[i].used = 0;
    }
}

void sfbuf_InitAringBuf(SfdBufEnt *ents, char **areas, int *sizes, int index) {
    char **area = &areas[index];
    int *size = &sizes[index];
    SfdBufEnt *ent = &ents[index];
    SfdBufAring *ring = &ent->u.aring;
    sfbuf_InitBufData(ent, SFBUF_MODE_ARING, *size != 0);
    ring->data = *area;
    ring->size = *size;
    ring->usr = 0;
    ring->bits = 0;
    ring->nch = 0;
    ring->ch0 = 0;
    ring->ch1 = 0;
    ring->len = 0;
    ring->wpos = 0;
    ring->rpos = 0;
    ring->wtot = 0;
    ring->rtot = 0;
}

void SFBUF_FixAringBuf(SfdPly *hn, int index, int bits, int nch, int usr) {
    SfdBufEnt *ents = hn->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufAring *ring = &ent->u.aring;
    int size;
    char *data;
    int bytes;
    size = ring->size;
    data = ring->data;
    if (nch >= 2) {
        size /= nch;
    }
    bytes = (bits + 7) / 8;
    ring->bits = bits;
    ring->nch = nch;
    ring->usr = usr;
    ring->ch0 = data;
    ring->ch1 = data + size;
    ring->len = size / bytes;
}

/* The buffer of the user outputs. It has no memory of its own, so areas and sizes are not used: it only keeps the
 * application's stream joints, none at first. */
void sfbuf_InitUoSjBuf(SfdBufEnt *ents, char **areas, int *sizes, int index) {
    SfdBufEnt *ent = &ents[index];
    SfdUoch *uoch = ent->u.uoch;
    sfbuf_InitBufData(ent, SFBUF_MODE_UOCH, 1);
    sfbuf_InitUoSj(uoch);
}

void sfbuf_InitBufData(SfdBufEnt *ent, int mode, int used) {
    ent->mode = mode;
    ent->used = used;
    ent->prepFlg = 0;
    ent->termFlg = 0;
    ent->inTr = SFD_TR_NONE;
    ent->outTr = SFD_TR_NONE;
}

void sfbuf_InitUoSj(SfdUoch *uoch) {
    int i;
    for (i = 0; i < SFD_NUOCH; i++) {
        uoch[i].sj = 0;
        uoch[i].begin = 0;
        uoch[i].end = 0;
        uoch[i].arg = 0;
    }
}

/* Gives the handle's first module the application's stream joint to read from. */
int SFBUF_SetSupplySj(void *sfd, SfdSupplyPrm *prm) {
    SfdPly *hn = sfd;
    int index;
    if (sfbuf_ChkSupSj(prm) != 0) {
        return SFLIB_SetErr(hn, SFD_ERR_SUPPLY_PRM);
    }
    if (SFTRN_IsSetup(hn, SFD_TR_SYSTEM) != 0) {
        index = SFD_BUF_SYSTEM;
    } else if (SFTRN_IsSetup(hn, SFD_TR_VIDEO) != 0) {
        index = SFD_BUF_VIDEO;
    } else if (SFTRN_IsSetup(hn, SFD_TR_AUDIO) != 0) {
        index = SFD_BUF_AUDIO;
    } else {
        index = SFD_BUF_SYSTEM;
    }
    return sfbuf_SetSupplySjSub(hn, prm, index);
}

int sfbuf_ChkSupSj(SfdSupplyPrm *prm) {
    if (prm->sj == 0) {
        return -1;
    }
    if (prm->kind == SFD_SUPPLY_INPUT_RING) {
        if (prm->buf == 0) {
            return -1;
        }
        if (prm->size <= 0) {
            return -1;
        }
        if (prm->rsv > 0) {
            return -1;
        }
    }
    return 0;
}

int sfbuf_SetSupplySjSub(SfdPly *hn, SfdSupplyPrm *prm, int index) {
    SfdBufEnt *ents = hn->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufRing *ring = &ent->u.ring;
    if (ent->mode != SFBUF_MODE_NONE) {
        return SFLIB_SetErr(hn, SFD_ERR_SUPPLY_OWN_RING);
    }
    sfbuf_SetSupSj(ring, prm, ent, prm->sj != 0);
    return 0;
}

/* Gives a ring its stream joint and starts it anew: no start code remembered, nothing written or read, no time stamps. The lock
 * keeps the server out. */
void sfbuf_SetSupSj(SfdBufRing *ring, SfdSupplyPrm *prm, SfdBufEnt *ent, int used) {
    int cs;
    SFLIB_LockCs(&cs);
    ent->used = used;
    memcpy(&ring->sup, prm, sizeof(SfdSupplyPrm));
    sfbuf_InitConti(&ring->dlm);
    ring->wtot = 0;
    ring->rtot = 0;
    SFPTS_InitPtsQue(&ring->ptsque);
    SFLIB_UnlockCs(&cs);
}

void sfbuf_InitConti(SfdBufDlm *dlm) {
    dlm->pos = 0;
    dlm->end = 0;
}

/* Sets user output `slot` of buffer `index`: the application's stream joint and callbacks for one private stream. */
void SFBUF_SetUoch(void *sfd, int index, int slot, SfdUoch *uoch) {
    SfdPly *hn = sfd;
    SfdBufEnt *ents = hn->buf;
    SfdBufEnt *ent = &ents[index];
    SfdUoch *uochs = ent->u.uoch;

    /* matching construct: the pointer moved on (natural: uochs[slot], 5 words differ; ent->u.uoch[slot], 4 bytes longer) */
    uochs += slot;
    *uochs = *uoch;
}

/* Copies user output `slot` of buffer `index` to *uoch: the stream joint and callbacks SFBUF_SetUoch stored there. The
 * demultiplexer asks for them for each packet of a private stream, to know where its data goes. */
void SFBUF_GetUoch(void *sfd, int index, int slot, SfdUoch *uoch) {
    SfdPly *hn = sfd;
    SfdBufEnt *ents = hn->buf;
    SfdBufEnt *ent = &ents[index];
    SfdUoch *uochs = ent->u.uoch;

    /* matching construct: the pointer moved on (natural: uochs[slot], 5 words differ; ent->u.uoch[slot], 4 bytes longer) */
    uochs += slot;
    *uoch = *uochs;
}

void SFBUF_GetRingSj(SfdPly *hn, int index, SjObj **out) {
    SfdBufEnt *ents = hn->buf;
    SfdBufEnt *ent = &ents[index];
    *out = ent->u.ring.sup.sj;
}

/* The data (SJ_LIN_DATA) or the free space (SJ_LIN_FREE) of a ring; it stays in the stream joint. */
int sfbuf_RingGetSub(SfdPly *hn, int index, SfdBufStat *stat, int line) {
    SfdBufEnt *ents = hn->buf;
    SfdBufEnt *ent;
    SfdBufRing *ring;
    SjObj *sj;
    SjChunk first;
    SjChunk second;
    stat->ck0.len = 0;
    stat->ck1.len = 0;
    stat->tailLen = 0;
    stat->tailFlag = 0;
    stat->ck0.data = 0;
    stat->ck1.data = 0;
    stat->tailData = 0;
    ent = &ents[index];
    ring = &ent->u.ring;
    sj = ring->sup.sj;
    if (ent->used == 0 || sj == 0) {
        return 0;
    }
    sfbuf_PeekChunk(sj, line, &first, &second);
    stat->ck0.data = first.data;
    stat->ck0.len = first.len;
    stat->ck1.data = second.data;
    stat->ck1.len = second.len;
    return 0;
}

int SFBUF_RingGetWrite(void *sfd, int index, SfdBufStat *stat) {
    SfdPly *hn = sfd;
    return sfbuf_RingGetSub(hn, index, stat, SJ_LIN_FREE);
}

int SFBUF_RingGetRead(void *sfd, int index, SfdBufStat *stat) {
    SfdPly *hn = sfd;
    return sfbuf_RingGetSub(hn, index, stat, SJ_LIN_DATA);
}

/* The next two move a ring on, by len bytes that were written or read. `tail` is not used. */
int SFBUF_RingAddWrite(void *sfd, int index, int len, int tail) {
    SfdPly *hn = sfd;
    return sfbuf_RingAddSub(hn, index, len, SJ_LIN_FREE);
}

int SFBUF_RingAddRead(void *sfd, int index, int len) {
    SfdPly *hn = sfd;
    return sfbuf_RingAddSub(hn, index, len, SJ_LIN_DATA);
}

/* Takes len bytes from one line of a ring's stream joint and puts them to the other: SJ_LIN_FREE after they were written,
 * SJ_LIN_DATA after they were read. A joint hands out one piece at a time, and the bytes are two when they go round the ring's
 * end. The totals count both ways. */
int sfbuf_RingAddSub(SfdPly *hn, int index, int len, int line) {
    SfdBufEnt *ents = hn->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufRing *ring = &ent->u.ring;
    SjObj *sj = ring->sup.sj;
    int ret = 0;
    int moved;
    int rest;
    if (len == 0)
        return 0;
    if (ent->used == 0 || sj == 0)
        return 0;
    moved = sfbuf_MoveChunk(sj, line, len);
    if (moved < len) {
        rest = len - moved;
        if (sfbuf_MoveChunk(sj, line, rest) < rest)
            ret = SFLIB_SetErr(hn, SFD_ERR_RING_MOVE);
    }
    if (line == SJ_LIN_DATA) {
        if (index == line) /* SFD_BUF_VIDEO is 1 too: the only ring whose delimiter is remembered */
            sfbuf_ResetConti(ring);
        if (ring->rtot >= 0)
            ring->rtot += len;
    } else {
        if (ring->wtot >= 0)
            ring->wtot += len;
    }
    hn->pending = 1;
    return ret;
}

/* Forgets the remembered delimiter when it has been read past. */
void sfbuf_ResetConti(SfdBufRing *ring) {
    SfdBufDlm *dlm = &ring->dlm;
    SjChunk first;
    SjChunk second;
    char *pos;
    sfbuf_PeekChunk(ring->sup.sj, SJ_LIN_DATA, &first, &second);
    pos = dlm->pos;
    if (pos < first.data || pos >= first.data + first.len) {
        if (pos < second.data || pos >= second.data + second.len) {
            dlm->pos = 0;
            dlm->end = 0;
        }
    }
}

/* The chunks of a line, which has at most two, without taking them. */
int sfbuf_PeekChunk(SjObj *sj, int line, SjChunk *first, SjChunk *second) {
    int numData = SJ_GetNumData(sj, line);
    SJ_GetChunk(sj, line, SJCK_LEN_MAX, first);
    if (first->len < numData) {
        SJ_GetChunk(sj, line, SJCK_LEN_MAX, second);
        SJ_UngetChunk(sj, line, second);
    } else {
        second->data = 0;
        second->len = 0;
    }
    SJ_UngetChunk(sj, line, first);
    return numData;
}

int sfbuf_MoveChunk(SjObj *sj, int line, int len) {
    SjChunk ck;
    int other = line == SJ_LIN_FREE;
    SJ_GetChunk(sj, line, len, &ck);
    SJ_PutChunk(sj, other, &ck);
    return ck.len;
}

void SFBUF_RingGetDlm(void *sfd, int index, char **pos, char **end) {
    SfdPly *hn = sfd;
    int cs;
    SfdBufDlm *dlm = &hn->buf[index].u.ring.dlm;
    SFLIB_LockCs(&cs);
    *pos = dlm->pos;
    *end = dlm->end;
    SFLIB_UnlockCs(&cs);
}

void SFBUF_RingSetDlm(void *sfd, int index, char *pos, char *end) {
    SfdPly *hn = sfd;
    int cs;
    SfdBufDlm *dlm = &hn->buf[index].u.ring.dlm;
    SFLIB_LockCs(&cs);
    dlm->pos = pos;
    dlm->end = end;
    SFLIB_UnlockCs(&cs);
}

int SFBUF_GetRingBufSiz(void *sfd, int index) {
    SfdPly *hn = sfd;
    SfdBufEnt *ents = hn->buf;
    SfdBufEnt *ent = &ents[index];
    return ent->u.ring.sup.size;
}

int SFBUF_GetRTot(void *sfd, int index) {
    SfdPly *hn = sfd;
    SfdBufEnt *ents = hn->buf;
    SfdBufEnt *ent = &ents[index];
    return ent->u.ring.rtot;
}

/* The bytes written so far. A ring that was only read, because the application writes to its stream joint itself, gives those
 * read and those waiting. */
int SFBUF_GetWTot(void *sfd, int index) {
    SfdPly *hn = sfd;
    int cs;
    SfdBufRing *ring = &hn->buf[index].u.ring;
    int wtot;
    int rtot;
    SFLIB_LockCs(&cs);
    wtot = ring->wtot;
    rtot = ring->rtot;
    if (wtot == 0 && rtot != 0) {
        wtot = rtot + SJ_GetNumData(ring->sup.sj, SJ_LIN_DATA);
    }
    if (wtot < 0) {
        wtot = 0x7FFFFFFF;
    }
    SFLIB_UnlockCs(&cs);
    return wtot;
}

int SFBUF_RingGetSj(void *sfd, int index, SjObj **out) {
    SfdPly *hn = sfd;
    SfdBufEnt *ents = hn->buf;
    SfdBufEnt *ent;
    *out = 0;
    ent = &ents[index];
    if (ent->used == 0) {
        return SFLIB_SetErr(hn, SFD_ERR_BUF_UNUSED);
    }
    *out = ent->u.ring.sup.sj;
    return 0;
}

/* Counts bytes a module took from the stream joint itself. */
void SFBUF_AddRtotSj(void *sfd, int index, int len) {
    SfdPly *hn = sfd;
    SfdBufRing *ring = &hn->buf[index].u.ring;
    if (ring->rtot >= 0) {
        ring->rtot += len;
    }
}

int SFBUF_AringAddWrite(SfdPly *hn, int index, int nsmpl) {
    SfdBufEnt *ents = hn->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufAring *ring;
    int cs;
    int ret = 0;
    int pos;
    if (nsmpl == 0)
        return 0;
    if (ent->used == 0) {
        return SFLIB_SetErr(hn, SFD_ERR_BUF_UNUSED);
    }
    ring = &ent->u.aring;
    SFLIB_LockCs(&cs);
    pos = ring->wpos + nsmpl;
    ring->wpos = pos;
    if (pos >= ring->len)
        ring->wpos = pos - ring->len;
    ring->wtot += nsmpl;
    if (ring->rtot + ring->len < ring->wtot)
        ret = SFLIB_SetErr(hn, SFD_ERR_PCM_OVERRUN);
    hn->pending = 1;
    SFLIB_UnlockCs(&cs);
    return ret;
}

/* The free space of an audio ring, in one or two areas. */
int SFBUF_AringGetWrite(SfdPly *hn, int index, SfdBufAringInf *inf) {
    SfdBufEnt *ents = hn->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufAring *ring;
    int cs;
    int usr;
    char *ch0;
    char *ch1;
    int bits;
    int nch;
    int len;
    int wpos;
    int rpos;
    int wtot;
    int rtot;
    if (ent->used == 0) {
        return SFLIB_SetErr(hn, SFD_ERR_BUF_UNUSED);
    }
    ring = &ent->u.aring;
    SFLIB_LockCs(&cs);
    usr = ring->usr;
    bits = ring->bits;
    nch = ring->nch;
    ch0 = ring->ch0;
    ch1 = ring->ch1;
    len = ring->len;
    wpos = ring->wpos;
    rpos = ring->rpos;
    wtot = ring->wtot;
    rtot = ring->rtot;
    SFLIB_UnlockCs(&cs);
    inf->usr = usr;
    inf->bits = bits;
    inf->nch = nch;
    inf->wtot = wtot;
    inf->rtot = rtot;
    if (wtot >= rtot + len) {
        inf->len[0] = 0;
        inf->ptr[0][0] = 0;
        inf->ptr[0][1] = 0;
        inf->len[1] = 0;
        inf->ptr[1][0] = 0;
        inf->ptr[1][1] = 0;
    } else if (wpos < rpos) {
        inf->len[0] = rpos - wpos;
        inf->ptr[0][0] = (bits <= 8) ? ch0 + wpos : ch0 + wpos * 2;
        inf->ptr[0][1] = (bits <= 8) ? ch1 + wpos : ch1 + wpos * 2;
        inf->len[1] = 0;
        inf->ptr[1][0] = 0;
        inf->ptr[1][1] = 0;
    } else {
        inf->len[0] = len - wpos;
        inf->ptr[0][0] = (bits <= 8) ? ch0 + wpos : ch0 + wpos * 2;
        inf->ptr[0][1] = (bits <= 8) ? ch1 + wpos : ch1 + wpos * 2;
        inf->len[1] = rpos;
        inf->ptr[1][0] = ch0;
        inf->ptr[1][1] = ch1;
    }
    return 0;
}

/* The samples waiting in an audio ring. */
int SFBUF_AringGetRead(SfdPly *hn, int index, SfdBufAringInf *inf) {
    SfdBufEnt *ents = hn->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufAring *ring;
    int cs;
    int usr;
    char *ch0;
    char *ch1;
    int bits;
    int nch;
    int len;
    int wpos;
    int rpos;
    int wtot;
    int rtot;
    if (ent->used == 0) {
        return SFLIB_SetErr(hn, SFD_ERR_BUF_UNUSED);
    }
    ring = &ent->u.aring;
    SFLIB_LockCs(&cs);
    usr = ring->usr;
    bits = ring->bits;
    nch = ring->nch;
    ch0 = ring->ch0;
    ch1 = ring->ch1;
    len = ring->len;
    wpos = ring->wpos;
    rpos = ring->rpos;
    wtot = ring->wtot;
    rtot = ring->rtot;
    SFLIB_UnlockCs(&cs);
    inf->usr = usr;
    inf->bits = bits;
    inf->nch = nch;
    inf->wtot = wtot;
    inf->rtot = rtot;
    if (rtot >= wtot) {
        inf->len[0] = 0;
        inf->ptr[0][0] = 0;
        inf->ptr[0][1] = 0;
        inf->len[1] = 0;
        inf->ptr[1][0] = 0;
        inf->ptr[1][1] = 0;
    } else if (rpos < wpos) {
        inf->len[0] = wpos - rpos;
        inf->ptr[0][0] = (bits <= 8) ? ch0 + rpos : ch0 + rpos * 2;
        inf->ptr[0][1] = (bits <= 8) ? ch1 + rpos : ch1 + rpos * 2;
        inf->len[1] = 0;
        inf->ptr[1][0] = 0;
        inf->ptr[1][1] = 0;
    } else {
        inf->len[0] = len - rpos;
        inf->ptr[0][0] = (bits <= 8) ? ch0 + rpos : ch0 + rpos * 2;
        inf->ptr[0][1] = (bits <= 8) ? ch1 + rpos : ch1 + rpos * 2;
        inf->len[1] = wpos;
        inf->ptr[1][0] = ch0;
        inf->ptr[1][1] = ch1;
    }
    return 0;
}

int SFBUF_AringAddRead(SfdPly *hn, int index, int nsmpl) {
    SfdBufEnt *ents = hn->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufAring *ring;
    int cs;
    int ret = 0;
    int pos;
    if (nsmpl == 0)
        return 0;
    if (ent->used == 0) {
        return SFLIB_SetErr(hn, SFD_ERR_BUF_UNUSED);
    }
    ring = &ent->u.aring;
    SFLIB_LockCs(&cs);
    pos = ring->rpos + nsmpl;
    ring->rpos = pos;
    if (pos >= ring->len)
        ring->rpos = pos - ring->len;
    ring->rtot += nsmpl;
    if (ring->wtot < ring->rtot)
        ret = SFLIB_SetErr(hn, SFD_ERR_PCM_UNDERRUN);
    hn->pending = 1;
    SFLIB_UnlockCs(&cs);
    return ret;
}

/* The writing side of a frame buffer, which nothing calls: the video decoder keeps its frames itself (SfdMpvFrm), and the
 * reader gets them from there, as the next two functions show. */
int SFBUF_VfrmGetWrite(void) {
    return 0;
}

int SFBUF_VfrmAddWrite(SfdPly *hn, int index, int len) {
    hn->pending = 1;
    return 0;
}

/* Sets *frm to the next decoded frame of buffer `index`. While the buffer itself is not in use (`used` is 0), the module that
 * writes it, the video decoder, is asked for the frame; otherwise nothing happens. */
int SFBUF_VfrmGetRead(void *sfd, int index, SfdFrameInfo **frm) {
    SfdPly *hn = sfd;
    SfdBufEnt *ents = hn->buf;
    SfdBufEnt *ent = &ents[index];
    if (ent->used == 0) {
        return SFTRN_CallTrtTrif(hn, ent->inTr, SFD_TRF_GET_READ, (int)frm, 0);
    }
    return 0;
}

/* Gives back frame `frm`, which SFBUF_VfrmGetRead handed out and the reader is done with. As there, it goes to the module that
 * writes the buffer, the video decoder, which may decode into it again. `pending` makes the next server step run. */
int SFBUF_VfrmAddRead(void *sfd, int index, SfdFrameInfo *frm) {
    SfdPly *hn = sfd;
    SfdBufEnt *ents = hn->buf;
    SfdBufEnt *ent = &ents[index];
    int result = 0;
    if (ent->used == 0) {
        result = SFTRN_CallTrtTrif(hn, ent->inTr, SFD_TRF_ADD_READ, (int)frm, 0);
    }
    hn->pending = 1;
    return result;
}

void SFBUF_SetPrepFlg(void *sfd, int index, int value) {
    SfdPly *hn = sfd;
    SfdBufEnt *ents = hn->buf;
    SfdBufEnt *ent = &ents[index];
    ent->prepFlg = value;
}

int SFBUF_GetPrepFlg(void *sfd, int index) {
    SfdPly *hn = sfd;
    SfdBufEnt *ents = hn->buf;
    SfdBufEnt *ent = &ents[index];
    return ent->prepFlg;
}

void SFBUF_SetTermFlg(void *sfd, int index, int value) {
    SfdPly *hn = sfd;
    SfdBufEnt *ents = hn->buf;
    SfdBufEnt *ent = &ents[index];
    ent->termFlg = value;
}

int SFBUF_GetTermFlg(void *sfd, int index) {
    SfdPly *hn = sfd;
    SfdBufEnt *ents = hn->buf;
    SfdBufEnt *ent = &ents[index];
    return ent->termFlg;
}

int SFBUF_RingGetDataSiz(void *sfd, int index) {
    SfdPly *hn = sfd;
    SfdBufStat stat;
    SFBUF_RingGetRead(hn, index, &stat);
    return stat.ck0.len + stat.ck1.len;
}

int SFBUF_RingGetFreeSiz(SfdPly *hn, int index) {
    SfdBufStat stat;
    SFBUF_RingGetWrite(hn, index, &stat);
    return stat.ck0.len + stat.ck1.len;
}

/* The bytes written to a stream joint and read from it, for the flow counts; 0 for a kind that does not count. */
void sfbuf_GetSjPos(SjObj *sj, int *wtot, int *rtot) {
    if (sfbuf_IsSjRbf(sj) != 0) {
        *wtot = SJRBF_GetFlowCnt(sj, SJ_LIN_DATA, SJ_FLOW_PUT);
        *rtot = SJRBF_GetFlowCnt(sj, SJ_LIN_FREE, SJ_FLOW_PUT);
    } else if (sfbuf_IsSjMem(sj) != 0) {
        *wtot = SJMEM_GetBufSize(sj);
        *rtot = *wtot - SJ_GetNumData(sj, SJ_LIN_DATA);
    } else {
        *wtot = 0;
        *rtot = 0;
    }
}

void sfbuf_InitSjUuid(void) {
    char work[16];
    SjObj *sj;
    sj = SJRBF_Create(work, 8, 0);
    sfbuf_sjrbf_uuid = SJ_GetUuid(sj);
    SJ_Destroy(sj);
    sj = SJMEM_Create(work, 8);
    sfbuf_sjmem_uuid = SJ_GetUuid(sj);
    SJ_Destroy(sj);
}

int sfbuf_IsSjRbf(SjObj *sj) {
    return SJ_GetUuid(sj) == sfbuf_sjrbf_uuid;
}

int sfbuf_IsSjMem(SjObj *sj) {
    return SJ_GetUuid(sj) == sfbuf_sjmem_uuid;
}

/* A 64-bit total whose low word is counted elsewhere: a smaller low word than before has wrapped. */
long sfbuf_MergeTotal(long total, unsigned int low) {
    long high = total >> 32;
    unsigned int carry = low < (unsigned int)total;
    high += carry;
    return (high << 32) | low;
}
