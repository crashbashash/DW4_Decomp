namespace Gap {
namespace Attrs {

/* apply: create the render destination on first use (copying the current one's format unless
 * `_iCreateMode` is 1, or adopting it when 2), then hold the context. */

void igRenderDestinationAttr::apply(igVisualContext *vc)
{

    if (!_bEnabled) {
        return;
    }
    _iPrevRDHandle = APPLY_TO_VC(vc, getCurrentRenderDestination());
    if (_iRDHandle < 0) {
        if (_iCreateMode != RENDERDESTINATION_CREATE_MODE_AUTONOMOUS) {
            int sizeX;
            int sizeY;
            APPLY_TO_VC(vc, getRenderDestinationSize(_iPrevRDHandle, sizeX, sizeY));
            _iSizeX = sizeX;
            _iSizeY = sizeY;
            _iColorBitCount = APPLY_TO_VC(vc, getColorBitsPerPixel(_iPrevRDHandle));
            _iAlphaBitCount = APPLY_TO_VC(vc, getAlphaBitsPerPixel(_iPrevRDHandle));
            _iDepthBitCount = APPLY_TO_VC(vc, getDepthBitsPerPixel(_iPrevRDHandle));
            _iStencilBitCount = APPLY_TO_VC(vc, getStencilBitsPerPixel(_iPrevRDHandle));
        }
        if (_iCreateMode == RENDERDESTINATION_CREATE_MODE_USE_DEFAULT) {
            _iRDHandle = _iPrevRDHandle;
        } else {
            igRenderDestinationFormat desc;
            desc._iWidth = _iSizeX;
            desc._iHeight = _iSizeY;
            desc._iColorBitsPerPixel = _iColorBitCount;
            desc._iAlphaBitsPerPixel = _iAlphaBitCount;
            desc._iDepthBitsPerPixel = _iDepthBitCount;
            desc._iStencilBitsPerPixel = _iStencilBitCount;
            desc._iType = (IG_GFX_RENDERDESTINATION_TYPE)_iType;
            _iRDHandle = APPLY_TO_VC(vc, createRenderDestination(&desc));
        }
    }
    _vc = vc;
}

void igRenderDestinationAttr::synchronizeDefault(igVisualContext *pVC)
{
    int size[2];

    int handle = pVC->getCurrentRenderDestination();
    _iRDHandle = pVC->getCurrentRenderDestination();
    _iColorBitCount = pVC->getColorBitsPerPixel(handle);
    _iAlphaBitCount = pVC->getAlphaBitsPerPixel(handle);
    _iDepthBitCount = pVC->getDepthBitsPerPixel(handle);
    _iStencilBitCount = pVC->getStencilBitsPerPixel(handle);
    pVC->getRenderDestinationSize(handle, size[0], size[1]);
    setSize(size[0], size[1]);
}

void igRenderDestinationAttr::releaseDefaults()
{
    reset();
    igVisualAttribute::releaseDefaults();
}

void igRenderDestinationAttr::reset()
{
    if (_iCreateMode != RENDERDESTINATION_CREATE_MODE_USE_DEFAULT) {
        if (_vc != 0 && _iRDHandle >= 0) {
            _vc->deleteRenderDestination(_iRDHandle);
        }
        _vc = 0;
        _iRDHandle = -1;
    }
}
}
}
