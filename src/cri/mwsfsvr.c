/* MWSFSVR: the servers of MWSFD. SVM calls them at the V-sync, in the main loop and in the time that leaves; the V-sync one runs SFD's
 * clock, one of the others decodes (MWSFSVR_DecodeServer) for each player: the file read, the start once enough is prepared,
 * the end of the supply, errors. MWSFSVM, at the top, are the calls into SVM. */
#include "dw4/cri/mwply.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sj.h"
#include <string.h>
#include "dw4/cri/sfd.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/adxstm.h"
#include "dw4/cri/svm.h"
#include "dw4/newlib/newlib_stdio.h"

/* the servers of SVM */
enum {
    SVM_SVR_VINT = 0,
    SVM_SVR_VSYNC = 2,
    SVM_SVR_MAIN = 5,
    SVM_SVR_MWIDLE = 6
};

static int mwg_field_no = 0;
volatile int mwg_vcnt = 0;
static MwsfdPly *mwsfd_hn_last = 0;  /* the player the server is executing */
static char mwsfd_err_msg[256];
static int mwsfsvr_vint_svr_id;
static int mwsfsvr_vsync_svr_id;
static int mwsfsvr_mwidle_svr_id;
static int mwsfsvr_main_svr_id;

void MWSFSVR_CheckForceSvrBdr(MwsfdPly *ply);
void MWSFD_SetReqSvrBdrHn(MwsfdPly *ply, int sw);
int MWSFSVR_GetHnMwplySvrFlg(MwsfdPly *ply);
int MWSFD_GetReqSvrBdrLib(void);
int mwsfd_ExecSvrHndl(MwsfdPly *ply);
int MWSFSVR_GetMwsfdSvrFlg(void);
void mwsfsvr_VsyncBegin(void *obj);
void mwsfsvr_VsyncEnd(void *obj);
void mwl_callErrCb(const char *msg);
void mwsfsvr_ExecForceSvrBdr(MwsfdPly *ply);
int mwsfd_StartStm(MwsfdPly *ply);
void mwply_CheckPrepared(MwsfdPly *ply);
void mwply_ApplyCompoMode(MwsfdPly *ply);
void mwply_CheckPreparedSst(MwsfdPly *ply);
void mwply_CheckPreparedStm(MwsfdPly *ply);
void mwsfd_CheckFsErr(MwsfdPly *ply);
int mwsfsvr_IsDecSvr(void);
int mwsfsvr_ExecVsync(void *obj);
int MWSFSVR_DecodeServer(void *obj);
void mwSfdVsync(void);

void MWSFSVM_Init(void)
{
    SVM_Init();
    mwsfsvr_vint_svr_id = 0;
    mwsfsvr_vsync_svr_id = 0;
    mwsfsvr_mwidle_svr_id = 0;
    mwsfsvr_main_svr_id = 0;
}

void MWSFSVM_Finish(void)
{
    SVM_Finish();
}

void MWSFSVM_EntryVint(SvmSvrFunc fn, void *obj)
{
    mwsfsvr_vint_svr_id = SVM_SetCbSvr(SVM_SVR_VINT, fn, obj);
}

void MWSFSVM_DeleteVint(void)
{
    SVM_DelCbSvr(SVM_SVR_VINT, mwsfsvr_vint_svr_id);
}

void MWSFSVM_EntryVfunc(SvmSvrFunc fn, void *obj)
{
    mwsfsvr_vsync_svr_id = SVM_SetCbSvr(SVM_SVR_VSYNC, fn, obj);
}

void MWSFSVM_EntryIdVfunc(int id, SvmSvrFunc fn, void *obj)
{
    SVM_SetCbSvrId(SVM_SVR_VSYNC, id, fn, obj);
    mwsfsvr_vsync_svr_id = id;
}

void MWSFSVM_DeleteVfunc(void)
{
    SVM_DelCbSvr(SVM_SVR_VSYNC, mwsfsvr_vsync_svr_id);
}

void MWSFSVM_EntryIdleFunc(SvmSvrFunc fn, void *obj)
{
    mwsfsvr_mwidle_svr_id = SVM_SetCbSvr(SVM_SVR_MWIDLE, fn, obj);
}

void MWSFSVM_DeleteIdleFunc(void)
{
    SVM_DelCbSvr(SVM_SVR_MWIDLE, mwsfsvr_mwidle_svr_id);
}

void MWSFSVM_EntryMainFunc(SvmSvrFunc fn, void *obj)
{
    mwsfsvr_main_svr_id = SVM_SetCbSvr(SVM_SVR_MAIN, fn, obj);
}

void MWSFSVM_DeleteMainFunc(void)
{
    SVM_DelCbSvr(SVM_SVR_MAIN, mwsfsvr_main_svr_id);
}

void mwsfsvr_SetVsyncHooks(void)
{
    SVM_SetCbVsyncBegin(mwsfsvr_VsyncBegin, 0);
    SVM_SetCbVsyncEnd(mwsfsvr_VsyncEnd, 0);
}

void mwsfsvr_DelVsyncHooks(void)
{
    SVM_SetCbVsyncBegin(0, 0);
    SVM_SetCbVsyncEnd(0, 0);
}

void mwsfsvr_VsyncBegin(void *obj)
{
    mwPlySaveRsc();
}

void mwsfsvr_VsyncEnd(void *obj)
{
    mwPlyRestoreRsc();
}

int mwsfsvr_LockVar(void)
{
    SVM_LockVar();
    return 1;
}

void mwsfsvr_UnlockVar(void)
{
    SVM_UnlockVar();
}

int mwsfsvr_LockRsc(void)
{
    SVM_LockSync();
    return 1;
}

void mwsfsvr_UnlockRsc(void)
{
    SVM_UnlockSync();
}

int mwsfsvr_LockDev(void)
{
    SVM_LockDev();
    return 1;
}

void mwsfsvr_UnlockDev(void)
{
    SVM_UnlockDev();
}

int MWSFSVM_Lock(void)
{
    SVM_LockThrd();
    return 1;
}

void MWSFSVM_Unlock(void)
{
    SVM_UnlockThrd();
}

int MWSFSVM_TestAndSet(int *flag)
{
    return SVM_TestAndSet(flag);
}

void MWSFSVM_Error(const char *format, ...)
{
    va_list args;

    memset(mwsfd_err_msg, 0, sizeof(mwsfd_err_msg));
    __builtin_stdarg_start(args, format);
    vsprintf(mwsfd_err_msg, format, args);
    mwl_callErrCb(mwsfd_err_msg);
    __builtin_va_end(args);
}

void MWSFSVM_GotoIdleBorder(void)
{
    SVM_GotoSvrBorder(SVM_SVR_MWIDLE);
}

void mwPlyEntryErrFn(SvmErrFunc fn, void *obj)
{
    ADXM_SetCbErr(fn, obj);
}

void mwl_callErrCb(const char *msg)
{
    SVM_CallErr1(msg);
}

int MWSFSVR_IsEndDec(void)
{
    return SFD_GetSvrStat() != SFD_SVRSTAT_BUSY;
}

void MWSFSVR_CheckForceSvrBdr(MwsfdPly *ply)
{
    if (ply->svrBusy == 1) {
        mwsfsvr_ExecForceSvrBdr(ply);
    }
}

/* Lets the server run for up to 10 V-syncs until it is out of the player. */
void mwsfsvr_ExecForceSvrBdr(MwsfdPly *ply)
{
    int i;

    for (i = 0; i < 10; i++) {
        MWSFD_SetReqSvrBdrHn(ply, 1);
        ADXM_ExecVsyncFrame();
        MWSFD_SetReqSvrBdrHn(ply, 0);
        if (ply->svrBusy == 0) {
            break;
        }
    }
}

/* MWSFD_STAT_PREP: starts the file read asked for, then playback once SFD is prepared. */
void mwlSfdExecDecSvrPrep(MwsfdPly *ply)
{
    int stmReq = ply->stmReq;
    void *sfd = ply->sfd;
    int sfdStat;

    if (stmReq == 1 && mwsfd_StartStm(ply) == stmReq) {
        ply->stmReq = 0;
    }
    mwply_CheckPrepared(ply);
    sfdStat = SFD_GetHnStat(sfd);
    if (sfdStat == SFD_STAT_PLAY || sfdStat == SFD_STAT_FIN) {
        ply->stat = MWSFD_STAT_PLAYING;
        mwply_ApplyCompoMode(ply);
    }
}

void mwply_ApplyCompoMode(MwsfdPly *ply)
{
    MWSFSFX_DecideCompoMode(ply);
}

void mwply_CheckPrepared(MwsfdPly *ply)
{
    if (ply->sst.created == 1) {
        mwply_CheckPreparedSst(ply);
        return;
    }
    mwply_CheckPreparedStm(ply);
}

static const char mwply_lnk_err_msg[] = "E99072103 mwPlyStartXX: can't link stream";

/* The same with MWSST's audio player, which must be ready too (its state 2) or have nothing to play. */
void mwply_CheckPreparedSst(MwsfdPly *ply)
{
    MwsfdSst *sst = &ply->sst;
    int st = SFD_GetHnStat(ply->sfd);
    int sstStat = MWSST_GetStat(sst);

    if (st == SFD_STAT_STBY) {
        if (sstStat == 2 || SJ_GetNumData(sst->sj, SJ_LIN_DATA) == 0) {
            mwPlySfdStart(ply);
            if (ply->pause == 0) {
                mwSfdPause(ply, 0);
            }
            if (ply->linkReq == 1 && SFD_SetConcatPlay(ply->sfd) != 0) {
                MWSFSVM_Error(mwply_lnk_err_msg);
            }
            if (ply->pause == 0) {
                MWSST_Pause(sst, 0);
            }
        }
    }
}

void mwply_CheckPreparedStm(MwsfdPly *ply)
{
    if (SFD_GetHnStat(ply->sfd) == SFD_STAT_STBY) {
        mwPlySfdStart(ply);
        if (ply->pause == 0) {
            mwSfdPause(ply, 0);
        }
        if (ply->linkReq == 1 && SFD_SetConcatPlay(ply->sfd) != 0) {
            MWSFSVM_Error(mwply_lnk_err_msg);
        }
    }
}

/* 1 when the file read runs, -1 while the stream is busy or for an error. */
int mwsfd_StartStm(MwsfdPly *ply)
{
    SjObj *sj;

    if (MWSTM_GetStat(ply->stm) == ADXSTM_STAT_READ) {
        return -1;
    }
    sj = ply->sj;
    if (sj != 0) {
        SJ_Reset(sj);
    }
    MWSTM_SetFileRange(ply->stm, ply->fname, ply->stmDir, ply->stmOfst, ply->stmNsct);
    if (MWSTM_ReqStart(ply->stm) == -1) {
        ply->stat = MWSFD_STAT_ERROR;
        MWSFLIB_SetErrCode(MWSFD_ERR_STM_START);
        MWSFSVM_Error("E211141 MWSTM_ReqStart: can't start '%s'", ply->fname);
        ply->stmReq = 0;
        return -1;
    }
    MWSFCRE_SetSupplySj(ply);
    return 1;
}

/* MWSFD_STAT_PLAYING: after mwPlyReleaseSeamless the supply ends with the last file queued. */
void mwlSfdExecDecSvrPlaying(MwsfdPly *ply)
{
    void *sfd = ply->sfd;

    if (ply->linkPrev == 1) {
        if (LSC_GetNumStm(ply->lsc) == 0) {
            if (SFD_TermSupply(sfd) != 0) {
                MWSFSVM_Error("E99072102 mwlSfdExecDecSvrPlaying: can't term");
            }
            ply->linkPrev = 0;
        }
    } else {
        mwPlyChkSupply(ply);
    }
    if (SFD_GetHnStat(sfd) == SFD_STAT_FIN) {
        ply->stat = MWSFD_STAT_PLAYEND;
    }
}

int mwSfdExecDecSvrHndl(MwsfdPly *ply)
{
    switch (ply->stat) {
    case MWSFD_STAT_PREP:
        mwlSfdExecDecSvrPrep(ply);
        break;
    case MWSFD_STAT_PLAYING:
        mwlSfdExecDecSvrPlaying(ply);
        break;
    case MWSFD_STAT_STOP:
    case MWSFD_STAT_PLAYEND:
    case MWSFD_STAT_ERROR:
    default:
        break;
    }
    mwsfd_CheckFsErr(ply);
    MWSFSEE_ChkSupply(ply);
    return 0;
}

void mwsfd_CheckFsErr(MwsfdPly *ply)
{
    void *stm = ply->stm;
    struct LscObj *lsc;

    if (stm != 0 && MWSTM_IsFsStatErr(stm) != 0) {
        ply->stat = MWSFD_STAT_ERROR;
    }
    lsc = ply->lsc;
    if (lsc != 0 && MWSFLSC_IsFsStatErr(lsc) == 1) {
        ply->stat = MWSFD_STAT_ERROR;
    }
}

int MWSFSVR_VsyncThrdProc(void *obj)
{
    int result = 0;

    if (ADXM_IsSetupThrd() == 1) {
        result = mwsfsvr_ExecVsync(obj);
    }
    return result;
}

int MWSFSVR_MainThrdProc(void *obj)
{
    int result = 0;
    int thrd = ADXM_IsSetupThrd();

    if (thrd == 1) {
        if (mwsfsvr_IsDecSvr() == thrd) {
            result = MWSFSVR_DecodeServer(obj);
        }
    } else {
        mwsfsvr_ExecVsync(obj);
        result = MWSFSVR_DecodeServer(obj);
    }
    return result;
}

/* The server for the time that is left: with threads, it decodes when the main loop's server does not (mwsfsvr_IsDecSvr).
 * Returns whether there is more to do. */
int MWSFSVR_IdleThrdProc(void *obj)
{
    int result = 0;
    int thrd = ADXM_IsSetupThrd();

    if (thrd == 1 && mwsfsvr_IsDecSvr() != thrd) {
        result = MWSFSVR_DecodeServer(obj);
    }
    return result;
}

/* Whether decoding runs in the main loop (MWSFD_DEC_SVR_MAIN). */
int mwsfsvr_IsDecSvr(void)
{
    return (int)MWSFLIB_GetLibWorkPtr()->prm.decSvr;
}

int mwsfsvr_ExecVsync(void *obj)
{
    mwSfdVsync();
    return 0;
}

/* The V-sync function: SFD's clock, unless it interrupts itself. */
void mwSfdVsync(void)
{
    int init;
    int *execLock;

    mwg_field_no++;
    mwg_vcnt++;
    init = mwsfd_init_flag;
    if (init == 1) {
        execLock = &MWSFLIB_GetLibWorkPtr()->execLock;
        if (MWSFSVM_TestAndSet(execLock) != 0) {
            if (mwsfd_init_flag == init) {
                SFD_VbIn();
            }
            *execLock = 0;
        }
    }
}

void mwsfsvr_SetSvrHooks(void (*preFn)(void *obj), void *preObj, void (*postFn)(void *obj), void *postObj)
{
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();

    work->preSvrFn = preFn;
    work->preSvrObj = preObj;
    work->postSvrFn = postFn;
    work->postSvrObj = postObj;
}

void mwsfsvr_CallPreSvr(void)
{
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();
    void (*fn)(void *obj) = work->preSvrFn;
    void *obj = work->preSvrObj;

    if (fn != 0) {
        fn(obj);
    }
}

void mwsfsvr_CallPostSvr(void)
{
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();
    void *obj = work->postSvrObj;
    void (*fn)(void *obj) = work->postSvrFn;

    if (fn != 0) {
        fn(obj);
    }
}

void mwsfsvr_SetIdleHook(void (*fn)(void *obj), void *obj)
{
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();

    work->idleFn = fn;
    work->idleObj = obj;
}

void mwsfsvr_CallIdle(void)
{
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();
    void *obj = work->idleObj;
    void (*fn)(void *obj) = work->idleFn;

    if (fn != 0) {
        fn(obj);
    }
}

/* One step of every player, between the functions of mwsfsvr_SetSvrHooks. Returns whether there is more to do; if not, the idle
 * function is called. */
int MWSFSVR_DecodeServer(void *obj)
{
    MwsfdWork *work;
    MwsfdPly *ply;
    int i;
    int result;

    if (mwsfd_init_flag != 1)
        return 0;
    work = MWSFLIB_GetLibWorkPtr();
    if (MWSFSVM_TestAndSet(&work->svrLock) == 0)
        return 0;
    ply = work->ply;
    mwsfsvr_CallPreSvr();
    for (i = 0; i < MWSFD_NPLY; i++, ply++) {
        if (ply != 0) {
            mwSfdExecSvrHndl(ply);
        }
    }
    MWSFSVR_SetMwsfdSvrFlg(0);
    if (SFD_IsSvrWait() == 1) {
        result = 0;
    } else {
        result = 1;
    }
    mwsfsvr_CallPostSvr();
    if (result == 0 && MWSFD_GetReqSvrBdrLib() != 1)
        mwsfsvr_CallIdle();
    return result;
}

/* Runs a player's server pass, unless there is none to run: the library or the player is not in use, a pass of this player is
 * running already, or somebody has asked all servers to stay out (MWSFD_GetReqSvrBdrLib). 0 then. */
int mwSfdExecSvrHndl(MwsfdPly *ply)
{
    int used;

    if (mwsfd_init_flag != 1) {
        return 0;
    }
    if (ply == 0) {
        MWSFSVM_Error("E1071901 mwPlyExecSvrHndl: NULL handle.");
        return 0;
    }
    used = ply->used;
    if (used != mwsfd_init_flag) {
        return 0;
    }
    if (MWSFSVR_GetHnMwplySvrFlg(ply) == used) {
        return 0;
    }
    if (MWSFD_GetReqSvrBdrLib() == used) {
        return 0;
    }
    return mwsfd_ExecSvrHndl(ply);
}

/* One server pass for a player: SFD's step, then MWSFD's own (mwSfdExecDecSvrHndl), which is left out for a stopped player.
 * svrBusy and inSfdExec are set meanwhile, for those who wait for the server to leave the player. Returns whether SFD has more
 * to do. */
int mwsfd_ExecSvrHndl(MwsfdPly *ply)
{
    void *sfd = ply->sfd;
    int used;

    MWSFSVR_SetHnMwplySvrFlg(ply, 1);
    used = ply->used;
    if (used != 1) {
        MWSFSVR_SetHnMwplySvrFlg(ply, 0);
        return 0;
    }
    mwsfd_hn_last = ply;
    MWSFSVR_SetHnSfdSvrFlg(ply, 1);
    SFD_ExecOne(sfd);
    MWSFSVR_SetHnSfdSvrFlg(ply, 0);
    if (ply->stat == MWSFD_STAT_STOP) {
        ply->execFlg = 0;
    } else {
        ply->execFlg = used;
        mwSfdExecDecSvrHndl(ply);
    }
    MWSFSVR_SetHnMwplySvrFlg(ply, 0);
    return SFD_IsHnSvrWait(sfd) != 1;
}

int MWSFSVR_Vint(void)
{
    mwSfdVsync();
    return 0;
}

/* A pass over all players, called by hand. Nothing does: the functions that mwsflib_SetSvrFunc enters make the passes. */
void mwsfsvr_Exec(void)
{
    MWSFSVR_DecodeServer(0);
}

void MWSFSVR_SetMwsfdSvrFlg(int lock)
{
    MWSFLIB_GetLibWorkPtr()->svrLock = lock;
}

int MWSFSVR_GetMwsfdSvrFlg(void)
{
    return MWSFLIB_GetLibWorkPtr()->svrLock;
}

void MWSFSVR_SetHnMwplySvrFlg(MwsfdPly *ply, int sw)
{
    ply->svrBusy = sw;
}

int MWSFSVR_GetHnMwplySvrFlg(MwsfdPly *ply)
{
    return ply->svrBusy;
}

void MWSFSVR_SetHnSfdSvrFlg(MwsfdPly *ply, int sw)
{
    ply->inSfdExec = sw;
}

int MWSFSVR_GetHnSfdSvrFlg(MwsfdPly *ply)
{
    return ply->inSfdExec;
}

/* Whether no server pass is running for the player at the moment. */
int MWSFSVR_IsSvrBdrHndl(MwsfdPly *ply)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E2011101: MWSFSVR_IsSvrBdrHndl: handle is invalid.");
        return 0;
    }
    return MWSFSVR_GetHnMwplySvrFlg(ply) != 1;
}

/* With sw 1 the servers stay out of the players, because somebody waits until none is in `ply`; 0 lets them in again. The library's
 * flag is the one they look at, so it stops them for every player. The player's own is only answered by MWSFD_GetReqSvrBdrHn,
 * which nothing calls. */
void MWSFD_SetReqSvrBdrHn(MwsfdPly *ply, int sw)
{
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();

    ply->waitingSvr = sw;
    work->waitingSvr = sw;
}

int MWSFD_GetReqSvrBdrHn(MwsfdPly *ply)
{
    return ply->waitingSvr;
}

/* Whether somebody waits for the servers to stay out, for any player. */
int MWSFD_GetReqSvrBdrLib(void)
{
    return MWSFLIB_GetLibWorkPtr()->waitingSvr;
}

int mwPlyIsSvrBdr(void)
{
    return MWSFSVR_GetMwsfdSvrFlg() != 1;
}

/* Waits until no server is in the player: asks them to stay out, then waits for the idle moment between two passes. A server may
 * still run meanwhile, so the scratchpad holds Sofdec's data for that time and then the application's again. */
void mwlSfdSleepDecSvr(MwsfdPly *ply)
{
    mwPlySaveRsc();
    MWSFD_SetReqSvrBdrHn(ply, 1);
    MWSFSVM_GotoIdleBorder();
    MWSFD_SetReqSvrBdrHn(ply, 0);
    mwPlyRestoreRsc();
    MWSFSVR_CheckForceSvrBdr(ply);
}
