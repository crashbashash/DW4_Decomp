namespace Gap {
namespace Core {

igMetaObject *igInfoList::_Meta;

igInfoList *igInfoList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igInfoList *)_Meta->createInstance(pool);
}

igMetaObject *igInfoList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igInfoList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igInfoList::retrieveVTablePointer()
{
    igInfoList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igInfoList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igInfoList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igInfo::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igInfoList",
        sizeof(igInfoList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

