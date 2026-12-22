namespace Gap {
namespace Core {

igMetaObject *igMemoryDictionary::_Meta;
igMetaField *igMemoryDictionary::k_capacity;
igMetaField *igMemoryDictionary::k_count;
igMetaField *igMemoryDictionary::k_memoryEntries;
igMetaField *igMemoryDictionary::k_cachedIndex;

igMemoryDictionary *igMemoryDictionary::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igMemoryDictionary *)_Meta->createInstance(pool);
}

igMetaObject *igMemoryDictionary::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMemoryDictionary::retrieveVTablePointer()
{
    igMemoryDictionary temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMemoryDictionary::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMemoryDictionary::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igUnsignedIntListNoClean::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igMemoryDictionary",
        sizeof(igMemoryDictionary),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igMemoryDictionary::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_capacity", "_count", "_memoryEntries", "_cachedIndex" };
    static igMetaField **enumStorage[] = { &k_capacity, &k_count, &k_memoryEntries, &k_cachedIndex };
    static int offsets[] = { 8, 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igUnsignedIntListNoClean::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

