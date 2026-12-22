namespace Gap {
namespace Bec {

igMetaObject *beSaveIntfComMdlDataList::_Meta;

igMetaObject *beSaveIntfComMdlDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beSaveIntfComMdlDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSaveIntfComMdlDataList::retrieveVTablePointer()
{
    beSaveIntfComMdlDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSaveIntfComMdlDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSaveIntfComMdlDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beSaveIntfComMdlData::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beSaveIntfComMdlDataList",
        sizeof(beSaveIntfComMdlDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

