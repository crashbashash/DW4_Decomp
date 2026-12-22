/* libosd.c - the kernel patch for ExecPS2 on consoles whose kernel needs it. */
#include "dw4/sony/libkernl.h"

#define OSD_PATCH_ADDR ((void *)0x80074000)
#define OSD_PATCH_SIZE 0x7a8

/* the OSD configuration word's 3-bit field at bit 13: kernels that keep it there are already patched */
#define OSD_PATCH_FIELD_SHIFT 13
#define OSD_PATCH_FIELD (7 << OSD_PATCH_FIELD_SHIFT)

static int kCopy(int *dst, int *src, unsigned int size);

/* the kernel code that replaces the OSD configuration calls and ExecPS2 (src/sony/libkernl/kpatch/osdsrc.c) */
static unsigned char osdsrc[OSD_PATCH_SIZE] = {
#include "osdsrc.inc"
};

/* the calls InitExecPS2 installs: Copy's kernel side, the patch's lookup as call 91, then ExecPS2's hook at
 * the address the patch's lookup gives */
static SyscallEntry SysExecPS2Entry[3] = {
    {SYSCALL_COPY, kCopy},
    {SYSCALL_GET_ENTRY_ADDRESS, OSD_PATCH_ADDR},
    {SYSCALL_EXECPS2_HOOK, 0},
};

/* SetSyscall */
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

/* the kernel's handler of system call `number` */
static void *GetEntryAddress(int number)
{
    __asm__("li $3, 91\n\tsyscall");
}

/* An unpatched kernel drops a value written to the configuration field. */
static int PatchIsNeeded(void)
{
    unsigned int saved;
    unsigned int probe;
    GetOsdConfigParam(&saved);
    probe = (saved & ~OSD_PATCH_FIELD) | (1 << OSD_PATCH_FIELD_SHIFT);
    SetOsdConfigParam(&probe);
    GetOsdConfigParam(&probe);
    SetOsdConfigParam(&saved);
    return ((probe >> OSD_PATCH_FIELD_SHIFT) & 7) == 0;
}

/* Installs the patch at start-up where the kernel needs it: Copy's kernel side, the patch copied into kernel memory,
 * the caches brought up to date with the new code, then the patch's lookup and ExecPS2's hook at the address it
 * gives. */
void InitExecPS2(void)
{
    unsigned int i;
    if (PatchIsNeeded() != 0) {
        setup(SysExecPS2Entry[0].number, SysExecPS2Entry[0].handler);
        Copy(OSD_PATCH_ADDR, osdsrc, OSD_PATCH_SIZE);
        FlushCache(WRITEBACK_DCACHE);
        FlushCache(INVALIDATE_ICACHE);
        setup(SysExecPS2Entry[1].number, SysExecPS2Entry[1].handler);
        for (i = 2; i < sizeof(SysExecPS2Entry) / sizeof(SysExecPS2Entry[0]); i++) {
            setup(SysExecPS2Entry[i].number, GetEntryAddress(SysExecPS2Entry[i].number));
        }
    }
}
