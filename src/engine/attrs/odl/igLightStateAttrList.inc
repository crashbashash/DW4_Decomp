namespace Gap {
namespace Attrs {

igMetaObject *igLightStateAttrList::_Meta;

igMetaObject *igLightStateAttrList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igLightStateAttrList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igLightStateAttrList::retrieveVTablePointer()
{
    igLightStateAttrList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igLightStateAttrList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLightStateAttrList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igLightStateAttr::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igLightStateAttrList",
        sizeof(igLightStateAttrList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
