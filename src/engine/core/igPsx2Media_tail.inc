namespace Gap {
namespace Core {

igMetaObject *igPsx2Media::_Meta;
igMetaField *igPsx2Media::k_headAndTailBuffer;
igMetaField *igPsx2Media::k_connection;
igMetaField *igPsx2Media::k_sema;
igMetaField *igPsx2Media::k_commandBuffer;
igMetaField *igPsx2Media::k_writeBuffer;
igMetaField *igPsx2Media::k_handlePool;
igMetaField *igPsx2Media::k_conversionString;
igMetaField *igPsx2Media::k_initialized;

igPsx2Media *igPsx2Media::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igPsx2Media *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igPsx2Media::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2Media::retrieveVTablePointer()
{
    igPsx2Media temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igPsx2Media::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPsx2Media::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igPsx2IopRpcConnection::arkRegister, Gap::Core::igSemaphore::arkRegister, Gap::Core::igStringObj::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igMedia::arkRegisterInternal,
        Gap::Core::igMedia::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPsx2Media",
        sizeof(igPsx2Media),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPsx2Media::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_headAndTailBuffer", "_connection", "_sema", "_commandBuffer", "_writeBuffer", "_handlePool", "_conversionString", "_initialized" };
    static igMetaField **enumStorage[] = { &k_headAndTailBuffer, &k_connection, &k_sema, &k_commandBuffer, &k_writeBuffer, &k_handlePool, &k_conversionString, &k_initialized };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 8);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_memType = (int)Gap::Core::igUnsignedCharMetaField::getMetaField();
        metaField->_resetMethod = 3;
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Core::igPsx2IopRpcConnection::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Core::igSemaphore::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_memType = (int)Gap::Core::igUnsignedCharMetaField::getMetaField();
        metaField->_resetMethod = 3;
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_memType = (int)Gap::Core::igUnsignedCharMetaField::getMetaField();
        metaField->_resetMethod = 3;
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_resetMethod = 3;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->_metaObject = (int)Gap::Core::igStringObj::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

