#ifndef DW4_GFX_IGUSERUCODEEXT_H
#define DW4_GFX_IGUSERUCODEEXT_H

#include "dw4/core/igContextExt.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gfx {
/* The program's own microcode in place of the engine's. 20 bytes. */
class igUserUCodeExt : public igContextExt {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igUserUCodeExt)
};
}
}

#endif
