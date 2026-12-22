namespace Gap {
namespace Attrs {

void igTimeAttr::apply(igVisualContext *rc)
{
    rc->_renderingTime = _time;
}

void igTimeAttr::synchronizeDefault(igVisualContext *visualContext)
{
    _time = visualContext->_renderingTime;
}
}
}
