namespace Gap {
namespace Attrs {
/* Lets each morph of the list change the vertices of the geometry, then draws the geometry.
 * Not in this game's program: the original's linker left it out. Its body was read from the game's GameCube version. */
void igMorphedGeometryAttr::apply(igVisualContext *vc)
{
    if (_geometry != 0) {
        igVertexArray *vertices = _geometry->_vertexArray;
        vertices->setUsageFlags(vertices->_usageFlags | IG_GFX_USAGE_UPDATE_AFTER_DRAW);
        for (int i = 0; i < _morphList->getCount(); i++) {
            _morphList->get(i)->morph(vertices);
        }
        _geometry->apply(vc);
    }
}
}
}
