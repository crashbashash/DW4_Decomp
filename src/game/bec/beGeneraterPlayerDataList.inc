namespace Gap {
namespace Bec {

igMetaObject *beGeneraterPlayerDataList::_Meta;

igMetaObject *beGeneraterPlayerDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beGeneraterPlayerDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beGeneraterPlayerDataList::retrieveVTablePointer()
{
    beGeneraterPlayerDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beGeneraterPlayerDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beGeneraterPlayerDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beGeneraterPlayerData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beGeneraterPlayerDataList",
        sizeof(beGeneraterPlayerDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

