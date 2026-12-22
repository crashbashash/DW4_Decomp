namespace Gap {
namespace Core {

igMetaObject *igNamedObjectList::_Meta;

igMetaObject *igNamedObjectList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igNamedObjectList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igNamedObjectList::retrieveVTablePointer()
{
    igNamedObjectList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igNamedObjectList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igNamedObjectList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNamedObject::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igNamedObjectList",
        sizeof(igNamedObjectList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

