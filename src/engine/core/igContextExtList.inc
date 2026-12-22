namespace Gap {
namespace Core {

igMetaObject *igContextExtList::_Meta;

igMetaObject *igContextExtList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igContextExtList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igContextExtList::retrieveVTablePointer()
{
    igContextExtList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igContextExtList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igContextExtList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igContextExt::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igContextExtList",
        sizeof(igContextExtList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

