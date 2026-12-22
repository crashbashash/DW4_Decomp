namespace Gap {
namespace Attrs {

void igTextureUnloadAttr::apply(igVisualContext *vc)
{
    igTextureAttr *texture = _texture;

    if (texture != 0) {
        int texId = texture->_texId;

        if (texId != -1)
            APPLY_TO_VC(vc, unloadTexture(texId));
    }
}

IG_DEFINE_SYNCHRONIZE_CACHED_UNIT_ID(igTextureUnloadAttr)

void igTextureUnloadAttr::postFileRead()
{
    igVisualAttribute::postFileRead();
    igAttr::setUnitID((short)_unitID);
}

void igTextureUnloadAttr::setUnitID(short id)
{
    _unitID = id;
    igAttr::setUnitID(id);
}

void igTextureUnloadAttr::synchronizeDefault(igVisualContext *vc)
{

}

int igTextureUnloadAttr::getUnitCount(igCapabilityManager *capabilityManager)
{
    return capabilityManager->getCapability(IG_GFX_CAPABILITY_MAX_TEXTURE_STAGES_PSX2);
}
}
}
