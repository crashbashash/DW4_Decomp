namespace Gap {
namespace Core {

igMetaObject *igSymbolTable::_Meta;
igMetaField *igSymbolTable::k_capacity;
igMetaField *igSymbolTable::k_hashCapacity;
igMetaField *igSymbolTable::k_lowAddress;
igMetaField *igSymbolTable::k_highAddress;
igMetaField *igSymbolTable::k_hashIncrement;
igMetaField *igSymbolTable::k_symbols;
igMetaField *igSymbolTable::k_hashIndex;
igMetaField *igSymbolTable::k_symbolNames;
igMetaField *igSymbolTable::k_sourceFileNames;

igSymbolTable *igSymbolTable::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igSymbolTable *)_Meta->createInstance(pool);
}

igMetaObject *igSymbolTable::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igSymbolTable::retrieveVTablePointer()
{
    igSymbolTable temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igSymbolTable::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igSymbolTable::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igUnsignedIntListNoClean::arkRegister, igIntListNoClean::arkRegister, igStringTable::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igSymbolTable",
        sizeof(igSymbolTable),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igSymbolTable::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_capacity", "_hashCapacity", "_lowAddress", "_highAddress", "_hashIncrement", "_symbols", "_hashIndex", "_symbolNames", "_sourceFileNames" };
    static igMetaField **enumStorage[] = { &k_capacity, &k_hashCapacity, &k_lowAddress, &k_highAddress, &k_hashIncrement, &k_symbols, &k_hashIndex, &k_symbolNames, &k_sourceFileNames };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 9);
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(-1);
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igUnsignedIntListNoClean::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igIntListNoClean::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igStringTable::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igStringTable::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

