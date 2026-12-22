/* libkernl.h - what Sony libkernl's files share and export: the kernel patch tables, the interrupt
 * and DMA-channel switches, data-cache maintenance, the kernel printf, the start-up calls, threads,
 * timers and alarms, the DECI2 console and newlib's system-call glue. */
#ifndef DW4_SONY_LIBKERNL_H
#define DW4_SONY_LIBKERNL_H

#include "dw4/sony/libkernl_patch.h"

#ifdef __cplusplus
extern "C" {
#endif

/* the errors of libkernl's threads, timers and alarms */
#define KE_OK 0
#define KE_BUSY 0x80000010
#define KE_ILLEGAL_HANDLER 0x80000016
#define KE_ERROR 0x80008001
#define KE_ILLEGAL_ID 0x80008002
#define KE_NO_SEMAPHORE 0x80008003
#define KE_NONE_FREE 0x80008005 /* every counter, or alarm, is in use */
#define KE_INTERRUPTS_OFF 0x80008008
#define KE_NO_HANDLER 0x80009021
/* an errno number in that form */
#define KE_ERRNO(errno) (0x80000000 | (errno))

/* An alarm's callback: its return is the next schedule, or 0 to free the alarm. */
typedef int (*AlarmCallback)(int id, int schedule, int actual, void *arg);

int DIntr(void);
int EIntr(void);
/* FlushCache's modes: the data cache written back, the instruction cache emptied */
#define WRITEBACK_DCACHE 0
#define INVALIDATE_ICACHE 2
void FlushCache(int mode);
void iFlushCache(int mode);
int DisableIntc(int cause);
int EnableIntc(int cause);
int DisableDmac(int channel);
int EnableDmac(int channel);
void iDisableDmac(int channel);
void iEnableDmac(int channel);
/* Write back (Sync) or discard (Invalid) the data-cache lines covering [start, end]; the i form is
 * for interrupt handlers. */
void SyncDCache(void *start, void *end);
void iSyncDCache(void *start, void *end);
void InvalidDCache(void *start, void *end);
void scePrintf(const char *format, ...);
void kprintf(const char *format, ...);
int kputs(char *s);

/* the start-up calls initsys.c makes, and the semaphore newlib's malloc lock takes */
int InitThread(void);
void InitTLBFunctions(void);
int InitTLB(void);
void InitExecPS2(void);
void InitAlarm(void);
void sceSifInitRebootNotify(void);
void sceSifExecNotifyHandler(int system, void *arg);
/* the console's settings word: language, screen, sound output, time zone */
void GetOsdConfigParam(void *param);
int SetOsdConfigParam(void *param);
extern int __sce_sema_id;
/* the library's version tag, "PsIIlibkernl" and the release, four digits */
extern char __ps2_klibinfo__[];
#define KLIB_VERSION_AT 12
/* the argument block _ExecPS2 hands to the new program */
extern char *_kExecArg;
void Exit(int status);

int DelayThread(unsigned int usec);
int iSuspendThread(int thread);

/* timer.c: the counters and the system time; clocks are bus-clock cycles (a 64-bit long) */
int InitTimer(int clock);
int StartTimerSystemTime(void);
unsigned long sceTimerUSec2BusClock(unsigned int sec, unsigned int usec);
int AllocTimerCounter(void);
int iAllocTimerCounter(void);
int FreeTimerCounter(int id);
int iFreeTimerCounter(int id);
int StartTimerCounter(int id);
int iStartTimerCounter(int id);

/* timeralarm.c */
int _sceTimerAlarmInit(void);
int SetTimerAlarm(unsigned long clocks, AlarmCallback callback, void *arg);
int iSetTimerAlarm(unsigned long clocks, AlarmCallback callback, void *arg);

/* tty.c and deci2.c: the console over DECI2 */
int sceTtyInit(void);
int sceTtyRead(char *buf, int n);
int sceTtyWrite(const char *buf, int n);
int sceDeci2ReqSend(int socket, char dest);
void sceDeci2Poll(int socket);
int sceDeci2ExRecv(int socket, void *buf, unsigned short size);
int sceDeci2ExSend(int socket, void *buf, unsigned short size);

/* glue.c: vblank waits, and newlib's system calls */
struct stat;
void VSync(void);
long VSync2(void);
void sceResetttyinit(void);
int read(int fd, void *buf, int size);
int write(int fd, const void *buf, int size);
int close(int fd);
long lseek(int fd, long offset, int whence);
int isatty(int fd);
int fstat(int fd, struct stat *st);
void *sbrk(int incr);
int getpid(void);
int kill(int pid, int sig);

#ifdef __cplusplus
}
#endif

#endif
