namespace Gap {
namespace Core {

igMetaObject *igMetaObjectListList::_Meta;

igMetaObject *igMetaObjectListList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMetaObjectListList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMetaObjectListList::retrieveVTablePointer()
{
    igMetaObjectListList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMetaObjectListList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMetaObjectListList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMetaObjectList::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igMetaObjectListList",
        sizeof(igMetaObjectListList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

