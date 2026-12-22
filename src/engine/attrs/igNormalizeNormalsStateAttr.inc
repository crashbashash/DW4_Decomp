namespace Gap {
namespace Attrs {

void igNormalizeNormalsStateAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setNormalizeNormalsState(_enabled));
}

void igNormalizeNormalsStateAttr::synchronizeDefault(igVisualContext *vc)
{
    _enabled = vc->getNormalizeNormalsState();
}
}
}
