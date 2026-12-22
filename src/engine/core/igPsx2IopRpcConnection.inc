namespace Gap {
namespace Core {

igMetaObject *igPsx2IopRpcConnection::_Meta;
igMetaField *igPsx2IopRpcConnection::k_sifData;
igMetaField *igPsx2IopRpcConnection::k_dataMemory;
igMetaField *igPsx2IopRpcConnection::k_sema;

igPsx2IopRpcConnection *igPsx2IopRpcConnection::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igPsx2IopRpcConnection *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igPsx2IopRpcConnection::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igPsx2IopRpcConnection::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPsx2IopRpcConnection::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPsx2IopRpcConnection",
        sizeof(igPsx2IopRpcConnection),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igPsx2IopRpcConnection::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_sifData", "_dataMemory", "_sema" };
    static igMetaField **enumStorage[] = { &k_sifData, &k_dataMemory, &k_sema };
    static int offsets[] = { 8, 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 3);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

