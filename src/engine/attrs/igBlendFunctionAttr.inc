namespace Gap {
namespace Attrs {

igBlendEquationExt *igBlendFunctionAttr::_extension;

void igBlendFunctionAttr::releaseDefaults()
{
    if (getMeta()->getInstanceCount(true) == 0)
        _extension = 0;
    igVisualAttribute::releaseDefaults();
}

void igBlendFunctionAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setBlendingStageFunc(getSource(), getDestination(), _blendConstant, _blendStage));
    if (_extension != 0) {
        _extension->setEquation(_eq);
        ((igPsx2BlendEquationExt *)_extension)->setBlendFactors(_blendA, _blendB, _blendC, _blendD,
                                               (char)_blendConstant);
        _extension->applyEquation();
    }
}

void igBlendFunctionAttr::synchronizeDefault(igVisualContext *vc)
{
    setSource(vc->getBlendingSource());
    setDestination(vc->getBlendingDestination());
    if (_extension == 0)
        _extension = (igBlendEquationExt *)vc->getExt("igBlendEquationExt");
}

void igBlendFunctionAttr::setDestination(IG_GFX_BLENDING_FUNCTION d)
{
    _dst = d;
}

void igBlendFunctionAttr::setSource(IG_GFX_BLENDING_FUNCTION s)
{
    _src = s;
}

IG_DEFINE_SYNCHRONIZE_CACHED_UNIT_ID(igBlendFunctionAttr)

void igBlendFunctionAttr::setUnitID(short id)
{
    _blendStage = id;
    igAttr::setUnitID(id);
}

void igBlendFunctionAttr::postFileRead()
{
    igVisualAttribute::postFileRead();
    igAttr::setUnitID(_blendStage);
}

/* The invariance function of the field _blendConstantFloat: makes the GS's constant from it, where 128 is 1. */
void igBlendFunctionAttr::constantChanged(igObject *obj)
{
    igBlendFunctionAttr *attr = (igBlendFunctionAttr *)obj;

    attr->_blendConstant = (unsigned int)(128.0f * attr->_blendConstantFloat);
}

int igBlendFunctionAttr::getUnitCount(igCapabilityManager *capabilityManager)
{
    return capabilityManager->getCapability(IG_GFX_CAPABILITY_MAX_TEXTURE_STAGES_PSX2);
}
}
}
