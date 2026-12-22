namespace Gap {
namespace Bec {

igMetaObject *beNDMWDegiDataList::_Meta;

igMetaObject *beNDMWDegiDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWDegiDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWDegiDataList::retrieveVTablePointer()
{
    beNDMWDegiDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWDegiDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWDegiDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWDegiData::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beNDMWDegiDataList",
        sizeof(beNDMWDegiDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

