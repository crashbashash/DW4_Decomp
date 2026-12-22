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

void igShadeModelAttr::setMode(IG_GFX_SHADING_MODE m)
{
    _mode = m;
}
}
}
