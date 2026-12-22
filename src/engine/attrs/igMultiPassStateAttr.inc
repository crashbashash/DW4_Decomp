namespace Gap {
namespace Attrs {

void igMultiPassStateAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setMultiPassCount(_numPasses));
}

void igMultiPassStateAttr::synchronizeDefault(igVisualContext *visualContext)
{
    setNumPasses(APPLY_TO_VC(visualContext, _bMultiPassNum));
}

/* Setter for the pass count (`_numPasses`, +12). */

void igMultiPassStateAttr::setNumPasses(int num)
{
    _numPasses = num;
}
}
}
