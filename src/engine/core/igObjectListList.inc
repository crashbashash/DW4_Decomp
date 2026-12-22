namespace Gap {
namespace Core {

igMetaObject *igObjectListList::_Meta;

igMetaObject *igObjectListList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igObjectListList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igObjectListList::retrieveVTablePointer()
{
    igObjectListList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igObjectListList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igObjectListList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igObjectList::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igObjectListList",
        sizeof(igObjectListList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

