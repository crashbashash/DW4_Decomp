namespace Gap {
namespace Gfx {

void igPsx2UserUCodeExt::setContext(igContext *context)
{
    _context = (igPsx2VisualContext *)context;
    _pDLists = (igRawRefMetaField *)_context->getMeta()->getMetaField("_pDLists");
    _currentDListHandle = (igIntMetaField *)_context->getMeta()->getMetaField("_currentDListHandle");
}
}
}
