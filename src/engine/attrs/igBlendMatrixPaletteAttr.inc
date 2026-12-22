namespace Gap {
namespace Attrs {

void igBlendMatrixPaletteAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setBlendingMatrices(_currentMatrixCount, getMatrixArray()));
}

void igBlendMatrixPaletteAttr::synchronizeDefault(igVisualContext *vc)
{
}
}
}
