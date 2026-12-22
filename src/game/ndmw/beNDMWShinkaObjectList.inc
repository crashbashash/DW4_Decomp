namespace Gap {
namespace Bec {

igMetaObject *beNDMWShinkaObjectList::_Meta;

igMetaObject *beNDMWShinkaObjectList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWShinkaObjectList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShinkaObjectList::retrieveVTablePointer()
{
    beNDMWShinkaObjectList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShinkaObjectList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShinkaObjectList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWShinkaObject::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beNDMWShinkaObjectList",
        sizeof(beNDMWShinkaObjectList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

