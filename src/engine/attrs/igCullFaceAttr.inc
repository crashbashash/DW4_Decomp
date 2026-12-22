namespace Gap {
namespace Attrs {

void igCullFaceAttr::synchronizeDefault(igVisualContext *vc)
{
    setState(vc->getCullFaceState());
    setMode(vc->getCullFaceMode());
}

void igCullFaceAttr::setMode(IG_GFX_CULL_FACE_MODE m)
{
    _mode = m;
}

void igCullFaceAttr::setState(bool enabled)
{
    _enabled = enabled;
}

void igCullFaceAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setCullFaceState(_enabled));
    APPLY_TO_VC(vc, setCullFaceMode(getMode()));
}
}
}
