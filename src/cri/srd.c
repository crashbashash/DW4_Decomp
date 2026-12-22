/* CRI SRD (sector read): one read request at a time, for the disc or for a host file, carried out by the file-system
 * server, and host-file calls that can share its lock. DVCI and HTCI make the requests. */
#include <string.h>
#include "dw4/sony/libkernl.h"
#include "dw4/sony/libcdvd.h"
#include "dw4/sony/sifdev.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/cri_srd.h"

enum SrdDevType {
    SRD_DEVTYPE_DVD = 1,
    SRD_DEVTYPE_HST = 2
};

#define SRD_MAX_HST_WAIT 0x9000         /* polls before srd_wait_hst gives up */
#define SRD_MAX_SVR_WAIT 0x19640000     /* turns before SRD_WaitForExecServer does, about ten seconds */
#define SRD_MAX_LOCK_WAIT 1000
#define SRD_SCT_LEN 2048

/* The marks this file gives to SRD_SetHistory, by what it is about to do. */
enum {
    SRD_MARK_WAIT_HST = 0x1100,
    SRD_MARK_REQ_DVD = 0x1200,
    SRD_MARK_WAIT_DVD = 0x1300,
    SRD_MARK_DVD_ERROR = 0x1400,
    SRD_MARK_DVD_ERROR_UNLOCKED = 0x1500,
    SRD_MARK_DVD_BREAK = 0x1600,
    SRD_MARK_DVD_BREAK_SYNC = 0x1700,
    SRD_MARK_DVD_READ = 0x1800,
    SRD_MARK_DVD_READ_SYNC = 0x1900,
    SRD_MARK_HST_SEEK = 0x2000,
    SRD_MARK_HST_READ = 0x2100,
    SRD_MARK_HST_READ_STATUS = 0x2200,
    SRD_MARK_STATUS_DVD = 0x2300,
    SRD_MARK_STATUS_HST = 0x2400,
    SRD_MARK_DVD_SEEK = 0x9600
};

struct SrdObj {
    signed char used;        /* 0x00 */
    signed char devtype;     /* 0x01: SrdDevType */
    signed char stat;        /* 0x02: SrdStat */
    signed char mode;        /* 0x03: never read */
    int abort_request;       /* 0x04 */
    int lsn;                 /* 0x08 */
    int nsct;                /* 0x0c */
    void *buf;               /* 0x10 */
    sceCdRMode rmode;        /* 0x14 */
    void *host_buf;          /* 0x18 */
    int rsv;
    long long host_size;     /* 0x20: bytes */
    long long host_sector;   /* 0x28 */
    int fd;                  /* 0x30 */
    int error;               /* 0x34: a failed call's result, the drive's error, or -1 when a read does not start */
};

static SrdObj srd_obj = {0};
static char *volatile srd_build = "\nSRD/PS2EE Ver.2.22 Build:Oct  6 2004 11:47:44\n";
static int srd_enter_fg = 0;
static volatile int srd_dvd_exec_locked = 0;
static volatile int srd_hst_exec_locked = 0;
static volatile int srd_geterror_locked = 0;
static volatile int srd_geterror_call = 1;
static volatile unsigned int srd_wait_svr_cnt = 0;
static volatile int srd_debug_geterror = 0;
static volatile int srd_debug_rdbg_cnt = 0;
static volatile int srd_debug_rded_cnt = 0;
static volatile int srd_create_cnt = 0;
static int srd_destroy_cnt = 0;
static volatile int srd_history_pre = 0;
static volatile int srd_history = 0;
static int srd_filesystem64 = 0;
static int srd_host_lock = 0;
int srd_spindlctrl_sw = 0;
unsigned char srd_spindlctrl = 0;

void srd_sw_lock(void);
void srd_sw_unlock(void);

void srd_reset_obj(void)
{
    srd_build;
    memset(&srd_obj, 0, sizeof(srd_obj));
}

SrdObj *SRD_Create(void)
{
    SrdObj *srd = 0;

    SVM_LockVar();
    if (srd_obj.used == 0) {
        srd_reset_obj();
        srd_obj.used = 1;
        srd_obj.stat = SRD_STAT_STOP;
        srd_obj.mode = -1;
        srd_obj.abort_request = 0;
        srd_create_cnt++;
        srd = &srd_obj;
    }
    SVM_UnlockVar();
    return srd;
}

void SRD_Destroy(SrdObj *srd)
{
    SVM_LockVar();
    if (srd != &srd_obj) {
        scePrintf("SRD: SRD_Destroy, invalidate srd handle. hn=%0x, srd_obj=%08x\r\n", srd, &srd_obj);
    } else {
        if (srd->stat != SRD_STAT_STOP && srd->stat != SRD_STAT_COMPLETE && srd->stat != SRD_STAT_ERROR) {
            scePrintf("SRD: invalid SRD_Destroy.\r\n");
        }
        srd_reset_obj();
        srd_obj.used = 0;
        srd_destroy_cnt++;
    }
    SVM_UnlockVar();
}

int SRD_ReqRdDvd(SrdObj *srd, int lsn, int nsct, void *buf, sceCdRMode *mode)
{
    int queued = 0;
    int busy;

    SRD_SetHistory(SRD_MARK_REQ_DVD);
    busy = sceCdSync(SRD_CD_POLL);
    SRD_SetHistory(SRD_AFTER(SRD_MARK_REQ_DVD));
    if (busy == 1) {
        return 0;
    }
    SVM_LockVar();
    if (srd->stat == SRD_STAT_STOP || srd->stat == SRD_STAT_COMPLETE || srd->stat == SRD_STAT_ERROR) {
        srd->devtype = SRD_DEVTYPE_DVD;
        srd->stat = SRD_STAT_REQ;
        srd->lsn = lsn;
        srd->rmode = *mode;
        srd->nsct = nsct;
        srd->buf = buf;
        srd->abort_request = 0;
        queued = 1;
    }
    SVM_UnlockVar();
    return queued;
}

int SRD_ReqRdHst(SrdObj *srd, int fd, long long sector, long long size, void *buf)
{
    int queued = 0;

    SVM_LockVar();
    if (srd->stat == SRD_STAT_STOP || srd->stat == SRD_STAT_COMPLETE || srd->stat == SRD_STAT_ERROR) {
        srd->devtype = SRD_DEVTYPE_HST;
        srd->stat = SRD_STAT_REQ;
        queued = 1;
        srd->fd = fd;
        srd->host_buf = buf;
        srd->host_size = size;
        srd->host_sector = sector;
        srd->abort_request = 0;
    }
    SVM_UnlockVar();
    return queued;
}

char SRD_GetStat(SrdObj *srd)
{
    return srd->stat;
}

/* A short pause, 512 turns of an empty loop, between two looks at something that is busy. */
void srd_wait(void)
{
    int i;

    for (i = 0x3FFF; i > -1; i -= 32) {
    }
}

void srd_wait_dvd(SrdObj *srd)
{
    SRD_SetHistory(SRD_MARK_WAIT_DVD);
    sceCdSync(SRD_CD_WAIT);
    SRD_SetHistory(SRD_AFTER(SRD_MARK_WAIT_DVD));
}

void srd_wait_hst(SrdObj *srd)
{
    int busy = 1;
    int result;
    int ntry = 0;

    for (;;) {
        if (busy != 1) {
            return;
        }
        SRD_SetHistory(SRD_MARK_WAIT_HST);
        result = SRD_SceIoctl(srd->fd, SRD_IOCTL_EXECUTING, &busy);
        SRD_SetHistory(SRD_AFTER(SRD_MARK_WAIT_HST));
        if (result < 0) {
            srd->stat = SRD_STAT_ERROR;
            srd->error = result;
            return;
        }
        srd_wait();
        if (++ntry > SRD_MAX_HST_WAIT) {
            scePrintf("SRD: srd_wait_hst timeout.\r\n");
            return;
        }
    }
}

void SRD_WaitComplete(SrdObj *srd)
{
    short i;

    for (i = 0; i < SRD_MAX_LOCK_WAIT; i++) {
        SVM_Lock();
        if (srd_enter_fg == 1) {
            SVM_Unlock();
            srd_wait();
            continue;
        }
        srd_enter_fg = 1;
        SVM_Unlock();
        break;
    }
    if (srd->stat == SRD_STAT_READ) {
        if (srd_obj.devtype == SRD_DEVTYPE_DVD) {
            srd_wait_dvd(srd);
        }
        if (srd_obj.devtype == SRD_DEVTYPE_HST) {
            srd_wait_hst(srd);
        }
        if (srd->stat != SRD_STAT_ERROR) {
            srd->stat = SRD_STAT_COMPLETE;
            srd_debug_rded_cnt++;
        }
    }
    srd_enter_fg = 0;
}

void SRD_WaitCompleteVoid(void)
{
    SRD_WaitComplete(&srd_obj);
}

void SRD_Break(SrdObj *srd)
{
    SVM_LockVar();
    if (srd == 0) {
        scePrintf("SRD: SRD_Break handle is NULL\r\n");
    } else if (srd->abort_request == 1) {
        scePrintf("SRD: Already Break!\r\n");
    } else {
        srd->abort_request = 1;
    }
    SVM_UnlockVar();
}

/* Whether the drive reports an error for the running read. -1 is no answer. Why a wrong place is let
 * pass is not known. */
int srd_check_dvd_error(SrdObj *srd)
{
    int err;

    if (srd_geterror_call == 0) {
        return 0;
    }
    if (srd->stat != SRD_STAT_READ) {
        return 0;
    }
    srd_debug_geterror = 1;
    if (srd_geterror_locked == 1) {
        SVM_LockDev();
        SRD_SetHistory(SRD_MARK_DVD_ERROR);
        err = sceCdGetError();
        SRD_SetHistory(SRD_AFTER(SRD_MARK_DVD_ERROR));
        SVM_UnlockDev();
    } else {
        SRD_SetHistory(SRD_MARK_DVD_ERROR_UNLOCKED);
        err = sceCdGetError();
        SRD_SetHistory(SRD_AFTER(SRD_MARK_DVD_ERROR_UNLOCKED));
    }
    srd_debug_geterror = 0;
    if (err != 0 && err != -1) {
        if (err != SRD_CD_ERR_PLACE) {
            srd->error = err;
            scePrintf("SRD: Drive Error (sceCdGetError = 0x%x)\r\n", err);
            return 1;
        }
    }
    return 0;
}

void SRD_SetSpindlCtrl(unsigned char speed)
{
    srd_spindlctrl = speed;
}

void SRD_SetSpindlCtrlSw(int sw)
{
    srd_spindlctrl_sw = sw;
}

unsigned char SRD_GetSpindlCtrl(void)
{
    return srd_spindlctrl;
}

int SRD_GetSpindlCtrlSw(void)
{
    return srd_spindlctrl_sw;
}

/* The server step of a disc read: carries out a stop that was asked for, starts a request, and looks whether the running read
 * has ended. rmode is Sony's read mode; its spindle speed can be set for all reads. */
void srd_exec_dvd(SrdObj *srd)
{
    int busy;
    int failed;

    if (srd->abort_request == 1) {
        switch (srd->stat) {
        case SRD_STAT_READ:
            SRD_SetHistory(SRD_MARK_DVD_BREAK);
            busy = sceCdBreak();
            SRD_SetHistory(SRD_AFTER(SRD_MARK_DVD_BREAK));
            if (busy == 0)
                scePrintf("SRD: sceCdBreak is fail. %d\n", srd_debug_geterror);
            SRD_SetHistory(SRD_MARK_DVD_BREAK_SYNC);
            sceCdSync(SRD_CD_WAIT);
            SRD_SetHistory(SRD_AFTER(SRD_MARK_DVD_BREAK_SYNC));
            srd->stat = SRD_STAT_STOP;
            srd_debug_rded_cnt++;
            break;
        case SRD_STAT_REQ:
        case SRD_STAT_COMPLETE:
        case SRD_STAT_ERROR:
            srd->stat = SRD_STAT_STOP;
            break;
        case SRD_STAT_STOP:
            break;
        }
        srd->abort_request = 0;
    }
    if (srd->stat == SRD_STAT_REQ) {
        SRD_SetHistory(SRD_MARK_DVD_READ);
        if (srd_spindlctrl_sw == 1)
            srd->rmode.spindlctrl = srd_spindlctrl;
        busy = sceCdRead(srd->lsn, srd->nsct, srd->buf, &srd->rmode);
        SRD_SetHistory(SRD_AFTER(SRD_MARK_DVD_READ));
        if (busy == 1) {
            srd_debug_rdbg_cnt++;
            srd->stat = SRD_STAT_READ;
        } else {
            srd->stat = SRD_STAT_ERROR;
            srd->error = -1;
        }
    }
    if (srd->stat == SRD_STAT_READ) {
        SRD_SetHistory(SRD_MARK_DVD_READ_SYNC);
        busy = sceCdSync(SRD_CD_POLL);
        SRD_SetHistory(SRD_AFTER(SRD_MARK_DVD_READ_SYNC));
        failed = srd_check_dvd_error(srd);
        if (busy == 0) {
            srd->stat = (failed == 1) ? SRD_STAT_ERROR : SRD_STAT_COMPLETE;
            srd_debug_rded_cnt++;
        }
    }
}

/* The same for a file of the host. Sony's read returns at once, and an ioctl tells when it has ended. */
void srd_exec_hst(SrdObj *srd)
{
    long result;
    int busy;

    if (srd->abort_request == 1) {
        switch (srd->stat) {
        case SRD_STAT_READ:
            srd_wait_hst(srd);
            srd->stat = SRD_STAT_STOP;
            srd_debug_rded_cnt++;
            /* fall through */
        case SRD_STAT_REQ:
        case SRD_STAT_COMPLETE:
        case SRD_STAT_ERROR:
            srd->stat = SRD_STAT_STOP;
            break;
        case SRD_STAT_STOP:
            break;
        }
        srd->abort_request = 0;
    }
    if (srd->stat == SRD_STAT_REQ) {
        SRD_SetHistory(SRD_MARK_HST_SEEK);
        result = SRD_SceLseek(srd->fd, srd->host_sector * SRD_SCT_LEN, SCE_SEEK_SET);
        SRD_SetHistory(SRD_AFTER(SRD_MARK_HST_SEEK));
        if (result < 0) {
            srd->stat = SRD_STAT_ERROR;
            srd->error = (int)result;
        }
        SRD_SetHistory(SRD_MARK_HST_READ);
        result = SRD_SceRead(srd->fd, srd->host_buf, srd->host_size);
        SRD_SetHistory(SRD_AFTER(SRD_MARK_HST_READ));
        if (result >= 0) {
            srd->stat = SRD_STAT_READ;
            srd_debug_rdbg_cnt++;
        } else {
            srd->stat = SRD_STAT_ERROR;
            srd->error = (int)result;
        }
    }
    if (srd->stat == SRD_STAT_READ) {
        SRD_SetHistory(SRD_MARK_HST_READ_STATUS);
        if (SRD_SceIoctl(srd->fd, SRD_IOCTL_EXECUTING, &busy) < 0) {
            SRD_SetHistory(SRD_AFTER(SRD_MARK_HST_READ_STATUS));
            srd->stat = SRD_STAT_ERROR;
            srd->error = -1;
        } else {
            SRD_SetHistory(SRD_AFTER_ELSE(SRD_MARK_HST_READ_STATUS));
            if (busy == 0) {
                srd->stat = SRD_STAT_COMPLETE;
                srd_debug_rded_cnt++;
            }
        }
    }
}

int SRD_IsExecute(void)
{
    return srd_enter_fg;
}

void SRD_ExecServer(void)
{
    SrdObj *srd = &srd_obj;

    if (SVM_TestAndSet(&srd_enter_fg) == 0) {
        return;
    }
    if (srd->devtype == SRD_DEVTYPE_DVD) {
        if (srd_dvd_exec_locked == 1) {
            SVM_LockDev();
        }
        srd_exec_dvd(srd);
        if (srd_dvd_exec_locked == 1) {
            SVM_UnlockDev();
        }
    }
    if (srd->devtype == SRD_DEVTYPE_HST) {
        if (srd_hst_exec_locked == 1) {
            SVM_LockDev();
        }
        srd_exec_hst(srd);
        if (srd_hst_exec_locked == 1) {
            SVM_UnlockDev();
        }
    }
    srd_enter_fg = 0;
}

signed char SRD_GetDevTypeNow(void)
{
    return srd_obj.devtype;
}

int SRD_GetErrCode(void)
{
    return srd_obj.error;
}

void SRD_WaitForExecServer(void)
{
    srd_wait_svr_cnt = 0;
    while (srd_enter_fg == 1) {
        srd_wait_svr_cnt++;
        if (srd_wait_svr_cnt > SRD_MAX_SVR_WAIT) {
            scePrintf("SRD: SRD_WaitForExecServer timeout.(10sec)\n");
            break;
        }
    }
}

/* Four switches. Before one is changed, a server pass that runs is waited for, though not for ever (SRD_MAX_SVR_WAIT). The first three say
 * whether the device is locked (SVM_LockDev) during a call to it: for reads from the disc, for reads from the host, for asking the drive for
 * errors. The last says whether it is asked at all. */
void SRD_LockedForDvdExec(int sw)
{
    SRD_WaitForExecServer();
    srd_dvd_exec_locked = (signed char)sw;
}

void SRD_LockedForHstExec(int sw)
{
    SRD_WaitForExecServer();
    srd_hst_exec_locked = (char)sw;
}

void SRD_LockedForGetError(int sw)
{
    SRD_WaitForExecServer();
    srd_geterror_locked = (char)sw;
}

void SRD_CallForGetError(int sw)
{
    SRD_WaitForExecServer();
    srd_geterror_call = (char)sw;
}

void SRD_SetError(void)
{
    srd_obj.stat = SRD_STAT_ERROR;
}

int SRD_GetReadStatusDvd(void)
{
    int busy;

    SRD_SetHistory(SRD_MARK_STATUS_DVD);
    busy = sceCdSync(SRD_CD_POLL);
    SRD_SetHistory(SRD_AFTER(SRD_MARK_STATUS_DVD));
    return busy;
}

int SRD_GetReadStatusHost(void)
{
    int status;

    if (srd_obj.stat == SRD_STAT_READ) {
        SVM_Lock();
        SRD_SetHistory(SRD_MARK_STATUS_HST);
        if (SRD_SceIoctl(srd_obj.fd, SRD_IOCTL_EXECUTING, &status) < 0) {
            SRD_SetHistory(SRD_AFTER(SRD_MARK_STATUS_HST));
        } else {
            SRD_SetHistory(SRD_AFTER_ELSE(SRD_MARK_STATUS_HST));
            if (status != 0) {
                SVM_Unlock();
                return 1;
            }
        }
        SVM_Unlock();
    }
    return 0;
}

int SRD_GetReadStatus(void)
{
    if (srd_obj.devtype == SRD_DEVTYPE_DVD) {
        return SRD_GetReadStatusDvd() * 2;
    }
    if (srd_obj.devtype == SRD_DEVTYPE_HST) {
        return SRD_GetReadStatusHost();
    }
    return 0;
}

int SRD_DebugPrint(void)
{
    scePrintf("SRD: SRD Info.\n");
    scePrintf(" srd_enter_fg       = %d\n", srd_enter_fg);
    scePrintf(" srd_debug_geterror = %d\n", srd_debug_geterror);
    scePrintf(" srd_obj.stat       = %d\n", srd_obj.stat);
    if (srd_obj.devtype == SRD_DEVTYPE_DVD) {
        scePrintf(" srd_obj.devtype    = DVD\n");
    }
    if (srd_obj.devtype == SRD_DEVTYPE_HST) {
        scePrintf(" srd_obj.devtype    = HOST\n");
    }
    scePrintf(" Read Status(DVD=2/HST=1) = %d\n", SRD_GetReadStatus());
    return 0;
}

int SRD_GetReadEndCount(void)
{
    return srd_debug_rded_cnt;
}

int SRD_GetReadBeginCount(void)
{
    return srd_debug_rdbg_cnt;
}

/* Marks for the debug print, to see where a hang was: the last two are kept. Each call into Sony's libraries has a number of its
 * own, set before it, and one more after it. */
void SRD_SetHistory(int value)
{
    srd_history_pre = srd_history;
    srd_history = value;
}

int SRD_GetHistory(void)
{
    return srd_history;
}

void SRD_SetFilesystem64(int sw)
{
    srd_filesystem64 = sw;
    if (sw == 1) {
        scePrintf("SRD: 64bit Host filesystem.\r\n");
    }
}

int SRD_GetFilesystem64(void)
{
    return srd_filesystem64;
}

void SRD_SetLockHost(int sw)
{
    srd_hst_exec_locked = (char)sw;
    srd_host_lock = srd_hst_exec_locked;
    if (sw == 1) {
        scePrintf("SRD: Enable HostLock\r\n");
    }
}

int SRD_GetLockHost(void)
{
    return srd_host_lock;
}

void srd_sw_lock(void)
{
    if (srd_host_lock == 1) {
        SVM_LockDev();
    }
}

void srd_sw_unlock(void)
{
    if (srd_host_lock == 1) {
        SVM_UnlockDev();
    }
}

/* Moves the disc drive's head to a sector ahead of a read. Returns the drive's error, or 0: when the seek has begun, but also
 * when SRD is busy with another call and nothing was done. The two history values tell the debug print where SRD was last,
 * before and after Sony's call. */
int SRD_SetDvdSeekPos(int lsn)
{
    int ok;
    int err = 0;
    int result = SVM_TestAndSet(&srd_enter_fg);

    if (result != 0) {
        SRD_SetHistory(SRD_MARK_DVD_SEEK);
        ok = sceCdSeek(lsn);
        SRD_SetHistory(SRD_AFTER(SRD_MARK_DVD_SEEK));
        if (ok == 0) {
            err = sceCdGetError();
        }
        srd_enter_fg = 0;
        result = err;
    }
    return result;
}

/* The host-file calls, one at a time when the host lock is on. */
long long SRD_SceLseek(int fd, long long offset, int whence)
{
    long long result;

    srd_sw_lock();
    if (srd_filesystem64 == 1) {
        result = sceLseek64(fd, offset, whence);
        if (result < 0) {
            scePrintf("SRD: sceLseek64 error = %d\r\n", result);
        }
    } else {
        result = sceLseek(fd, offset, whence);
        if (result < 0) {
            scePrintf("SRD: sceLseek error = %d\r\n", result);
        }
    }
    srd_sw_unlock();
    return result;
}

int SRD_SceIoctl(int fd, int cmd, int *result)
{
    int error;

    srd_sw_lock();
    error = sceIoctl(fd, cmd, result);
    if (error < 0) {
        scePrintf("SRD: sceIoctl error = %d\r\n", error);
    }
    srd_sw_unlock();
    return error;
}

int SRD_SceOpen(const char *name, int flags)
{
    int result;

    srd_sw_lock();
    result = sceOpen(name, flags);
    if (result < 0) {
        scePrintf("SRD: sceOpen error = %d\r\n", result);
    }
    srd_sw_unlock();
    return result;
}

int SRD_SceClose(int fd)
{
    int result;

    srd_sw_lock();
    result = sceClose(fd);
    if (result < 0) {
        scePrintf("SRD: sceClose error = %d\r\n", result);
    }
    srd_sw_unlock();
    return result;
}

int SRD_SceRead(int fd, void *buf, int size)
{
    int result;

    srd_sw_lock();
    result = sceRead(fd, buf, size);
    if (result < 0) {
        scePrintf("SRD: sceRead error = %d\r\n", result);
    }
    srd_sw_unlock();
    return result;
}
