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

/* Setter: stores the alpha-test reference value (`_refValue`, an igFloatMetaField of the reflected
 * igAlphaFunctionAttr). */
void igAlphaFunctionAttr::setRefValue(float val)
{
    _refValue = val;
}

/* Setter for the alpha-test comparison function (`_func`, +12); `_refValue` at +16 is the
 * reference it compares to. */

void igAlphaFunctionAttr::setAlphaFunc(IG_GFX_ALPHA_FUNCTION afunc)
{
    _func = afunc;
}
}
}
