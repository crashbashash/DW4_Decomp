namespace Gap {
namespace Bec {

igMetaObject *beBinDataObject::_Meta;
igMetaField *beBinDataObject::k_dataBuffer;
igMetaField *beBinDataObject::k_dataSize;

igMetaObject *beBinDataObject::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void beBinDataObject::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beBinDataObject::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beBinDataObject",
        sizeof(beBinDataObject),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beBinDataObject::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_dataBuffer", "_dataSize" };
    static igMetaField **enumStorage[] = { &k_dataBuffer, &k_dataSize };
    static int offsets[] = { 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_memType = igCharMetaField::getMetaField();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

