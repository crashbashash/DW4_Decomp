namespace Gap {
namespace Attrs {

void igStencilStateAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setStencilState(_enabled));
}

void igStencilStateAttr::synchronizeDefault(igVisualContext *vc)
{
    setState(vc->getStencilState());
}

void igStencilStateAttr::setState(bool enabled)
{
    _enabled = enabled;
}
}
}
