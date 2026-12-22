#ifndef DW4_GUI_IGRENDERER_H
#define DW4_GUI_IGRENDERER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igVisualContext.h"

namespace Gap {
namespace Gui {
/* Draws one part of a frame. The insight core calls its renderers one after the other. 12 bytes. */
class igRenderer : public igObject {
public:
    igSmartPointer<igVisualContext> _visualContext; /* +8 */
    IG_ABSTRACT_OBJECT_DEFINE(igRenderer)
protected:
    static igMetaField *k_visualContext;
public:
    void setVisualContext(igVisualContext *context);
    virtual void initializeDrawing() = 0;
    virtual void terminateDrawing() = 0;
    virtual void traverse() = 0;
    virtual void draw() = 0;
};
}
}

#endif
