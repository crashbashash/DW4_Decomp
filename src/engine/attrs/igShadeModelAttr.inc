namespace Gap {
namespace Attrs {

void igShadeModelAttr::apply(igVisualContext *vc)
{
    ((igPsx2VisualContext *)vc)->igPsx2VisualContext::setShadingMode(getMode());
}

void igShadeModelAttr::synchronizeDefault(igVisualContext *vc)
{
    setMode(vc->getShadingMode());
}

/* Setter for the reflected _mode field (the shading mode enum). */

void igShadeModelAttr::setMode(IG_GFX_SHADING_MODE m)
{
    _mode = m;
}
}
}

/* The copy of igPointSpriteExt::setSpriteSizeSpace the extensions' tables point to. */
void igPointSpriteExt_SetSpriteSizeSpace(Gap::Gfx::igPointSpriteExt *ext, IG_GFX_SPRITE_SIZE_SPACE space) {
    ext->_spriteSizeSpace = space;
}
