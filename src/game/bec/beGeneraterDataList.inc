namespace Gap {
namespace Bec {

igMetaObject *beGeneraterDataList::_Meta;

igMetaObject *beGeneraterDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beGeneraterDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beGeneraterDataList::retrieveVTablePointer()
{
    beGeneraterDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beGeneraterDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beGeneraterDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beGeneraterData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beGeneraterDataList",
        sizeof(beGeneraterDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

