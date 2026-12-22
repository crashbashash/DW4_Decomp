namespace Gap {
namespace Attrs {

void igStencilFunctionAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setStencilOps(_stenFailOp, _stenPassZPassOp, _stenPassZFailOp));
    APPLY_TO_VC(vc, setStencilRefVal(_refVal));
    APPLY_TO_VC(vc, setStencilFunc(getFunction()));
    APPLY_TO_VC(vc, setStencilReadMask(_readMask));
    APPLY_TO_VC(vc, setStencilWriteMask(_writeMask));
}

void igStencilFunctionAttr::synchronizeDefault(igVisualContext *vc)
{
    setRefVal(vc->getStencilRefVal());
    setFunction(vc->getStencilFunc());
}

void igStencilFunctionAttr::setFunction(IG_GFX_STENCIL_FUNCTION func)
{
    _func = func;
}

void igStencilFunctionAttr::setRefVal(unsigned int refVal)
{
    _refVal = refVal;
}
}
}
