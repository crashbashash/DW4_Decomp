namespace Gap {
namespace Bec {

igMetaObject *beWaterMoveDataList::_Meta;

igMetaObject *beWaterMoveDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beWaterMoveDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beWaterMoveDataList::retrieveVTablePointer()
{
    beWaterMoveDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beWaterMoveDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beWaterMoveDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beWaterMoveData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beWaterMoveDataList",
        sizeof(beWaterMoveDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

