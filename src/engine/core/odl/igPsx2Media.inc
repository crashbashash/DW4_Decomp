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

igPsx2Media *igPsx2Media::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igPsx2Media *)_Meta->createInstance(pool);
}

igMetaObject *igPsx2Media::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2Media::retrieveVTablePointer()
{
    igPsx2Media temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igPsx2Media::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2Media::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igPsx2IopRpcConnection::arkRegister, igSemaphore::arkRegister, igStringObj::arkRegister, 0 };

    _libIGCore_Init();
    return igArkRegister(
        false,
        &_Meta,
        igMedia::arkRegisterInternal,
        igMedia::getClassMeta,
        getClassMetaSafe,
        "igPsx2Media",
        sizeof(igPsx2Media),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPsx2Media::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_headAndTailBuffer", "_connection", "_sema", "_commandBuffer", "_writeBuffer", "_handlePool", "_conversionString", "_initialized" };
    static igMetaField **enumStorage[] = { &k_headAndTailBuffer, &k_connection, &k_sema, &k_commandBuffer, &k_writeBuffer, &k_handlePool, &k_conversionString, &k_initialized };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 8);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_memType = igUnsignedCharMetaField::getMetaField();
        metaField->_resetMethod = igMetaField::kResetByNoReset;
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igPsx2IopRpcConnection::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igSemaphore::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_memType = igUnsignedCharMetaField::getMetaField();
        metaField->_resetMethod = igMetaField::kResetByNoReset;
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_memType = igUnsignedCharMetaField::getMetaField();
        metaField->_resetMethod = igMetaField::kResetByNoReset;
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_resetMethod = igMetaField::kResetByNoReset;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igStringObj::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
