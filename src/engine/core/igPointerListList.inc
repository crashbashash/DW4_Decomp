namespace Gap {
namespace Core {

igMetaObject *igPointerListList::_Meta;

igMetaObject *igPointerListList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igPointerListList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPointerListList::retrieveVTablePointer()
{
    igPointerListList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPointerListList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPointerListList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igPointerList::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igPointerListList",
        sizeof(igPointerListList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

