namespace Gap {
namespace Core {

igMetaObject *igMetaObjectList::_Meta;

igMetaObjectList *igMetaObjectList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igMetaObjectList *)_Meta->createInstance(pool);
}

igMetaObject *igMetaObjectList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMetaObjectList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMetaObjectList::retrieveVTablePointer()
{
    igMetaObjectList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMetaObjectList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMetaObjectList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMetaObject::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igMetaObjectList",
        sizeof(igMetaObjectList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

