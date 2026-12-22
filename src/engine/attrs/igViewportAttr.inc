namespace Gap {
namespace Attrs {

void igViewportAttr::apply(igVisualContext *vc)
{
    ((igPsx2VisualContext *)vc)->igPsx2VisualContext::setViewport(_x, _y, _w, _h, _nearZ, _farZ);
}

void igViewportAttr::synchronizeDefault(igVisualContext *vc)
{
    int x;
    int y;
    int w;
    int h;
    float nearZ;
    float farZ;

    vc->getViewport(x, y, w, h, nearZ, farZ);
    _x = x;
    _y = y;
    _w = w;
    _h = h;
    _nearZ = nearZ;
    _farZ = farZ;
}
}
}
