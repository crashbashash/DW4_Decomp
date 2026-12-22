/* cache.c - libkernl's data-cache maintenance by address range. The EE data cache is 8 KB, two ways
 * of 64 lines of 64 bytes; each walk reads every line's tag (TagLo, COP0 $28) and writes back or
 * invalidates the lines whose address falls in [start, end]. */

#include "dw4/sony/eeregs.h"
#include "dw4/sony/libkernl.h"

typedef unsigned int u_int;

/* operations of the `cache` instruction on the data cache, by index: read a line's tag into TagLo, write back and
 * invalidate, invalidate. The way is bit 0 of the address. */
#define DXLTG "0x10"
#define DXWBIN "0x14"
#define DXIN "0x16"

#define DCACHE_WAY_SIZE 4096
#define DCACHE_LINE_SIZE 64
#define DCACHE_LINE_MASK 0xffffffc0
#define DCACHE_TAG_MASK 0xfffff000

/* write back and invalidate */
void _sceSDC(u_int start, u_int end)
{
    int i;
    u_int tag;
    for (i = 0; i < DCACHE_WAY_SIZE; i += DCACHE_LINE_SIZE) {
        __asm__("sync\n\tcache " DXLTG ", 0(%1)\n\tsync\n\tmfc0 %0, $28" : "=r"(tag) : "r"(i));
        tag = (tag & DCACHE_TAG_MASK) + i;
        if (tag >= start && tag <= end) {
            __asm__("sync\n\tcache " DXWBIN ", 0(%0)\n\tsync" : : "r"(i));
        }
        __asm__("sync\n\tcache " DXLTG ", 1(%1)\n\tsync\n\tmfc0 %0, $28" : "=r"(tag) : "r"(i));
        tag = (tag & DCACHE_TAG_MASK) + i;
        if (tag >= start && tag <= end) {
            __asm__("sync\n\tcache " DXWBIN ", 1(%0)\n\tsync" : : "r"(i));
        }
        __asm__("sync");
    }
}

void SyncDCache(void *start, void *end)
{
    u_int stat;
    GET_SR(stat);
    stat &= SR_EIE;
    if (stat) DIntr();
    _sceSDC((u_int)start & DCACHE_LINE_MASK, (u_int)end & DCACHE_LINE_MASK);
    if (stat) EIntr();
}

void iSyncDCache(void *start, void *end)
{
    _sceSDC((u_int)start & DCACHE_LINE_MASK, (u_int)end & DCACHE_LINE_MASK);
}

/* invalidate without write-back */
void _sceIDC(u_int start, u_int end)
{
    int i;
    u_int tag;
    for (i = 0; i < DCACHE_WAY_SIZE; i += DCACHE_LINE_SIZE) {
        __asm__("sync\n\tcache " DXLTG ", 0(%1)\n\tsync\n\tmfc0 %0, $28" : "=r"(tag) : "r"(i));
        tag = (tag & DCACHE_TAG_MASK) + i;
        if (tag >= start && tag <= end) {
            __asm__("sync\n\tcache " DXIN ", 0(%0)\n\tsync" : : "r"(i));
        }
        __asm__("sync\n\tcache " DXLTG ", 1(%1)\n\tsync\n\tmfc0 %0, $28" : "=r"(tag) : "r"(i));
        tag = (tag & DCACHE_TAG_MASK) + i;
        if (tag >= start && tag <= end) {
            __asm__("sync\n\tcache " DXIN ", 1(%0)\n\tsync" : : "r"(i));
        }
        __asm__("sync");
    }
}

void InvalidDCache(void *start, void *end)
{
    u_int stat;
    GET_SR(stat);
    stat &= SR_EIE;
    if (stat) DIntr();
    _sceIDC((u_int)start & DCACHE_LINE_MASK, (u_int)end & DCACHE_LINE_MASK);
    if (stat) EIntr();
}

void iInvalidDCache(u_int start, u_int end)
{
    _sceIDC((u_int)start & DCACHE_LINE_MASK, (u_int)end & DCACHE_LINE_MASK);
}
