namespace Gap {
namespace Bec {

igMetaObject *beActionStarterDataList::_Meta;

igMetaObject *beActionStarterDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beActionStarterDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beActionStarterDataList::retrieveVTablePointer()
{
    beActionStarterDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beActionStarterDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beActionStarterDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beActionStarterData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beActionStarterDataList",
        sizeof(beActionStarterDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

