namespace Gap {
namespace Attrs {

void igClearAttr::apply(igVisualContext *vc)
{
    unsigned int mode;

    APPLY_TO_VC(vc, setClearDepth(getDepth()));
    APPLY_TO_VC(vc, setClearColor(_colorPacked));
    APPLY_TO_VC(vc, setClearStencil(getStencil()));
    mode = getMode();
    if (mode != 0) {
        APPLY_TO_VC(vc, clearRenderDestination(mode));
    }
}

void igClearAttr::synchronizeDefault(igVisualContext *vc)
{
    setStencil(vc->getClearStencil());
    setDepth(vc->getClearDepth());
    _colorPacked = vc->getClearColor();
}

void igClearAttr::initDefaults()
{
    igVisualAttribute::initDefaults();
    _colorPacked = _color.packColor();
    _depthF = _depth;
}

void igClearAttr::userPostLoad()
{
    igVisualAttribute::userPostLoad();
    _colorPacked = _color.packColor();
    _depthF = _depth;
}
}
}
