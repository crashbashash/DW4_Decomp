namespace Gap {
namespace Attrs {

void igMatrixOptStateAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setMatrixOptimizationState(_enabled));
}

void igMatrixOptStateAttr::synchronizeDefault(igVisualContext *vc)
{
    setState(APPLY_TO_VC(vc, getMatrixOptimizationState()));
}

/* Setter for the attribute's reflected _enabled flag. */
void igMatrixOptStateAttr::setState(bool enabled)
{
    _enabled = enabled;
}
}
}
