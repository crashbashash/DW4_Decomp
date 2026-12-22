namespace Gap {
namespace Attrs {

IG_DEFINE_SYNCHRONIZE_CACHED_UNIT_ID(igTexGenMatrixAttr)

void igTexGenMatrixAttr::setUnitID(short id)
{
    _unitID = id;
    igAttr::setUnitID(id);
}

void igTexGenMatrixAttr::postFileRead()
{
    igVisualAttribute::postFileRead();
    igAttr::setUnitID((short)_unitID);
}

void igTexGenMatrixAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setMatrixPsx2(MATRIX_STACK_TEXGEN, m.mat[0]));
}

void igTexGenMatrixAttr::synchronizeDefault(igVisualContext *vc)
{
    igMatrix44f matrix;

    APPLY_TO_VC(vc, getMatrixPsx2(MATRIX_STACK_TEXGEN, matrix.mat[0]));
    m = matrix;
}
}
}
