namespace Gap {
namespace Attrs {
/* Not in this game's program: the original's linker left it out. Its body was read from the game's GameCube version. */
void igPointSpriteSizeAttr::apply(igVisualContext *vc)
{
    if (_extension != 0) {
        _extension->setSpriteSize(_size);
    }
}
}
}
