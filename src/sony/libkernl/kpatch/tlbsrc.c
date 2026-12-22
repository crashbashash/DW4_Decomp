/* tlbsrc.c - the TLB kernel patch. Linked to run at 0x80075000, where tlbfunc.c copies it, it adds the TLB
 * system calls to the kernel. */
#include "dw4/sony/libkernl_patch.h"

typedef unsigned int u_int;

#define TLB_ENTRIES 48

/* the COP0 registers of the TLB: which entry, and its four words; Wired is the number of entries that `tlbwr` spares */
#define INDEX "$0"
#define ENTRY_LO0 "$2"
#define ENTRY_LO1 "$3"
#define PAGE_MASK "$5"
#define WIRED "$6"
#define ENTRY_HI "$10"

#define SCRATCHPAD_VADDR 0x70004000
#define SCRATCHPAD_MIN_ADDR 0x100000 /* below it lies the kernel */
#define PAGE_SIZE 0x1000

/* EntryLo for the page at `addr`: its number from bit 6 on, then cached, writable, valid, for every address space */
#define ENTRY_LO(addr) ((((addr) & ~(PAGE_SIZE - 1)) >> 6) | 0x1f)
/* the address an unused entry stands on: 8 KB of the kernel's mapped segment for each index, so that no two agree */
#define UNUSED_ENTRY_HI(index) (((index) << 13) + 0xe0010000)

int kPutTLBEntry(u_int pagemask, u_int hi, u_int lo0, u_int lo1);
int kSetTLBEntry(int index, u_int pagemask, u_int hi, u_int lo0, u_int lo1);
int kGetTLBEntry(int index, u_int *pagemask, u_int *hi, u_int *lo0, u_int *lo1);
int kProbeTLBEntry(u_int hi, u_int *pagemask, u_int *lo0, u_int *lo1);
int kExpandScratchPad(u_int addr);

/* the argument area Exit and the ExecPS2 calls fill, just past the patch (the link script defines it) */
extern char kExecArg[];

SyscallEntry kSysEntry[6] = {
    {SYSCALL_PUT_TLB_ENTRY, kPutTLBEntry},
    {SYSCALL_SET_TLB_ENTRY, kSetTLBEntry},
    {SYSCALL_GET_TLB_ENTRY, kGetTLBEntry},
    {SYSCALL_PROBE_TLB_ENTRY, kProbeTLBEntry},
    {SYSCALL_EXPAND_SCRATCHPAD, kExpandScratchPad},
    {SYSCALL_EXEC_ARG, kExecArg},
};

/* system call 91 while the patch is installed: what tlbfunc.c installs for each call number */
void *kGetEntryAddress(int number)
{
    u_int i;
    for (i = 0; i < sizeof(kSysEntry) / sizeof(kSysEntry[0]); i++) {
        if (number == kSysEntry[i].number) {
            return kSysEntry[i].handler;
        }
    }
    return 0;
}

/* Writes a random TLB entry for a user-segment address; returns the entry's index. */
int kPutTLBEntry(u_int pagemask, u_int hi, u_int lo0, u_int lo1)
{
    int index;
    /* by the address's highest digit */
    switch ((hi >> 24) & 0xf0) {
    case 0x00: /* main memory */
    case 0x20: /* the same uncached */
    case 0x30: /* the same uncached accelerated */
    case 0x40:
        break;
    case 0x10: /* the hardware registers */
    case 0x50:
    case 0x70: /* the scratchpad */
    default:
        return -1;
    }
    __asm__("mtc0 %1, " PAGE_MASK "\n\t"
            "mtc0 %2, " ENTRY_HI "\n\t"
            "mtc0 %3, " ENTRY_LO0 "\n\t"
            "mtc0 %4, " ENTRY_LO1 "\n\t"
            "sync.p\n\ttlbwr\n\tsync.p\n\ttlbp\n\tsync.p\n\t"
            "mfc0 %0, " INDEX
            : "=r"(index)
            : "r"(pagemask), "r"(hi), "r"(lo0), "r"(lo1));
    return index;
}

int kSetTLBEntry(int index, u_int pagemask, u_int hi, u_int lo0, u_int lo1)
{
    if ((u_int)index >= TLB_ENTRIES) {
        return -1;
    }
    __asm__("mtc0 %0, " INDEX "\n\t"
            "mtc0 %1, " PAGE_MASK "\n\t"
            "mtc0 %2, " ENTRY_HI "\n\t"
            "mtc0 %3, " ENTRY_LO0 "\n\t"
            "mtc0 %4, " ENTRY_LO1 "\n\t"
            "sync.p\n\ttlbwi\n\tsync.p"
            : : "r"(index), "r"(pagemask), "r"(hi), "r"(lo0), "r"(lo1));
    return index;
}

int kGetTLBEntry(int index, u_int *pagemask, u_int *hi, u_int *lo0, u_int *lo1)
{
    if ((u_int)index >= TLB_ENTRIES) {
        return -1;
    }
    __asm__ volatile("mtc0 %1, " INDEX "\n\tsync.p\n\ttlbr\n\tsync.p\n\tmfc0 %0, " PAGE_MASK
                     : "=r"(*pagemask) : "r"(index));
    __asm__("mfc0 %0, " ENTRY_HI : "=r"(*hi));
    __asm__("mfc0 %0, " ENTRY_LO0 : "=r"(*lo0));
    __asm__("mfc0 %0, " ENTRY_LO1 : "=r"(*lo1));
    return index;
}

/* Looks up the entry mapping `hi`; returns its index, or -1 when none does. */
int kProbeTLBEntry(u_int hi, u_int *pagemask, u_int *lo0, u_int *lo1)
{
    int index;
    __asm__("mtc0 %1, " ENTRY_HI "\n\tsync.p\n\ttlbp\n\tsync.p\n\tmfc0 %0, " INDEX : "=r"(index) : "r"(hi));
    if (index < 0) {
        index = -1;
    } else {
        __asm__ volatile("tlbr\n\tsync.p\n\tmfc0 %0, " PAGE_MASK : "=r"(*pagemask));
        __asm__("mfc0 %0, " ENTRY_LO0 : "=r"(*lo0));
        __asm__("mfc0 %0, " ENTRY_LO1 : "=r"(*lo1));
    }
    return index;
}

/* Maps 8 KB of main memory at `addr` behind the scratchpad through a wired entry, or with `addr` 0 removes
 * that entry; returns the entry's index (0 after a removal). */
int kExpandScratchPad(u_int addr)
{
    u_int pagemask, lo0, lo1;
    int index, wired;
    u_int hi;

    if ((addr & (PAGE_SIZE - 1)) != 0 || (addr != 0 && addr < SCRATCHPAD_MIN_ADDR)) {
        return -1;
    }
    index = kProbeTLBEntry(SCRATCHPAD_VADDR, &pagemask, &lo0, &lo1);
    if (index < 0) {
        if (addr == 0) {
            return 0;
        }
        /* none yet: a new wired entry, which the random replacement leaves alone, behind those there are */
        __asm__("mfc0 %0, " WIRED : "=r"(index));
        wired = index + 1;
        __asm__("mtc0 %0, " WIRED "\n\tsync.p" : : "r"(wired));
    } else if (addr == 0) {
        /* out of use: one wired entry less, and this one maps nothing */
        hi = UNUSED_ENTRY_HI(index - 1);
        __asm__ volatile("mfc0 %0, " WIRED : "=r"(wired));
        wired--;
        __asm__("mtc0 %0, " WIRED "\n\t"
                "mtc0 %1, " INDEX "\n\t"
                "mtc0 $0, " PAGE_MASK "\n\t"
                "mtc0 %2, " ENTRY_HI "\n\t"
                "mtc0 $0, " ENTRY_LO0 "\n\t"
                "mtc0 $0, " ENTRY_LO1 "\n\t"
                "sync.p\n\ttlbwi\n\tsync.p"
                : : "r"(wired), "r"(index), "r"(hi));
        return 0;
    }
    pagemask = 0;
    hi = SCRATCHPAD_VADDR;
    lo0 = ENTRY_LO(addr);
    lo1 = ENTRY_LO(addr + PAGE_SIZE);
    __asm__("mtc0 %0, " INDEX : : "r"(index));
    __asm__("mtc0 %0, " PAGE_MASK "\n\t"
            "mtc0 %1, " ENTRY_HI "\n\t"
            "mtc0 %2, " ENTRY_LO0 "\n\t"
            "mtc0 %3, " ENTRY_LO1 "\n\t"
            "sync.p\n\ttlbwi\n\tsync.p"
            : : "r"(pagemask), "r"(hi), "r"(lo0), "r"(lo1));
    return index;
}
