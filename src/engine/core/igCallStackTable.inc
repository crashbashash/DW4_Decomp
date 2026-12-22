namespace Gap {
namespace Core {

igMetaObject *igCallStackTable::_Meta;
igMetaField *igCallStackTable::k_capacity;
igMetaField *igCallStackTable::k_hashCapacity;
igMetaField *igCallStackTable::k_callStacks;
igMetaField *igCallStackTable::k_hashIndex;

igMetaObject *igCallStackTable::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igCallStackTable::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCallStackTable::retrieveVTablePointer()
{
    igCallStackTable temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCallStackTable::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCallStackTable::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igUnsignedIntListNoClean::arkRegister, igIntListNoClean::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igCallStackTable",
        sizeof(igCallStackTable),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCallStackTable::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_capacity", "_hashCapacity", "_callStacks", "_hashIndex" };
    static igMetaField **enumStorage[] = { &k_capacity, &k_hashCapacity, &k_callStacks, &k_hashIndex };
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
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igIntListNoClean::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

