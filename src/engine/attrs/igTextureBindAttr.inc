int g_igTextureBindAttr_applySlotFast;
int g_igTextureBindAttr_applySlotDefault;

namespace Gap {
namespace Attrs {

int igTextureBindAttr::getUnitCount(igCapabilityManager *capabilityManager)
{
    return ((igCapabilityManagerDispatchView *)capabilityManager)->getCapability(IG_GFX_CAPABILITY_MAX_TEXTURE_STAGES_PSX2);
}

/* Empty leaf in igTextureBindAttr vtable slot 26 (+0x68): a do-nothing default for a virtual this
 * attribute does not need. */
void igTextureBindAttr::synchronizeDefault(igVisualContext *vc)
{

}

void igTextureBindAttr::reset()
{
    if (_texture != 0) {
        _texture->reset();
    }
}

void igTextureBindAttr::setup(igVisualContext *context)
{
    if (_texture != 0) {
        _texture->setup(context);
    }
}

void igTextureBindAttr::applyFast(igVisualContext *vc)
{
    igTextureAttr *texture = _texture;

    ((igPsx2VisualContext *)vc)->igPsx2VisualContext::setTexture(texture ? texture->getHandle() : -1, _unitID);
}

void igTextureBindAttr::apply(igVisualContext *vc)
{
    int texId;

    if (_texture == 0) {
        ((igPsx2VisualContext *)vc)->igPsx2VisualContext::setTexture(-1, _unitID);
        return;
    }
    _texture->apply(vc);
    texId = _texture->getHandle();
    if (texId >= 0) {
        ((igPsx2VisualContext *)vc)->igPsx2VisualContext::setTexture(texId, _unitID);
    }
}

void igTextureBindAttr::synchronizeCachedUnitID(igObject *obj)
{
    igTextureBindAttr *attr = (igTextureBindAttr *)obj;

    attr->setCachedUnitID(attr->_unitID);
}

void igTextureBindAttr::userPostLoad()
{
    igVisualAttribute::userPostLoad();
    igAttr::setUnitID((short)_unitID);
}

void igTextureBindAttr::setUnitID(short id)
{
    _unitID = id;
    igAttr::setUnitID(id);
}
}
}

typedef void (Gap::Attrs::igTextureBindAttr::*BindApplyFunction)(Gap::Gfx::igVisualContext *vc);

/* How the compiler holds a pointer to a member function; a virtual one is the offset of its slot. */
struct MemberFunctionWords {
    int thisDelta;
    int slotOffset;
    void *address;
};

/* Puts applyFast in the place of apply in igTextureBindAttr's virtual table, or apply back. */
void igTextureBindAttr_SetFastApply(int enable) {
    BindApplyFunction apply = &Gap::Attrs::igTextureBindAttr::apply;
    int slot;
    int offset;
    int vtable;
    vtable = Gap::Attrs::igTextureBindAttr::getClassMeta()->_vTablePointer;
    offset = ((MemberFunctionWords *)&apply)->slotOffset;
    if (g_igTextureBindAttr_slotsCached == 0) {
        g_igTextureBindAttr_applySlotDefault = *(int *)(vtable + offset);
        BindApplyFunction applyFast = &Gap::Attrs::igTextureBindAttr::applyFast;
        g_igTextureBindAttr_applySlotFast = *(int *)(vtable + ((MemberFunctionWords *)&applyFast)->slotOffset);
        g_igTextureBindAttr_slotsCached = 1;
    }
    if (enable != 0) {
        slot = g_igTextureBindAttr_applySlotFast;
    } else {
        slot = g_igTextureBindAttr_applySlotDefault;
    }
    *(int *)(vtable + offset) = slot;
    g_igTextureBindAttr_fastApplyEnabled = enable;
}

namespace Gap {
namespace Attrs {

void igTextureBindAttr::userRegister()
{
    unsigned char enable;

    enable = 0;
    ((igRegistry *)g_objectSystem->configRegistry)->getValue(7, "enableIgTextureAttrFastApply", enable, 0, 0);
    igTextureBindAttr_SetFastApply(enable);
}
}
}
