#ifndef DW4_GFX_IGFILEIMAGE_H
#define DW4_GFX_IGFILEIMAGE_H

#include "dw4/gfx/igImage.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gfx {
/* An image read from a file of a common format. 92 bytes. */
class igFileImage : public igImage {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igFileImage)
};
}
}

#endif
