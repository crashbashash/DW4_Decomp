#ifndef DW4_ATTRS_IGPIXELPIPELINEMODEATTR_H
#define DW4_ATTRS_IGPIXELPIPELINEMODEATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igGfx.h"

namespace Gap {
namespace Attrs {
/* 16 bytes */
class igPixelPipelineModeAttr : public igVisualAttribute {
public:
    IG_GFX_PIXEL_PIPELINE_MODE _pipelineMode;      /* +12 */
    IG_OBJECT_DEFINE(igPixelPipelineModeAttr)
protected:
    static igMetaField *k_pipelineMode;
public:
    inline void setPipelineMode(IG_GFX_PIXEL_PIPELINE_MODE mode) { _pipelineMode = mode; }
    inline IG_GFX_PIXEL_PIPELINE_MODE getPipelineMode() { return _pipelineMode; }
    virtual void apply(igVisualContext *vc);
    virtual void synchronizeDefault(igVisualContext *vc);
};
}
}

#endif
