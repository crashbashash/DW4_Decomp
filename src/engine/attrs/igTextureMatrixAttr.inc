namespace Gap {
namespace Attrs {

void igTextureMatrixAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setTextureMatrixProjectiveState(_unitID, _isProjective));
    APPLY_TO_VC(vc, setMatrix((IG_GFX_MATRIX_STACK)(_unitID + IG_GFX_MATRIX_STACK_TEXTURE_0), _m));
}

IG_DEFINE_SYNCHRONIZE_CACHED_UNIT_ID(igTextureMatrixAttr)

void igTextureMatrixAttr::postFileRead()
{
    igVisualAttribute::postFileRead();
    igAttr::setUnitID((short)_unitID);
}

void igTextureMatrixAttr::setUnitID(short id)
{
    _unitID = id;
    igAttr::setUnitID(id);
}

void igTextureMatrixAttr::synchronizeDefault(igVisualContext *vc)
{
    igMatrix44f matrix;

    vc->getMatrix((IG_GFX_MATRIX_STACK)(_unitID + IG_GFX_MATRIX_STACK_TEXTURE_0), matrix);
    setMatrix(matrix);
    _isProjective = APPLY_TO_VC(vc, getTextureMatrixProjectiveState(_unitID));
}

void igTextureMatrixAttr::setMatrix(const igMatrix44f &matrix)
{
    _m = matrix;
}

int igTextureMatrixAttr::getUnitCount(igCapabilityManager *capabilityManager)
{
    return capabilityManager->getCapability(IG_GFX_CAPABILITY_MAX_TEXTURE_STAGES_PSX2);
}
}
}
