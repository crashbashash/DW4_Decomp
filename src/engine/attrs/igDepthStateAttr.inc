namespace Gap {
namespace Attrs {

void igDepthStateAttr::synchronizeDefault(igVisualContext *vc)
{
    setState(vc->getDepthTestState());
}

void igDepthStateAttr::setState(bool enabled)
{
    _enabled = enabled;
}

void igDepthStateAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setDepthTestState(_enabled));
}
}
}
