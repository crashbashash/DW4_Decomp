namespace Gap {
namespace Attrs {

void igPolygonModeAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setRenderMode(getMode()));
}

void igPolygonModeAttr::synchronizeDefault(igVisualContext *vc)
{
    setMode(vc->getRenderMode());
}

void igPolygonModeAttr::setMode(IG_GFX_RENDER_MODE mode)
{
    _mode = mode;
}
}
}
