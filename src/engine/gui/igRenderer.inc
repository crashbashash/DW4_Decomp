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
    igVisualContext *context;

    _visualContext->setClearStencil(0);
    _buffersToClear = 3;
    context = _visualContext;
    if (context->getStencilBitsPerPixel(context->getCurrentRenderDestination()) > 0) {
        _buffersToClear = _buffersToClear | 4;
    }
}

void igClearRenderer::draw()
{
    _visualContext->clearRenderDestination(_buffersToClear);
}
}
}
