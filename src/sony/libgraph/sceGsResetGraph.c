/* sceGsResetGraph.c - sceGsResetGraph: resets the GS and sets the display mode, and the record of that mode the
 * library keeps (libgraph.a). */
#include "dw4/sony/eeregs.h"
#include "dw4/sony/libgraph.h"
#include "dw4/support/eekernel.h"
#include "dw4/sony/libkernl.h"

#define GS_CSR (*(volatile unsigned long long *)0x12001000)
#define GS_CSR_RESET 0x200
#define GS_CSR_FLUSH 0x100

/* sceGsResetGraph's modes */
enum { SCE_GS_RESET_ALL = 0, SCE_GS_RESET_FLUSH = 1, SCE_GS_RESET_DISPLAY = 5 };
#define GS_IMR_MASK_ALL 0xff00
#define GS_CSR_REV(csr) (((csr) >> 16) & 0xff)

int GsPutIMR(unsigned long long imr);
void SetGsCrt(short interlace, short omode, short ffmode);

static char __ps2_libinfo__[16] = "PsIIlibgraph2800";

static GsGParam gp = {SCE_GS_INTERLACE, SCE_GS_NTSC, SCE_GS_FRAME, 3, 0, 0};

void sceGsResetGraph(short mode, short inter, short omode, short ffmode)
{
    GsGParam *g;

    switch (mode) {
    case SCE_GS_RESET_ALL:
        g = sceGsGetGParam();
        GS_CSR = GS_CSR_RESET;
        g->inter = inter;
        g->omode = omode;
        g->version = GS_CSR_REV(GS_CSR);
        GsPutIMR(GS_IMR_MASK_ALL);
        g->ffmode = ffmode ? SCE_GS_FRAME : SCE_GS_FIELD;
        if (g->vsync_set) {
            DisableIntc(INTC_VBLANK_START);
            RemoveIntcHandler(INTC_VBLANK_START, g->vsync_id);
            g->vsync_set = 0;
            g->vsync_id = 0;
        }
        SetGsCrt(inter & 1, omode & 0xff, ffmode & 1);
        break;
    case SCE_GS_RESET_FLUSH:
        GS_CSR = GS_CSR_FLUSH;
        break;
    case SCE_GS_RESET_DISPLAY:
        g = sceGsGetGParam();
        g->ffmode = ffmode ? SCE_GS_FRAME : SCE_GS_FIELD;
        g->inter = inter;
        g->omode = omode;
        g->version = GS_CSR_REV(GS_CSR);
        SetGsCrt(inter & 1, omode & 0xff, ffmode & 1);
        break;
    }
}

GsGParam *sceGsGetGParam(void)
{
    return &gp;
}
