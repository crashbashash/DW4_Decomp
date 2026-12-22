namespace Gap {
namespace Bec {

igMetaObject *beBaseInfoRamList::_Meta;

igMetaObject *beBaseInfoRamList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beBaseInfoRamList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beBaseInfoRamList::retrieveVTablePointer()
{
    beBaseInfoRamList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beBaseInfoRamList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beBaseInfoRamList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beBaseInfoRam::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beBaseInfoRamList",
        sizeof(beBaseInfoRamList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

