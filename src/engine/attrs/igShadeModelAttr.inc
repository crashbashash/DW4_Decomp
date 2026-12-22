namespace Gap {
namespace Attrs {

void igShadeModelAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setShadingMode(getMode()));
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

