namespace Gap {
namespace Core {

igMetaObject *igRegistryValueList::_Meta;

igMetaObject *igRegistryValueList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igRegistryValueList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igRegistryValueList::retrieveVTablePointer()
{
    igRegistryValueList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igRegistryValueList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igRegistryValueList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igRegistryValue::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igRegistryValueList",
        sizeof(igRegistryValueList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

