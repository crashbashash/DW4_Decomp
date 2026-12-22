#ifndef DW4_INSIGHT_IGFLUSHRENDERER_H
#define DW4_INSIGHT_IGFLUSHRENDERER_H

#include "dw4/gui/igRenderer.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Insight {
/* Sends off what the renderers before it have drawn. 12 bytes. */
class igFlushRenderer : public igRenderer {
public:
    IG_OBJECT_DEFINE(igFlushRenderer)
    virtual void traverse() {}
    virtual void initializeDrawing() {}
    virtual void terminateDrawing() {}
    virtual void draw();
};
}
}

#endif
