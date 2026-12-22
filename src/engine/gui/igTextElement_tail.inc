namespace Gap {
namespace Gui {

void igTextElement::setCurrentSize(const igVec3f &size)
{

}

void igTextElement::updateColor()
{
    igVertexArray *vertexArray = _geometryAttr->_vertexArray;
    if (vertexArray) {
        int count = vertexArray->_numVerts;
        for (int i = 0; i < count; i++)
            _geometryAttr->_vertexArray->setColor(i, _color);
    }
}

void igView::setModel(igModel *model)
{
    if (_model) {
        _model->removeView(this);
    }
    _model = model;

    if (_model) {
        _model->appendView(this);
    }
}
}
}

