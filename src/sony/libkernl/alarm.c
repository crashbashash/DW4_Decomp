/* alarm.c - the kernel patch that adds the alarm system calls on kernels without them. */
#include "dw4/sony/eeregs.h"
#include "dw4/sony/libkernl.h"

#define ALARM_PATCH_ADDR ((void *)0x80076000)
#define ALARM_PATCH_SIZE 0x740
/* the null program the patch leaves at 0x82000 */
#define EENULL_ADDR ((void *)0x82000)
#define EENULL_SIZE 0x28

static int kCopy(int *dst, int *src, unsigned int size);

/* the kernel code that adds the alarm calls (src/sony/libkernl/kpatch/srcfile.c, alarmuser.S) */
static unsigned char srcfile[ALARM_PATCH_SIZE] = {
#include "srcfile.inc"
};

/* the user-mode side of an alarm handler (src/sony/libkernl/kpatch/eenull.S) */
static unsigned char eenull[EENULL_SIZE] = {
#include "eenull.inc"
};

/* the calls InitAlarm installs: Copy's kernel side, the patch's lookup as call 91, then the patch's own calls,
 * each at the address the patch's lookup gives */
static SyscallEntry SysEntry[8] = {
    {SYSCALL_COPY, kCopy},
    {SYSCALL_GET_ENTRY_ADDRESS, ALARM_PATCH_ADDR},
    {SYSCALL_SET_ALARM, 0},
    {SYSCALL_I_SET_ALARM, 0},
    {SYSCALL_RELEASE_ALARM, 0},
    {SYSCALL_I_RELEASE_ALARM, 0},
    {SYSCALL_T3_INTR, 0},
    {SYSCALL_RESUME_T3_INTR, 0},
};

/* SetSyscall, call 116: from now on `handler` answers system call `number`. */
static void setup(int number, void *handler)
{
    __asm__("li $3, 116\n\tsyscall");
}

/* system call 90: a copy into kernel memory */
static int Copy(void *dst, void *src, int size)
{
    __asm__("li $3, 90\n\tsyscall");
}

static int kCopy(int *dst, int *src, unsigned int size)
{
    unsigned int i;
    size >>= 2;
    for (i = 0; i < size; i++) {
        *dst = *src;
        src++;
        dst++;
    }
    return 0;
}

/* The address in the kernel of the handler for system call `number`: call 91, which the patch answers itself
 * (kGetEntryAddress). */
static void *GetEntryAddress(int number)
{
    __asm__("li $3, 91\n\tsyscall");
}

/* Installs the patch at start-up: the calls Copy needs, the two programs copied into kernel memory, the caches brought
 * up to date with the new code, then the patch's lookup, which names the handler of every other call. */
void InitAlarm(void)
{
    unsigned int i;
    /* a kernel with the alarm calls built in runs them on timer 3, its compare interrupt enabled */
    if (!(T3_MODE & T_MODE_CMPE)) {
        setup(SysEntry[0].number, SysEntry[0].handler);
        Copy(ALARM_PATCH_ADDR, srcfile, ALARM_PATCH_SIZE);
        Copy(EENULL_ADDR, eenull, EENULL_SIZE);
        FlushCache(WRITEBACK_DCACHE);
        FlushCache(INVALIDATE_ICACHE);
        setup(SysEntry[1].number, SysEntry[1].handler);
        for (i = 2; i < sizeof(SysEntry) / sizeof(SysEntry[0]); i++) {
            setup(SysEntry[i].number, GetEntryAddress(SysEntry[i].number));
        }
    }
}
