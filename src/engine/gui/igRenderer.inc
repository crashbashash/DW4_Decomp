namespace Gap {
namespace Gui {

void igRenderer::setVisualContext(igVisualContext *context)
{
    if (_visualContext != context) {
        if (_visualContext)
            terminateDrawing();
        _visualContext = context;
        if (_visualContext)
            initializeDrawing();
    }
}

void igClearRenderer::initializeDrawing() {
    _visualContext->setClearStencil(0);
    _buffersToClear = IG_GFX_RENDER_BUFFER_BITS_COLOR | IG_GFX_RENDER_BUFFER_BITS_DEPTH;
    igVisualContext *context = _visualContext;
    if (context->getStencilBitsPerPixel(context->getCurrentRenderDestination()) > 0) {
        _buffersToClear = _buffersToClear | IG_GFX_RENDER_BUFFER_BITS_STENCIL;
    }
}

void igClearRenderer::draw()
{
    _visualContext->clearRenderDestination(_buffersToClear);
}
}
}
