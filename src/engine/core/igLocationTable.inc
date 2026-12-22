namespace Gap {
namespace Core {

igMetaObject *igLocationTable::_Meta;
igMetaField *igLocationTable::k_capacity;
igMetaField *igLocationTable::k_hashCapacity;
igMetaField *igLocationTable::k_locations;
igMetaField *igLocationTable::k_hashIndex;
igMetaField *igLocationTable::k_symbolNames;
igMetaField *igLocationTable::k_sourceFileNames;

igMetaObject *igLocationTable::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igLocationTable::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igLocationTable::retrieveVTablePointer()
{
    igLocationTable temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igLocationTable::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLocationTable::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igUnsignedIntListNoClean::arkRegister, igIntListNoClean::arkRegister, igStringTable::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igLocationTable",
        sizeof(igLocationTable),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igLocationTable::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_capacity", "_hashCapacity", "_locations", "_hashIndex", "_symbolNames", "_sourceFileNames" };
    static igMetaField **enumStorage[] = { &k_capacity, &k_hashCapacity, &k_locations, &k_hashIndex, &k_symbolNames, &k_sourceFileNames };
    static int offsets[] = { 8, 12, 16, 20, 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igUnsignedIntListNoClean::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igIntListNoClean::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igStringTable::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igStringTable::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

