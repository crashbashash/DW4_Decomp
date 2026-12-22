namespace Gap {
namespace Attrs {
/* Not in this game's program: the original's linker left it out. Its body was read from the game's GameCube version. */
void igGeometryAttr2::reset()
{
    if (_vertexArray != 0) {
        _vertexArray->reset();
    }
    if (_indexArray != 0) {
        _indexArray->reset();
    }
}
}
}
