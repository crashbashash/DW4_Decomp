namespace Gap {
namespace Gfx {

igMetaObject *igTgaLoader::_Meta;
igMetaField *igTgaLoader::k_file;
igMetaField *igTgaLoader::k_palette;
igMetaField *igTgaLoader::k_tempMap;
igMetaField *igTgaLoader::k_tempRow;
igMetaField *igTgaLoader::k_bCount;
igMetaField *igTgaLoader::k_bType;
igMetaField *igTgaLoader::k_psize;
igMetaField *igTgaLoader::k_nextChar;
igMetaField *igTgaLoader::k_limitChar;
igMetaField *igTgaLoader::k_sbpr;

igTgaLoader *igTgaLoader::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igTgaLoader *)_Meta->createInstance(pool);
}

igMetaObject *igTgaLoader::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTgaLoader::retrieveVTablePointer()
{
    igTgaLoader temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igTgaLoader::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTgaLoader::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igFile::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igImageLoader::arkRegisterInternal,
        igImageLoader::getClassMeta,
        getClassMetaSafe,
        "igTgaLoader",
        sizeof(igTgaLoader),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igTgaLoader::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_file", "_palette", "_tempMap", "_tempRow", "_bCount", "_bType", "_psize", "_nextChar", "_limitChar", "_sbpr" };
    static igMetaField **enumStorage[] = { &k_file, &k_palette, &k_tempMap, &k_tempRow, &k_bCount, &k_bType, &k_psize, &k_nextChar, &k_limitChar, &k_sbpr };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40, 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 10);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igFile::getClassTypeLazy();
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_memType = igUnsignedCharMetaField::getMetaField();
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_memType = igUnsignedCharMetaField::getMetaField();
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_memType = igUnsignedCharMetaField::getMetaField();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
