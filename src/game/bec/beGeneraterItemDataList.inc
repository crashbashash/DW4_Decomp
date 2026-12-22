namespace Gap {
namespace Bec {

igMetaObject *beGeneraterItemDataList::_Meta;

igMetaObject *beGeneraterItemDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beGeneraterItemDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beGeneraterItemDataList::retrieveVTablePointer()
{
    beGeneraterItemDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beGeneraterItemDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beGeneraterItemDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beGeneraterItemData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beGeneraterItemDataList",
        sizeof(beGeneraterItemDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

