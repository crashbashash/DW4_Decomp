namespace Gap {
namespace Attrs {

void igVertexBlendStateAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setVertexBlendingState(_enabled));
}

void igVertexBlendStateAttr::synchronizeDefault(igVisualContext *vc)
{
    setState(vc->getVertexBlendingState());
}

void igVertexBlendStateAttr::setState(bool enabled)
{
    _enabled = enabled;
}
}
}
