namespace Gap {
namespace Core {

igMetaObject *igCharListNoClean::_Meta;

igMetaObject *igCharListNoClean::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igCharListNoClean::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCharListNoClean::retrieveVTablePointer()
{
    igCharListNoClean temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCharListNoClean::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCharListNoClean::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igCharList::arkRegisterInternal,
        igCharList::getClassMeta,
        getClassMetaSafe,
        "igCharListNoClean",
        sizeof(igCharListNoClean),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

