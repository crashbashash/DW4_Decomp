namespace Gap {
namespace Core {

igMetaObject *igMemoryFile::_Meta;
igMetaField *igMemoryFile::k_bIsOpen;
igMetaField *igMemoryFile::k_buffer;
igMetaField *igMemoryFile::k_iBufferSize;
igMetaField *igMemoryFile::k_iSeekPosition;

igMemoryFile *igMemoryFile::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igMemoryFile *)_Meta->createInstance(pool);
}

igMetaObject *igMemoryFile::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMemoryFile::retrieveVTablePointer()
{
    igMemoryFile temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMemoryFile::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMemoryFile::arkRegisterInternal()
{
    _libIGCore_Init();
    return igArkRegister(
        false,
        &_Meta,
        igFile::arkRegisterInternal,
        igFile::getClassMeta,
        getClassMetaSafe,
        "igMemoryFile",
        sizeof(igMemoryFile),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        igMemoryFile::arkRegisterUser,
        0
    );
}

igMetaObject *igFile::_Meta;
igMetaField *igFile::k_fileName;
igMetaField *igFile::k_readMode;
igMetaField *igFile::k_openMode;
igMetaField *igFile::k_fileHandle;
igMetaField *igFile::k_optimalReadChunkSize;
igMetaField *igFile::k_optimalWriteChunkSize;
igMetaField *igFile::k_pageSize;
igMetaField *igFile::k_completeFilename;

void igMemoryFile::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_bIsOpen", "_buffer", "_iBufferSize", "_iSeekPosition" };
    static igMetaField **enumStorage[] = { &k_bIsOpen, &k_buffer, &k_iBufferSize, &k_iSeekPosition };
    static int offsets[] = { 44, 48, 52, 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_writeProxy = igFile::getClassMetaSafe;
    igMetaObject::registerClassDestructor(igMemoryFile::_classDestructor);
}

void igMemoryFile::arkRegisterUser() {
    userRegister();
}

void igMemoryFile::_classDestructor() {
    userUnregister();
}
}
}
