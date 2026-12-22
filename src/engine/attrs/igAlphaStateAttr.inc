namespace Gap {
namespace Attrs {

void igAlphaStateAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setAlphaTestState(_enabled));
}

void igAlphaStateAttr::synchronizeDefault(igVisualContext *vc)
{
    setState(vc->getAlphaTestState());
}

void igAlphaStateAttr::setState(bool enabled)
{
    _enabled = enabled;
}
}
}
