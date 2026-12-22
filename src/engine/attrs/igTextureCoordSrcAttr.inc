namespace Gap {
namespace Attrs {

void igTextureCoordSourceAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setTextureStageCoordSource(_unitID, getMode(), _texCoordIndex));
}

int igTextureCoordSourceAttr::getUnitCount(igCapabilityManager *capabilityManager)
{
    return capabilityManager->getCapability(IG_GFX_CAPABILITY_MAX_TEXTURE_STAGES_PSX2);
}

IG_DEFINE_SYNCHRONIZE_CACHED_UNIT_ID(igTextureCoordSourceAttr)

void igTextureCoordSourceAttr::userPostLoad()
{
    igVisualAttribute::userPostLoad();
    igAttr::setUnitID((short)_unitID);
}

void igTextureCoordSourceAttr::setUnitID(short id)
{
    _unitID = id;
    igAttr::setUnitID(id);
}

void igTextureCoordSourceAttr::synchronizeDefault(igVisualContext *vc)
{
    IG_GFX_TEXTURE_COORD_SOURCE source = (IG_GFX_TEXTURE_COORD_SOURCE)_mode;
    int index;

    vc->getTextureStageCoordSource(_unitID, source, index);
    _mode = source;
    _texCoordIndex = index;
}
}
}
