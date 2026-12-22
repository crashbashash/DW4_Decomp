namespace Gap {
namespace Gfx {

igMetaObject *igPsx2UserUCodeExt::_Meta;
igMetaField *igPsx2UserUCodeExt::k_context;
igMetaField *igPsx2UserUCodeExt::k_currentDListHandle;
igMetaField *igPsx2UserUCodeExt::k_pDLists;
igMetaField *igPsx2UserUCodeExt::k_bCompiling;

igMetaObject *igScissorExt::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}
}
}

