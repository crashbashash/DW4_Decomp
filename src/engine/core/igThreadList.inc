namespace Gap {
namespace Core {

igMetaObject *igThreadList::_Meta;

igMetaObject *igThreadList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igThreadList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igThreadList::retrieveVTablePointer()
{
    igThreadList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igThreadList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igThreadList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igThread::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igThreadList",
        sizeof(igThreadList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

