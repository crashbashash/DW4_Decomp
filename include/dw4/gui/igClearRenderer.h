#ifndef DW4_GUI_IGCLEARRENDERER_H
#define DW4_GUI_IGCLEARRENDERER_H

#include "dw4/gui/igRenderer.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gui {
/* Clears the buffers before the other renderers draw. 16 bytes. */
class igClearRenderer : public igRenderer {
public:
    unsigned int _buffersToClear;                  /* +12 */
    IG_OBJECT_DEFINE(igClearRenderer)
private:
    static igMetaField *k_buffersToClear;
public:
    virtual void traverse() {}
    virtual void initializeDrawing();
    virtual void terminateDrawing() {}
    virtual void draw();
};
}
}

#endif
