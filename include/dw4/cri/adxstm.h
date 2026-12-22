/* CRI ADXSTM: a file stream that reads sectors of one file through cvFs into an SJ. */
#ifndef DW4_CRI_ADXSTM_H
#define DW4_CRI_ADXSTM_H

#include "dw4/cri/cri_cvfs.h"
#include "dw4/cri/sj.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ADXSTM_MAX_OBJ 40
#define ADXSTM_SCT_LEN 2048
#define ADXSTM_NO_MAXSCT 0xFFFFF
#define ADXSTM_NRML_NSCT 256        /* ADXSTM_Create gives buffers from here on a normal handle, smaller ones a real-time one */
#define ADXSTM_NSCT_ALL 0xFFFFF     /* a range up to the end of the file */
#define ADXSTM_NO_EOS 0x7fffffff    /* no end-of-stream callback */
/* The size of a stream bound with ADXSTM_NSCT_ALL, until the file is opened. */
#define ADXSTM_FSIZE_UNKNOWN (ADXSTM_NSCT_ALL * ADXSTM_SCT_LEN)

enum AdxStmStat {
    ADXSTM_STAT_STOP = 1,
    ADXSTM_STAT_READ = 2,
    ADXSTM_STAT_READEND = 3,
    ADXSTM_STAT_ERROR = 4
};

typedef struct AdxStmObj {
    signed char used;
    signed char stat;           /* AdxStmStat */
    signed char rdflg;          /* a cvFs read is in flight */
    signed char errcnt;         /* failed reads in a row */
    SjObj *sj;
    CvFsHandle *fp;
    int stpos;                  /* first sector of the range */
    int fsize;                  /* bytes */
    int fsct;                   /* sectors */
    int maxsize;                /* free SJ bytes taken by one read */
    int minsize;                /* a read starts once the SJ holds fewer bytes */
    int reqsct;                 /* sectors of the read in flight */
    SjChunk reqck;              /* the SJ chunk the read fills */
    int rdsct;                  /* sector limit of one read */
    int esct;                   /* sector that fires the end-of-stream callback */
    int tbyte;                  /* bytes read since the start */
    void (*eosfunc)(void *obj);
    void *eosobj;
    int bsize;                  /* SJ capacity */
    signed char pauseflg;
    signed char open_req;
    signed char close_req;
    signed char start_req;      /* a start not yet seen by the server */
    signed char stop_req;
    signed char opened;
    signed char rtimflg;        /* one of the real-time handles, not of the normal ones */
    char rsv[5];
    const char *fname;
    void *dir;
    int curpos;                 /* next sector to read */
    int maxsct;                 /* sector to stop at, ADXSTM_NO_MAXSCT for none */
} AdxStmObj;

void ADXT_SetupRtimeNumStm(int num);
void ADXT_SetupNrmlNumStm(int num);
int ADXSTM_Init(void);
void ADXSTM_Reset(void);
void ADXSTM_Finish(void);
AdxStmObj *ADXSTMF_CreateCvfsRt(CvFsHandle *fd, int fofst, int fsize, SjObj *sj);
AdxStmObj *ADXSTMF_CreateCvfs(CvFsHandle *fd, int fofst, int fsize, SjObj *sj);
AdxStmObj *ADXSTM_Create(SjObj *sj, int maxsct);
void ADXSTM_Destroy(AdxStmObj *stm);
void ADXSTM_BindFileNw(AdxStmObj *stm, const char *fname, void *dir, int ofst, int nsct);
void ADXSTM_BindFile(AdxStmObj *stm, const char *fname, void *dir, int ofst, int nsct);
void ADXSTM_ReleaseFileNw(AdxStmObj *stm);
void ADXSTM_ReleaseFile(AdxStmObj *stm);
int ADXSTM_IsOpenedFile(AdxStmObj *stm);
int ADXSTM_GetStat(AdxStmObj *stm);
int ADXSTM_Seek(AdxStmObj *stm, int pos);
int ADXSTM_Tell(AdxStmObj *stm);
int ADXSTM_Start(AdxStmObj *stm);
int ADXSTM_Start2(AdxStmObj *stm, int maxsct);
void ADXSTM_StopNw(AdxStmObj *stm);
void ADXSTM_Stop(AdxStmObj *stm);
void ADXSTM_EntryEosFunc(AdxStmObj *stm, void (*func)(void *obj), void *obj);
void ADXSTM_SetEos(AdxStmObj *stm, int eos);
void ADXSTM_ExecServer(void);
int ADXSTM_GetCurSct(AdxStmObj *stm, int *nsct);
int ADXSTM_GetBufSize(AdxStmObj *stm, int *min, int *max);
SjObj *ADXSTM_GetSj(AdxStmObj *stm);
int ADXSTM_SetBufSize(AdxStmObj *stm, int min, int max);
int ADXSTM_SetReqRdSize(AdxStmObj *stm, int nsct);
void ADXSTM_EntryErrFunc(AdxStmObj *stm, int prio);
int ADXSTM_GetFileLen(AdxStmObj *stm);
int ADXSTM_GetFileSct(AdxStmObj *stm);
void ADXSTM_SetPause(AdxStmObj *stm, int sw);
int ADXSTM_GetPause(AdxStmObj *stm);
void ADXSTM_GetCvdfsStat(AdxStmObj *stm, int *stat);
int ADXSTM_GetFad(AdxStmObj *stm, int *fad);
int ADXSTM_GetFsizeSct(const char *fname, int *nsct);
int ADXSTM_GetFsizeByte(const char *fname, int *nbyte);
void ADXSTM_SetSj(AdxStmObj *stm, SjObj *sj);
void ADXSTM_SetRdSct(AdxStmObj *stm, int nsct);
void ADXSTM_SetOfst(AdxStmObj *stm, int ofst);
void ADXT_SetNumRetry(int num);
int ADXSTM_GetReadFlg(AdxStmObj *stm);
void ADXSTM_OpenCvfs(AdxStmObj *stm);

#ifdef __cplusplus
}
#endif

#endif
