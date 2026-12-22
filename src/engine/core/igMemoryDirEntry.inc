namespace Gap {
namespace Core {

igMetaObject *igMemoryDirEntry::_Meta;
igMetaField *igMemoryDirEntry::k_memSize;
igMetaField *igMemoryDirEntry::k_memTypeSize;
igMetaField *igMemoryDirEntry::k_memType;
igMetaField *igMemoryDirEntry::k_memTypeIndex;
igMetaField *igMemoryDirEntry::k_refCounted;
igMetaField *igMemoryDirEntry::k_alignmentTypeIndex;
igMetaField *igMemoryDirEntry::k_memoryPoolHandle;

igMemoryDirEntry *igMemoryDirEntry::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igMemoryDirEntry *)_Meta->createInstance(pool);
}

igMetaObject *igMemoryDirEntry::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMemoryDirEntry::retrieveVTablePointer()
{
    igMemoryDirEntry temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMemoryDirEntry::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMemoryDirEntry::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMetaField::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDirEntry::arkRegisterInternal,
        igDirEntry::getClassMeta,
        getClassMetaSafe,
        "igMemoryDirEntry",
        sizeof(igMemoryDirEntry),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igMemoryDirEntry::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_memSize", "_memTypeSize", "_memType", "_memTypeIndex", "_refCounted", "_alignmentTypeIndex", "_memoryPoolHandle" };
    static igMetaField **enumStorage[] = { &k_memSize, &k_memTypeSize, &k_memType, &k_memTypeIndex, &k_refCounted, &k_alignmentTypeIndex, &k_memoryPoolHandle };
    static int offsets[] = { 28, 32, 36, 40, 52, 44, 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igMetaField::getClassTypeLazy();
        metaField->setDefault(igCharMetaField::getMetaField());
        metaField->_refCounted = 0;
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(-1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(-1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(-1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

