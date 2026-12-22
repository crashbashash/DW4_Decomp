namespace Gap {
namespace Attrs {

void igProjectionMatrixAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setMatrix(IG_GFX_MATRIX_STACK_PROJECTION, _m));
}

void igProjectionMatrixAttr::synchronizeDefault(igVisualContext *vc)
{
    igMatrix44f matrix;

    vc->getMatrix(IG_GFX_MATRIX_STACK_PROJECTION, matrix);
    setMatrix(matrix);
}

void igProjectionMatrixAttr::setMatrix(const igMatrix44f &matrix)
{
    _m = matrix;
}
}
}
