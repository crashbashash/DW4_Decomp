/* CRI ADXM, the ADX side of the PS2's threads: one thread per server type of SVM, from the V-sync thread down to the
 * idle ones, woken from the vertical-blank interrupt, and the lock SVM uses, which raises the caller above all of them.
 *
 * While the lock is held a "safe" thread is ready to run just below the caller's lock priority: if the caller sleeps in
 * the middle of its work, that thread keeps the processor away from the servers.
 */
#include "dw4/support/eekernel.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxmsg.h"

typedef struct AdxmCallback {
    void (*func)(void *obj);
    void *obj;
} AdxmCallback;

/* The default priorities; a lower number runs first. */
#define ADXPS2_PRIO_LOCK 1
#define ADXPS2_PRIO_SAFE 8
#define ADXPS2_PRIO_USRVSYNC 15
#define ADXPS2_PRIO_VSYNC 16
#define ADXPS2_PRIO_FS 18
#define ADXPS2_PRIO_MAIN 24
#define ADXPS2_PRIO_MWIDLE 25
#define ADXPS2_PRIO_USRIDLE 26

#define ADXM_MAX_BORDER_WAIT 200000000  /* tries before adxm_goto_svr_border gives up */
#define GS_BGCOLOR ((volatile unsigned long long *)0x120000E0)  /* the colour outside the picture */

void adxm_WakeupThread(int thid);
int adxm_ResumeThread(int thid);
int adxm_SuspendThread(int thid);
void adxm_SleepThread(void);
int adxm_IsSetupThrdEx(void);
void adxm_call_mwidle_sleep_cb(void);
void adxm_call_vsync_frame_cb(void);
/* adxtinit.c's V-sync count, read volatile here and in adxtsvr.c, plain in adxt.c */
extern volatile int adxt_vsync_cnt;

static char *volatile adxps2_build = "\nADXPS2 Ver.2.57 Build:Oct  6 2004 11:47:32\n";
static int adxm_setup_count = 0;
static int adxm_usridle_mode = 0;
static AdxmThreadPrmEx adxm_tprm = {0};
static int adxm_lock_level = 0;
static volatile int adxm_border_request = 0;
static volatile int adxm_vsync_busy = 0;
static volatile int adxm_usrvsync_busy = 0;
static volatile int adxm_fs_busy = 0;
static volatile int adxm_mwidle_busy = 0;
static volatile int adxm_usridle_busy = 0;
static volatile int adxm_vsync_waiting = 0;
static long long adxm_safe_loop_count = 0;
static long long adxm_usrvsync_count = 0;
static volatile long long adxm_vsync_count = 0;
static volatile long long adxm_fs_count = 0;
static volatile long long adxm_mwidle_count = 0;
static long long adxm_usridle_count = 0;
static long long adxm_vint_cnt = 0;
static volatile int adxm_safe_thid = 0;
static volatile int adxm_usrvsync_thid = 0;
static volatile int adxm_vsync_thid = 0;
static volatile int adxm_fs_thid = 0;
static volatile int adxm_main_thid = 0;
static volatile int adxm_mwidle_thid = 0;
static volatile int adxm_usridle_thid = 0;
static volatile long long adxm_safe_exit_request = 0;
static volatile long long adxm_safe_exited = 0;
static volatile long long adxm_usrvsync_exit_request = 0;
static volatile long long adxm_usrvsync_exited = 0;
static volatile long long adxm_vsync_exit_request = 0;
static volatile long long adxm_vsync_exited = 0;
static volatile long long adxm_fs_exit_request = 0;
static volatile long long adxm_fs_exited = 0;
static volatile long long adxm_mwidle_exit_request = 0;
static volatile long long adxm_mwidle_exited = 0;
static volatile long long adxm_usridle_exit_request = 0;
static volatile long long adxm_usridle_exited = 0;
static int adxps2_server_busy = 0;
static volatile int adxps2_exec_vint = 0;
static int (*adxm_old_cbf)(int arg) = 0;
static unsigned short adxm_fs_bgcolor = 0;
static volatile int adxm_mwidle_slept = 0;
static char adxm_safe_stack[2048] __attribute__((aligned(16))) = {0};
static char adxm_usrvsync_stack[4096] __attribute__((aligned(16))) = {0};
static char adxm_vsync_stack[4096] __attribute__((aligned(16))) = {0};
static char adxm_fs_stack[4096] __attribute__((aligned(16))) = {0};
static char adxm_mwidle_stack[8192] __attribute__((aligned(16))) = {0};
static char adxm_usridle_stack[8192] __attribute__((aligned(16))) = {0};
static int adxm_lock_saved_prio = 0;
static int adxm_lock_thid = 0;
static int adxm_main_init_prio = 0;
static AdxmCallback adxm_vsync_frame_cb;
static AdxmCallback adxm_mwidle_sleep_cb;

void adxm_ShutdownMwIdleThrd(void);
void adxm_ShutdownVsyncThrd(void);
void adxm_ShutdownFsThrd(void);
void adxm_ShutdownSafeThrd(void);

/* A check whose report is not compiled in. */
#define ADXM_CHECK_THID(id) if ((id) < 0) { }

void _adxm_lock(void *obj)
{
    int thid;

    if (adxm_lock_level == 0) {
        thid = GetThreadId();
        adxm_lock_saved_prio = ChangeThreadPriority(thid, adxm_tprm.lockPrio);
        adxm_lock_thid = thid;
        adxm_ResumeThread(adxm_safe_thid);
        ADXM_CHECK_THID(adxm_safe_thid);
    }
    adxm_lock_level++;
}

void _adxm_unlock(void *obj)
{
    if (--adxm_lock_level == 0) {
        adxm_SuspendThread(adxm_safe_thid);
        ADXM_CHECK_THID(adxm_safe_thid);
        ChangeThreadPriority(GetThreadId(), adxm_lock_saved_prio);
    }
    if (adxm_lock_level < 0) {
        adxm_lock_level = 0;
    }
}

/* Runs a thread, raised to the lock's priority, until it comes to the end of a server pass and takes the request. */
void adxm_goto_svr_border(int thid, int priority)
{
    int i;

    if (thid == 0) {
        return;
    }
    adxm_border_request = 1;
    ChangeThreadPriority(thid, adxm_tprm.lockPrio);
    for (i = 0; ; i++) {
        adxm_WakeupThread(thid);
        adxm_ResumeThread(thid);
        if (adxm_border_request == 0) {
            break;
        }
        if (i > ADXM_MAX_BORDER_WAIT - 1) {
            SVM_CallErr1("1060102: Internal Error: adxm_goto_svr_border");
            break;
        }
    }
    ChangeThreadPriority(thid, priority);
}

void adxm_goto_mwidle_border(void *obj)
{
    adxm_goto_svr_border(adxm_mwidle_thid, adxm_tprm.mwIdlePrio);
}

void adxm_goto_usridle_border(void *obj)
{
    adxm_goto_svr_border(adxm_usridle_thid, adxm_tprm.usrIdlePrio);
}

/* The safe thread only counts. */
void adxm_safe_trap(void)
{
    adxm_safe_loop_count += 1;
}

void adxm_safe_proc(void *arg)
{
    while (adxm_safe_exit_request == 0) {
        adxm_safe_trap();
    }
    adxm_safe_exited = 1;
    ExitDeleteThread();
}

#define ADXM_SET_BUSY(flag) do { (flag) = 1; } while (0)

void adxm_usrvsync_proc(void *arg)
{
    while (adxm_usrvsync_exit_request == 0) {
        adxm_usrvsync_count++;
        ADXM_SET_BUSY(adxm_usrvsync_busy);
        SVM_ExecSvrUsrVsync();
        adxm_usrvsync_busy = 0;
        adxm_SleepThread();
    }
    adxm_usrvsync_exited = 1;
    ExitDeleteThread();
}

/* Starts a frame: the idle threads stop where they are until the main thread waits for the next V-sync. */
void adxm_vsync_proc(void *arg)
{
    while (adxm_vsync_exit_request == 0) {
        adxm_vsync_count++;
        adxm_SuspendThread(adxm_mwidle_thid);
        if (adxm_mwidle_slept == 0) {
            adxm_call_mwidle_sleep_cb();
        }
        adxm_mwidle_slept = 0;
        if (adxm_IsSetupThrdEx() == 1) {
            adxm_SuspendThread(adxm_usridle_thid);
        }
        ADXPS2_WakeupMainThrd();
        adxm_vsync_busy = 1;
        SVM_ExecSvrVsync();
        adxm_vsync_busy = 0;
        adxm_SleepThread();
    }
    adxm_vsync_exited = 1;
    ExitDeleteThread();
}

void adxm_fs_proc(void *arg)
{
    while (adxm_fs_exit_request == 0) {
        adxm_fs_count++;
        adxm_fs_busy = 1;
        if (adxm_fs_bgcolor != 0) {
            *GS_BGCOLOR = adxm_fs_bgcolor;
        }
        SVM_ExecSvrFs();
        if (adxm_fs_bgcolor != 0) {
            *GS_BGCOLOR = 0;
        }
        adxm_fs_busy = 0;
        adxm_SleepThread();
    }
    adxm_fs_exited = 1;
    ExitDeleteThread();
}

/* Runs its servers over and over while one of them has work, then lets the caller's idle thread run. */
void adxm_mwidle_thrd(void *arg)
{
    int busy;

    while (adxm_mwidle_exit_request == 0) {
        adxm_mwidle_count++;
        adxm_mwidle_busy = 1;
        busy = SVM_ExecSvrMwIdle();
        adxm_mwidle_busy = 0;
        if (adxm_border_request == 1) {
            adxm_border_request = 0;
            adxm_SleepThread();
        }
        if (busy == 0) {
            if (adxm_IsSetupThrdEx() == 1) {
                if (adxm_ResumeThread(adxm_usridle_thid) == adxm_usridle_thid) {
                    adxm_WakeupThread(adxm_usridle_thid);
                }
            }
            if (adxm_border_request != 1) {
                adxm_call_mwidle_sleep_cb();
                adxm_mwidle_slept = 1;
            }
            adxm_SleepThread();
        }
    }
    adxm_mwidle_exited = 1;
    ExitDeleteThread();
}

void adxm_usridle_thrd(void *arg)
{
    int busy;

    while (adxm_usridle_exit_request == 0) {
        adxm_usridle_count++;
        ADXM_SET_BUSY(adxm_usridle_busy);
        busy = SVM_ExecSvrUsrIdle();
        adxm_usridle_busy = 0;
        if (adxm_border_request == 1) {
            adxm_border_request = 0;
            adxm_SleepThread();
        }
        if (busy == 0) {
            adxm_SleepThread();
        }
    }
    adxm_usridle_exited = 1;
    ExitDeleteThread();
}

void adxm_iWakeupThread(int thid)
{
    struct ThreadParam status;

    if (thid != 0) {
        iReferThreadStatus(thid, &status);
        if (status.status == THREAD_WAITING || status.status == THREAD_WAIT_SUSPENDED) {
            iWakeupThread(thid);
        }
    }
}

void adxm_WakeupThread(int thid)
{
    struct ThreadParam status;

    if (thid != 0) {
        ReferThreadStatus(thid, &status);
        if (status.status == THREAD_WAITING || status.status == THREAD_WAIT_SUSPENDED) {
            WakeupThread(thid);
        }
    }
}

void adxm_SleepThread(void)
{
    SleepThread();
}

int adxm_ResumeThread(int thid)
{
    struct ThreadParam status;
    int result = 0;

    if (thid != 0) {
        ReferThreadStatus(thid, &status);
        if (status.status == THREAD_SUSPENDED || status.status == THREAD_WAIT_SUSPENDED) {
            result = ResumeThread(thid);
        }
    }
    return result;
}

int adxm_SuspendThread(int thid)
{
    struct ThreadParam status;
    int result = 0;

    if (thid != 0) {
        ReferThreadStatus(thid, &status);
        if (status.status != THREAD_SUSPENDED && status.status != THREAD_WAIT_SUSPENDED) {
            result = SuspendThread(thid);
        }
    }
    return result;
}

void adxm_SetupSafeThrd(void)
{
    struct ThreadParam param;

    param.entry = adxm_safe_proc;
    param.stack = adxm_safe_stack;
    param.stackSize = sizeof(adxm_safe_stack);
    param.initPriority = adxm_main_init_prio;
    param.gpReg = _gp;
    adxm_safe_thid = CreateThread(&param);
    ADXM_CHECK_THID(adxm_safe_thid);
    _StartThread(adxm_safe_thid, 0);
    if (adxm_safe_thid != 0) {
        adxm_SuspendThread(adxm_safe_thid);
        ADXM_CHECK_THID(adxm_safe_thid);
    }
    ChangeThreadPriority(adxm_safe_thid, adxm_tprm.safePrio);
}

void adxm_create_usrvsync_thrd(void *stack, int stackSize)
{
    struct ThreadParam param;

    param.entry = adxm_usrvsync_proc;
    if (stack == 0) {
        param.stack = adxm_usrvsync_stack;
        param.stackSize = sizeof(adxm_usrvsync_stack);
    } else {
        param.stack = stack;
        param.stackSize = stackSize;
        ADXMSG_PrintErr("ADXM: UsrVsyncThread Stack pointer = 0x%08x, size = %d\r\n", stack, stackSize);
    }
    param.initPriority = adxm_main_init_prio;
    param.gpReg = _gp;
    adxm_usrvsync_thid = CreateThread(&param);
    ADXM_CHECK_THID(adxm_usrvsync_thid);
    _StartThread(adxm_usrvsync_thid, 0);
    ChangeThreadPriority(adxm_usrvsync_thid, adxm_tprm.usrVsyncPrio);
}

void adxm_SetupVsyncThrd(void)
{
    struct ThreadParam param;

    param.entry = adxm_vsync_proc;
    param.stack = adxm_vsync_stack;
    param.stackSize = sizeof(adxm_vsync_stack);
    param.initPriority = adxm_main_init_prio;
    param.gpReg = _gp;
    adxm_vsync_thid = CreateThread(&param);
    ADXM_CHECK_THID(adxm_vsync_thid);
    _StartThread(adxm_vsync_thid, 0);
    ChangeThreadPriority(adxm_vsync_thid, adxm_tprm.vsyncPrio);
}

void adxm_SetupFsThrd(void)
{
    struct ThreadParam param;

    param.entry = adxm_fs_proc;
    param.stack = adxm_fs_stack;
    param.stackSize = sizeof(adxm_fs_stack);
    param.initPriority = adxm_main_init_prio;
    param.gpReg = _gp;
    adxm_fs_thid = CreateThread(&param);
    ADXM_CHECK_THID(adxm_fs_thid);
    _StartThread(adxm_fs_thid, 0);
    ChangeThreadPriority(adxm_fs_thid, adxm_tprm.fsPrio);
}

void adxm_SetupMwIdleThrd(void)
{
    struct ThreadParam param;

    param.entry = adxm_mwidle_thrd;
    param.stack = adxm_mwidle_stack;
    param.stackSize = sizeof(adxm_mwidle_stack);
    param.initPriority = adxm_main_init_prio;
    param.gpReg = _gp;
    adxm_mwidle_thid = CreateThread(&param);
    ADXM_CHECK_THID(adxm_mwidle_thid);
    _StartThread(adxm_mwidle_thid, 0);
    ChangeThreadPriority(adxm_mwidle_thid, adxm_tprm.mwIdlePrio);
    adxm_SuspendThread(adxm_mwidle_thid);
    ADXM_CHECK_THID(adxm_mwidle_thid);
}

void adxm_create_usridle_thrd(void *stack, int stackSize)
{
    struct ThreadParam param;

    param.entry = adxm_usridle_thrd;
    if (stack == 0) {
        param.stack = adxm_usridle_stack;
        param.stackSize = sizeof(adxm_usridle_stack);
    } else {
        param.stack = stack;
        param.stackSize = stackSize;
        ADXMSG_PrintErr("ADXM: UsrIdleThread Stack pointer = 0x%08x, size = %d\r\n", stack, stackSize);
    }
    param.initPriority = adxm_main_init_prio;
    param.gpReg = _gp;
    adxm_usridle_thid = CreateThread(&param);
    ADXM_CHECK_THID(adxm_usridle_thid);
    _StartThread(adxm_usridle_thid, 0);
    ChangeThreadPriority(adxm_usridle_thid, adxm_tprm.usrIdlePrio);
    adxm_SuspendThread(adxm_usridle_thid);
    ADXM_CHECK_THID(adxm_mwidle_thid);  /* the original checks this one */
}

/* Whether the threads were set up by ADXM_SetupThrdEx, with an idle thread for the application besides the library's. The game uses
 * ADXM_SetupThrd, so here it is 0. */
int adxm_IsSetupThrdEx(void)
{
    return adxm_usridle_mode;
}

void ADXM_ExecSvrUsrVsync(void)
{
    SVM_ExecSvrUsrVsync();
}

void ADXM_ExecSvrVsync(void)
{
    SVM_ExecSvrVsync();
}

void ADXM_ExecSvrFs(void)
{
    SVM_ExecSvrFs();
}

void ADXM_ExecSvrMain(void)
{
    SVM_ExecSvrMain();
}

void ADXM_ExecSvrMwIdle(void)
{
    SVM_ExecSvrMwIdle();
}

void ADXM_ExecSvrUsrIdle(void)
{
    SVM_ExecSvrUsrIdle();
}

int ADXM_ExecSvrAll(void)
{
    SVM_ExecSvrUsrVsync();
    SVM_ExecSvrVsync();
    SVM_ExecSvrMain();
    SVM_ExecSvrMwIdle();
    SVM_ExecSvrUsrIdle();
    return 0;
}

int ADXM_IsSetupThrd(void)
{
    return adxm_setup_count != 0;
}

void ADXM_SetCbErr(SvmErrFunc func, void *obj)
{
    SVM_SetCbErr(func, obj);
}

void ADXM_SetupThrd(AdxmThreadPrm *tprm)
{
    struct ThreadParam param;

    adxps2_build;
    adxm_vsync_waiting = 0;
    if (adxm_setup_count == 0) {
        SVM_Init();
        SVM_SetCbLock(_adxm_lock, 0);
        SVM_SetCbUnlock(_adxm_unlock, 0);
        adxm_vsync_frame_cb.func = 0;
        adxm_vsync_frame_cb.obj = 0;
        adxm_mwidle_sleep_cb.func = 0;
        adxm_mwidle_sleep_cb.obj = 0;
        if (tprm == 0) {
            adxm_tprm.mainPrio = ADXPS2_PRIO_MAIN;
            adxm_tprm.lockPrio = ADXPS2_PRIO_LOCK;
            adxm_tprm.safePrio = ADXPS2_PRIO_SAFE;
            adxm_tprm.vsyncPrio = ADXPS2_PRIO_VSYNC;
            adxm_tprm.fsPrio = ADXPS2_PRIO_FS;
            adxm_tprm.mwIdlePrio = ADXPS2_PRIO_MWIDLE;
        } else {
            adxm_tprm.mainPrio = tprm->mainPrio;
            adxm_tprm.lockPrio = tprm->lockPrio;
            adxm_tprm.safePrio = tprm->safePrio;
            adxm_tprm.vsyncPrio = tprm->vsyncPrio;
            adxm_tprm.fsPrio = tprm->fsPrio;
            adxm_tprm.mwIdlePrio = tprm->mwIdlePrio;
        }
        adxm_main_thid = GetThreadId();
        ReferThreadStatus(adxm_main_thid, &param);
        adxm_main_init_prio = param.currentPriority;
        adxm_SetupSafeThrd();
        adxm_SetupVsyncThrd();
        adxm_SetupFsThrd();
        adxm_SetupMwIdleThrd();
        ChangeThreadPriority(adxm_main_thid, adxm_tprm.mainPrio);
        SVM_SetCbBdr(SVM_SVTYPE_MWIDLE, adxm_goto_mwidle_border, 0);
    }
    adxm_setup_count++;
}

void adxm_ShutdownPreProcedure(void)
{
    adxm_safe_exit_request = 1;
    adxm_usrvsync_exit_request = 1;
    adxm_vsync_exit_request = 1;
    adxm_fs_exit_request = 1;
    adxm_mwidle_exit_request = 1;

    adxm_usridle_exit_request = 1;
}

void ADXM_ShutdownThrd(void)
{
    if (--adxm_setup_count == 0) {
        adxm_ShutdownPreProcedure();
        adxm_ShutdownMwIdleThrd();
        adxm_ShutdownFsThrd();
        adxm_ShutdownVsyncThrd();
        adxm_ShutdownSafeThrd();
        ChangeThreadPriority(adxm_main_thid, adxm_main_init_prio);
        SVM_SetCbLock(0, 0);
        SVM_SetCbUnlock(0, 0);
        SVM_Finish();
    }
}

void adxm_delete_usridle_thrd(void)
{
    while (adxm_usridle_exited == 0) {
        adxm_usridle_exit_request = 1;
        ChangeThreadPriority(adxm_usridle_thid, ADXPS2_PRIO_LOCK);
        WakeupThread(adxm_usridle_thid);
        adxm_ResumeThread(adxm_usridle_thid);
    }
    adxm_usridle_exited = 0;
    adxm_usridle_exit_request = 0;
    adxm_usridle_thid = 0;
}

void adxm_ShutdownMwIdleThrd(void)
{
    while (adxm_mwidle_exited == 0) {
        adxm_mwidle_exit_request = 1;
        ChangeThreadPriority(adxm_mwidle_thid, ADXPS2_PRIO_LOCK);
        WakeupThread(adxm_mwidle_thid);
        adxm_ResumeThread(adxm_mwidle_thid);
    }
    adxm_mwidle_exited = 0;
    adxm_mwidle_exit_request = 0;
    adxm_mwidle_thid = 0;
}

void adxm_ShutdownVsyncThrd(void)
{
    while (adxm_vsync_exited == 0) {
        adxm_vsync_exit_request = 1;
        ChangeThreadPriority(adxm_vsync_thid, ADXPS2_PRIO_LOCK);
        WakeupThread(adxm_vsync_thid);
        adxm_ResumeThread(adxm_vsync_thid);
    }
    adxm_vsync_exited = 0;
    adxm_vsync_exit_request = 0;
    adxm_vsync_thid = 0;
}

void adxm_ShutdownFsThrd(void)
{
    while (adxm_fs_exited == 0) {
        adxm_fs_exit_request = 1;
        ChangeThreadPriority(adxm_fs_thid, ADXPS2_PRIO_LOCK);
        WakeupThread(adxm_fs_thid);
        adxm_ResumeThread(adxm_fs_thid);
    }
    adxm_fs_exited = 0;
    adxm_fs_exit_request = 0;
    adxm_fs_thid = 0;
}

void adxm_delete_usrvsync_thrd(void)
{
    while (adxm_usrvsync_exited == 0) {
        adxm_usrvsync_exit_request = 1;
        ChangeThreadPriority(adxm_usrvsync_thid, ADXPS2_PRIO_LOCK);
        WakeupThread(adxm_usrvsync_thid);
        adxm_ResumeThread(adxm_usrvsync_thid);
    }
    adxm_usrvsync_exited = 0;
    adxm_usrvsync_exit_request = 0;
    adxm_usrvsync_thid = 0;
}

void adxm_ShutdownSafeThrd(void)
{
    while (adxm_safe_exited == 0) {
        adxm_safe_exit_request = 1;
        ChangeThreadPriority(adxm_safe_thid, ADXPS2_PRIO_LOCK);
        WakeupThread(adxm_safe_thid);
        adxm_ResumeThread(adxm_safe_thid);
    }
    adxm_safe_exited = 0;
    adxm_safe_exit_request = 0;
    adxm_safe_thid = 0;
}

void ADXM_Lock(void)
{
    SVM_Lock();
}

void ADXM_Unlock(void)
{
    SVM_Unlock();
}

int ADXM_GetLockLevel(void)
{
    return adxm_lock_level;
}

int ADXPS2_ExecVint(int arg)
{
    adxt_vsync_cnt += 1;

    if (adxps2_exec_vint == 0) {
        adxps2_exec_vint = 1;
        if (adxm_setup_count > 0) {
            if (adxm_vsync_busy != 1) {
                adxm_iWakeupThread(adxm_vsync_thid);
            }
            if (adxm_fs_busy != 1) {
                adxm_iWakeupThread(adxm_fs_thid);
            }
            if (adxm_IsSetupThrdEx() == 1 && adxm_usrvsync_busy != 1) {
                adxm_iWakeupThread(adxm_usrvsync_thid);
            }
            adxm_vint_cnt += 1;
        }
        SVM_ExecSvrVint();
        adxps2_exec_vint = 0;
    }
    if (adxm_old_cbf != 0) {
        return adxm_old_cbf(arg);
    }
    return 0;
}

int ADXM_ExecVint(int arg)
{
    return ADXPS2_ExecVint(arg);
}

void ADXM_ExecMain(void)
{
    SVM_ExecSvrMain();
}

void ADXPS2_ResumeIdleThrd(void)
{
    if (adxm_ResumeThread(adxm_mwidle_thid) == adxm_mwidle_thid) {
        adxm_WakeupThread(adxm_mwidle_thid);
    }
    if (adxm_IsSetupThrdEx() == 1 && adxm_ResumeThread(adxm_usridle_thid) == adxm_usridle_thid) {
        adxm_WakeupThread(adxm_usridle_thid);
    }
}

void ADXPS2_WakeupMainThrd(void)
{
    struct ThreadParam info;

    if (adxm_vsync_waiting == 1) {
        ReferThreadStatus(adxm_main_thid, &info);
        if (info.status == THREAD_WAITING || info.status == THREAD_WAIT_SUSPENDED) {
            if (WakeupThread(adxm_main_thid) == adxm_main_thid) {
                adxm_vsync_waiting = 0;
            }
        }
    }
}

void ADXPS2_SleepMainThrd(void)
{
    adxm_vsync_waiting = 1;

    adxm_SleepThread();
}

void ADXM_ExecVsyncFrame(void)
{
    SVM_ExecVsyncBegin();
    ADXPS2_ResumeIdleThrd();
    adxm_call_vsync_frame_cb();
    ADXPS2_SleepMainThrd();
    SVM_ExecVsyncEnd();
}

void ADXPS2_WaitVsync(void)
{
    ADXM_ExecVsyncFrame();
}

int ADXPS2_ExecServerEx(void)
{
    if (adxps2_server_busy == 0) {
        adxps2_server_busy = 1;
        ADXT_ExecServer();
        ADXT_ExecFsSvr();
        adxps2_server_busy = 0;
    }
    return 0;
}

void ADXPS2_SetupThrd(Adxps2ThreadPrm *prm)
{
    AdxmThreadPrm tprm;
    AdxmThreadPrm *tprmp;

    if (prm != 0) {
        tprm.mainPrio = prm->mainPrio;
        tprm.lockPrio = prm->lockPrio;
        tprm.safePrio = prm->safePrio;
        tprm.vsyncPrio = prm->vsyncPrio;
        tprm.fsPrio = tprm.vsyncPrio + 1;
        tprm.mwIdlePrio = ADXPS2_PRIO_MWIDLE;
        tprmp = &tprm;
    } else {
        tprmp = 0;
    }
    ADXM_SetupThrd(tprmp);
}

void ADXPS2_ShutdownThrd(void)
{
    ADXM_ShutdownThrd();
}

void ADXPS2_ExecServerLocked(void)
{
    ADXM_Lock();
    if (adxps2_server_busy == 0) {
        adxps2_server_busy = 1;
        ADXM_Unlock();
        ADXT_ExecServer();
        ADXT_ExecFsSvr();
        adxps2_server_busy = 0;
    } else {
        ADXM_Unlock();
    }
}

void ADXPS2_Lock(void)
{
    SVM_Lock();
}

void ADXPS2_Unlock(void)
{
    SVM_Unlock();
}

void ADXM_SetupThrdEx(AdxmThreadPrmEx *tprm)
{
    struct ThreadParam param;

    adxps2_build;
    if (adxm_setup_count == 0) {
        SVM_Init();
        SVM_SetCbLock(_adxm_lock, 0);
        SVM_SetCbUnlock(_adxm_unlock, 0);
        if (tprm == 0) {
            adxm_tprm.mainPrio = ADXPS2_PRIO_MAIN;
            adxm_tprm.lockPrio = ADXPS2_PRIO_LOCK;
            adxm_tprm.safePrio = ADXPS2_PRIO_SAFE;
            adxm_tprm.usrVsyncPrio = ADXPS2_PRIO_USRVSYNC;
            adxm_tprm.vsyncPrio = ADXPS2_PRIO_VSYNC;
            adxm_tprm.fsPrio = ADXPS2_PRIO_FS;
            adxm_tprm.mwIdlePrio = ADXPS2_PRIO_MWIDLE;
            adxm_tprm.usrIdlePrio = ADXPS2_PRIO_USRIDLE;
            adxm_tprm.usrVsyncStack = 0;
            adxm_tprm.usrVsyncStackSize = 0;
            adxm_tprm.usrIdleStack = 0;
            adxm_tprm.usrIdleStackSize = 0;
        } else {
            adxm_tprm.mainPrio = tprm->mainPrio;
            adxm_tprm.lockPrio = tprm->lockPrio;
            adxm_tprm.safePrio = tprm->safePrio;
            adxm_tprm.usrVsyncPrio = tprm->usrVsyncPrio;
            adxm_tprm.vsyncPrio = tprm->vsyncPrio;
            adxm_tprm.fsPrio = tprm->fsPrio;
            adxm_tprm.mwIdlePrio = tprm->mwIdlePrio;
            adxm_tprm.usrIdlePrio = tprm->usrIdlePrio;
            adxm_tprm.usrVsyncStack = tprm->usrVsyncStack;
            adxm_tprm.usrVsyncStackSize = tprm->usrVsyncStackSize;
            adxm_tprm.usrIdleStack = tprm->usrIdleStack;
            adxm_tprm.usrIdleStackSize = tprm->usrIdleStackSize;
        }
        adxm_main_thid = GetThreadId();
        ReferThreadStatus(adxm_main_thid, &param);
        adxm_main_init_prio = param.currentPriority;
        adxm_SetupSafeThrd();
        adxm_create_usrvsync_thrd(adxm_tprm.usrVsyncStack, adxm_tprm.usrVsyncStackSize);
        adxm_SetupVsyncThrd();
        adxm_SetupFsThrd();
        adxm_SetupMwIdleThrd();
        adxm_create_usridle_thrd(adxm_tprm.usrIdleStack, adxm_tprm.usrIdleStackSize);
        ChangeThreadPriority(adxm_main_thid, adxm_tprm.mainPrio);
        SVM_SetCbBdr(SVM_SVTYPE_MWIDLE, adxm_goto_mwidle_border, 0);
        SVM_SetCbBdr(SVM_SVTYPE_USRIDLE, adxm_goto_usridle_border, 0);
        adxm_usridle_mode = 1;
    }
    adxm_setup_count++;
}

void ADXM_ShutdownThrdEx(void)
{
    if (--adxm_setup_count == 0) {
        adxm_ShutdownPreProcedure();
        adxm_delete_usridle_thrd();
        adxm_ShutdownMwIdleThrd();
        adxm_ShutdownFsThrd();
        adxm_ShutdownVsyncThrd();
        adxm_delete_usrvsync_thrd();
        adxm_ShutdownSafeThrd();
        ChangeThreadPriority(adxm_main_thid, adxm_main_init_prio);
        SVM_SetCbLock(0, 0);
        SVM_SetCbUnlock(0, 0);
        adxm_usridle_mode = 0;
        SVM_Finish();
    }
}

void ADXM_SetCbUsrVsync(SvmSvrFunc func, void *obj)
{
    SVM_SetCbSvrId(SVM_SVTYPE_USRVSYNC, 0, func, obj);
}

void ADXM_SetCbUsrIdle(SvmSvrFunc func, void *obj)
{
    SVM_SetCbSvrId(SVM_SVTYPE_USRIDLE, 0, func, obj);
}

void ADXM_GotoUsrIdleBdr(void)
{
    SVM_GotoSvrBorder(SVM_SVTYPE_USRIDLE);
}

void ADXM_SetCbVsyncFrame(void (*vsync_func)(void *), void *vsync_obj, void (*sleep_func)(void *), void *sleep_obj)
{
    adxm_vsync_frame_cb.func = vsync_func;
    adxm_vsync_frame_cb.obj = vsync_obj;
    adxm_mwidle_sleep_cb.func = sleep_func;
    adxm_mwidle_sleep_cb.obj = sleep_obj;
}

void adxm_call_vsync_frame_cb(void)
{
    if (adxm_vsync_frame_cb.func != 0) {
        adxm_vsync_frame_cb.func(adxm_vsync_frame_cb.obj);
    }
}

void adxm_call_mwidle_sleep_cb(void)
{
    if (adxm_mwidle_sleep_cb.func != 0) {
        adxm_mwidle_sleep_cb.func(adxm_mwidle_sleep_cb.obj);
    }
}
