/* glue.c - libkernl's newlib system-call glue: the console reads and writes through the DECI2 tty,
 * the heap grows up to EndOfHeap, files are unsupported. VSync waits on the INTC's vblank bit. */

#include "dw4/support/eekernel.h"
#include "dw4/support/eekernel_intr.h"
#include "dw4/sony/libkernl.h"
#include "dw4/newlib/newlib_errno.h"

/* newlib's struct stat with the EE's 64-bit long */
struct stat {
    short st_dev;
    short st_ino;
    int st_mode;
    short st_nlink;
    short st_uid;
    short st_gid;
    short st_rdev;
    long st_size;
    long st_atime;
    long st_spare1;
    long st_mtime;
    long st_spare2;
    long st_ctime;
    long st_spare3;
    long st_blksize;
    long st_blocks;
    long st_spare4[2];
};

#define S_IFCHR 0x2000
#define EIO 5
#define ENOMEM 12

#define INTC_STAT_VBLANK_START (1 << INTC_VBLANK_START)

enum { STDIN, STDOUT, STDERR };

/* has the kernel set *flag and store GS_CSR at the next vertical blank */
void SetVSyncFlag(int *flag, unsigned long *csr);
void *EndOfHeap(void);

static int ttyinit = 0;

void sceResetttyinit(void)
{
    ttyinit = 0;
}

void VSync(void)
{
    int interrupts = DIntr();
    INTC_STAT = INTC_STAT_VBLANK_START;
    __asm__("sync");
    if (interrupts) EIntr();
    while ((INTC_STAT & INTC_STAT_VBLANK_START) == 0) {
    }
    interrupts = DIntr();
    INTC_STAT = INTC_STAT_VBLANK_START;
    __asm__("sync");
    if (interrupts) EIntr();
}

/* VSync that also returns GS_CSR as it was at the vertical blank: its FIELD bit names the field */
long VSync2(void)
{
    int interrupts;
    volatile struct {
        int flag;
        unsigned long csr;
    } vsync;
    vsync.flag = 0;
    SetVSyncFlag((int *)&vsync.flag, (unsigned long *)&vsync.csr);
    interrupts = DIntr();
    INTC_STAT = INTC_STAT_VBLANK_START;
    __asm__("sync");
    if (interrupts) EIntr();
    while ((INTC_STAT & INTC_STAT_VBLANK_START) == 0 && vsync.flag == 0) {
    }
    interrupts = DIntr();
    INTC_STAT = INTC_STAT_VBLANK_START;
    __asm__("sync");
    if (interrupts) EIntr();
    return vsync.csr;
}

int write(int fd, const void *buf, int size)
{
    if (fd == STDOUT || fd == STDERR) {
        if (ttyinit == 0) {
            if (sceTtyInit() == 0) return -1;
            ttyinit = 1;
        }
        return sceTtyWrite(buf, size);
    }
    return -1;
}

int read(int fd, void *buf, int size)
{
    if (fd == STDIN) {
        if (ttyinit == 0) {
            if (sceTtyInit() == 0) return -1;
            ttyinit = 1;
        }
        return sceTtyRead(buf, size);
    }
    return -1;
}

int open(void)
{
    *__errno() = EIO;
    return -1;
}

int close(int fd)
{
    return -1;
}

int ioctl(void)
{
    return -1;
}

long lseek(int fd, long offset, int whence)
{
    return -1;
}

void *sbrk(int incr)
{
    static char *heap_ptr = _end;
    unsigned int interrupts;
    char *prev;
    char *next;
    GET_SR(interrupts);
    interrupts &= SR_EIE;
    if (interrupts) DI();
    next = heap_ptr + incr;
    if ((char *)EndOfHeap() < next) {
        *__errno() = ENOMEM;
        if (interrupts) EI();
        return (void *)-1;
    }
    prev = heap_ptr;
    heap_ptr = next;
    if (interrupts) EI();
    return prev;
}

int isatty(int fd)
{
    return 1;
}

int fstat(int fd, struct stat *st)
{
    st->st_blksize = 0;
    st->st_mode = S_IFCHR;
    return 0;
}

int getpid(void)
{
    return 1;
}

/* signalling the process itself exits */
int kill(int pid, int sig)
{
    if (pid == 1) {
        Exit(sig);
    }
    return 0;
}

int stat_glue(void)
{
    *__errno() = EIO;
    return -1;
}

int unlink(void)
{
    *__errno() = EIO;
    return -1;
}
