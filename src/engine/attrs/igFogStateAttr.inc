namespace Gap {
namespace Attrs {

void igFogStateAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setFogState(_enabled));
}

void igFogStateAttr::synchronizeDefault(igVisualContext *vc)
{
    setState(vc->getFogState());
}

void igFogStateAttr::setState(bool enabled)
{
    _enabled = enabled;
}
}
}
