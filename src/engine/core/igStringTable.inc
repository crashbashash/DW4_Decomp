namespace Gap {
namespace Core {

igMetaObject *igStringTable::_Meta;
igMetaField *igStringTable::k_capacity;
igMetaField *igStringTable::k_hashCapacity;
igMetaField *igStringTable::k_strings;
igMetaField *igStringTable::k_hashIndex;

igStringTable *igStringTable::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igStringTable *)_Meta->createInstance(pool);
}

igMetaObject *igStringTable::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igStringTable::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igStringTable::retrieveVTablePointer()
{
    igStringTable temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igStringTable::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igStringTable::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igCharListNoClean::arkRegister, igIntListNoClean::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igStringTable",
        sizeof(igStringTable),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igStringTable::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_capacity", "_hashCapacity", "_strings", "_hashIndex" };
    static igMetaField **enumStorage[] = { &k_capacity, &k_hashCapacity, &k_strings, &k_hashIndex };
    static int offsets[] = { 8, 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igCharListNoClean::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igIntListNoClean::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

