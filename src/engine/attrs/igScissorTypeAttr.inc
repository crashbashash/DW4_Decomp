namespace Gap {
namespace Attrs {
/* Not in this game's program: the original's linker left it out. Its body was read from the game's GameCube version. */
void igScissorTypeAttr::synchronizeDefault(igVisualContext *vc)
{
    _type = vc->getScissorType();
}
}
}
