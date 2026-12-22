namespace Gap {
namespace Display {

igMetaObject *igControllerList::_Meta;

igMetaObject *igControllerList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igControllerList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igControllerList::retrieveVTablePointer()
{
    igControllerList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igControllerList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igControllerList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igController::arkRegister, 0 };

    WindowInputLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igControllerList",
        sizeof(igControllerList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
