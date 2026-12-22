namespace Gap {
namespace Core {

igMetaObject *igDirectoryList::_Meta;

igMetaObject *igDirectoryList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igDirectoryList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDirectoryList::retrieveVTablePointer()
{
    igDirectoryList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igDirectoryList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDirectoryList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igDirectory::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igDirectoryList",
        sizeof(igDirectoryList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

