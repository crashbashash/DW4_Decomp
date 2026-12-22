namespace Gap {
namespace Core {

igMetaObject *igFloatListList::_Meta;

igMetaObject *igFloatListList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igFloatListList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igFloatListList::retrieveVTablePointer()
{
    igFloatListList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igFloatListList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igFloatListList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igFloatList::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igFloatListList",
        sizeof(igFloatListList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

