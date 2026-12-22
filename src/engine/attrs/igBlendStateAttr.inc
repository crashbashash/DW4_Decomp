namespace Gap {
namespace Attrs {

void igBlendStateAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setBlendingState(_enabled));
}

void igBlendStateAttr::synchronizeDefault(igVisualContext *vc)
{
    setState(vc->getBlendingState());
}

void igBlendStateAttr::setState(bool enabled)
{
    _enabled = enabled;
}
}
}
