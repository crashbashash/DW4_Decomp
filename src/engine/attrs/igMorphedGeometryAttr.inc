namespace Gap {
namespace Attrs {
/* Not in this game's program: the original's linker left it out. Its body was read from the game's GameCube version. */
void igMorphedGeometryAttr::apply(igVisualContext *vc)
{
    if (_geometry != 0) {
        igVertexArray *vertices = _geometry->_vertexArray;
        vertices->setUsageFlags(vertices->_usageFlags | 4);
        for (int i = 0; i < _morphList->getCount(); i++) {
            _morphList->get(i)->morph(vertices);
        }
        _geometry->apply(vc);
    }
}
}
}
