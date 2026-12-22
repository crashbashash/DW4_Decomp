namespace Gap {
namespace Utils {

igMetaObject *igMatrixObjectList::_Meta;

igMetaObject *igMatrixObjectList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMatrixObjectList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMatrixObjectList::retrieveVTablePointer()
{
    igMatrixObjectList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMatrixObjectList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMatrixObjectList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMatrixObject::arkRegister, 0 };

    DataPumpLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igMatrixObjectList",
        sizeof(igMatrixObjectList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
