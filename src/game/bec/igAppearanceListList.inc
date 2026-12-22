namespace Gap {
namespace Bec {

igMetaObject *igAppearanceListList::_Meta;

igMetaObject *igAppearanceListList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAppearanceListList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAppearanceListList::retrieveVTablePointer()
{
    igAppearanceListList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAppearanceListList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAppearanceListList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAppearanceList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igAppearanceListList",
        sizeof(igAppearanceListList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

igMetaObject *igModelViewMatrixBoneSelectList::_Meta;

igMetaObject *igModelViewMatrixBoneSelectList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}
}
}
