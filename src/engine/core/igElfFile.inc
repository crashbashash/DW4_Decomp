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

igElfFile *igElfFile::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igElfFile *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igElfFile::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igElfFile::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igProgramFile::arkRegisterInternal,
        Gap::Core::igProgramFile::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igElfFile",
        sizeof(igElfFile),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igElfFile::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igStructMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStructMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStructMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStructMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStructMetaField::_instantiateFromPool };
    static const char *names[] = { "_header", "_sectionHeaderStringTableSize", "_sectionHeaderStringTable", "_sectionHeaderCount", "_sectionHeaders", "_symbolStringTableSize", "_symbolStringTable", "_symbolCount", "_symbols" };
    static igMetaField **enumStorage[] = { &k_header, &k_sectionHeaderStringTableSize, &k_sectionHeaderStringTable, &k_sectionHeaderCount, &k_sectionHeaders, &k_symbolStringTableSize, &k_symbolStringTable, &k_symbolCount, &k_symbols };
    static int offsets[] = { 16, 68, 72, 76, 80, 84, 88, 92, 96 };
    _Meta->_persistent = 0;
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 9);
    {
        igMetaField *metaField = (igMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_size = 0x34;
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = (igMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = (igMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_size = 0x4;
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = (igMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = (igMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_size = 0x4;
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = (igMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = (igMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->_size = 0x4;
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = (igMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = (igMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->_size = 0x4;
        metaField->_persistent = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

