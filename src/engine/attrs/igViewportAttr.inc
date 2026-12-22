namespace Gap {
namespace Attrs {

void igViewportAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setViewport(_x, _y, _w, _h, _nearZ, _farZ));
}

void igViewportAttr::synchronizeDefault(igVisualContext *vc)
{
    int x;
    int y;
    int width;
    int height;
    float nearZ;
    float farZ;

    vc->getViewport(x, y, width, height, nearZ, farZ);
    _x = x;
    _y = y;
    _w = width;
    _h = height;
    _nearZ = nearZ;
    _farZ = farZ;
}
}
}
