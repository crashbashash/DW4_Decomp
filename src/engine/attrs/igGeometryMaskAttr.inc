namespace Gap {
namespace Attrs {

void igGeometryMaskAttr::apply(igVisualContext *vc)
{
    igVertexComponentFilter mask = getMask();

    APPLY_TO_VC(vc, setVertexMask(mask));
}

void igGeometryMaskAttr::synchronizeDefault(igVisualContext *vc)
{
    igVertexComponentFilter mask = vc->getVertexMask();

    _mask = mask;
}
}
}
