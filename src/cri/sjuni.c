/* CRI SJUNI: an SJ whose four lines are lists of chunks, the list nodes drawn from a pool in the caller's
 * work area. The upper-case entry points take the SJ critical section around the lower-case bodies. */
#include "dw4/cri/sj.h"
#include <string.h>

#define SJUNI_MAX_OBJ 64
#define SJUNI_NLINE 4

typedef struct SjckChain SjckChain;
struct SjckChain {
    SjckChain *next;
    int rsv;
    SjChunk ck;
};

typedef struct SjUniObj {
    const SjVtbl *vtbl;
    signed char used;
    signed char mode;
    const SjUuid *uuid;
    SjckChain *pool;
    int npool;
    SjckChain *free;
    SjckChain *lines[SJUNI_NLINE];
    SjErrFunc errfunc;
    void *errobj;
} SjUniObj;


static SjVtbl sjuni_vtbl = {
    0, 0, 0,
    SJUNI_Destroy, SJUNI_GetUuid, SJUNI_Reset, SJUNI_GetChunk, SJUNI_UngetChunk,
    SJUNI_PutChunk, SJUNI_GetNumData, SJUNI_IsGetChunk, SJUNI_EntryErrFunc
};
static int sjuni_init_cnt = 0;
static SjUniObj sjuni_obj[SJUNI_MAX_OBJ] = {0};
static const SjUuid sjuni_uuid = {0x2e534fa3, 0xaf97, 0x11d2, {0xa5, 0x27, 0x00, 0x60, 0x08, 0x94, 0x48, 0xbc}};

void sjuni_Init(void);
void sjuni_Finish(void);
SjUniObj *sjuni_Create(int mode, char *work, int wksize);
void sjuni_Destroy(SjUniObj *sj);
const SjUuid *sjuni_GetUuid(SjUniObj *sj);
void sjuni_EntryErrFunc(SjUniObj *sj, SjErrFunc func, void *obj);
void sjuni_Reset(SjUniObj *sj);
int sjuni_GetNumData(SjUniObj *sj, unsigned int line);
void sjuni_GetChunk(SjUniObj *sj, unsigned int line, int nbyte, SjChunk *ck);
void sjuni_PutChunk(SjUniObj *sj, unsigned int line, SjChunk *ck);
void sjuni_UngetChunk(SjUniObj *sj, unsigned int line, SjChunk *ck);
int sjuni_IsGetChunk(SjUniObj *sj, unsigned int line, int nbyte, int *rbyte);
int sjuni_GetNumChunk(SjUniObj *sj, int line);
int sjuni_GetNumFreeNode(SjUniObj *sj);

void SJUNI_Error(void *obj, int code)
{
    SJERR_CallErr("SJUNI Error");
}

void SJUNI_Init(void)
{
    SJCRS_Lock();
    sjuni_Init();
    SJCRS_Unlock();
}

void sjuni_Init(void)
{
    if (sjuni_init_cnt == 0) {
        memset(sjuni_obj, 0, sizeof(sjuni_obj));
    }
    sjuni_init_cnt += 1;
}

void SJUNI_Finish(void)
{
    SJCRS_Lock();
    sjuni_Finish();
    SJCRS_Unlock();
}

void sjuni_Finish(void)
{
    if (--sjuni_init_cnt == 0) {
        memset(sjuni_obj, 0, sizeof(sjuni_obj));
    }
}

SjObj *SJUNI_Create(int mode, char *work, int wksize)
{
    SjUniObj *sj;

    SJCRS_Lock();
    sj = sjuni_Create(mode, work, wksize);
    SJCRS_Unlock();
    return (SjObj *)sj;
}

SjUniObj *sjuni_Create(int mode, char *work, int wksize)
{
    SjUniObj *sj;
    int i;

    for (i = 0; i < SJUNI_MAX_OBJ; i++) {
        if (sjuni_obj[i].used == 0) {
            break;
        }
    }
    if (i == SJUNI_MAX_OBJ) {
        return 0;
    }
    sj = &sjuni_obj[i];
    sj->used = 1;
    sj->vtbl = &sjuni_vtbl;
    sj->mode = mode;
    sj->uuid = &sjuni_uuid;
    sj->pool = (SjckChain *)work;
    sj->npool = wksize / (int)sizeof(SjckChain);
    sj->errfunc = SJUNI_Error;
    sj->errobj = sj;
    sjuni_Reset(sj);
    return sj;
}

void SJUNI_Destroy(SjObj *sj)
{
    SJCRS_Lock();
    sjuni_Destroy((SjUniObj *)sj);
    SJCRS_Unlock();
}

void sjuni_Destroy(SjUniObj *sj)
{
    if (sj == 0) {
        SJERR_CallErr("E2004090261 : NULL pointer is specified.");
        return;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090262 : Specified handle is invalid.");
        return;
    }
    memset(sj, 0, sizeof(*sj));
    sj->used = 0;
}

const SjUuid *SJUNI_GetUuid(SjObj *sj)
{
    const SjUuid *uuid;

    SJCRS_Lock();
    uuid = sjuni_GetUuid((SjUniObj *)sj);
    SJCRS_Unlock();
    return uuid;
}

const SjUuid *sjuni_GetUuid(SjUniObj *sj)
{
    if (sj == 0) {
        SJERR_CallErr("E2004090263 : NULL pointer is specified.");
        return 0;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090264 : Specified handle is invalid.");
        return 0;
    }
    return sj->uuid;
}

void SJUNI_EntryErrFunc(SjObj *sj, SjErrFunc func, void *obj)
{
    SJCRS_Lock();
    sjuni_EntryErrFunc((SjUniObj *)sj, func, obj);
    SJCRS_Unlock();
}

void sjuni_EntryErrFunc(SjUniObj *sj, SjErrFunc func, void *obj)
{
    if (sj == 0) {
        SJERR_CallErr("E2004090265 : NULL pointer is specified.");
        return;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090266 : Specified handle is invalid.");
        return;
    }
    sj->errfunc = func;
    sj->errobj = obj;
}

void SJUNI_Reset(SjObj *sj)
{
    SJCRS_Lock();
    sjuni_Reset((SjUniObj *)sj);
    SJCRS_Unlock();
}

/* Links the node pool into one free list and empties every line. */
void sjuni_Reset(SjUniObj *sj)
{
    SjckChain *pool;
    int i;

    if (sj == 0) {
        SJERR_CallErr("E2004090267 : NULL pointer is specified.");
        return;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090268 : Specified handle is invalid.");
        return;
    }
    pool = sj->pool;
    sj->free = pool;
    for (i = 0; i < sj->npool - 1; i++) {
        pool[i].ck.len = 0;
        pool[i].ck.data = 0;
        pool[i].next = &pool[i + 1];
    }
    pool[i].next = 0;
    pool[i].ck.data = 0;
    pool[i].ck.len = 0;
    for (i = SJUNI_NLINE - 1; i >= 0; i--) {
        sj->lines[i] = 0;
    }
}

int SJUNI_GetNumData(SjObj *sj, int line)
{
    int ndata;

    SJCRS_Lock();
    ndata = sjuni_GetNumData((SjUniObj *)sj, line);
    SJCRS_Unlock();
    return ndata;
}

int sjuni_GetNumData(SjUniObj *sj, unsigned int line)
{
    SjckChain *node;
    int ndata;

    if (sj == 0) {
        SJERR_CallErr("E2004090269 : NULL pointer is specified.");
        return 0;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090270 : Specified handle is invalid.");
        return 0;
    }
    if (line >= SJUNI_NLINE) {
        if (sj->errfunc != 0) {
            sj->errfunc(sj->errobj, SJ_ERR_PRM);
        }
        return 0;
    }
    ndata = 0;
    for (node = sj->lines[line]; node != 0; node = node->next) {
        ndata += node->ck.len;
    }
    return ndata;
}

void SJUNI_GetChunk(SjObj *sj, int line, int nbyte, SjChunk *ck)
{
    SJCRS_Lock();
    sjuni_GetChunk((SjUniObj *)sj, line, nbyte, ck);
    SJCRS_Unlock();
}

/* Takes a line's first chunk whole; in join mode a longer one is split and its rest stays queued. */
void sjuni_GetChunk(SjUniObj *sj, unsigned int line, int nbyte, SjChunk *ck)
{
    SjChunk head;
    SjChunk rest;
    SjckChain *node;

    if (sj == 0) {
        SJERR_CallErr("E2004090271 : NULL pointer is specified.");
        return;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090272 : Specified handle is invalid.");
        return;
    }
    if (line >= SJUNI_NLINE) {
        if (sj->errfunc != 0) {
            sj->errfunc(sj->errobj, SJ_ERR_PRM);
        }
    } else {
        node = sj->lines[line];
        if (node != 0) {
            head = node->ck;
            if (nbyte >= head.len) {
                *ck = head;
                sj->lines[line] = node->next;
                node->next = sj->free;
                sj->free = node;
                return;
            }
            if (sj->mode == SJUNI_MODE_JOIN) {
                SJ_SplitChunk(&head, nbyte, &head, &rest);
                *ck = head;
                node->ck = rest;
                return;
            }
        }
    }
    ck->data = 0;
    ck->len = 0;
}

void SJUNI_PutChunk(SjObj *sj, int line, SjChunk *ck)
{
    SJCRS_Lock();
    sjuni_PutChunk((SjUniObj *)sj, line, ck);
    SJCRS_Unlock();
}

/* Appends a chunk to a line's end; in join mode a chunk that continues the end chunk lengthens it. */
void sjuni_PutChunk(SjUniObj *sj, unsigned int line, SjChunk *ck)
{
    SjckChain **link;
    SjckChain *node;

    if (sj == 0) {
        SJERR_CallErr("E2004090273 : NULL pointer is specified.");
        return;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090274 : Specified handle is invalid.");
        return;
    }
    if (line >= SJUNI_NLINE) {
        if (sj->errfunc != 0) {
            sj->errfunc(sj->errobj, SJ_ERR_PRM);
        }
        return;
    }
    if (ck->len <= 0 || ck->data == 0) {
        return;
    }
    link = &sj->lines[line];
    node = 0;
    while (*link != 0) {
        node = *link;
        link = &node->next;
    }
    if (sj->mode == SJUNI_MODE_JOIN && node != 0 && node->ck.data + node->ck.len == ck->data) {
        node->ck.len += ck->len;
        return;
    }
    node = sj->free;
    if (node == 0) {
        if (sj->errfunc != 0) {
            sj->errfunc(sj->errobj, SJ_ERR_PRM);
        }
        return;
    }
    sj->free = node->next;
    node->ck = *ck;
    node->next = 0;
    *link = node;
}

void SJUNI_UngetChunk(SjObj *sj, int line, SjChunk *ck)
{
    SJCRS_Lock();
    sjuni_UngetChunk((SjUniObj *)sj, line, ck);
    SJCRS_Unlock();
}

/* Gives a chunk back to the head of a line; in join mode one that ends where the head chunk starts is
 * merged into it. */
void sjuni_UngetChunk(SjUniObj *sj, unsigned int line, SjChunk *ck)
{
    SjckChain *node;

    if (sj == 0) {
        SJERR_CallErr("E2004090275 : NULL pointer is specified.");
        return;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090276 : Specified handle is invalid.");
        return;
    }
    if (line >= SJUNI_NLINE) {
        if (sj->errfunc != 0) {
            sj->errfunc(sj->errobj, SJ_ERR_PRM);
        }
        return;
    }
    if (ck->len <= 0 || ck->data == 0) {
        return;
    }
    node = sj->lines[line];
    if (sj->mode == SJUNI_MODE_JOIN && node != 0 && ck->data + ck->len == node->ck.data) {
        node->ck.data = ck->data;
        node->ck.len += ck->len;
        return;
    }
    node = sj->free;
    if (node == 0) {
        if (sj->errfunc != 0) {
            sj->errfunc(sj->errobj, SJ_ERR_PRM);
        }
        return;
    }
    sj->free = node->next;
    node->ck = *ck;
    node->next = 0;
    node->next = sj->lines[line];
    sj->lines[line] = node;
}

int SJUNI_IsGetChunk(SjObj *sj, int line, int nbyte, int *rbyte)
{
    int ok;

    SJCRS_Lock();
    ok = sjuni_IsGetChunk((SjUniObj *)sj, line, nbyte, rbyte);
    SJCRS_Unlock();
    return ok;
}

int sjuni_IsGetChunk(SjUniObj *sj, unsigned int line, int nbyte, int *rbyte)
{
    SjChunk ck;

    if (sj == 0) {
        SJERR_CallErr("E2004090277 : NULL pointer is specified.");
        return 0;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090278 : Specified handle is invalid.");
        return 0;
    }
    *rbyte = 0;
    if (line >= SJUNI_NLINE) {
        if (sj->errfunc != 0) {
            sj->errfunc(sj->errobj, SJ_ERR_PRM);
        }
        return 0;
    }
    if (sj->lines[line] == 0) {
        return 0;
    }
    ck = sj->lines[line]->ck;
    *rbyte = ck.len;
    if (sj->mode == SJUNI_MODE_JOIN) {
        if (ck.len >= nbyte) {
            return 1;
        }
        return 0;
    }
    return ck.len == nbyte;
}

int SJUNI_GetNumChunk(SjObj *sj, int line)
{
    int nchunk;

    SJCRS_Lock();
    nchunk = sjuni_GetNumChunk((SjUniObj *)sj, line);
    SJCRS_Unlock();
    return nchunk;
}

int sjuni_GetNumChunk(SjUniObj *sj, int line)
{
    SjckChain *node;
    int nchunk;

    if (sj == 0) {
        SJERR_CallErr("E2004090279 : NULL pointer is specified.");
        return 0;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090280 : Specified handle is invalid.");
        return 0;
    }
    nchunk = 0;
    for (node = sj->lines[line]; node != 0; node = node->next) {
        nchunk++;
    }
    return nchunk;
}

int SJUNI_GetNumFreeNode(SjObj *sj)
{
    int nnode;

    SJCRS_Lock();
    nnode = sjuni_GetNumFreeNode((SjUniObj *)sj);
    SJCRS_Unlock();
    return nnode;
}

int sjuni_GetNumFreeNode(SjUniObj *sj)
{
    SjckChain *node;
    int nnode;

    if (sj == 0) {
        SJERR_CallErr("E2004090281 : NULL pointer is specified.");
        return 0;
    }
    if (sj->used == 0) {
        SJERR_CallErr("E2004090282 : Specified handle is invalid.");
        return 0;
    }
    nnode = 0;
    for (node = sj->free; node != 0; node = node->next) {
        nnode++;
    }
    return nnode;
}
