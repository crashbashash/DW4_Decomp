/* CRI SRD (sector read): the one read request at a time that the DVD and host file systems queue for the
 * file-system server, and the host-file calls it serialises; src/cri/srd.c. */
#ifndef DW4_CRI_CRI_SRD_H
#define DW4_CRI_CRI_SRD_H

#include "dw4/sony/libcdvd.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SrdObj SrdObj;

/* The one request: asked for, reading, and its end. */
enum SrdStat {
    SRD_STAT_STOP = 0,
    SRD_STAT_REQ = 1,
    SRD_STAT_READ = 2,
    SRD_STAT_COMPLETE = 3,
    SRD_STAT_ERROR = 9
};

/* The host-file ioctl (Sony's SCE_FS_EXECUTING) that tells whether a read without waiting still runs. */
#define SRD_IOCTL_EXECUTING 1
/* sceCdSync modes. */
#define SRD_CD_WAIT 0
#define SRD_CD_POLL 1
/* sceCdGetError: a place to read from that the disc does not have (SCECdErIPI). */
#define SRD_CD_ERR_PLACE 0x20
/* sceCdRMode.spindlctrl: the nominal speed. */
#define SRD_CD_SPIN_NOM 1


/* nonzero: reads use srd_spindlctrl as the disc spindle speed */
extern int srd_spindlctrl_sw;
extern unsigned char srd_spindlctrl;

SrdObj *SRD_Create(void);
void SRD_Destroy(SrdObj *srd);
int SRD_ReqRdDvd(SrdObj *srd, int lsn, int nsct, void *buf, sceCdRMode *mode);
int SRD_ReqRdHst(SrdObj *srd, int fd, long long sector, long long size, void *buf);
char SRD_GetStat(SrdObj *srd);
void SRD_Break(SrdObj *srd);
void SRD_WaitComplete(SrdObj *srd);
void SRD_WaitCompleteVoid(void);
int SRD_IsExecute(void);
void SRD_ExecServer(void);
void SRD_WaitForExecServer(void);
/* Leaves a mark for finding hangs: SRD keeps the last two. Every call to the system stands between two, its mark before it
 * and SRD_AFTER of that behind it; SRD_AFTER_ELSE where the code has gone the other of two ways. */
#define SRD_AFTER(mark) ((mark) + 1)
#define SRD_AFTER_ELSE(mark) ((mark) + 2)
void SRD_SetHistory(int value);
void SRD_SetFilesystem64(int sw);
int SRD_GetFilesystem64(void);
void SRD_SetLockHost(int sw);
int SRD_GetLockHost(void);
int SRD_SetDvdSeekPos(int lsn);
long long SRD_SceLseek(int fd, long long offset, int whence);
int SRD_SceIoctl(int fd, int cmd, int *result);
int SRD_SceOpen(const char *name, int flags);
int SRD_SceClose(int fd);
int SRD_SceRead(int fd, void *buf, int size);

void SRD_SetSpindlCtrl(unsigned char speed);
void SRD_SetSpindlCtrlSw(int sw);
unsigned char SRD_GetSpindlCtrl(void);
int SRD_GetSpindlCtrlSw(void);
signed char SRD_GetDevTypeNow(void);
int SRD_GetErrCode(void);
int SRD_GetReadStatus(void);
int SRD_GetReadStatusDvd(void);
int SRD_GetReadStatusHost(void);
int SRD_GetReadBeginCount(void);
int SRD_GetReadEndCount(void);
int SRD_GetHistory(void);

#ifdef __cplusplus
}
#endif

#endif
