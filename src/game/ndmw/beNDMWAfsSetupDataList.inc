namespace Gap {
namespace Bec {

igMetaObject *beNDMWAfsSetupDataList::_Meta;

igMetaObject *beNDMWAfsSetupDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWAfsSetupDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWAfsSetupDataList::retrieveVTablePointer()
{
    beNDMWAfsSetupDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWAfsSetupDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWAfsSetupDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWAfsSetupData::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beNDMWAfsSetupDataList",
        sizeof(beNDMWAfsSetupDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

