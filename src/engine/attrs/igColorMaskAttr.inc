namespace Gap {
namespace Attrs {

/* Setter for the colour write mask: one flag per channel. */


void igColorMaskAttr::setMask(bool r, bool g, bool b, bool a)
{
    _red = r;
    _green = g;
    _blue = b;
    _alpha = a;
}

void igColorMaskAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setColorMask(_red, _green, _blue, _alpha));
}

void igColorMaskAttr::synchronizeDefault(igVisualContext *vc)
{
    bool red;
    bool green;
    bool blue;
    bool alpha;

    vc->getColorMask(red, green, blue, alpha);
    _red = red;
    _green = green;
    _blue = blue;
    _alpha = alpha;
}
}
}
