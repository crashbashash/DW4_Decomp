namespace Gap {
namespace Bec {

igMetaObject *beHitLandResultDataList::_Meta;

igMetaObject *beHitLandResultDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beHitLandResultDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beHitLandResultDataList::retrieveVTablePointer()
{
    beHitLandResultDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beHitLandResultDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beHitLandResultDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beHitLandResultData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beHitLandResultDataList",
        sizeof(beHitLandResultDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

