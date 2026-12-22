namespace Gap {
namespace Attrs {

IG_DEFINE_SYNCHRONIZE_CACHED_UNIT_ID(igTexGenMatrixAttr)

void igTexGenMatrixAttr::setUnitID(short id)
{
    _unitID = id;
    igAttr::setUnitID(id);
}

void igTexGenMatrixAttr::userPostLoad()
{
    igVisualAttribute::userPostLoad();
    igAttr::setUnitID((short)_unitID);
}

void igTexGenMatrixAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setMatrixPsx2(14, m.mat[0]));
}

void igTexGenMatrixAttr::synchronizeDefault(igVisualContext *vc)
{
    igMatrix44f matrix;

    APPLY_TO_VC(vc, getMatrixPsx2(14, matrix.mat[0]));
    m = matrix;
}
}
}
