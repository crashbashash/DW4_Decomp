namespace Gap {
namespace Attrs {

IG_DEFINE_SYNCHRONIZE_CACHED_UNIT_ID(igTextureStateAttr)

void igTextureStateAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setTextureStageState(_unitID, _enabled));
}

void igTextureStateAttr::postFileRead()
{
    igVisualAttribute::postFileRead();
    igAttr::setUnitID((short)_unitID);
}

void igTextureStateAttr::setUnitID(short id)
{
    _unitID = id;
    igAttr::setUnitID(id);
}

void igTextureStateAttr::synchronizeDefault(igVisualContext *vc)
{
    setState(vc->getTextureStageState(_unitID));
}

/* Setter for the reflected bool field _enabled. */

void igTextureStateAttr::setState(bool enb)
{
    _enabled = enb;
}

int igTextureStateAttr::getUnitCount(igCapabilityManager *capabilityManager)
{
    return capabilityManager->getCapability(IG_GFX_CAPABILITY_MAX_TEXTURE_STAGES_PSX2);
}
}
}
