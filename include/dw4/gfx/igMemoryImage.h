#ifndef DW4_GFX_IGMEMORYIMAGE_H
#define DW4_GFX_IGMEMORYIMAGE_H

#include "dw4/gfx/igImage.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gfx {
/* 92 bytes */
class igMemoryImage : public igImage {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igMemoryImage)
};
}
}

#endif
