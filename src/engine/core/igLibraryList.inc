namespace Gap {
namespace Core {

igMetaObject *igLibraryList::_Meta;

igMetaObject *igLibraryList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igLibraryList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igLibraryList::retrieveVTablePointer()
{
    igLibraryList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igLibraryList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLibraryList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igLibrary::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igLibraryList",
        sizeof(igLibraryList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

