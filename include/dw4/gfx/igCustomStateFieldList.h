#ifndef DW4_GFX_IGCUSTOMSTATEFIELDLIST_H
#define DW4_GFX_IGCUSTOMSTATEFIELDLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igCustomStateField.h"

namespace Gap {
namespace Gfx {
/* 20 bytes */
class igCustomStateFieldList : public Core::igTObjectList<igCustomStateField> {
public:
    IG_OBJECT_DEFINE(igCustomStateFieldList)
};
}
}

#endif
