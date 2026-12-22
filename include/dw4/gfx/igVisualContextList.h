#ifndef DW4_GFX_IGVISUALCONTEXTLIST_H
#define DW4_GFX_IGVISUALCONTEXTLIST_H

#include "dw4/core/igTNonRefCountedObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igVisualContext.h"

namespace Gap {
namespace Gfx {
/* 20 bytes */
class igVisualContextList : public Core::igTNonRefCountedObjectList<igVisualContext> {
public:
    IG_OBJECT_DEFINE(igVisualContextList)
};
}
}

#endif
