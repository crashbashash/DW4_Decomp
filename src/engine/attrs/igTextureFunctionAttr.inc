namespace Gap {
namespace Attrs {

igMultiTextureExt *igTextureFunctionAttr::_extension;

IG_DEFINE_SYNCHRONIZE_CACHED_UNIT_ID(igTextureFunctionAttr)

void igTextureFunctionAttr::setUnitID(short id)
{
    _unitID = id;
    igAttr::setUnitID(id);
}

void igTextureFunctionAttr::postFileRead()
{
    igVisualAttribute::postFileRead();
    igAttr::setUnitID((short)_unitID);
}

/* The PlayStation 2 takes the modes of its own texture functions. */
void igTextureFunctionAttr::userRegister()
{
    ((igEnumMetaField *)k_mode)->_getMetaEnumFunction = igPsx2MultiTextureExt::getTEXTURE_FUNCTION_PSX2MetaEnum;
}

void igTextureFunctionAttr::initDefaults()
{
    igVisualAttribute::initDefaults();
    _arg0 = igMultiTextureExt::IG_MULTITEXTURE_ARGUMENT_TEXTURE;
    _arg1 = igMultiTextureExt::IG_MULTITEXTURE_ARGUMENT_PREV_STAGE_OUTPUT;
    _type = igMultiTextureExt::IG_MULTITEXTURE_STAGE_COMBINE2;
    _functionType = igMultiTextureExt::IG_MULTITEXTURE_FUNCTION_TYPE_COLOR_AND_ALPHA;
}

void igTextureFunctionAttr::releaseDefaults()
{
    if (getMeta()->getInstanceCount(true) == 0)
        _extension = 0;
    igVisualAttribute::releaseDefaults();
}

void igTextureFunctionAttr::synchronizeDefault(igVisualContext *vc)
{
    _mode = vc->getTextureStageFunc(_unitID);
    if (_extension == 0)
        _extension = (igMultiTextureExt *)vc->getExt("igMultiTextureExt");
}

int igTextureFunctionAttr::getUnitCount(igCapabilityManager *capabilityManager)
{
    return capabilityManager->getCapability(IG_GFX_CAPABILITY_MAX_TEXTURE_STAGES_PSX2);
}

void igTextureFunctionAttr::setStageType(igMultiTextureExt::TEXTURE_STAGE_TYPE type)
{
    _type = type;
    _call_state = IG_TEXTURE_FUNCTION_ATTR_TYPE_ALL;
}

void igTextureFunctionAttr::apply(igVisualContext *vc)
{
    if (_extension != 0) {
        igMultiTextureExt::TEXTURE_FUNCTION_TYPE functionType = _functionType;

        if (_call_state == IG_TEXTURE_FUNCTION_ATTR_TYPE_FUNC) {
            APPLY_TO_VC(vc, setTextureStageFunc(_unitID, (IG_GFX_TEXTURE_FUNCTION)_mode));
            return;
        }
        if (_unitID > 0)
            _extension->setTextureStageFunction(_unitID, functionType,
                                                (igMultiTextureExt::TEXTURE_FUNCTION)_mode);
        _extension->setTextureStageType(_unitID, functionType, (igMultiTextureExt::TEXTURE_STAGE_TYPE)(igEnum)_type);
        return;
    }
    APPLY_TO_VC(vc, setTextureStageFunc(_unitID, (IG_GFX_TEXTURE_FUNCTION)_mode));
}
}
}
