/* CRI LSC (link stream controller): plays a queue of file ranges into one SJ stream; src/cri/lsc.c. */
#ifndef DW4_CRI_LSC_H
#define DW4_CRI_LSC_H

#include "dw4/cri/sj.h"
#include "dw4/cri/adxstm.h"

#ifdef __cplusplus
extern "C" {
#endif

#define LSC_MAX_STM 16

/* What a queued file waits for. */
enum LscStmStat {
    LSC_STM_STAT_WAIT = 0,
    LSC_STM_STAT_READ = 1,
    LSC_STM_STAT_END = 2
};

/* WAIT: started, and the queue is empty. */
enum LscStat {
    LSC_STAT_STOP = 0,
    LSC_STAT_WAIT = 1,
    LSC_STAT_EXEC = 2,
    LSC_STAT_ERROR = 3
};

typedef void (*LscStatFunc)(void *obj, void *usr);
typedef void (*LscErrFunc)(void *obj, const char *msg);

/* One queued file range. */
typedef struct LscStm {
    int id;
    const char *fname;
    int fname_sum;          /* the name's characters added up, to notice when the caller has changed it */
    void *dir;
    int ofst;
    int nsct;
    int stat;               /* LscStmStat */
    int rdsct;              /* sectors read so far */
} LscStm;

typedef struct LscObj {
    signed char used;
    signed char stat;       /* LscStat */
    signed char rdflg;      /* the stream has a file of the queue */
    signed char lpflg;      /* a played file goes back to the end of the queue */
    signed char pause;
    char rsv1;
    short rsv2;
    SjObj *sj;
    SjChunk ck;
    int bufmin;             /* a read starts once sj holds fewer bytes */
    int bsize;              /* what sj can hold */
    int wpos;               /* the queue: where the next file goes, the file that plays, and how many there are */
    int rpos;
    int nstm;
    AdxStmObj *fp;          /* the stream that reads the files, the owner's */
    int fsct;               /* sectors of the file that plays */
    int reqsct;
    int errcnt;
    LscStm sinfo[LSC_MAX_STM];
} LscObj;

LscObj *LSC_Create(SjObj *sj);
void LSC_Destroy(LscObj *lsc);
void LSC_SetStmHndl(LscObj *lsc, AdxStmObj *stm);
int LSC_EntryFname(LscObj *lsc, const char *fname);
int LSC_EntryFileRange(LscObj *lsc, const char *fname, void *dir, int ofst, int nsct);
void LSC_ResetEntry(LscObj *lsc);
void LSC_Start(LscObj *lsc);
void LSC_Stop(LscObj *lsc);
void LSC_Pause(LscObj *lsc, int sw);
void LSC_ExecServer(void);
int LSC_GetStat(LscObj *lsc);
int LSC_GetNumStm(LscObj *lsc);
int LSC_GetStmId(LscObj *lsc, int no);
const char *LSC_GetStmFname(LscObj *lsc, int id);
int LSC_GetStmStat(LscObj *lsc, int id);
int LSC_GetStmRdSct(LscObj *lsc, int id);
void LSC_SetFlowLimit(LscObj *lsc, int min);
int LSC_GetFlowLimit(LscObj *lsc);
void LSC_EntryChgStatFunc(LscStatFunc func, void *obj, void *usr);
void LSC_SetLpFlg(LscObj *lsc, int loop);
void LSC_EntryErrFunc(LscErrFunc func, void *obj);
void LSC_CallErrFunc(const char *format, ...);
void LSC_Init(void);
void LSC_Finish(void);

#ifdef __cplusplus
}
#endif

#endif
