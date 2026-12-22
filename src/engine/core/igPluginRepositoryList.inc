namespace Gap {
namespace Core {

igMetaObject *igPluginRepositoryList::_Meta;
igMetaEnum *igPluginRepository::LOCATION_TYPE_Meta;

igMetaObject *igPluginRepositoryList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igPluginRepositoryList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPluginRepositoryList::retrieveVTablePointer()
{
    igPluginRepositoryList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPluginRepositoryList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPluginRepositoryList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igPluginRepository::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igPluginRepositoryList",
        sizeof(igPluginRepositoryList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

