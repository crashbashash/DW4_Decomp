namespace Gap {
namespace Attrs {

void igAlphaFunctionAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setAlphaFunc(getAlphaFunc()));
    APPLY_TO_VC(vc, setAlphaRefValue(getRefValue()));
}

void igAlphaFunctionAttr::synchronizeDefault(igVisualContext *vc)
{
    setAlphaFunc(vc->getAlphaFunc());
    setRefValue(vc->getAlphaRefValue());
}

void igAlphaFunctionAttr::setRefValue(float val)
{
    _refValue = val;
}

void igAlphaFunctionAttr::setAlphaFunc(IG_GFX_ALPHA_FUNCTION afunc)
{
    _func = afunc;
}
}
}
