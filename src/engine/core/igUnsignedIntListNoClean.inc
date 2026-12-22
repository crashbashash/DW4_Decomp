namespace Gap {
namespace Core {

igMetaObject *igUnsignedIntListNoClean::_Meta;

igUnsignedIntListNoClean *igUnsignedIntListNoClean::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igUnsignedIntListNoClean *)_Meta->createInstance(pool);
}

igMetaObject *igUnsignedIntListNoClean::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igUnsignedIntListNoClean::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igUnsignedIntListNoClean::retrieveVTablePointer()
{
    igUnsignedIntListNoClean temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igUnsignedIntListNoClean::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igUnsignedIntListNoClean::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igUnsignedIntList::arkRegisterInternal,
        igUnsignedIntList::getClassMeta,
        getClassMetaSafe,
        "igUnsignedIntListNoClean",
        sizeof(igUnsignedIntListNoClean),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

