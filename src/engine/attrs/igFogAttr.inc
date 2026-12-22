namespace Gap {
namespace Attrs {

void igFogAttr::apply(igVisualContext *rc)
{
    APPLY_TO_VC(rc, setFogMode((IG_GFX_FOG_MODE)getMode()));
    APPLY_TO_VC(rc, setFogDensity(_density));
    APPLY_TO_VC(rc, setFogColor(_color));
    APPLY_TO_VC(rc, setFogNear(_nearVal));
    APPLY_TO_VC(rc, setFogFar(_farVal));
}

void igFogAttr::synchronizeDefault(igVisualContext *vc)
{
    setMode(vc->getFogMode());
    setDensity(vc->getFogDensity());
    igVec4f color;
    vc->getFogColor(color);
    setColor(color);
    setNearFar(vc->getFogNear(), vc->getFogFar());
}
}
}
