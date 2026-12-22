/* CRI SJMEM: a stream joint over a memory block the caller owns. Its data line hands out the block
 * front to back; nothing is ever free to put back. The entry points take SJCRS around
 * the work, but for the three that only read a value (GetNumData, GetBufPtr, GetBufSize). */
#include "dw4/cri/sj.h"
#include <string.h>

#define SJMEM_MAX_OBJ 32

typedef struct SjMemObj {
    const SjVtbl *vtbl; /* 0x00 */
    int used;           /* 0x04 */
    const SjUuid *uuid; /* 0x08 */
    int ndata;          /* 0x0c: bytes left to read */
    int rpos;           /* 0x10: read offset into buf */
    char *buf;          /* 0x14 */
    int bsize;          /* 0x18 */
    SjErrFunc errfunc;  /* 0x1c */
    void *errobj;       /* 0x20 */
} SjMemObj;

SjVtbl sjmem_vtbl = {
    0, 0, 0,
    SJMEM_Destroy,
    SJMEM_GetUuid,
    SJMEM_Reset,
    SJMEM_GetChunk,
    SJMEM_UngetChunk,
    SJMEM_PutChunk,
    SJMEM_GetNumData,
    SJMEM_IsGetChunk,
    SJMEM_EntryErrFunc
};
int sjmem_init_cnt = 0;
SjMemObj sjmem_obj[SJMEM_MAX_OBJ] = {0};
const SjUuid sjmem_uuid = {0xdd9eee41, 0x1679, 0x11d2, {0x93, 0x6c, 0x00, 0x60, 0x08, 0x94, 0x48, 0xbc}};

void sjmem_Reset(SjMemObj *sj);
void sjmem_Init(void);
void sjmem_Finish(void);
SjMemObj *sjmem_Create(char *buf, int bsize);
void sjmem_Destroy(SjMemObj *sj);
const SjUuid *sjmem_GetUuid(SjMemObj *sj);
void sjmem_EntryErrFunc(SjMemObj *sj, SjErrFunc func, void *obj);
void sjmem_GetChunk(SjMemObj *sj, int line, int nbyte, SjChunk *ck);
void sjmem_PutChunk(SjMemObj *sj, int line, SjChunk *ck);
void sjmem_UngetChunk(SjMemObj *sj, int line, SjChunk *ck);
int sjmem_IsGetChunk(SjMemObj *sj, int line, int nbyte, int *rbyte);

void sjmem_Error(void *obj, int code)
{
    SJERR_CallErr("SJMEM Error");
}

void SJMEM_Init(void)
{
    SJCRS_Lock();
    sjmem_Init();
    SJCRS_Unlock();
}

void sjmem_Init(void)
{
    if (sjmem_init_cnt == 0) {
        memset(sjmem_obj, 0, sizeof(sjmem_obj));
    }
    sjmem_init_cnt++;
}

void SJMEM_Finish(void)
{
    SJCRS_Lock();
    sjmem_Finish();
    SJCRS_Unlock();
}

void sjmem_Finish(void)
{
    if (--sjmem_init_cnt == 0) {
        memset(sjmem_obj, 0, sizeof(sjmem_obj));
    }
}

SjObj *SJMEM_Create(char *buf, int bsize)
{
    SjMemObj *sj;

    SJCRS_Lock();
    sj = sjmem_Create(buf, bsize);
    SJCRS_Unlock();
    return (SjObj *)sj;
}

SjMemObj *sjmem_Create(char *buf, int bsize)
{
    SjMemObj *sj;
    int i;

    for (i = 0; i < SJMEM_MAX_OBJ; i++) {
        if (sjmem_obj[i].used == 0) {
            break;
        }
    }
    if (i == SJMEM_MAX_OBJ) {
        return 0;
    }
    sj = &sjmem_obj[i];
    sj->used = 1;
    sj->vtbl = &sjmem_vtbl;
    sj->buf = buf;
    sj->bsize = bsize;
    sj->uuid = &sjmem_uuid;
    sj->errfunc = sjmem_Error;
    sj->errobj = sj;
    sjmem_Reset(sj);
    return sj;
}

void SJMEM_Destroy(SjObj *sj)
{
    SJCRS_Lock();
    sjmem_Destroy((SjMemObj *)sj);
    SJCRS_Unlock();
}

void sjmem_Destroy(SjMemObj *sj)
{
    if (sj == 0) {
        SJERR_CallErr("E2004090231 : NULL pointer is specified.");
        return;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090232 : Specified handle is invalid.");
        return;
    }
    memset(sj, 0, sizeof(*sj));
    sj->used = 0;
}

const SjUuid *SJMEM_GetUuid(SjObj *sj)
{
    const SjUuid *uuid;

    SJCRS_Lock();
    uuid = sjmem_GetUuid((SjMemObj *)sj);
    SJCRS_Unlock();
    return uuid;
}

const SjUuid *sjmem_GetUuid(SjMemObj *sj)
{
    if (sj == 0) {
        SJERR_CallErr("E2004090233 : NULL pointer is specified.");
        return 0;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090234 : Specified handle is invalid.");
        return 0;
    }
    return sj->uuid;
}

void SJMEM_EntryErrFunc(SjObj *sj, SjErrFunc func, void *obj)
{
    SJCRS_Lock();
    sjmem_EntryErrFunc((SjMemObj *)sj, func, obj);
    SJCRS_Unlock();
}

void sjmem_EntryErrFunc(SjMemObj *sj, SjErrFunc func, void *obj)
{
    if (sj == 0) {
        SJERR_CallErr("E2004090235 : NULL pointer is specified.");
        return;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090236 : Specified handle is invalid.");
        return;
    }
    sj->errfunc = func;
    sj->errobj = obj;
}

void SJMEM_Reset(SjObj *sj)
{
    SJCRS_Lock();
    sjmem_Reset((SjMemObj *)sj);
    SJCRS_Unlock();
}

void sjmem_Reset(SjMemObj *sj)
{
    if (sj == 0) {
        SJERR_CallErr("E2004090237 : NULL pointer is specified.");
        return;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090238 : Specified handle is invalid.");
        return;
    }
    sj->ndata = sj->bsize;
    sj->rpos = 0;
}

int SJMEM_GetNumData(SjObj *sj, int line)
{
    SjMemObj *sjmem = (SjMemObj *)sj;

    if (line == SJ_LIN_DATA) {
        return sjmem->ndata;
    }
    if (line != SJ_LIN_FREE) {
        if (sjmem->errfunc != 0) {
            sjmem->errfunc(sjmem->errobj, SJ_ERR_PRM);
        }
    }
    return 0;
}

void SJMEM_GetChunk(SjObj *sj, int line, int nbyte, SjChunk *ck)
{
    SJCRS_Lock();
    sjmem_GetChunk((SjMemObj *)sj, line, nbyte, ck);
    SJCRS_Unlock();
}

void sjmem_GetChunk(SjMemObj *sj, int line, int nbyte, SjChunk *ck)
{
    if (sj == 0) {
        SJERR_CallErr("E2004090241 : NULL pointer is specified.");
        return;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090242 : Specified handle is invalid.");
        return;
    }
    if (line == SJ_LIN_FREE) {
        ck->len = 0;
        ck->data = 0;
        return;
    }
    if (line == SJ_LIN_DATA) {
        ck->len = (sj->ndata < nbyte) ? sj->ndata : nbyte;
        ck->data = sj->buf + sj->rpos;
        sj->rpos += ck->len;
        sj->ndata -= ck->len;
        return;
    }
    ck->len = 0;
    ck->data = 0;
    if (sj->errfunc != 0) {
        sj->errfunc(sj->errobj, SJ_ERR_PRM);
    }
}

void SJMEM_PutChunk(SjObj *sj, int line, SjChunk *ck)
{
    SJCRS_Lock();
    sjmem_PutChunk((SjMemObj *)sj, line, ck);
    SJCRS_Unlock();
}

/* A memory joint takes nothing back: a chunk put on either line is dropped. */
void sjmem_PutChunk(SjMemObj *sj, int line, SjChunk *ck)
{
    if (sj == 0) {
        SJERR_CallErr("E2004090243 : NULL pointer is specified.");
        return;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090244 : Specified handle is invalid.");
        return;
    }
    if (ck->len > 0 && ck->data != 0 && line != SJ_LIN_FREE && line != SJ_LIN_DATA) {
        ck->len = 0;
        ck->data = 0;
        if (sj->errfunc != 0) {
            sj->errfunc(sj->errobj, SJ_ERR_PRM);
        }
    }
}

void SJMEM_UngetChunk(SjObj *sj, int line, SjChunk *ck)
{
    SJCRS_Lock();
    sjmem_UngetChunk((SjMemObj *)sj, line, ck);
    SJCRS_Unlock();
}

/* Puts a chunk back on the data line: the read position goes back by its length. Only the chunk read last fits; another is
 * reported, but afterwards. The free line takes nothing back. */
void sjmem_UngetChunk(SjMemObj *sj, int line, SjChunk *ck)
{
    int rpos;

    if (sj == 0) {
        SJERR_CallErr("E2004090245 : NULL pointer is specified.");
        return;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090246 : Specified handle is invalid.");
        return;
    }
    if (ck->len <= 0 || ck->data == 0) {
        return;
    }
    if (line == SJ_LIN_FREE) {
        if (sj->errfunc != 0) {
            sj->errfunc(sj->errobj, SJ_ERR_PRM);
        }
    } else if (line == SJ_LIN_DATA) {
        rpos = sj->rpos - ck->len;
        if (rpos < 0) {
            rpos = 0;
        }
        sj->rpos = rpos;
        sj->ndata = (sj->bsize < sj->ndata + ck->len) ? sj->bsize : sj->ndata + ck->len;
        if (rpos != ck->data - sj->buf) {
            if (sj->errfunc != 0) {
                sj->errfunc(sj->errobj, SJ_ERR_PRM);
            }
        }
    } else {
        ck->len = 0;
        ck->data = 0;
        if (sj->errfunc != 0) {
            sj->errfunc(sj->errobj, SJ_ERR_PRM);
        }
    }
}

int SJMEM_IsGetChunk(SjObj *sj, int line, int nbyte, int *rbyte)
{
    int ok;

    SJCRS_Lock();
    ok = sjmem_IsGetChunk((SjMemObj *)sj, line, nbyte, rbyte);
    SJCRS_Unlock();
    return ok;
}

int sjmem_IsGetChunk(SjMemObj *sj, int line, int nbyte, int *rbyte)
{
    int avail;

    if (sj == 0) {
        SJERR_CallErr("E2004090247 : NULL pointer is specified.");
        return 0;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090248 : Specified handle is invalid.");
        return 0;
    }
    switch (line) {
    case SJ_LIN_FREE:
        avail = 0;
        break;
    case SJ_LIN_DATA:
        avail = sj->ndata < nbyte ? sj->ndata : nbyte;
        break;
    default:
        avail = 0;
        if (sj->errfunc != 0) {
            sj->errfunc(sj->errobj, SJ_ERR_PRM);
        }
        break;
    }
    *rbyte = avail;
    return avail == nbyte;
}

char *SJMEM_GetBufPtr(SjObj *sj)
{
    return ((SjMemObj *)sj)->buf;
}

int SJMEM_GetBufSize(SjObj *sj)
{
    return ((SjMemObj *)sj)->bsize;
}
