namespace Gap {
namespace Core {

igMetaObject *igIntListNoClean::_Meta;

igIntListNoClean *igIntListNoClean::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igIntListNoClean *)_Meta->createInstance(pool);
}

igMetaObject *igIntListNoClean::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igIntListNoClean::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igIntListNoClean::retrieveVTablePointer()
{
    igIntListNoClean temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igIntListNoClean::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igIntListNoClean::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igIntList::arkRegisterInternal,
        igIntList::getClassMeta,
        getClassMetaSafe,
        "igIntListNoClean",
        sizeof(igIntListNoClean),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

