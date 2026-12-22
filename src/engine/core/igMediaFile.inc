namespace Gap {
namespace Core {

igMetaObject *igMediaFile::_Meta;
igMetaField *igMediaFile::k_isBinary;
igMetaField *igMediaFile::k_isOpen;
igMetaField *igMediaFile::k_write;
igMetaField *igMediaFile::k_read;
igMetaField *igMediaFile::k_bufSize;
igMetaField *igMediaFile::k_fileSize;
igMetaField *igMediaFile::k_bufPos;
igMetaField *igMediaFile::k_fBuf;
igMetaField *igMediaFile::k_media;

igMetaObject *igMediaFile::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMediaFile::retrieveVTablePointer()
{
    igMediaFile temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMediaFile::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMediaFile::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMedia::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igFile::arkRegisterInternal,
        igFile::getClassMeta,
        getClassMetaSafe,
        "igMediaFile",
        sizeof(igMediaFile),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igMediaFile::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_isBinary", "_isOpen", "_write", "_read", "_bufSize", "_fileSize", "_bufPos", "_fBuf", "_media" };
    static igMetaField **enumStorage[] = { &k_isBinary, &k_isOpen, &k_write, &k_read, &k_bufSize, &k_fileSize, &k_bufPos, &k_fBuf, &k_media };
    static int offsets[] = { 44, 45, 46, 47, 48, 52, 56, 60, 64 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 9);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_memType = igUnsignedCharMetaField::getMetaField();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igMedia::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

