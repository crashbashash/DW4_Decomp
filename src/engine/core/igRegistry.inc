namespace Gap {
namespace Core {

igMetaObject *igRegistry::_Meta;
igMetaField *igRegistry::k_valueTable;
igMetaField *igRegistry::k_registryFile;
igMetaField *igRegistry::k_additionalSectionNames;
igMetaField *igRegistry::k_showQueries;
igMetaField *igRegistry::k_valueNameCaseSensitive;

igRegistry *igRegistry::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igRegistry *)_Meta->createInstance(pool);
}

igMetaObject *igRegistry::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igRegistry::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igRegistry::retrieveVTablePointer()
{
    igRegistry temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igRegistry::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igRegistry::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igRegistryValueList::arkRegister, igFile::arkRegister, igStringObjList::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igRegistry",
        sizeof(igRegistry),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igRegistry::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_valueTable", "_registryFile", "_additionalSectionNames", "_showQueries", "_valueNameCaseSensitive" };
    static igMetaField **enumStorage[] = { &k_valueTable, &k_registryFile, &k_additionalSectionNames, &k_showQueries, &k_valueNameCaseSensitive };
    static int offsets[] = { 8, 12, 16, 20, 21 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igRegistryValueList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igFile::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igStringObjList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

