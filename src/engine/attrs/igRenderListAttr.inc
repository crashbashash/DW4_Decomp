/* igVisualContext's default for the slot igRenderDestinationAttr's release calls with its handle. */

namespace Gap {
namespace Attrs {

void igRenderListAttr::apply(igVisualContext *vc)
{
    int handle = _handle;

    if (handle >= 0)
        APPLY_TO_VC(vc, executeRenderList(handle));
}

void igRenderListAttr::synchronizeDefault(igVisualContext *vc)
{

}

void igRenderListAttr::releaseDefaults()
{
    reset();
    igVisualAttribute::releaseDefaults();
}

void igRenderListAttr::reset()
{
    if (_handle != -1)
        _vc->deleteRenderList(_handle);
    _handle = -1;
    _vc = 0;
}
}
}

