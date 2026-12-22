namespace Gap {
namespace Bec {

igMetaObject *beLuaDataObject::_Meta;
igMetaField *beLuaDataObject::k_dataSize;
igMetaField *beLuaDataObject::k_data;

igMetaObject *beLuaDataObject::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beLuaDataObject::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beLuaDataObject::retrieveVTablePointer()
{
    beLuaDataObject temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beLuaDataObject::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beLuaDataObject::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beLuaDataObject",
        sizeof(beLuaDataObject),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beLuaDataObject::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_dataSize", "_data" };
    static igMetaField **enumStorage[] = { &k_dataSize, &k_data };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_memType = igCharMetaField::getMetaField();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

