namespace Gap {
namespace Attrs {

IG_DEFINE_SYNCHRONIZE_CACHED_UNIT_ID(igTextureMatrixStateAttr)

void igTextureMatrixStateAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setTextureMatrixState(_unitID, _enabled));
}

void igTextureMatrixStateAttr::postFileRead()
{
    igVisualAttribute::postFileRead();
    igAttr::setUnitID((short)_unitID);
}

void igTextureMatrixStateAttr::setUnitID(short id)
{
    _unitID = id;
    igAttr::setUnitID(id);
}

void igTextureMatrixStateAttr::synchronizeDefault(igVisualContext *vc)
{
    setState(vc->getTextureMatrixState(_unitID));
}

/* Setter for the reflected bool field _enabled. */

void igTextureMatrixStateAttr::setState(bool enb)
{
    _enabled = enb;
}

int igTextureMatrixStateAttr::getUnitCount(igCapabilityManager *capabilityManager)
{
    return capabilityManager->getCapability(IG_GFX_CAPABILITY_MAX_TEXTURE_STAGES_PSX2);
}
}
}
