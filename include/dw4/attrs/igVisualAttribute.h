#ifndef DW4_ATTRS_IGVISUALATTRIBUTE_H
#define DW4_ATTRS_IGVISUALATTRIBUTE_H

#include "dw4/attrs/igAttr.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Attrs {
/* The base of the attributes that act on the visual context. 12 bytes. */
class igVisualAttribute : public igAttr {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igVisualAttribute)
    virtual void setup(igVisualContext *vc);
};
}
}

#endif
