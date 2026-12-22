/* CRI SJRBF: a ring-buffer SJ whose buffer carries an extra area past its end that mirrors its start, so a
 * chunk can run over the wrap point. The upper-case entry points take the SJ critical section around the
 * lower-case bodies. */
#include "dw4/cri/sj.h"
#include <string.h>

#define SJRBF_MAX_OBJ 256

typedef struct SjRbfObj {
    const SjVtbl *vtbl;
    int used;
    const SjUuid *uuid;
    int ndata;
    int nfree;
    int wpos;   /* the free line's position */
    int rpos;   /* the data line's position */
    char *buf;
    int bsize;
    int xsize;
    int flowcnt[2][2];  /* per line, bytes got and put */
    SjErrFunc errfunc;
    void *errobj;
} SjRbfObj;

#define MIN(a, b) ((a) < (b) ? (a) : (b))

static char sj_build[] = "\nSJ/PS2EE Ver.6.28 Build:Oct  6 2004 11:47:20\n";
static SjVtbl sjrbf_vtbl = {
    0, 0, 0,
    SJRBF_Destroy, SJRBF_GetUuid, SJRBF_Reset, SJRBF_GetChunk, SJRBF_UngetChunk,
    SJRBF_PutChunk, SJRBF_GetNumData, SJRBF_IsGetChunk, SJRBF_EntryErrFunc
};
static int sjrbf_init_cnt = 0;
static SjRbfObj sjrbf_obj[SJRBF_MAX_OBJ] = {0};
static const SjUuid sjrbf_uuid = {0x3b9a9e81, 0x0dbb, 0x11d2, {0xa6, 0xbf, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};

void sjrbf_Init(void);
void sjrbf_Finish(void);
SjRbfObj *sjrbf_Create(char *buf, int bsize, int xsize);
void sjrbf_Destroy(SjRbfObj *sj);
void sjrbf_Reset(SjRbfObj *sj);
void sjrbf_GetChunk(SjRbfObj *sj, int line, int nbyte, SjChunk *ck);
void sjrbf_PutChunk(SjRbfObj *sj, int line, SjChunk *ck);
void sjrbf_UngetChunk(SjRbfObj *sj, int line, SjChunk *ck);
int sjrbf_IsGetChunk(SjRbfObj *sj, int line, int nbyte, int *rbyte);

void SJRBF_Error(void *obj, int code)
{
    SJERR_CallErr("SJRBF Error");
}

void SJRBF_Init(void)
{
    SJCRS_Lock();
    sjrbf_Init();
    SJCRS_Unlock();
}

void sjrbf_Init(void)
{
    if (sjrbf_init_cnt == 0) {
        memset(sjrbf_obj, 0, sizeof(sjrbf_obj));
    }
    sjrbf_init_cnt += 1;
}

void SJRBF_Finish(void)
{
    SJCRS_Lock();
    sjrbf_Finish();
    SJCRS_Unlock();
}

void sjrbf_Finish(void)
{
    if (--sjrbf_init_cnt == 0) {
        memset(sjrbf_obj, 0, sizeof(sjrbf_obj));
    }
}

SjObj *SJRBF_Create(char *buf, int bsize, int xsize)
{
    SjRbfObj *sj;

    SJCRS_Lock();
    sj = sjrbf_Create(buf, bsize, xsize);
    SJCRS_Unlock();
    return (SjObj *)sj;
}

SjRbfObj *sjrbf_Create(char *buf, int bsize, int xsize)
{
    SjRbfObj *sj;
    int i;

    for (i = 0; i < SJRBF_MAX_OBJ; i++) {
        if (sjrbf_obj[i].used == 0) {
            break;
        }
    }
    sj = 0;
    if (i != SJRBF_MAX_OBJ) {
        sj = &sjrbf_obj[i];
        sj->used = 1;
        sj->vtbl = &sjrbf_vtbl;
        sj->buf = buf;
        sj->bsize = bsize;
        sj->xsize = xsize;
        sj->uuid = &sjrbf_uuid;
        sj->errfunc = SJRBF_Error;
        sj->errobj = sj;
        sjrbf_Reset(sj);
    }
    return sj;
}

void SJRBF_Destroy(SjObj *sj)
{
    SJCRS_Lock();
    sjrbf_Destroy((SjRbfObj *)sj);
    SJCRS_Unlock();
}

void sjrbf_Destroy(SjRbfObj *sj)
{
    if (sj == 0) {
        SJERR_CallErr("E2004090201 : NULL pointer is specified.");
        return;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090202 : Specified handle is invalid.");
        return;
    }
    memset(sj, 0, sizeof(*sj));
    sj->used = 0;
}

const SjUuid *SJRBF_GetUuid(SjObj *sj)
{
    return ((SjRbfObj *)sj)->uuid;
}

void SJRBF_EntryErrFunc(SjObj *sj, SjErrFunc func, void *obj)
{
    ((SjRbfObj *)sj)->errfunc = func;
    ((SjRbfObj *)sj)->errobj = obj;
}

void SJRBF_Reset(SjObj *sj)
{
    SJCRS_Lock();
    sjrbf_Reset((SjRbfObj *)sj);
    SJCRS_Unlock();
}

void sjrbf_Reset(SjRbfObj *sj)
{
    if (sj == 0) {
        SJERR_CallErr("E2004090207 : NULL pointer is specified.");
        return;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090208 : Specified handle is invalid.");
        return;
    }
    sj->nfree = sj->bsize;
    sj->ndata = 0;
    sj->wpos = 0;
    sj->rpos = 0;
    sj->flowcnt[SJ_LIN_FREE][SJ_FLOW_GET] = 0;
    sj->flowcnt[SJ_LIN_FREE][SJ_FLOW_PUT] = 0;
    sj->flowcnt[SJ_LIN_DATA][SJ_FLOW_GET] = 0;
    sj->flowcnt[SJ_LIN_DATA][SJ_FLOW_PUT] = 0;
}

int SJRBF_GetNumData(SjObj *sj, int line)
{
    SjRbfObj *sjrbf = (SjRbfObj *)sj;

    if (line == SJ_LIN_DATA) {
        return sjrbf->ndata;
    }
    if (line == SJ_LIN_FREE) {
        return sjrbf->nfree;
    }
    if (sjrbf->errfunc != 0) {
        sjrbf->errfunc(sjrbf->errobj, SJ_ERR_PRM);
    }
    return 0;
}

void SJRBF_GetChunk(SjObj *sj, int line, int nbyte, SjChunk *ck)
{
    SJCRS_Lock();
    sjrbf_GetChunk((SjRbfObj *)sj, line, nbyte, ck);
    SJCRS_Unlock();
}

/* Takes up to nbyte from a line; a chunk may run into the extra area past the buffer's end. */
void sjrbf_GetChunk(SjRbfObj *sj, int line, int nbyte, SjChunk *ck)
{
    if (sj == 0) {
        SJERR_CallErr("E2004090211 : NULL pointer is specified.");
        return;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090212 : Specified handle is invalid.");
        return;
    }
    if (sj->bsize == 0) {
        SJERR_CallErr("E2004090219 : Illegal buffer size.");
        return;
    }
    if (line == SJ_LIN_FREE) {
        ck->len = MIN(MIN(sj->nfree, sj->bsize - sj->wpos + sj->xsize), nbyte);
        ck->data = sj->buf + sj->wpos;
        sj->wpos = (sj->wpos + ck->len) % sj->bsize;
        sj->nfree -= ck->len;
        sj->flowcnt[SJ_LIN_FREE][SJ_FLOW_GET] += ck->len;
    } else if (line == SJ_LIN_DATA) {
        ck->len = MIN(MIN(sj->ndata, sj->bsize - sj->rpos + sj->xsize), nbyte);
        ck->data = sj->buf + sj->rpos;
        sj->rpos = (sj->rpos + ck->len) % sj->bsize;
        sj->ndata -= ck->len;
        sj->flowcnt[SJ_LIN_DATA][SJ_FLOW_GET] += ck->len;
    } else {
        ck->len = 0;
        ck->data = 0;
        if (sj->errfunc != 0) {
            sj->errfunc(sj->errobj, SJ_ERR_PRM);
        }
    }
}

void SJRBF_PutChunk(SjObj *sj, int line, SjChunk *ck)
{
    SJCRS_Lock();
    sjrbf_PutChunk((SjRbfObj *)sj, line, ck);
    SJCRS_Unlock();
}

/* Data put back is copied into the extra area, and data past the end to the start, so the mirror stays
 * whole. */
void sjrbf_PutChunk(SjRbfObj *sj, int line, SjChunk *ck)
{
    int ofst;   /* first of the chunk's start, then of its end */
    int nover;  /* bytes past the buffer's end */

    if (sj == 0) {
        SJERR_CallErr("E2004090213 : NULL pointer is specified.");
        return;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090214 : Specified handle is invalid.");
        return;
    }
    if (ck->len <= 0 || ck->data == 0) {
        return;
    }
    if (line == SJ_LIN_DATA) {
        ofst = ck->data - sj->buf;
        if (ofst < sj->xsize) {
            memcpy(sj->buf + (sj->bsize + ofst), ck->data, MIN(ck->len, sj->xsize - ofst));
        }
        ofst = ck->data - sj->buf;
        ofst += ck->len;
        if (sj->bsize < ofst) {
            nover = MIN(ck->len, ofst - sj->bsize);
            memcpy(sj->buf, sj->buf + (ofst - nover), nover);
        }
        sj->ndata += ck->len;
        sj->flowcnt[SJ_LIN_DATA][SJ_FLOW_PUT] += ck->len;
    } else if (line == SJ_LIN_FREE) {
        sj->nfree += ck->len;
        sj->flowcnt[SJ_LIN_FREE][SJ_FLOW_PUT] += ck->len;
    } else {
        ck->len = 0;
        ck->data = 0;
        if (sj->errfunc != 0) {
            sj->errfunc(sj->errobj, SJ_ERR_PRM);
        }
    }
}

void SJRBF_UngetChunk(SjObj *sj, int line, SjChunk *ck)
{
    SJCRS_Lock();
    sjrbf_UngetChunk((SjRbfObj *)sj, line, ck);
    SJCRS_Unlock();
}

/* Gives back the tail of the last chunk got from a line; it must end at the line's position. */
void sjrbf_UngetChunk(SjRbfObj *sj, int line, SjChunk *ck)
{
    int pos;

    if (sj == 0) {
        SJERR_CallErr("E2004090215 : NULL pointer is specified.");
        return;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090216 : Specified handle is invalid.");
        return;
    }
    if (sj->bsize == 0) {
        SJERR_CallErr("E2004090220 : Illegal buffer size.");
        return;
    }
    if (ck->len <= 0 || ck->data == 0) {
        return;
    }
    if (line == SJ_LIN_FREE) {
        pos = (sj->wpos + sj->bsize - ck->len) % sj->bsize;
        if (pos == (ck->data - sj->buf) % sj->bsize) {
            sj->wpos = pos;
            sj->nfree += ck->len;
        } else if (sj->errfunc != 0) {
            sj->errfunc(sj->errobj, SJ_ERR_PRM);
        }
        sj->flowcnt[SJ_LIN_FREE][SJ_FLOW_GET] -= ck->len;
    } else if (line == SJ_LIN_DATA) {
        pos = (sj->rpos + sj->bsize - ck->len) % sj->bsize;
        if (pos == (ck->data - sj->buf) % sj->bsize) {
            sj->rpos = pos;
            sj->ndata += ck->len;
        } else if (sj->errfunc != 0) {
            sj->errfunc(sj->errobj, SJ_ERR_PRM);
        }
        sj->flowcnt[SJ_LIN_DATA][SJ_FLOW_GET] -= ck->len;
    } else {
        ck->len = 0;
        ck->data = 0;
        if (sj->errfunc != 0) {
            sj->errfunc(sj->errobj, SJ_ERR_PRM);
        }
    }
}

/* Whether SJ_GetChunk would give nbyte bytes of the line in one piece; *rbyte is how many it would give. */
int SJRBF_IsGetChunk(SjObj *sj, int line, int nbyte, int *rbyte)
{
    int ok;

    SJCRS_Lock();
    ok = sjrbf_IsGetChunk((SjRbfObj *)sj, line, nbyte, rbyte);
    SJCRS_Unlock();
    return ok;
}

/* Reports in *rbyte how much a GetChunk of nbyte would give, and whether that is all of it. */
int sjrbf_IsGetChunk(SjRbfObj *sj, int line, int nbyte, int *rbyte)
{
    int avail;

    if (sj == 0) {
        SJERR_CallErr("E2004090217 : NULL pointer is specified.");
        return 0;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090218 : Specified handle is invalid.");
        return 0;
    }
    if (line == SJ_LIN_FREE) {
        avail = sj->bsize - sj->wpos + sj->xsize;
        avail = MIN(sj->nfree, avail);
        avail = MIN(avail, nbyte);
    } else if (line == SJ_LIN_DATA) {
        avail = sj->bsize - sj->rpos + sj->xsize;
        avail = MIN(sj->ndata, avail);
        avail = MIN(avail, nbyte);
    } else {
        avail = 0;
        if (sj->errfunc != 0) {
            sj->errfunc(sj->errobj, SJ_ERR_PRM);
        }
    }
    *rbyte = avail;
    return avail == nbyte;
}

char *SJRBF_GetBufPtr(SjObj *sj)
{
    return ((SjRbfObj *)sj)->buf;
}

int SJRBF_GetBufSize(SjObj *sj)
{
    return ((SjRbfObj *)sj)->bsize;
}

int SJRBF_GetXtrSize(SjObj *sj)
{
    return ((SjRbfObj *)sj)->xsize;
}

void SJRBF_SetFlowCnt(SjObj *sj, int line, int flow, int cnt)
{
    ((SjRbfObj *)sj)->flowcnt[line][flow] = cnt;
}

int SJRBF_GetFlowCnt(SjObj *sj, int line, int flow)
{
    return ((SjRbfObj *)sj)->flowcnt[line][flow];
}
