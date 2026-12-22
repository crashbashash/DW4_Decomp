#ifndef DW4_ATTRS_IGPOLYGONMODEATTR_H
#define DW4_ATTRS_IGPOLYGONMODEATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igGfx.h"

namespace Gap {
namespace Attrs {
/* Whether surfaces are drawn filled or as lines or points. 16 bytes. */
class igPolygonModeAttr : public igVisualAttribute {
public:
    IG_GFX_RENDER_MODE _mode;                      /* +12 */
    IG_OBJECT_DEFINE(igPolygonModeAttr)
private:
    static igMetaField *k_mode;
public:
    virtual void apply(igVisualContext *vc);
    virtual void setMode(IG_GFX_RENDER_MODE mode);
    inline IG_GFX_RENDER_MODE getMode() const { return (IG_GFX_RENDER_MODE)(igEnum)_mode; }
    virtual void synchronizeDefault(igVisualContext *vc);
};
}
}

#endif
