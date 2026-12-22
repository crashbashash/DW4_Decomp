namespace Gap {
namespace Bec {

igMetaObject *beSvSlotDataList::_Meta;

igMetaObject *beSvSlotDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beSvSlotDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvSlotDataList::retrieveVTablePointer()
{
    beSvSlotDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSvSlotDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSvSlotDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beSvSlotData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beSvSlotDataList",
        sizeof(beSvSlotDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

