namespace Gap {
namespace Bec {

igMetaObject *bePadDataList::_Meta;

igMetaObject *bePadDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *bePadDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *bePadDataList::retrieveVTablePointer()
{
    bePadDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void bePadDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *bePadDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { bePadData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "bePadDataList",
        sizeof(bePadDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

