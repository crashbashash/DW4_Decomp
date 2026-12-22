namespace Gap {
namespace Gfx {

void igPsx2UserUCodeExt::setContext(igContext *context)
{
    _context = (igPsx2VisualContext *)context;
    _pDLists = (igRawRefMetaField *)igMetaObject_FindFieldByName((igMetaObject *)_context->getMeta(), "_pDLists");
    _currentDListHandle = (igIntMetaField *)igMetaObject_FindFieldByName((igMetaObject *)_context->getMeta(),
                                                                        "_currentDListHandle");
}
}
}

