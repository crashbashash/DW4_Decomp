namespace Gap {
namespace Attrs {

void igSetRenderDestinationAttr::apply(igVisualContext *pVC)
{
    if (_pRDAttr == 0) {
        return;
    }
    if (_pRDAttr->getHandle() < 0) {
        _pRDAttr->apply(pVC);
        if (_pRDAttr->getHandle() < 0) {
            return;
        }
    }
    if (_pRDAttr->getType() == IG_GFX_RENDERDESTINATION_TEXTURE) {

        if (_pRDAttr->getTexture() == 0) {
            return;
        }
        if (_pRDAttr->getTexture()->getSource() != IG_GFX_TEXTURE_SOURCE_BUFFER) {
            _pRDAttr->getTexture()->reset();
            _pRDAttr->getTexture()->setSource(IG_GFX_TEXTURE_SOURCE_BUFFER);
        }
        int texId = _pRDAttr->getTexture()->getHandle();
        if (texId > -1) {
            APPLY_TO_VC(pVC, setRenderDestination(_pRDAttr->getHandle(), &texId, 0));
        } else if (_pRDAttr->getTextureCreateMode() == igRenderDestinationAttr::RENDERDESTINATION_TEXTURE_CREATE_MODE_AUTO_CREATE) {
            APPLY_TO_VC(pVC, setRenderDestination(_pRDAttr->getHandle(), &texId, 0));
            _pRDAttr->getTexture()->setHandle(texId);
        }
    } else {
        APPLY_TO_VC(pVC, setRenderDestination(_pRDAttr->getHandle(), 0));
    }
}

void igSetRenderDestinationAttr::synchronizeDefault(igVisualContext *vc)
{
    if (_pRDAttr == 0) {
        _pRDAttr = igSmartPointer<igRenderDestinationAttr>(igRenderDestinationAttr::_instantiateRefFromPool(getMemoryPool()));
    }
    _pRDAttr->synchronizeDefault(vc);
}

void igSetRenderDestinationAttr::releaseDefaults()
{
    reset();
    igVisualAttribute::releaseDefaults();
}

void igSetRenderDestinationAttr::reset()
{
    if (_pRDAttr != 0) {
        _pRDAttr->reset();
    }
}
}
}
