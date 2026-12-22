namespace Gap {
namespace Core {

igMetaObject *igElfFile::_Meta;
igMetaField *igElfFile::k_header;
igMetaField *igElfFile::k_sectionHeaderStringTableSize;
igMetaField *igElfFile::k_sectionHeaderStringTable;
igMetaField *igElfFile::k_sectionHeaderCount;
igMetaField *igElfFile::k_sectionHeaders;
igMetaField *igElfFile::k_symbolStringTableSize;
igMetaField *igElfFile::k_symbolStringTable;
igMetaField *igElfFile::k_symbolCount;
igMetaField *igElfFile::k_symbols;

igElfFile *igElfFile::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igElfFile *)_Meta->createInstance(pool);
}

igMetaObject *igElfFile::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igElfFile::retrieveVTablePointer()
{
    igElfFile temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igElfFile::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igElfFile::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igProgramFile::arkRegisterInternal,
        igProgramFile::getClassMeta,
        getClassMetaSafe,
        "igElfFile",
        sizeof(igElfFile),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igElfFile::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStructMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igStructMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igStructMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igStructMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igStructMetaField::_instantiateFromPool };
    static const char *names[] = { "_header", "_sectionHeaderStringTableSize", "_sectionHeaderStringTable", "_sectionHeaderCount", "_sectionHeaders", "_symbolStringTableSize", "_symbolStringTable", "_symbolCount", "_symbols" };
    static igMetaField **enumStorage[] = { &k_header, &k_sectionHeaderStringTableSize, &k_sectionHeaderStringTable, &k_sectionHeaderCount, &k_sectionHeaders, &k_symbolStringTableSize, &k_symbolStringTable, &k_symbolCount, &k_symbols };
    static int offsets[] = { 16, 68, 72, 76, 80, 84, 88, 92, 96 };
    _Meta->_persistent = 0;
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 9);
    {
        igMetaField *metaField = metaObject->getIndexedMetaField(start + 0);
        metaField->_size = 0x34;
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = metaObject->getIndexedMetaField(start + 1);
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = metaObject->getIndexedMetaField(start + 2);
        metaField->_size = 0x4;
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = metaObject->getIndexedMetaField(start + 3);
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = metaObject->getIndexedMetaField(start + 4);
        metaField->_size = 0x4;
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = metaObject->getIndexedMetaField(start + 5);
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = metaObject->getIndexedMetaField(start + 6);
        metaField->_size = 0x4;
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = metaObject->getIndexedMetaField(start + 7);
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = metaObject->getIndexedMetaField(start + 8);
        metaField->_size = 0x4;
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

