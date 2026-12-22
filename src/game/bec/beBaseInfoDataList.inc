namespace Gap {
namespace Bec {

igMetaObject *beBaseInfoDataList::_Meta;

beBaseInfoDataList *beBaseInfoDataList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beBaseInfoDataList *)_Meta->createInstance(pool);
}

igMetaObject *beBaseInfoDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beBaseInfoDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beBaseInfoDataList::retrieveVTablePointer()
{
    beBaseInfoDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beBaseInfoDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beBaseInfoDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beBaseInfoData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beBaseInfoDataList",
        sizeof(beBaseInfoDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

