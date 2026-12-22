namespace Gap {
namespace Utils {

igMetaObject *igNonRefCountedMatrixObjectList::_Meta;

igMetaObject *igNonRefCountedMatrixObjectList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igNonRefCountedMatrixObjectList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igNonRefCountedMatrixObjectList::retrieveVTablePointer()
{
    igNonRefCountedMatrixObjectList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igNonRefCountedMatrixObjectList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igNonRefCountedMatrixObjectList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMatrixObject::arkRegister, 0 };

    DataPumpLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNonRefCountedObjectList::arkRegisterInternal,
        igNonRefCountedObjectList::getClassMeta,
        getClassMetaSafe,
        "igNonRefCountedMatrixObjectList",
        sizeof(igNonRefCountedMatrixObjectList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
