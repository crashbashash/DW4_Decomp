namespace Gap {
namespace Bec {

igMetaObject *beSvPs2McImage128k::_Meta;
igMetaField *beSvPs2McImage128k::k_dataSize;
igMetaField *beSvPs2McImage128k::k_data;

igMetaObject *beSvPs2McImage128k::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvPs2McImage128k::retrieveVTablePointer()
{
    beSvPs2McImage128k temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSvPs2McImage128k::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSvPs2McImage128k::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beSvPs2McImage128k",
        sizeof(beSvPs2McImage128k),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beSvPs2McImage128k::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_dataSize", "_data" };
    static igMetaField **enumStorage[] = { &k_dataSize, &k_data };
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

