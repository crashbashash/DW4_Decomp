#ifndef DW4_GFX_IGCUSTOMSTATE_H
#define DW4_GFX_IGCUSTOMSTATE_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gfx {
/* The base of a program's own values for shaders, beside the ones the engine knows. 12 bytes. */
class igCustomState : public igNamedObject {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igCustomState)
};
}
}

#endif
