namespace Gap {
namespace Utils {

igMetaObject *igDataPumpList::_Meta;

igMetaObject *igDataPumpList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igDataPumpList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDataPumpList::retrieveVTablePointer()
{
    igDataPumpList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igDataPumpList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDataPumpList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igDataPump::arkRegister, 0 };

    DataPumpLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igDataPumpList",
        sizeof(igDataPumpList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
