#ifndef DW4_GFX_IGPSX2CLUTRECORD_H
#define DW4_GFX_IGPSX2CLUTRECORD_H

#include "dw4/gfx/igPsx2HandlePool.h"

namespace Gap {
namespace Gfx {
class igClut;
}
}

enum {
    CLUT_LAYOUT_16,               /* 16 colours as they are */
    CLUT_LAYOUT_256               /* 256 colours in the order the GS stores them */
};

/* igPsx2ClutRecord.state */
enum {
    CLUT_CHANGED = 0,
    CLUT_UPLOADED = 4,
    CLUT_BOUND_WITH_TEXTURE = 5   /* the texture using it binds it */
};

/* One colour table of igPsx2VisualContext (an element of its _pClutList pool): the igClut it was made from, the
 * GS image the palette is uploaded as, and the palette in memory laid out the way the GS reads it. */
struct igPsx2ClutRecord {
    int entryCount;               /* colours in the table, at most 256 */
    igClut *clut;       /* counted reference */
    struct p2Image *image;        /* the uploaded palette, 0 before the first upload */
    int layout;                   /* CLUT_LAYOUT_* */
    void *palette;                /* the GS-ordered colours, allocated from the image memory pool */
    int state;                    /* CLUT_CHANGED, _UPLOADED or _BOUND_WITH_TEXTURE */

    void reset();
};

typedef igPsx2HandlePool<igPsx2ClutRecord> igPsx2ClutPool;

#endif
