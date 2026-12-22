namespace Gap {
namespace Core {

igMetaObject *igContextExtInfoList::_Meta;

igContextExtInfoList *igContextExtInfoList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igContextExtInfoList *)_Meta->createInstance(pool);
}

igMetaObject *igContextExtInfoList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igContextExtInfoList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igContextExtInfoList::retrieveVTablePointer()
{
    igContextExtInfoList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igContextExtInfoList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igContextExtInfoList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igContextExtInfo::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igContextExtInfoList",
        sizeof(igContextExtInfoList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

