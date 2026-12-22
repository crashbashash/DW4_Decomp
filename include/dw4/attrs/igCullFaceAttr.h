#ifndef DW4_ATTRS_IGCULLFACEATTR_H
#define DW4_ATTRS_IGCULLFACEATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igGfx.h"

namespace Gap {
namespace Attrs {
/* 20 bytes */
class igCullFaceAttr : public igVisualAttribute {
public:
    bool _enabled;                                 /* +12 */
    char _pad13[3];
    IG_GFX_CULL_FACE_MODE _mode;                   /* +16 */
    IG_OBJECT_DEFINE(igCullFaceAttr)
private:
    static igMetaField *k_enabled;
    static igMetaField *k_mode;
public:
    virtual void apply(igVisualContext *vc);
    virtual void setMode(IG_GFX_CULL_FACE_MODE m);
    inline IG_GFX_CULL_FACE_MODE getMode() const { return (IG_GFX_CULL_FACE_MODE)(igEnum)_mode; }
    virtual void setState(bool enabled);
    inline bool getState() const { return _enabled; }
    virtual void synchronizeDefault(igVisualContext *vc);
};
}
}

#endif
