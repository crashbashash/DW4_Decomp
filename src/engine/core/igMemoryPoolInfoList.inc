namespace Gap {
namespace Core {

igMetaObject *igMemoryPoolInfoList::_Meta;

igMetaObject *igMemoryPoolInfoList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMemoryPoolInfoList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMemoryPoolInfoList::retrieveVTablePointer()
{
    igMemoryPoolInfoList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMemoryPoolInfoList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMemoryPoolInfoList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMemoryPoolInfo::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igMemoryPoolInfoList",
        sizeof(igMemoryPoolInfoList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

