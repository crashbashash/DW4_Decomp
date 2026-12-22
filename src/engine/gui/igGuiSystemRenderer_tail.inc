namespace Gap {
namespace Gui {

void igGuiSystemRenderer::initializeDrawing()
{
    _commonTraversal->setVisualContext(_visualContext);
    float viewMatrix[16];
    igMatrix44f_Copy(viewMatrix, (const float *)&_model->_viewMatrix);
    _commonTraversal->setViewMatrix((const igMatrix44f *)viewMatrix);
}

void igGuiSystemRenderer::terminateDrawing()
{

}

void igGuiSystemRenderer::traverse()
{
    _commonTraversal->reset();
    _commonTraversal->apply(_root);
    _displayListAttr = _commonTraversal->getOutput();
}

void igGuiSystemRenderer::draw()
{
    _visualContext->setMatrix(IG_GFX_MATRIX_STACK_PROJECTION, _model->_projectionMatrix);
    _displayListAttr->apply(_visualContext);
}
}
}

