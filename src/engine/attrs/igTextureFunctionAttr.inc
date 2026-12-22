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
    _arg0 = 3;
    _arg1 = 0;
    _type = 2;
    _functionType = 2;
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

/* Setter for `_type`; it also clears `_call_state`, the attribute's per-call state byte, so the
 * new type is applied afresh on the next apply. */

void igTextureFunctionAttr::setStageType(int type)
{
    _type = type;
    _call_state = 0;
}

void igTextureFunctionAttr::apply(igVisualContext *vc)
{
    if (_extension != 0) {
        int functionType = _functionType;

        if (_call_state == 2) {
            APPLY_TO_VC(vc, setTextureStageFunc(_unitID, _mode));
            return;
        }
        if (_unitID > 0)
            _extension->setTextureStageFunction(_unitID, (igMultiTextureExt::TEXTURE_FUNCTION_TYPE)functionType,
                                                (igMultiTextureExt::TEXTURE_FUNCTION)_mode);
        _extension->setTextureStageType(_unitID, (igMultiTextureExt::TEXTURE_FUNCTION_TYPE)functionType,
                                        (igMultiTextureExt::TEXTURE_STAGE_TYPE)_type);
        return;
    }
    APPLY_TO_VC(vc, setTextureStageFunc(_unitID, _mode));
}
}
}
