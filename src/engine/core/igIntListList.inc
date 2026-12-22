namespace Gap {
namespace Core {

igMetaObject *igIntListList::_Meta;

igMetaObject *igIntListList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igIntListList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igIntListList::retrieveVTablePointer()
{
    igIntListList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igIntListList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igIntListList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igIntList::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igIntListList",
        sizeof(igIntListList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

