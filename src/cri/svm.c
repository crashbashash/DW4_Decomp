/* CRI SVM (server manager): the critical section, error reporting and the server functions the CRI
 * libraries register per server type, which the host's threads run. The lock itself is a pair of
 * callbacks the host registers; the outermost lock records its type, and
 * the outermost unlock checks it. */
#include <string.h>
#include "dw4/cri/svm.h"
#include "dw4/newlib/newlib_stdio.h"

#define SVM_SVTYPE_NUM 8
#define SVM_SVR_NUM 6       /* server functions of one type */
#define SVM_BDR_NUM 8
#define SVM_ERRMSG_LEN 128
#define SVM_ITOA_DIGITS 32

/* What a lock is for; all are the same lock, the type only tells a wrong unlock. */
enum SvmLockType {
    SVM_LOCK_NONE = 0,
    SVM_LOCK = 1,
    SVM_LOCK_VAR = 2,
    SVM_LOCK_RSC = 3,
    SVM_LOCK_DEV = 4,
    SVM_LOCK_ETC = 5,
    SVM_LOCK_USR = 1000
};

typedef struct SvmSvr {
    SvmSvrFunc func;
    void *obj;
} SvmSvr;

typedef struct SvmCb {
    SvmFunc func;
    void *obj;
} SvmCb;

typedef struct SvmErrCb {
    SvmErrFunc func;
    void *obj;
} SvmErrCb;

static char *svm_build = "\nSVM/PS2EE Ver.1.54 Build:Oct  6 2004 11:47:19\n";
static volatile int svm_init_cnt = 0;
static volatile int svm_lock_level = 0;
static volatile int svm_lock_type = 0;
static int svm_exec_cnt[SVM_SVTYPE_NUM] = {0};
static int svm_svr_busy[SVM_SVTYPE_NUM] = {0};
static char svm_errmsg[SVM_ERRMSG_LEN] = "";
static char svm_itoa_work[SVM_ITOA_DIGITS];
static SvmSvr svm_svr[SVM_SVTYPE_NUM][SVM_SVR_NUM];
static SvmCb svm_bdr[SVM_BDR_NUM];     /* per server type, what waits for the end of its pass */
static SvmCb svm_cblock;
static SvmCb svm_cbunlock;
static SvmErrCb svm_cberr;
static SvmTasFunc svm_tas_func;
static SvmCb svm_cbvsync_begin;
static SvmCb svm_cbvsync_end;

void svm_reset_variable(void);

void svm_lock(int type)
{
    if (svm_cblock.func != 0) {
        svm_cblock.func(svm_cblock.obj);
        if (svm_lock_level == 0) {
            svm_lock_type = type;
        }
        svm_lock_level++;
    }
}

void svm_unlock(int type)
{
    if (svm_cbunlock.func != 0) {
        svm_lock_level--;
        if (svm_lock_level == 0) {
            if (svm_lock_type != type) {
                SVM_CallErr("2103102:SVM:svm_unlock:lock type miss match.(type org=%d, type now=%d)", svm_lock_type,
                            type);
            }
            svm_lock_type = SVM_LOCK_NONE;
        }
        svm_cbunlock.func(svm_cbunlock.obj);
    }
}

void SVM_Lock(void)
{
    svm_lock(SVM_LOCK);
}

void SVM_Unlock(void)
{
    svm_unlock(SVM_LOCK);
}

void SVM_LockVar(void)
{
    svm_lock(SVM_LOCK_VAR);
}

void SVM_LockSync(void)
{
    svm_lock(SVM_LOCK_RSC);
}

void SVM_LockDev(void)
{
    svm_lock(SVM_LOCK_DEV);
}

void SVM_LockThrd(void)
{
    svm_lock(SVM_LOCK_ETC);
}

void SVM_LockUsr(void)
{
    svm_lock(SVM_LOCK_USR);
}

void SVM_UnlockVar(void)
{
    svm_unlock(SVM_LOCK_VAR);
}

void SVM_UnlockSync(void)
{
    svm_unlock(SVM_LOCK_RSC);
}

void SVM_UnlockDev(void)
{
    svm_unlock(SVM_LOCK_DEV);
}

void SVM_UnlockThrd(void)
{
    svm_unlock(SVM_LOCK_ETC);
}

void SVM_UnlockUsr(void)
{
    svm_unlock(SVM_LOCK_USR);
}

int SVM_GetLockType(void)
{
    return svm_lock_type;
}

void SVM_CallErr(const char *format, ...)
{
    va_list args;

    memset(svm_errmsg, 0, sizeof(svm_errmsg));
    va_start(args, format);
    vsprintf(svm_errmsg, format, args);
    if (svm_cberr.func != 0) {
        svm_cberr.func(svm_cberr.obj, svm_errmsg);
    }
    va_end(args);
}

void SVM_CallErr1(const char *msg)
{
    strncpy(svm_errmsg, msg, sizeof(svm_errmsg) - 1);
    if (svm_cberr.func != 0) {
        svm_cberr.func(svm_cberr.obj, svm_errmsg);
    }
}

void SVM_CallErr2(const char *msg1, const char *msg2)
{
    strncpy(svm_errmsg, msg1, sizeof(svm_errmsg) - 1);
    strncat(svm_errmsg, msg2, sizeof(svm_errmsg) - 1);
    if (svm_cberr.func != 0) {
        svm_cberr.func(svm_cberr.obj, svm_errmsg);
    }
}

/* Meant to write value in decimal. A bug of the original, as in ADXERR_ItoA: the digits go to buf instead of
 * svm_itoa_work, which stays empty, so buf always ends up as an empty string. */
void SVM_ItoA(long value, char *buf, long size)
{
    long i;
    long len;

    for (i = 0; i < SVM_ITOA_DIGITS; i++) {
        buf[i] = value % 10;
        value /= 10;
        if (value == 0) {
            buf[i] = 0;
            break;
        }
    }
    len = strlen(svm_itoa_work);
    if (len >= size - 1) {
        len = size - 1;
    }
    for (i = 0; i < len; i++) {
        buf[i] = svm_itoa_work[len - 1 - i];
    }
    buf[i] = 0;
}

/* Meant to write both numbers with a space between them; SVM_ItoA gives empty strings. The size handed on for the second is no
 * help either: it is taken from the size of the pointer buf, 4, not from size. Nothing calls it. */
void SVM_ItoA2(long value1, long value2, char *buf, long size)
{
    char *end;

    SVM_ItoA(value1, buf, size);
    strncat(buf, " ", (int)size - strlen(buf) - 1);
    end = buf + strlen(buf);
    SVM_ItoA(value2, end, sizeof(buf) - strlen(buf));
}

/* Registers a server function in the first free slot of its type; returns the slot or -1. */
int SVM_SetCbSvr(int svtype, SvmSvrFunc func, void *obj)
{
    int id;

    SVM_Lock();
    for (id = 0; id < SVM_SVR_NUM; id++) {
        SvmSvr *svr = &svm_svr[svtype][id];

        if (svr->func == 0) {
            svr->func = func;
            svr->obj = obj;
            break;
        }
    }
    if (id == SVM_SVR_NUM) {
        SVM_CallErr1("1051001:SVM_SetCbSvr:too many server function");
    }
    SVM_Unlock();
    return id == SVM_SVR_NUM ? -1 : id;
}

void SVM_DelCbSvr(int svtype, unsigned int id)
{
    if (id >= SVM_SVR_NUM) {
        SVM_CallErr1("1051002:SVM_DelCbSvr:illegal id");
    }
    SVM_Lock();
    svm_svr[svtype][id].func = 0;
    svm_svr[svtype][id].obj = 0;
    SVM_Unlock();
}

void SVM_SetCbSvrId(int svtype, unsigned int id, SvmSvrFunc func, void *obj)
{
    SvmSvr *svr;

    if (id >= SVM_SVR_NUM) {
        SVM_CallErr1("1071201:SVM_SetCbSvrId:illegal id");
    }
    /* A bug of the original: the check of svtype tests id */
    if (svtype < 0 || (int)id >= SVM_SVTYPE_NUM) {
        SVM_CallErr1("1071202:SVM_SetCbSvrId:illegal svtype");
    }
    SVM_Lock();
    svr = &svm_svr[svtype][id];
    if (svr->func != 0) {
        SVM_CallErr1("2100801:SVM_SetCbSvrId:over write callback function.");
    }
    svr->func = func;
    svr->obj = obj;
    SVM_Unlock();
}

void SVM_SetCbBdr(int id, SvmFunc func, void *obj)
{
    SVM_Lock();
    svm_bdr[id].func = func;
    svm_bdr[id].obj = obj;
    SVM_Unlock();
}

void SVM_GotoSvrBorder(int id)
{
    if (svm_bdr[id].func != 0) {
        svm_bdr[id].func(svm_bdr[id].obj);
    }
}

void SVM_SetCbErr(SvmErrFunc func, void *obj)
{
    SVM_Lock();
    svm_cberr.func = func;
    svm_cberr.obj = obj;
    SVM_Unlock();
}

void SVM_SetCbLock(SvmFunc func, void *obj)
{
    svm_cblock.func = func;
    svm_cblock.obj = obj;
}

void SVM_SetCbUnlock(SvmFunc func, void *obj)
{
    svm_cbunlock.func = func;
    svm_cbunlock.obj = obj;
}

/* Runs every server function of a type, flagging the type busy around each; returns their results
 * or-ed together. */
int SVM_ExecSvrFunc(int svtype)
{
    SvmSvr *svr = svm_svr[svtype];
    int busy = 0;
    int id;

    for (id = 0; id < SVM_SVR_NUM; id++, svr++) {
        if (svr->func != 0) {
            svm_svr_busy[svtype] = 1;
            busy |= svr->func(svr->obj);
            svm_svr_busy[svtype] = 0;
        }
    }
    svm_exec_cnt[svtype]++;
    return busy;
}

int SVM_ExecSvrFuncId(int svtype, unsigned int id)
{
    SvmSvr *svr;
    int busy = 0;

    if (id >= SVM_SVR_NUM) {
        SVM_CallErr1("1071301:SVM_ExecSvrFuncId:illegal id");
    }
    /* A bug of the original: the check of svtype tests id */
    if (svtype < 0 || (int)id >= SVM_SVTYPE_NUM) {
        SVM_CallErr1("1071302:SVM_ExecSvrFuncId:illegal svtype");
    }
    svr = &svm_svr[svtype][id];
    if (svr->func != 0) {
        busy = svr->func(svr->obj);
    }
    return busy;
}

int SVM_ExecSvrVint(void)
{
    return SVM_ExecSvrFunc(SVM_SVTYPE_VINT);
}

int SVM_ExecSvrUsrVsync(void)
{
    return SVM_ExecSvrFunc(SVM_SVTYPE_USRVSYNC);
}

int SVM_ExecSvrVsync(void)
{
    return SVM_ExecSvrFunc(SVM_SVTYPE_VSYNC);
}

int SVM_ExecSvrVsync1(void)
{
    return SVM_ExecSvrFunc(SVM_SVTYPE_FSVSYNC);
}

int SVM_ExecSvrFs(void)
{
    return SVM_ExecSvrFunc(SVM_SVTYPE_FS);
}

int SVM_ExecSvrMain(void)
{
    return SVM_ExecSvrFunc(SVM_SVTYPE_MAIN);
}

int SVM_ExecSvrMwIdle(void)
{
    return SVM_ExecSvrFunc(SVM_SVTYPE_MWIDLE);
}

int SVM_ExecSvrUsrIdle(void)
{
    return SVM_ExecSvrFunc(SVM_SVTYPE_USRIDLE);
}

/* matching construct: the two variables; natural: 8 words differ */
int SVM_GetExecCount(int svtype)
{
    int ok = (unsigned int)svtype < SVM_SVTYPE_USRIDLE;  /* the original leaves that one out */
    int *cnt = &svm_exec_cnt[svtype];

    if (ok) {
        return *cnt;
    }
    return 0;
}

void svm_reset_variable(void)
{
    int *cnt;
    int i;

    memset(svm_svr_busy, 0, sizeof(svm_svr_busy));
    memset(&svm_cblock, 0, sizeof(svm_cblock));
    memset(&svm_cbunlock, 0, sizeof(svm_cbunlock));
    memset(&svm_cbvsync_begin, 0, sizeof(svm_cbvsync_begin));
    memset(&svm_cbvsync_end, 0, sizeof(svm_cbvsync_end));
    /* A bug of the original: the last two types are left out */
    cnt = svm_exec_cnt;
    for (i = SVM_SVTYPE_NUM - 3; i >= 0; i--) {
        *cnt++ = 0;
    }
    svm_tas_func = 0;
}

void SVM_Init(void)
{
    if (svm_init_cnt == 0) {
        svm_reset_variable();
    }
    svm_init_cnt++;
}

void SVM_Finish(void)
{
    svm_init_cnt--;
    if (svm_init_cnt == 0) {
        svm_reset_variable();
        memset(&svm_cberr, 0, sizeof(svm_cberr));
    }
}

/* Sets *flag to 1 and returns 1 if it was not 1 already, through the host's function when one is set. */
int SVM_TestAndSet(int *flag)
{
    int old;
    int got;

    if (svm_tas_func != 0) {
        got = svm_tas_func(flag);
    } else {
        SVM_Lock();
        old = *flag;
        *flag = 1;
        got = old != 1;
        SVM_Unlock();
    }
    return got;
}

int SVM_SetCbTestAndSet(SvmTasFunc func)
{
    if (svm_tas_func != 0) {
        return 0;
    }
    svm_tas_func = func;
    return 1;
}

/* A bug of the original: SVM_SetCbTestAndSet does nothing while a function is set. */
void SVM_DelCbTestAndSet(void)
{
    SVM_SetCbTestAndSet(0);
}

void SVM_SetCbVsyncBegin(SvmFunc func, void *obj)
{
    svm_cbvsync_begin.func = func;
    svm_cbvsync_begin.obj = obj;
}

void SVM_SetCbVsyncEnd(SvmFunc func, void *obj)
{
    svm_cbvsync_end.func = func;
    svm_cbvsync_end.obj = obj;
}

void SVM_ExecVsyncBegin(void)
{
    if (svm_cbvsync_begin.func != 0) {
        svm_cbvsync_begin.func(svm_cbvsync_begin.obj);
    }
}

void SVM_ExecVsyncEnd(void)
{
    if (svm_cbvsync_end.func != 0) {
        svm_cbvsync_end.func(svm_cbvsync_end.obj);
    }
}
