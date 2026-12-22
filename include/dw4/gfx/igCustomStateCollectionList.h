#ifndef DW4_GFX_IGCUSTOMSTATECOLLECTIONLIST_H
#define DW4_GFX_IGCUSTOMSTATECOLLECTIONLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igCustomStateCollection.h"

namespace Gap {
namespace Gfx {
/* 20 bytes */
class igCustomStateCollectionList : public Core::igTObjectList<igCustomStateCollection> {
public:
    IG_OBJECT_DEFINE(igCustomStateCollectionList)
};
}
}

#endif
