namespace Gap {
namespace Attrs {

void igAlphaStateAttr::apply(igVisualContext *vc)
{
    ((igPsx2VisualContext *)vc)->igPsx2VisualContext::setAlphaTestState(_enabled);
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
