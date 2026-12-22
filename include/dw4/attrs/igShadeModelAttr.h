#ifndef DW4_ATTRS_IGSHADEMODELATTR_H
#define DW4_ATTRS_IGSHADEMODELATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igGfx.h"

namespace Gap {
namespace Attrs {
/* 16 bytes */
class igShadeModelAttr : public igVisualAttribute {
public:
    IG_GFX_SHADING_MODE _mode;                     /* +12 */
    IG_OBJECT_DEFINE(igShadeModelAttr)
private:
    static igMetaField *k_mode;
public:
    virtual void apply(igVisualContext *vc);
    virtual void setMode(IG_GFX_SHADING_MODE m);
    inline IG_GFX_SHADING_MODE getMode() const { return (IG_GFX_SHADING_MODE)(igEnum)_mode; }
    virtual void synchronizeDefault(igVisualContext *vc);
};
}
}

#endif
