/* sceGsSyncV.c - sceGsSyncV: waits for the vertical blank and tells which field is shown (libgraph.a). */
#include "dw4/sony/libgraph.h"
#include "dw4/sony/libkernl.h"

#define GS_CSR (*(volatile unsigned long long *)0x12001000)
#define GS_CSR_FIELD 13

int sceGsSyncV(int mode)
{
    GsGParam *g = sceGsGetGParam();
    long long field;

    if (g->vsync_set == 0) {
        VSync();
        if (g->inter != SCE_GS_INTERLACE) return 1;
        return (GS_CSR >> GS_CSR_FIELD) & 1;
    }
    /* VSync2 returns GS_CSR as the vertical blank left it */
    field = (VSync2() >> GS_CSR_FIELD) & 1;
    if (g->inter != SCE_GS_INTERLACE) return 1;
    return field;
}
