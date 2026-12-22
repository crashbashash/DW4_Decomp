static const char *g_igFile_readModeNames[] = {
    "kDefaultReadMode", "kSequentialReadMode", "kChunkReadMode",
};
static int g_igFile_readModeValues[] = {
    0, 1, 2,
};

namespace Gap {
namespace Core {

igMetaEnum *igFile::ReadMode_Meta;
igMetaEnum *igFile::OpenMode_Meta;

igMetaEnum *igFile::getReadModeMetaEnum() {
    if (ReadMode_Meta == 0) {
        ReadMode_Meta = igMetaEnum::createMetaEnum("ReadMode", g_igFile_readModeNames, g_igFile_readModeValues, 3);
    }
    return ReadMode_Meta;
}
}
}

static const char *g_igFile_openModeNames[] = {
    "kRead", "kWrite", "kAppend", "kReadWrite",
    "kReadBinary", "kWriteBinary", "kAppendBinary", "kReadWriteBinary",
    "kDefaultOpenMode",
};
static int g_igFile_openModeValues[] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8,
};

namespace Gap {
namespace Core {

igMetaEnum *igFile::getOpenModeMetaEnum() {
    if (OpenMode_Meta == 0) {
        OpenMode_Meta = igMetaEnum::createMetaEnum("OpenMode", g_igFile_openModeNames, g_igFile_openModeValues, 9);
    }
    return OpenMode_Meta;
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

igFile *igFile::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igFile *)_Meta->createInstance(pool);
}

igMetaObject *igFile::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igFile::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igFile::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igFile::arkRegisterInternal()
{
    _libIGCore_Init();
    return igArkRegister(
        true,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igFile",
        sizeof(igFile),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igFile::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_fileName", "_readMode", "_openMode", "_fileHandle", "_optimalReadChunkSize", "_optimalWriteChunkSize", "_pageSize", "_completeFilename" };
    static igMetaField **enumStorage[] = { &k_fileName, &k_readMode, &k_openMode, &k_fileHandle, &k_optimalReadChunkSize, &k_optimalWriteChunkSize, &k_pageSize, &k_completeFilename };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 8);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault("DefaultFileName");
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = igFile::getReadModeMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = igFile::getOpenModeMetaEnum;
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(1048576);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(1048576);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(4096);
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_abstractProxy = igPsx2File::getClassMetaSafe;
}
}
}
