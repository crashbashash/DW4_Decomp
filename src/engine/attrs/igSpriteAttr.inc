namespace Gap {
namespace Attrs {
/* Not in this game's program: the original's linker left it out. Its body was read from the game's GameCube version. */
void igSpriteAttr::apply(igVisualContext *vc)
{
    vc->setVertexArray(_vertexArray);
    _extension->setSpriteSizeSpace(_spriteSpace);
    _extension->beginSprites();
    _extension->draw(_numPrims, _offset);
    _extension->endSprites();
}
}
}
