/* libkernl_patch.h - the system-call table row libkernl's kernel patches and the EE-side files that
 * install them share. The patches run in the kernel and name kernel routines (InitTimer, ...) that
 * the EE library also defines, so they include this, not libkernl.h. */
#ifndef DW4_SONY_LIBKERNL_PATCH_H
#define DW4_SONY_LIBKERNL_PATCH_H

/* The kernel's system calls that the patches install or replace. */
enum {
    SYSCALL_EXEC_ARG = 3, /* unused by the kernel; the TLB patch answers it with its argument area */
    SYSCALL_RESUME_T3_INTR = 8, /* back from an alarm's handler */
    SYSCALL_SET_OSD_CONFIG = 0x4a,
    SYSCALL_GET_OSD_CONFIG = 0x4b,
    SYSCALL_EXIT_TLB_HANDLER = 0x54,
    SYSCALL_PUT_TLB_ENTRY = 0x55,
    SYSCALL_SET_TLB_ENTRY = 0x56,
    SYSCALL_GET_TLB_ENTRY = 0x57,
    SYSCALL_PROBE_TLB_ENTRY = 0x58,
    SYSCALL_EXPAND_SCRATCHPAD = 0x59,
    SYSCALL_COPY = 0x5a, /* the file's kCopy */
    SYSCALL_GET_ENTRY_ADDRESS = 0x5b, /* the installed patch's kGetEntryAddress */
    SYSCALL_SET_OSD_CONFIG2 = 0x6e,
    SYSCALL_GET_OSD_CONFIG2 = 0x6f,
    SYSCALL_FIND_ADDRESS = 0x83,
    SYSCALL_SET_ALARM = 0xfc,
    SYSCALL_RELEASE_ALARM = 0xfd,
    SYSCALL_I_SET_ALARM = 0xfe,
    SYSCALL_I_RELEASE_ALARM = 0xff,
    SYSCALL_T3_INTR = 0x12c /* timer 3's interrupt */
};
/* Not a call: SetSyscall stores at the table plus four times its number, and this number lands on the instruction
 * that calls the kernel's ExecPS2. */
#define SYSCALL_EXECPS2_HOOK 0xffffc402

/* One row of a patch file's system-call table: the call number and the kernel-side handler that
 * `setup` installs for it; a row whose handler is 0 is restored to the kernel's own entry. */
typedef struct {
    int number;
    void *handler;
} SyscallEntry;

#endif
