namespace Gap {
namespace Attrs {

igMetaObject *igLightList::_Meta;

igMetaObject *igLightList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igLightList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igLightList::retrieveVTablePointer()
{
    igLightList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igLightList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLightList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igLightAttr::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igLightList",
        sizeof(igLightList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
