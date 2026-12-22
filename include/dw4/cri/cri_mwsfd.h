/* CRI MWSFD: the Sofdec player (MWPLY) on top of SFD; the work area with the library's settings, the
 * server hooks and the 8 player handles, and the player functions. */
#ifndef DW4_CRI_CRI_MWSFD_H
#define DW4_CRI_CRI_MWSFD_H

#include "dw4/cri/mwply.h"
#include "dw4/cri/svm.h"

struct MwsfdFrm;

#define MWSFD_NPLY 8

/* The error codes of MWSFD (MWSFD_GetErrCode). */
enum {
    MWSFD_ERR_NO_FREE_HN = -11,
    MWSFD_ERR_HN = -12,
    MWSFD_ERR_STM_INIT = -101,
    MWSFD_ERR_STM_START = -102,
    MWSFD_ERR_SFD_INIT = -301,
    MWSFD_ERR_SFD_SETERRFN = -303,
    MWSFD_ERR_SFD_CREATE = -305,
    MWSFD_ERR_SFD_DESTROY = -306,
    MWSFD_ERR_SFD_START = -307,
    MWSFD_ERR_SFD_STOP = -308,
    MWSFD_ERR_SFD_GETTIME = -309,
    MWSFD_ERR_SFD_PAUSE = -310,
    MWSFD_ERR_SFD_STANDBY = -311,
    MWSFD_ERR_SFD_SUPPLY = -312
};

/* mwPlySetSyncMode: the clock of the movie. */
enum {
    MWSFD_SYNCMODE_NONE = 0,
    MWSFD_SYNCMODE_VSYNC = 1,
    MWSFD_SYNCMODE_AUDIO = 2,
    MWSFD_SYNCMODE_EXT_CLOCK = 3
};

/* MwsfdInitPrm.decSvr */
#define MWSFD_DEC_SVR_IDLE 0       /* decoding runs in the time the main loop leaves */
#define MWSFD_DEC_SVR_MAIN 1       /* in the main loop */

/* the init parameters of mwPlyInitSfdFx, which copies all 32 bytes into the work area */
typedef struct MwsfdInitPrm {
    float vhz;          /* 0: V-syncs per second */
    int dispCycle;      /* 4: V-syncs between two display changes */
    int dispLatency;    /* 8: V-syncs from a frame's hand-out to its display */
    void *decSvr;       /* 12: MWSFD_DEC_SVR_*; a pointer, since mwsflib_InitLibWork matches only so */
    int reserved16[4];  /* 16 */
} MwsfdInitPrm;

typedef struct MwsfdWork {
    int f0;
    MwsfdInitPrm prm;              /* 4 */
    int waitingSvr;                /* 36: a caller waits for the server to leave a player */
    void *(*mallocFn)(void *obj, int size);  /* 40: mwPlySetMallocFn */
    void (*freeFn)(void *obj, void *ptr);    /* 44 */
    void *mallocObj;                         /* 48 */
    int seekFlg;                   /* 52: MWSFLIB_SetSeekFlg; nothing here reads it */
    int picUsrEnable;              /* 56: picture user data is handled */
    int pauseBdr;                  /* 60: a pause waits for the server */
    void (*preSvrFn)(void *obj);   /* 64: called before the server's player loop */
    void *preSvrObj;               /* 68 */
    void (*postSvrFn)(void *obj);  /* 72: called after it */
    void *postSvrObj;              /* 76 */
    void (*idleFn)(void *obj);     /* 80: called when no player is pending */
    void *idleObj;                 /* 84 */
    int svrLock;                   /* 88: the server runs */
    int execLock;                  /* 92: the V-sync function runs */
    char pad96[8];
    int errCode;                   /* 104: the last error code, MWSFLIB_SetErrCode */
    MwsfdPly ply[MWSFD_NPLY];      /* 108 */
} MwsfdWork;

/* The three planes of a YCC frame and the lengths of their lines. */
typedef struct MwsfdPlanes {
    char *y;
    char *cb;
    char *cr;
    int ywidth;
    int cbwidth;
    int crwidth;
} MwsfdPlanes;

/* mwPlyGetPlyInf: counts of frames */
typedef struct MwsfdPlyInf {
    int drop_frm_cnt;     /* skipped decodes and frames passed over */
    int skip_dec_cnt;
    int skip_disp_cnt;
    int skip_emptyb_cnt;
    int no_supply_cnt;    /* times data was missing */
} MwsfdPlyInf;

/* mwPlyGetFlowInf: bytes in, handled and skipped (audio: in, out, handled; then the same of ADXT's input) */
typedef struct MwsfdFlowInf {
    long long flow[12];
} MwsfdFlowInf;

struct AdxStmObj;
struct LscObj;
struct SfxHn;

#ifdef __cplusplus
extern "C" {
#endif

MwsfdWork *MWSFLIB_GetLibWorkPtr(void);
void MWSFSVR_SetMwsfdSvrFlg(int lock);

/* player parameters */
void *mwPlyGetSfdHn(MwsfdPly *ply);
void mwPlySetAudioCh(MwsfdPly *ply, int ch);
void MWSFD_SetCond(MwsfdPly *ply, int param, int value);
void MWSFD_SetFlowLimit(MwsfdPly *ply, int limit, int cap);
int MWSFD_IsEnableHndl(MwsfdPly *ply);
SjObj *mwPlyGetInputSj(MwsfdPly *ply);
void mwPlySetTimerCh(int ch);

/* player creation */
int mwPlyCalcWorkCprmSfd(MwsfdCreInf *cprm);
MwsfdPly *mwPlyCreateSofdec(MwsfdCreInf *cprm);
void MWSFCRE_SetSupplySj(MwsfdPly *ply);
int MWSFCRE_ResetSfdHn(MwsfdPly *ply);
void mwSfdDestroy(MwsfdPly *ply);
void mwPlyGetHdrInf(char *buf, int size, MwsfdHdrInf *out);

/* the library */
void mwPlyInitSfdFx(MwsfdInitPrm *iprm);
int MWSFD_GetUsePicUsr(void);
int MWSFD_GetPauseBdr(void);
void mwPlyFinishSfdFx(void);
int MWSFLIB_SetErrCode(int code);
void MWSFLIB_SfdErrFunc(void *obj, int code);
void mwPlyGetCurFrm(MwsfdPly *ply, struct MwsfdFrm *out);

/* 1 while MWSFD is initialised */
extern int mwsfd_init_flag;

/* resources and the scratchpad */
void MWSFD_InitRsc(void);
void MWSFD_FinishRsc(void);
void MWSFD_ExecSprCbFn(void *ply);
void mwPlySwitchToIdle(void);
void mwPlySaveRsc(void);
void mwPlyRestoreRsc(void);
void MWSFSEE_StartFnameSub1(void *ply, int ofst, int nsct);
void MWSFSEE_StartFnameSub2(void *ply, int ofst, int nsct);
void MWSFSEE_ChkSupply(void *ply);

/* frames */
void mwPlyCalcYccPlane(char *bufadr, int width, int height, MwsfdPlanes *out);
void mwPlyRelCurFrm(MwsfdPly *ply);
int mwPlyGetNumSkipDisp(MwsfdPly *ply);
void MWSFFRM_AnalyTotalFrmNum(char *buf, unsigned int size, MwsfdHdrInf *hdr);
int mwPlyGetFxType(MwsfdPly *ply);
void MWSFFRM_InitSfhInfTable(MwsfdPly *ply);
void MWSFFRM_SetShfCbFn(MwsfdPly *ply);

/* loop playback through LSC */
void mwPlyStartFnameLp(MwsfdPly *ply, const char *fname);
void mwPlyStartAfsLp(MwsfdPly *ply, int patid, int fid);
int MWSFLSC_IsFsStatErr(struct LscObj *lsc);
void MWSFLSC_SetFlowLimit(MwsfdPly *ply, int min);
void mwPlyLinkStm(void *hn, int sw);

/* playback */
int mwPlySfdStart(MwsfdPly *ply);
int mwPlyIsPause(MwsfdPly *ply);
void mwSfdStartSj(MwsfdPly *ply, SjObj *sj);
void mwSfdStopDec(MwsfdPly *ply);
void mwSfdPause(MwsfdPly *ply, int sw);
void mwPlyStartAfs(MwsfdPly *ply, int patid, int fid);
void MWSFPLY_SetFlowLimit(MwsfdPly *ply);
void mwPlyChkSupply(MwsfdPly *ply);
void MWSFPLY_RecordFname(MwsfdPly *ply, const char *fname);

/* audio output */
void MWSFRNA_SetOutVol(MwsfdPly *ply, int vol);
int MWSFRNA_GetOutVol(MwsfdPly *ply);
void MWSFRNA_SetOutPan(MwsfdPly *ply, int ch, int pan);
int MWSFRNA_GetOutPan(MwsfdPly *ply, int ch);

/* frame effects and tags */
void MWSFSFX_Init(void);
void MWSFSFX_Finish(void);
int MWSFSFX_CalcHnWorkSiz(int width, int height);
struct SfxHn *MWSFSFX_Create(char *work, int wksize, int width, int height);
void MWSFSFX_Destroy(void *sfx);
void MWSFSFX_SetCompoMode(MwsfdPly *ply, int mode);
void MWSFSFX_SetFxType(MwsfdPly *ply, int value);
void MWSFSFX_SetColAdj(MwsfdPly *ply, int value);
void MWSFD_SetColAdj(MwsfdPly *ply, int value);
int MWSFTAG_IsUseAinfSj(MwsfdCreInf *cre);
SjObj *MWSFTAG_CreateAinfSj(MwsfdPly *ply);
void MWSFTAG_DestroyAinfSj(MwsfdPly *ply);
int MWSFTAG_SetAinfSj(MwsfdPly *ply);
void MWSFTAG_InitTagInf(MwsfdPly *ply);
void MWSFTAG_ResetAinfSj(MwsfdPly *ply);
void MWSFTAG_UpdateTagInf(MwsfdPly *ply);
void MWSFSFX_SetPicUsrDat(MwsfdPly *ply, char *ud, int size);
int MWSFSFX_IsFrmCcs(MwsfdPly *ply);
int MWSFD_IsFrmDivField(MwsfdPly *ply);
int MWSFD_IsFrmIntl(MwsfdPly *ply);
int MWSFD_GetFrmExtScan(MwsfdPly *ply);
int MWSFD_GetFrmExtFlag(MwsfdPly *ply);
int MWSFD_GetFrmExtVal0(MwsfdPly *ply);
int MWSFD_GetFrmExtVal1(MwsfdPly *ply);
int MWSFD_GetFrmExtVal2(MwsfdPly *ply);
int MWSFD_GetFrmExtVal3(MwsfdPly *ply);
void MWSFD_SetZTblCbFn(MwsfdPly *ply, void (*fn)(unsigned int *tbl, unsigned int *buf, float zmin, float zmax));
void MWSFD_SetOptimizeSpeed(int sw);
void MWSFSFX_DecideCompoMode(MwsfdPly *ply);

/* MWSST: an audio player besides ADXT */
void MWSST_SetOutVol(MwsfdSst *sst, int vol);
int MWSST_GetOutVol(MwsfdSst *sst);
void MWSST_StartSj(MwsfdSst *sst);
void MWSST_Stop(MwsfdSst *sst);
int MWSST_GetStat(MwsfdSst *sst);
void MWSST_Pause(MwsfdSst *sst, int sw);
void MWSST_Reset(MwsfdPly *ply);
void MWSST_Destroy(MwsfdSst *sst);

/* the servers */
void MWSFSVM_Init(void);
void MWSFSVM_Finish(void);
void MWSFSVM_EntryIdVfunc(int id, SvmSvrFunc fn, void *obj);
void MWSFSVM_DeleteVfunc(void);
void MWSFSVM_EntryIdleFunc(SvmSvrFunc fn, void *obj);
void MWSFSVM_DeleteIdleFunc(void);
void MWSFSVM_EntryMainFunc(SvmSvrFunc fn, void *obj);
void MWSFSVM_DeleteMainFunc(void);
void mwsfsvr_SetVsyncHooks(void);
void mwsfsvr_DelVsyncHooks(void);
void MWSFSVM_Error(const char *format, ...);
void MWSFSVM_GotoIdleBorder(void);
int MWSFSVR_VsyncThrdProc(void *obj);
int MWSFSVR_MainThrdProc(void *obj);
int MWSFSVR_IdleThrdProc(void *obj);
void MWSFSVR_SetHnMwplySvrFlg(MwsfdPly *ply, int sw);
void MWSFSVR_SetHnSfdSvrFlg(MwsfdPly *ply, int sw);
void mwlSfdSleepDecSvr(MwsfdPly *ply);

/* MWSTM: the file stream */
int MWSTM_InitStatic(void);
int MWSTM_FinishStatic(void);
int MWSTM_SetRdSct(struct AdxStmObj *stm, int nsct);
int MWSTM_SetTrSct(struct AdxStmObj *stm);
int MWSTM_IsFsStatErr(struct AdxStmObj *stm);
void MWSTM_SetFlowLimit(struct AdxStmObj *stm, int min, int max);
void MWSTM_GetFlowLimit(struct AdxStmObj *stm, int *min, int *max);
void MWSTM_GetFsizeByte(struct AdxStmObj *stm, int *len);
int MWSTM_GetStatRead(struct AdxStmObj *stm);
struct AdxStmObj *MWSTM_Create(SjObj *sj);
void MWSTM_Destroy(struct AdxStmObj *stm);
void MWSTM_SetFileRange(struct AdxStmObj *stm, char *fname, void *dir, int ofst, int nsct);
int MWSTM_ReqStart(struct AdxStmObj *stm);
void MWSTM_ReqStop(struct AdxStmObj *stm);
int MWSTM_GetStat(struct AdxStmObj *stm);

#ifdef __cplusplus
}
#endif

/* the entries of the player's function table (mwsfd_if) */
void mwSfdVsync(void);
int mwSfdExecSvrHndl(MwsfdPly *ply);
void mwSfdStartFname(MwsfdPly *ply, char *fname);
void mwSfdStop(MwsfdPly *ply);
int mwSfdGetStat(MwsfdPly *ply);
void mwSfdGetTime(MwsfdPly *ply, int *count, int *unit);
void mwSfdSetOutVol(MwsfdPly *ply, int vol);
int mwSfdGetOutVol(MwsfdPly *ply);
void mwSfdSetOutPan(MwsfdPly *ply, int channel, int pan);
int mwSfdGetOutPan(MwsfdPly *ply, int channel);
void mwSfdStartMem(MwsfdPly *ply, char *buf, int size);

#endif
