#ifndef DW4_IGMIPMAPATTR_H
#define DW4_IGMIPMAPATTR_H

#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Attrs {
/* igMipMapAttr, the mipmap settings a multi-texture stage may carry after its four attributes. DW4's image never
 * registers it, so its handle stays null and reflected.h has no struct for it; the fields are unknown. */
class igMipMapAttr : public Gap::Attrs::igVisualAttribute {
public:
    IG_OBJECT_DEFINE(igMipMapAttr)
};
}
using Attrs::igMipMapAttr;
}

#endif
