namespace Gap {
namespace Attrs {

void igColorAttr::initDefaults()
{
    igVisualAttribute::initDefaults();
    _colorPacked = _color.packColor();
}

void igColorAttr::userPostLoad()
{
    igVisualAttribute::userPostLoad();
    _colorPacked = _color.packColor();
}

void igColorAttr::apply(igVisualContext *vc)
{
    ((igPsx2VisualContext *)vc)->igPsx2VisualContext::setColor(_colorPacked);
}

void igColorAttr::synchronizeDefault(igVisualContext *vc)
{
    _colorPacked = vc->getColor();
}

void igColorAttr::colorChanged(igObject *obj)
{
    igColorAttr *attr = (igColorAttr *)obj;

    attr->_colorPacked = attr->_color.packColor();
}
}
}

