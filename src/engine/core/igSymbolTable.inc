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

igSymbolTable *igSymbolTable::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igSymbolTable *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igSymbolTable::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igSymbolTable::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igUnsignedIntListNoClean::arkRegister, Gap::Core::igIntListNoClean::arkRegister, Gap::Core::igStringTable::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igSymbolTable",
        sizeof(igSymbolTable),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igSymbolTable::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_capacity", "_hashCapacity", "_lowAddress", "_highAddress", "_hashIncrement", "_symbols", "_hashIndex", "_symbolNames", "_sourceFileNames" };
    static igMetaField **enumStorage[] = { &k_capacity, &k_hashCapacity, &k_lowAddress, &k_highAddress, &k_hashIncrement, &k_symbols, &k_hashIndex, &k_symbolNames, &k_sourceFileNames };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 9);
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(-1);
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_metaObject = (int)Gap::Core::igUnsignedIntListNoClean::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->_metaObject = (int)Gap::Core::igIntListNoClean::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_metaObject = (int)Gap::Core::igStringTable::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->_metaObject = (int)Gap::Core::igStringTable::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

