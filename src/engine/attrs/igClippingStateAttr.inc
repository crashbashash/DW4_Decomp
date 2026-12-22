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

/* Setter: stores the clipping-state enable flag (`_enabled`, an igBoolMetaField of the reflected
 * igClippingStateAttr). */
void igClippingStateAttr::setState(bool enabled)
{
    _enabled = enabled;
}
}
}
