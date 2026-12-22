namespace Gap {
namespace Attrs {

void igClippingStateAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setViewportClippingState(_enabled));
}

void igClippingStateAttr::synchronizeDefault(igVisualContext *vc)
{
    setState(vc->getViewportClippingState());
}

void igClippingStateAttr::setState(bool enabled)
{
    _enabled = enabled;
}
}
}
