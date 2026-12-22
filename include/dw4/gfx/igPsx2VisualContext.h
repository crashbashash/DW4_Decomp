#ifndef DW4_IGPSX2VISUALCONTEXT_H
#define DW4_IGPSX2VISUALCONTEXT_H

#include "dw4/gfx/GfxMetaEnums.h"

/* How a draw blends its vertices, and whether the display list it was compiled into can still be used. */
enum {
    BLEND_STATE_NONE = 0,
    BLEND_STATE_SOFTWARE = 1,       /* the CPU blends them, into arrays of their own */
    BLEND_STATE_VU1 = 2,
    BLEND_STATE_RECOMPILE = 3       /* the list was compiled for another state */
};

/* What the VU1 programs blend with at most. */
#define VU1_BLEND_WEIGHTS 4
#define VU1_BLEND_MATRICES 120

/* The primitive the PS2 context draws sprites as, beside the IG_GFX_DRAW kinds. */
#define DRAW_SPRITES 0x1000

/* The user ID of the vertex data the software blend writes, and the component index its source moves to. */
#define SOFTWARE_BLEND_DATA 0x7734

#endif
