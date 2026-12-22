namespace Gap {
namespace Attrs {

void igVertexBlendMatrixAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setMatrix((IG_GFX_MATRIX_STACK)(_blendMatID + IG_GFX_MATRIX_STACK_VERTEX_BLEND_0), _m));
}

IG_DEFINE_SYNCHRONIZE_CACHED_UNIT_ID(igVertexBlendMatrixAttr)

void igVertexBlendMatrixAttr::setUnitID(short id)
{
    _blendMatID = id;
    igAttr::setUnitID(id);
}

void igVertexBlendMatrixAttr::postFileRead()
{
    igVisualAttribute::postFileRead();
    igAttr::setUnitID((short)_blendMatID);
}

void igVertexBlendMatrixAttr::synchronizeDefault(igVisualContext *vc)
{
    igMatrix44f matrix;

    vc->getMatrix((IG_GFX_MATRIX_STACK)(_blendMatID + IG_GFX_MATRIX_STACK_VERTEX_BLEND_0), matrix);
    setMatrix(matrix);
}

void igVertexBlendMatrixAttr::setMatrix(const igMatrix44f &matrix)
{
    _m = matrix;
}

int igVertexBlendMatrixAttr::getUnitCount(igCapabilityManager *capabilityManager)
{
    return capabilityManager->getCapability(IG_GFX_CAPABILITY_MAX_VERTEX_BLEND_MATRICES);
}
}
}
