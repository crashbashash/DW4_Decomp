/* CRI SJ (stream joint): the chunk interface every SJ implements, and the SJ modules: the memory
 * (SJMEM), ring-buffer (SJRBF) and chunk-list (SJUNI) joints, their IOP-side counterparts (SJRMT), the
 * EE-IOP join (SJX), the critical section (SJCRS), the error report (SJERR) and the tag utilities. */
#ifndef DW4_CRI_SJ_H
#define DW4_CRI_SJ_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SjObj SjObj;

typedef struct SjChunk {
    char *data;
    int len;
} SjChunk;

/* The id of a kind of joint, in the layout of a Windows GUID. */
typedef struct SjUuid {
    unsigned int data1;
    unsigned short data2;
    unsigned short data3;
    unsigned char data4[8];
} SjUuid;

typedef void (*SjErrFunc)(void *obj, int code);

/* What every joint can do. The first three slots, COM's, are empty in all of them. */
typedef struct SjVtbl {
    void *QueryInterface;
    void *AddRef;
    void *Release;
    void (*Destroy)(SjObj *sj);
    const SjUuid *(*GetUuid)(SjObj *sj);
    void (*Reset)(SjObj *sj);
    void (*GetChunk)(SjObj *sj, int line, int nbyte, SjChunk *ck);  /* gets nbyte or less, len 0 when there is none */
    void (*UngetChunk)(SjObj *sj, int line, SjChunk *ck);           /* back to the line it was got from */
    void (*PutChunk)(SjObj *sj, int line, SjChunk *ck);
    int (*GetNumData)(SjObj *sj, int line);                         /* bytes waiting on the line */
    int (*IsGetChunk)(SjObj *sj, int line, int nbyte, int *rbyte);  /* would GetChunk give all of nbyte? */
    void (*EntryErrFunc)(SjObj *sj, SjErrFunc func, void *obj);
} SjVtbl;

/* An SJ handle: every joint's object starts with its function table. */
struct SjObj {
    const SjVtbl *vtbl;
};

#define SJ_Destroy(sj) (sj)->vtbl->Destroy(sj)
#define SJ_GetUuid(sj) (sj)->vtbl->GetUuid(sj)
#define SJ_Reset(sj) (sj)->vtbl->Reset(sj)
#define SJ_GetChunk(sj, line, nbyte, ck) (sj)->vtbl->GetChunk(sj, line, nbyte, ck)
#define SJ_UngetChunk(sj, line, ck) (sj)->vtbl->UngetChunk(sj, line, ck)
#define SJ_PutChunk(sj, line, ck) (sj)->vtbl->PutChunk(sj, line, ck)
#define SJ_GetNumData(sj, line) (sj)->vtbl->GetNumData(sj, line)
#define SJ_IsGetChunk(sj, line, nbyte, rbyte) (sj)->vtbl->IsGetChunk(sj, line, nbyte, rbyte)
#define SJ_EntryErrFunc(sj, func, obj) (sj)->vtbl->EntryErrFunc(sj, func, obj)

/* The size to ask getChunk for when any will do. */
#define SJCK_LEN_MAX 0x7fffffff

/* The lines of a joint. A writer gets chunks from the free line and puts them, filled, to the data line; a reader
 * gets them from the data line and gives them back to the free line. */
enum SjLine {
    SJ_LIN_FREE = 0,
    SJ_LIN_DATA = 1
};

/* The code a joint hands its error function: a line it does not have, or a chunk that does not belong there. */
#define SJ_ERR_PRM (-3)

/* The two byte counts an SJRBF keeps of each line. */
enum SjFlow {
    SJ_FLOW_GET = 0,
    SJ_FLOW_PUT = 1
};

enum SjUniMode {
    SJUNI_MODE_SEPA = 0,
    SJUNI_MODE_JOIN = 1   /* a chunk that continues a line's end chunk is merged into it */
};

/* An SJX join; src/cri/sjx.c. */
typedef struct SjxObj SjxObj;

/* sjutl.c */
void SJ_SplitChunk(SjChunk *ck, int nbyte, SjChunk *head, SjChunk *rest);
void SJ_MakeTag(SjChunk *tag, const char *id);
void SJ_GetTagContent(char *tag, SjChunk *content);
char *SJ_SearchTag(SjChunk *ck, const char *id, const char *endid, SjChunk *content);

/* sjcrs.c */
void SJCRS_Init(void);
void SJCRS_Finish(void);
void SJCRS_BeginSvr(void);
void SJCRS_EndSvr(void);
void SJCRS_Lock(void);
void SJCRS_Unlock(void);

/* sjerr.c */
void SJERR_CallErr(const char *message);

/* sjmem.c */
void SJMEM_Init(void);
void SJMEM_Finish(void);
SjObj *SJMEM_Create(char *buf, int bsize);
void SJMEM_Destroy(SjObj *sj);
const SjUuid *SJMEM_GetUuid(SjObj *sj);
void SJMEM_EntryErrFunc(SjObj *sj, SjErrFunc func, void *obj);
void SJMEM_Reset(SjObj *sj);
int SJMEM_GetNumData(SjObj *sj, int line);
void SJMEM_GetChunk(SjObj *sj, int line, int nbyte, SjChunk *ck);
void SJMEM_PutChunk(SjObj *sj, int line, SjChunk *ck);
void SJMEM_UngetChunk(SjObj *sj, int line, SjChunk *ck);
int SJMEM_IsGetChunk(SjObj *sj, int line, int nbyte, int *rbyte);
char *SJMEM_GetBufPtr(SjObj *sj);
int SJMEM_GetBufSize(SjObj *sj);

/* sjrbf.c */
void SJRBF_Init(void);
void SJRBF_Finish(void);
SjObj *SJRBF_Create(char *buf, int bsize, int xsize);
void SJRBF_Destroy(SjObj *sj);
const SjUuid *SJRBF_GetUuid(SjObj *sj);
void SJRBF_EntryErrFunc(SjObj *sj, SjErrFunc func, void *obj);
void SJRBF_Reset(SjObj *sj);
int SJRBF_GetNumData(SjObj *sj, int line);
void SJRBF_GetChunk(SjObj *sj, int line, int nbyte, SjChunk *ck);
void SJRBF_PutChunk(SjObj *sj, int line, SjChunk *ck);
void SJRBF_UngetChunk(SjObj *sj, int line, SjChunk *ck);
int SJRBF_IsGetChunk(SjObj *sj, int line, int nbyte, int *rbyte);
char *SJRBF_GetBufPtr(SjObj *sj);
int SJRBF_GetBufSize(SjObj *sj);
int SJRBF_GetXtrSize(SjObj *sj);
void SJRBF_SetFlowCnt(SjObj *sj, int line, int flow, int cnt);
int SJRBF_GetFlowCnt(SjObj *sj, int line, int flow);

/* sjuni.c */
void SJUNI_Init(void);
void SJUNI_Finish(void);
SjObj *SJUNI_Create(int mode, char *work, int wksize);
void SJUNI_Destroy(SjObj *sj);
const SjUuid *SJUNI_GetUuid(SjObj *sj);
void SJUNI_EntryErrFunc(SjObj *sj, SjErrFunc func, void *obj);
void SJUNI_Reset(SjObj *sj);
int SJUNI_GetNumData(SjObj *sj, int line);
void SJUNI_GetChunk(SjObj *sj, int line, int nbyte, SjChunk *ck);
void SJUNI_PutChunk(SjObj *sj, int line, SjChunk *ck);
void SJUNI_UngetChunk(SjObj *sj, int line, SjChunk *ck);
int SJUNI_IsGetChunk(SjObj *sj, int line, int nbyte, int *rbyte);
int SJUNI_GetNumChunk(SjObj *sj, int line);
int SJUNI_GetNumFreeNode(SjObj *sj);

/* sjrmt.c: a remote handle is the IOP-side joint's address, and buffers and chunks are IOP memory too. */
void *SJRBF_CreateRmt(void *buf, int bsize, int xsize);
void *SJMEM_CreateRmt(void *buf, int bsize);
void *SJUNI_CreateRmt(int mode, void *work, int wksize);
void SJRMT_Destroy(void *sjrmt);
int *SJRMT_GetUuid(void *sjrmt);
void SJRMT_Reset(void *sjrmt);
void SJRMT_GetChunk(void *sjrmt, int line, int nbyte, SjChunk *ck);
void SJRMT_UngetChunk(void *sjrmt, int line, SjChunk *ck);
int SJRMT_PutChunk(void *sjrmt, int line, SjChunk *ck);
int SJRMT_GetNumData(void *sjrmt, int line);
int SJRMT_IsGetChunk(void *sjrmt, int line, int nbyte, int *rbyte);
void SJRMT_Init(void);
void SJRMT_Finish(void);

/* sjx.c */
void SJX_ExecServer(void);
void SJX_Init(void);
void SJX_Finish(void);
SjxObj *SJX_Create(SjObj *sj, void *sjrmt, int line);
void SJX_Destroy(SjxObj *sjx);
void SJX_Reset(SjxObj *sjx);

#ifdef __cplusplus
}
#endif

#endif
