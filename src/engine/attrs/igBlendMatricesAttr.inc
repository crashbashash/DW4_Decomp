namespace Gap {
namespace Attrs {

void igBlendMatricesAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setBlendingMatrices(_currentMatrixCount, getMatrixArray()));
}

void igBlendMatricesAttr::synchronizeDefault(igVisualContext *vc)
{

}
}
}
