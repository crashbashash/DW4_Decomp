namespace Gap {
namespace Attrs {

void igLightingStateAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setLightingState(_enabled));
}

void igLightingStateAttr::synchronizeDefault(igVisualContext *vc)
{
    setState(vc->getLightingState());
}

void igLightingStateAttr::setState(bool enabled)
{
    _enabled = enabled;
}
}
}
