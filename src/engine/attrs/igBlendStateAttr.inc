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

/* Setter: stores the blend-state enable flag (`_enabled`, an igBoolMetaField of the reflected
 * igBlendStateAttr). */
void igBlendStateAttr::setState(bool enabled)
{
    _enabled = enabled;
}
}
}
