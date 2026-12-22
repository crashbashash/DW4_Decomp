namespace Gap {
namespace Bec {

igMetaObject *beBaseInfoList::_Meta;

igMetaObject *beBaseInfoList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beBaseInfoList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beBaseInfoList::retrieveVTablePointer()
{
    beBaseInfoList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beBaseInfoList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beBaseInfoList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beBaseInfo::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beBaseInfoList",
        sizeof(beBaseInfoList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

