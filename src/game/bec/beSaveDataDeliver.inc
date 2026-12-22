namespace Gap {
namespace Bec {

igMetaObject *beSaveDataDeliver::_Meta;
igMetaField *beSaveDataDeliver::k_size;
igMetaField *beSaveDataDeliver::k_data;

igMetaObject *beSaveDataDeliver::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beSaveDataDeliver::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSaveDataDeliver::retrieveVTablePointer()
{
    beSaveDataDeliver temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSaveDataDeliver::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSaveDataDeliver::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beSaveDataDeliver",
        sizeof(beSaveDataDeliver),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beSaveDataDeliver::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_size", "_data" };
    static igMetaField **enumStorage[] = { &k_size, &k_data };
    static int offsets[] = { 12, 8 };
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

