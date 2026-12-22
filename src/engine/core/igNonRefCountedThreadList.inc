namespace Gap {
namespace Core {

igMetaObject *igNonRefCountedThreadList::_Meta;

igMetaObject *igNonRefCountedThreadList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igNonRefCountedThreadList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igNonRefCountedThreadList::retrieveVTablePointer()
{
    igNonRefCountedThreadList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igNonRefCountedThreadList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igNonRefCountedThreadList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igThread::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNonRefCountedObjectList::arkRegisterInternal,
        igNonRefCountedObjectList::getClassMeta,
        getClassMetaSafe,
        "igNonRefCountedThreadList",
        sizeof(igNonRefCountedThreadList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

