namespace Gap {
namespace Core {

igMetaObject *igPsx2IopRpcConnection::_Meta;
igMetaField *igPsx2IopRpcConnection::k_sifData;
igMetaField *igPsx2IopRpcConnection::k_dataMemory;
igMetaField *igPsx2IopRpcConnection::k_sema;

igPsx2IopRpcConnection *igPsx2IopRpcConnection::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igPsx2IopRpcConnection *)_Meta->createInstance(pool);
}

igMetaObject *igPsx2IopRpcConnection::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igPsx2IopRpcConnection::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2IopRpcConnection::retrieveVTablePointer()
{
    igPsx2IopRpcConnection temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2IopRpcConnection::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2IopRpcConnection::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igPsx2IopRpcConnection",
        sizeof(igPsx2IopRpcConnection),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igPsx2IopRpcConnection::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_sifData", "_dataMemory", "_sema" };
    static igMetaField **enumStorage[] = { &k_sifData, &k_dataMemory, &k_sema };
    static int offsets[] = { 8, 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

