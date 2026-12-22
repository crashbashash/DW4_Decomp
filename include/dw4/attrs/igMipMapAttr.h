#ifndef DW4_ATTRS_IGMIPMAPATTR_H
#define DW4_ATTRS_IGMIPMAPATTR_H
#include "dw4/attrs/igVisualAttribute.h"

#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Attrs {
/* igMipMapAttr, the mipmap settings a multi-texture stage may carry after its four attributes. DW4's image never
 * registers it, so its handle stays null and reflection has no fields for it; they are unknown. */
class igMipMapAttr : public igVisualAttribute {
public:
    IG_OBJECT_DEFINE(igMipMapAttr)
};
}
using Attrs::igMipMapAttr;
}

#endif
