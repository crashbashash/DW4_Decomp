namespace Gap {
namespace Core {

igMetaObject *igPsx2File::_Meta;
igMetaField *igPsx2File::k_fBuf;
igMetaField *igPsx2File::k_bufSize;
igMetaField *igPsx2File::k_bufPos;
igMetaField *igPsx2File::k_fileSize;
igMetaField *igPsx2File::k_isBinary;
igMetaField *igPsx2File::k_isOpen;
igMetaField *igPsx2File::k_stringFile;
igMetaField *igPsx2File::k_prefix;

igPsx2File *igPsx2File::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igPsx2File *)_Meta->createInstance(pool);
}

igMetaObject *igPsx2File::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2File::retrieveVTablePointer()
{
    igPsx2File temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igPsx2File::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2File::arkRegisterInternal()
{
    _libIGCore_Init();
    return igArkRegister(
        false,
        &_Meta,
        igFile::arkRegisterInternal,
        igFile::getClassMeta,
        getClassMetaSafe,
        "igPsx2File",
        sizeof(igPsx2File),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        igPsx2File::arkRegisterUser,
        0
    );
}

void igPsx2File::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_fBuf", "_bufSize", "_bufPos", "_fileSize", "_isBinary", "_isOpen", "_stringFile", "_prefix" };
    static igMetaField **enumStorage[] = { &k_fBuf, &k_bufSize, &k_bufPos, &k_fileSize, &k_isBinary, &k_isOpen, &k_stringFile, &k_prefix };
    static int offsets[] = { 44, 48, 52, 56, 60, 64, 68, 72 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 8);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_memType = igUnsignedCharMetaField::getMetaField();
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_resetMethod = igMetaField::kResetByNoReset;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_writeProxy = igFile::getClassMetaSafe;
}

void igPsx2File::arkRegisterUser() {
    userRegister();
}
}
}
