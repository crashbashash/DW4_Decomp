#ifndef DW4_ATTRS_IGATTRAPPLY_H
#define DW4_ATTRS_IGATTRAPPLY_H

#include "dw4/gfx/igPsx2VisualContext.h"

/* Calls FUNC of the platform's visual context, not through the virtual table: the attributes are built for one
 * platform, whose context nothing derives from. */
#define APPLY_TO_VC(VC, FUNC) ((igPsx2VisualContext *)VC)->igPsx2VisualContext::FUNC

#endif
