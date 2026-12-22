namespace Gap {
namespace Bec {

igMetaObject *igLightSetList::_Meta;

igMetaObject *igLightSetList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igLightSetList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igLightSetList::retrieveVTablePointer()
{
    igLightSetList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igLightSetList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLightSetList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igLightSet::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igLightSetList",
        sizeof(igLightSetList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

